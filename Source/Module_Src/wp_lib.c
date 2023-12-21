/*****************************************************************************
******************************************************************************

*****************************************************************************/
/***********************************History**********************************
*
*/

#include "wp_lib.h"

#include "adi_ss_extmod.h"
#include "adi_wavplayer_common.h"
#include "pcm_conversion.h"
#include "math.h"

#include "wp_lite_lib_extern.h"



void WP_Read_Flash(int32_t              s32_AudioAddr,
                   int32_t              s32_AudioLen,

                   float32_t *          f32p_AudioSrc,
                   float32_t *          f32p_AudioOut,
                   float32_t *          f32p_KaiserSinc,
                   WAV_PLAYER_STATE *   pWavPlayerState,
                   float32_t            f32_CurrPitch,
                   float32_t            f32_NextPitch,
                   bool                 b_read_switch,
                   bool                 b_ST_En,
                   int32_t              s32_BlockSize)
{
    /* Read audio data audio buffer */
    int32_t     s32_Sample;
    int32_t     s32_SincIdx;
    float32_t   f32_PitchSampleLen;
    float32_t   f32_PitchShiftFrac;
    float32_t   f32_BlockFrac;
    int32_t     s32_index;

    float32_t   f32_SincPoint;
    float32_t   f32_x0_Seg_L;
    float32_t   f32_x0_Seg_R;
    float32_t   f32_x0_Seg_L_Frac;
    float32_t   f32_x0_Seg_R_Frac;

    float32_t   f32_x0_L;
    float32_t   f32_x0_R;
    int32_t     s32_x1_L;
    int32_t     s32_x1_R;

    float32_t   f32_y1_L;
    float32_t   f32_y1_R;
    float32_t   f32_y2_L;
    float32_t   f32_y2_R;

    float32_t   f32_kaiserSincGain_L;
    float32_t   f32_kaiserSincGain_R;

    int32_t     s32_AudioSrcIdx_L;
    int32_t     s32_AudioSrcIdx_R;

    float32_t   f32_beta;
    float32_t   f32_delta;
    float32_t   f32_LeftStep;
    float32_t   f32_RightStep;

    int32_t     s32_intrmdtBufferLen = s32_BlockSize * 4;

    if (true == b_read_switch)
    {
        if (true == b_ST_En)
        {
            pWavPlayerState->nFWBlockSize = s32_BlockSize * 4;
        }
        else
        {
            pWavPlayerState->nFWBlockSize = s32_BlockSize;
        }
        pWavPlayerState->nBlockSize             = s32_BlockSize;
        pWavPlayerState->bLoopBackEn             = 1;

        if (pWavPlayerState->bReadEnable)
        {
            if (true == b_ST_En)
            {
                multi_sample_fixed_to_float(pWavPlayerState->pIntrmdtBuffer, f32p_AudioSrc, PACKED_PCM_16, 2, s32_intrmdtBufferLen);
                pWavPlayerState->nCurrSampleCnt += (int32_t)(pWavPlayerState->fPrevPitchFrac + pWavPlayerState->nBlockSize * f32_CurrPitch) * PCM_STEREO_DATA_SIZE;
            }
            else
            {
                multi_sample_fixed_to_float(pWavPlayerState->pIntrmdtBuffer, f32p_AudioSrc, PACKED_PCM_16, 1, s32_intrmdtBufferLen);
                pWavPlayerState->nCurrSampleCnt += (int32_t)(pWavPlayerState->fPrevPitchFrac + pWavPlayerState->nBlockSize * f32_CurrPitch) * PCM_DATA_SIZE;
            }
            if (pWavPlayerState->nCurrSampleCnt >=  pWavPlayerState->nFileLength) {
                pWavPlayerState->nCurrSampleCnt = pWavPlayerState->nCurrSampleCnt - pWavPlayerState->nFileLength;
            }

            for(s32_Sample = 0; s32_Sample < s32_BlockSize; s32_Sample++)
            {
                f32_beta = pWavPlayerState->fPrevPitchFrac + f32_CurrPitch * s32_Sample;
                f32_delta = f32_beta - (int32_t)(f32_beta);

                if (f32_delta == 0.0f) 
                {
                    if (true == b_ST_En)
                    {            
                        *(f32p_AudioOut + s32_Sample) = f32p_AudioSrc[((int32_t)(f32_beta) + SINC_PITCH_SHIFT_OFFSET) * 2];
                        *(f32p_AudioOut + s32_BlockSize + s32_Sample) = f32p_AudioSrc[((int32_t)(f32_beta) + SINC_PITCH_SHIFT_OFFSET) * 2 + 1];
                    }
                    else
                    {
                        *(f32p_AudioOut + s32_Sample) = f32p_AudioSrc[(int32_t)(f32_beta) + SINC_PITCH_SHIFT_OFFSET];
                    }
                }
                else
                {
                    f32_LeftStep = f32_delta;
                    f32_x0_Seg_L = SINC_TABLE_RESOLUTION * f32_LeftStep;
                    f32_x0_Seg_R = SINC_TABLE_RESOLUTION - f32_x0_Seg_L;

                    f32_x0_Seg_L_Frac = f32_x0_Seg_L - (int32_t)f32_x0_Seg_L;
                    f32_x0_Seg_R_Frac = f32_x0_Seg_R - (int32_t)f32_x0_Seg_R;

                    for (s32_SincIdx = 0; s32_SincIdx < SINC_PITCH_SHIFT_NUM; s32_SincIdx++)
                    {
                        f32_SincPoint = s32_SincIdx * SINC_TABLE_RESOLUTION;

                        f32_x0_L = f32_SincPoint + f32_x0_Seg_L;
                        f32_x0_R = f32_SincPoint + f32_x0_Seg_R;

                        s32_x1_L = (int32_t)f32_x0_L;
                        s32_x1_R = (int32_t)f32_x0_R;

                        f32_y1_L = f32p_KaiserSinc[s32_x1_L];
                        f32_y2_L = f32p_KaiserSinc[s32_x1_L + 1];

                        f32_y1_R = f32p_KaiserSinc[s32_x1_R];
                        f32_y2_R = f32p_KaiserSinc[s32_x1_R + 1];

                        /* Perform Linear Interpolation in Sinc Seg Seg*/
                        f32_kaiserSincGain_L = (f32_y2_L - f32_y1_L) * f32_x0_Seg_L_Frac + f32_y1_L;
                        f32_kaiserSincGain_R = (f32_y2_R - f32_y1_R) * f32_x0_Seg_R_Frac + f32_y1_R;

                        if (true == b_ST_En)
                        {
                            s32_AudioSrcIdx_L = 2 * ((int32_t)(f32_beta) + SINC_PITCH_SHIFT_OFFSET - s32_SincIdx);
                            s32_AudioSrcIdx_R = 2 * ((int32_t)(f32_beta) + SINC_PITCH_SHIFT_NUM + s32_SincIdx);
                        }
                        else
                        {
                            s32_AudioSrcIdx_L = (int32_t)(f32_beta) + SINC_PITCH_SHIFT_OFFSET - s32_SincIdx;
                            s32_AudioSrcIdx_R = (int32_t)(f32_beta) + SINC_PITCH_SHIFT_NUM + s32_SincIdx;
                        }


                        if (true == b_ST_En)
                        {
                            *(f32p_AudioOut + s32_Sample) = *(f32p_AudioOut + s32_Sample)
                                                            + f32p_AudioSrc[s32_AudioSrcIdx_L] * f32_kaiserSincGain_L
                                                            + f32p_AudioSrc[s32_AudioSrcIdx_R] * f32_kaiserSincGain_R;

                            *(f32p_AudioOut + s32_BlockSize + s32_Sample) = *(f32p_AudioOut + s32_BlockSize + s32_Sample)
                                                                            + f32p_AudioSrc[s32_AudioSrcIdx_L + 1] * f32_kaiserSincGain_L
                                                                            + f32p_AudioSrc[s32_AudioSrcIdx_R + 1] * f32_kaiserSincGain_R;
                        }
                        else
                        {
                            *(f32p_AudioOut + s32_Sample) = *(f32p_AudioOut + s32_BlockSize + s32_Sample)
                                                            + f32p_AudioSrc[s32_AudioSrcIdx_L] * f32_kaiserSincGain_L
                                                            + f32p_AudioSrc[s32_AudioSrcIdx_R] * f32_kaiserSincGain_R;
                        }
                    }
                }
            }
        }
        else
        {
            pWavPlayerState->nCurrSampleCnt = 0;
            pWavPlayerState->fPrevPitchFrac = 0.0f;

            if (true == b_ST_En)
            {
                for (s32_Sample = 0; s32_Sample < s32_BlockSize; s32_Sample++)
                {
                    *(f32p_AudioOut + s32_Sample) = 0.0f;
                    *(f32p_AudioOut + s32_BlockSize + s32_Sample)= 0.0f;
                }
            }
            else
            {
                for (s32_Sample = 0; s32_Sample < s32_BlockSize; s32_Sample++)
                {
                    *(f32p_AudioOut + s32_Sample) = 0.0f;
                }
            }
        }

        pWavPlayerState->bReadEnable = true;

        if (true == b_ST_En)
        {
            pWavPlayerState->nFileType = 1;
        }
        else
        {
            pWavPlayerState->nFileType = 0;
        }

        pWavPlayerState->nFileStartAddress = s32_AudioAddr;
        pWavPlayerState->nFileLength = s32_AudioLen;
        pWavPlayerState->fCurrPitchCoeff = f32_NextPitch + SINC_PITCH_EXTRA;

        /* Check the file length if less than 512  */
        if (pWavPlayerState->nFileLength < AUDIOFILE_MIN_LEN)
        {

            pWavPlayerState->bReadEnable = 0;
            pWavPlayerState->nCurrSampleCnt = 0;
            pWavPlayerState->fPrevPitchFrac = 0.0f;

            if (true == b_ST_En)
            {
                for (s32_Sample = 0; s32_Sample < s32_BlockSize; s32_Sample++)
                {
                    *(f32p_AudioOut + s32_Sample) = 0.0f;
                    *(f32p_AudioOut + s32_BlockSize + s32_Sample)= 0.0f;
                }
            }
            else
            {
                for (s32_Sample = 0; s32_Sample < s32_BlockSize; s32_Sample++)
                {
                    *(f32p_AudioOut + s32_Sample) = 0.0f;
                }
            }
        }

        f32_PitchSampleLen = pWavPlayerState->nBlockSize * f32_NextPitch;
        f32_PitchShiftFrac = f32_PitchSampleLen - (int32_t)(f32_PitchSampleLen);
        f32_BlockFrac = pWavPlayerState->fPrevPitchFrac + f32_PitchShiftFrac;
        pWavPlayerState->fPrevPitchFrac = f32_BlockFrac - (int32_t)( f32_BlockFrac);
    }
    else
    {
        /* Turn off SPI read when not need to read */
        pWavPlayerState->bReadEnable = false;
    }
}

void WP_Reset_Slew (float32_t   f32_Target_In,
                    uint32_t    u32_Slew_Num_In,
                    WP_SLEW_t * pSlew)
{

    pSlew->f32_Slew_End = f32_Target_In;
    pSlew->u32_Slew_Idx = u32_Slew_Num_In;
    pSlew->f32_Segments = 0;
    pSlew->u32_Is_Slew_Completed = 1;
    pSlew->u32_Slew_Num = u32_Slew_Num_In;
    pSlew->f32_Slew_Start = f32_Target_In;
}

void WP_Update_Slew(float32_t   f32_Target_In,
                    float32_t   u32_Slew_Num_In,
                    WP_SLEW_t * pSlew,
                    uint32_t    u32_Block_Size)
{

    if (u32_Slew_Num_In > 0)
    {
        if (f32_Target_In != pSlew->f32_Slew_End) {
            pSlew->u32_Slew_Idx = 1;
            pSlew->f32_Segments = (f32_Target_In - pSlew->f32_Slew_Start) / u32_Slew_Num_In;

            // update for gain process
            pSlew->f32_Gain_Proc_Start = pSlew->f32_Slew_Start;
            pSlew->f32_Gain_Proc_End = pSlew->f32_Slew_Start + pSlew->f32_Segments;

            pSlew->f32_Slew_Start = pSlew->f32_Slew_Start + pSlew->f32_Segments;
            pSlew->u32_Is_Slew_Completed = 0;
        }
        else {
            if (pSlew->u32_Slew_Idx == u32_Slew_Num_In)
            {

                /* update for gain process */
                pSlew->f32_Gain_Proc_Start = f32_Target_In;
                pSlew->f32_Gain_Proc_End = f32_Target_In;

                pSlew->u32_Is_Slew_Completed = 1;
            }
            else {
                if (u32_Slew_Num_In != pSlew->u32_Slew_Num)
                {
                    if (pSlew->u32_Is_Slew_Completed == 1)
                    {
                        pSlew->u32_Slew_Idx = u32_Slew_Num_In;

                        /* update for gain process */
                        pSlew->f32_Gain_Proc_Start = f32_Target_In;
                        pSlew->f32_Gain_Proc_End = f32_Target_In;

                    }
                    else {
                        pSlew->u32_Slew_Idx = 1;
                        pSlew->f32_Segments = (f32_Target_In - pSlew->f32_Slew_Start) / u32_Slew_Num_In;

                        /* update for gain process */
                        pSlew->f32_Gain_Proc_Start = pSlew->f32_Slew_Start;
                        pSlew->f32_Gain_Proc_End = pSlew->f32_Slew_Start + pSlew->f32_Segments;

                        pSlew->f32_Slew_Start = pSlew->f32_Slew_Start + pSlew->f32_Segments;
                        pSlew->u32_Is_Slew_Completed = 0;
                    }
                }
                else{
                    /* update for gain process */
                    pSlew->f32_Gain_Proc_Start = pSlew->f32_Slew_Start;
                    pSlew->f32_Gain_Proc_End = pSlew->f32_Slew_Start + pSlew->f32_Segments;

                    pSlew->f32_Slew_Start = pSlew->f32_Slew_Start + pSlew->f32_Segments;
                    pSlew->u32_Slew_Idx ++;
                    pSlew->u32_Is_Slew_Completed = 0;
                }
            }
        }
        pSlew->f32_Slew_End = f32_Target_In;
        pSlew->u32_Slew_Num = u32_Slew_Num_In;
    }
    else {

        /* update for gain process */
        pSlew->f32_Gain_Proc_Start = f32_Target_In;
        pSlew->f32_Gain_Proc_End = f32_Target_In;
    }
}

void WP_Slew_State_Init (WP_SLEW_t * pSlewState)
{
    pSlewState->f32_Gain_Proc_Start = 0.0f;
    pSlewState->f32_Gain_Proc_End = 0.0f;
    pSlewState->f32_Slew_Start = 0.0f;
    pSlewState->f32_Slew_End = 0.0f;
    pSlewState->f32_Segments = 0.0f;
    pSlewState->u32_Is_Slew_Completed = 0;
    pSlewState->u32_Slew_Num = 0;
    pSlewState->u32_Slew_Idx = 0;

}
