/*****************************************************************************
******************************************************************************

*****************************************************************************/
/***********************************History**********************************
*
*/

#include "adi_ss_extmod.h"
#include "asd_wp_lite.h"
#include "wp_lite_lib_extern.h"
#include "pcm_conversion.h"
#include "math.h"

#ifdef EVALUATION
#define EVALAUTION_COUNT_BLK  (4*60*60)*48000/64
#endif


void WP_Gain(float32_t *f32p_audio,
             float32_t f32_GainPre,
             float32_t f32_GainCurr,
             uint32_t  u32_BlockSize,
             float32_t f32_Gain_Divisor,
             uint32_t  u32_SamplesPerGain)
{

    uint32_t u32_i = 0;
    uint32_t u32_j = 0;
    float32_t f32_gain;

    float32_t f32_Gain_Seg = (f32_GainCurr - f32_GainPre) * f32_Gain_Divisor;

    f32_gain = f32_GainPre;

    do
    {
        f32_gain += f32_Gain_Seg;

        for(u32_j = 0; u32_j < u32_SamplesPerGain; u32_j++)
        {
            f32p_audio[u32_i + u32_j] = f32p_audio[u32_i + u32_j] * f32_gain;
        }

        u32_i += u32_SamplesPerGain;
    }while(u32_i < u32_BlockSize);
}

void WP_ClrOutBuf(ASD_WP_STATE_t * pState)
{
    int32_t s32_i;
    int32_t s32_j;

    for (s32_j = 0; s32_j < WPE_NUM; s32_j++)
    {
        for (s32_i = 0; s32_i < pState->s32_blocksize; s32_i++)
        {
            pState->f32pa_Out[s32_j * 2][s32_i] = 0.0f;
            pState->f32pa_Out[s32_j * 2 + 1][s32_i] = 0.0f;
        }
    }
}

float32_t  WP_Get_Table_Value(float32_t *f32p_lut,
                              uint32_t  s32_lut_len,
                              float32_t f32_x_start,
                              float32_t f32_x_end,
                              float32_t f32_x_in)
{
    float32_t f32_ret;
    float32_t f32_position;
    int32_t   s32_i;

    /* f32p_lut: even item is X(VIN), odd item is Y(Value) */
    /* (VIN[0], Value[0]) (VIN[1], Value[1]) ...... (VIN[N], Value[N]) */
    if (f32_x_in <= f32p_lut[0])
    {
        f32_ret = f32p_lut[1];
    }
    else if(f32_x_in >= f32p_lut[(s32_lut_len - 1) * 2])
    {
        f32_ret = f32p_lut[(s32_lut_len - 1) * 2 + 1];
    }
    else
    {
        /* Find the correct 2 adjacent points */
        for (s32_i = 1; s32_i < s32_lut_len; s32_i ++)
        {
            if(f32p_lut[s32_i * 2] >= f32_x_in)
            {
                /* Avoid divide by zero */
                if (f32p_lut[s32_i * 2 + 1] != f32p_lut[(s32_i - 1) * 2 + 1])
                {
                    /* Position is calculated by odd index */
                    f32_position = (f32_x_in - f32p_lut[(s32_i - 1) * 2]) / (f32p_lut[s32_i * 2] - f32p_lut[(s32_i - 1) * 2]);

                    /* Value is calculated by even index */
                    f32_ret = f32p_lut[(s32_i - 1) * 2 + 1] + f32_position * (f32p_lut[s32_i * 2 + 1] - f32p_lut[(s32_i - 1) * 2 + 1]);
                    break;
                }
                else
                {
                    f32_ret = f32p_lut[s32_i * 2 + 1];
                }
            }
        }
    }

    return f32_ret;
}


bool WP_Check_Table(float32_t *   f32p_lut,
                   int32_t       s32_lut_len,
                   float32_t     f32_value_min,
                   float32_t     f32_value_max)
{
    int32_t    s32_i;
    ASD_WP_RESULT    eResult = ASD_WP_SUCCESS;
    for (s32_i = 0; s32_i < s32_lut_len; s32_i ++)
    {
        /* f32p_lut: even item is X(VIN), odd item is Y(Value) */
        /* (VIN[0], Value[0]) (VIN[1], Value[1]) ...... (VIN[N], Value[N]) */
        if ((f32p_lut[s32_i * 2 + 1] > f32_value_max) || (f32p_lut[s32_i * 2 + 1] < f32_value_min))
        {
            eResult = ASD_WP_FAILED;
        }
    }

    return eResult;
}

void WP_Gear (E_GEAR_STATE_t e_gear,
              WPE_DR_UI_t* pWPE_DR_UI,
              float32_t* f32p_tempGain)
{
    switch(e_gear)
    {
        case (GEAR_STATE_P):
            *f32p_tempGain = 0;
            break;
        case (GEAR_STATE_R):
            *f32p_tempGain = powf(10, pWPE_DR_UI->f32_WPE_RGain * 0.05);
            break;
        case (GEAR_STATE_D):
            *f32p_tempGain = powf(10, pWPE_DR_UI->f32_WPE_DGain * 0.05);
            break;
        case (GEAR_STATE_N):
            *f32p_tempGain = powf(10, pWPE_DR_UI->f32_WPE_NGain * 0.05);
            break;
        default:
            break;
    }
}

void WP_Process(SSBlockAlgo* pBlkAlgoInfo,
                ASD_WP_PARAM_t * pParam,
                ASD_WP_STATE_t * pState,
                float32_t * f32p_audioData)
{
    float32_t       f32_vin                = (float32_t)0;
    float32_t       f32_temp_gain          = (float32_t)0;
    int32_t         s32_dg_idx             = (int32_t)0;
    int32_t         s32_sample_idx         = (int32_t)0;
    int32_t         s32_Gear_Input         = (int32_t)0;
    float32_t       f32a_WPE_G_Temp_G;
    int32_t         s32_isMuteEnable       = (int32_t)0;

    WP_UI_t *       pWP                     = 0;
    WPE_DR_UI_t *   pWPE_DR                 = 0;
    DG_UI_t *       pDG_UI                  = 0;

    ASD_WP_RESULT   eResult                 =  ASD_WP_SUCCESS;

    float32_t    f32_value_min              = (float32_t)0;
    float32_t    f32_value_max              = (float32_t)0;
    pState->u32_cnt++;


    /* Processing loop: WPE Number */
    pWP = (WP_UI_t *)&(pParam->WPn);

    if ((pWP->s32_WP_Enable)
        && (pWP->s32_WP_VIN_Select >= VIN_SEL_MIN)
        && (pWP->s32_WP_VIN_Select <= VIN_SEL_MAX))
    {
        f32_vin = pState->f32pa_In[pWP->s32_WP_VIN_Select - 1][0];

        if ((f32_vin >= pWP->f32_WP_VIN_Start) && (f32_vin < pWP->f32_WP_VIN_End))
        {
            /* Check pitch */
            if ((pWP->s32_WP_Pitch_Pts >= WP_PITCH_PTS_MIN)
                && (pWP->s32_WP_Pitch_Pts <= WP_PITCH_PTS_MAX))
            {
                /* Check pitch table range : 0.5 ~ 3*/
                if (ASD_WP_SUCCESS == WP_Check_Table(pWP->f32a_WP_Pitch_Curve,
                                                     pWP->s32_WP_Pitch_Pts,
                                                     PITCH_MIN,
                                                     PITCH_MAX))
                {
                    pState->WPE_PITCH.f32_CurrPitch = pState->WPE_PITCH.f32_NextPitch;
                    /* Find next pitch */
                    pState->WPE_PITCH.f32_NextPitch = WP_Get_Table_Value(pWP->f32a_WP_Pitch_Curve,
                                                                         pWP->s32_WP_Pitch_Pts,
                                                                         0,
                                                                         0,
                                                                         f32_vin);
                    /* Read audio from flash according to next pitch */
                    /* Audio data will be played next round */
                    WP_Read_Flash(pParam->WPn.s32_WP_Audio_Addr,
                                  pParam->WPn.s32_WP_Audio_Len,
                                  f32p_audioData,
                                  pState->f32pa_Out[OUT_WPE0],
                                  pState->f32pa_In[IN_KS],
                                  (WAV_PLAYER_STATE *)(pState->u32a_WPE_State_Addr),
                                  pState->WPE_PITCH.f32_CurrPitch,
                                  pState->WPE_PITCH.f32_NextPitch,
                                  true,
                                  false,
                                  pState->s32_blocksize);

                    /* Pitch conversion will be performed using current pitch */
                    /* Use the data from the buffer in state memory */
                }
                else
                {
                    eResult = ASD_WP_FAILED;
                    pState->u32_err_num = WP_PITCH_VALUE_ERR;
                }
            }
            else
            {
                eResult = ASD_WP_FAILED;
                pState->u32_err_num = WP_PITCH_PTS_ERR;
            }
        }
        else
        {
            WP_Read_Flash(pParam->WPn.s32_WP_Audio_Addr,
                          pParam->WPn.s32_WP_Audio_Len,
                          f32p_audioData,
                          pState->f32pa_Out[OUT_WPE0],
                          pState->f32pa_In[IN_KS],
                          (WAV_PLAYER_STATE *)(pState->u32a_WPE_State_Addr),
                          pState->WPE_PITCH.f32_CurrPitch,
                          pState->WPE_PITCH.f32_NextPitch,
                          false,
                          false,
                          pState->s32_blocksize);
        }
    }

    if (eResult == ASD_WP_SUCCESS)
    {
        for (s32_dg_idx = 0; s32_dg_idx < DG_NUM; s32_dg_idx++)
        {
            if (pParam->DGn[s32_dg_idx].s32_DG_Enable)
            {
                if ((pParam->DGn[s32_dg_idx].s32_DG_Pts >= DG_PTS_MIN)
                        && (pParam->DGn[s32_dg_idx].s32_DG_Pts <= DG_PTS_MAX))
                {
                    f32_value_min = pParam->DGn[s32_dg_idx].f32a_DG_Curve[0];
                    f32_value_max = pParam->DGn[s32_dg_idx].f32a_DG_Curve[(pParam->DGn[s32_dg_idx].s32_DG_Pts - 1) * 2];

                    if (f32_value_min <= f32_value_max)
                    {
                        pDG_UI = &(pParam->DGn[s32_dg_idx]);

                        if ((pDG_UI->s32_DG_VIN_Select - 1) != -1) /* DG VIN is selected */
                        {
                            f32_vin = pState->f32pa_In[pDG_UI->s32_DG_VIN_Select - 1][0];

                            if ((f32_vin >= f32_value_min)
                                 && (f32_vin <= f32_value_max))
                            {
                                /* get dynamic gain next */
                                f32_temp_gain = WP_Get_Table_Value(pParam->DGn[s32_dg_idx].f32a_DG_Curve,
                                                                   pParam->DGn[s32_dg_idx].s32_DG_Pts,
                                                                   0,
                                                                   0,
                                                                   f32_vin);

                            }
                            else if(f32_vin < f32_value_min)
                            {
                                f32_temp_gain = pParam->DGn[s32_dg_idx].f32a_DG_Curve[0];
                            }
                            else
                            {
                                f32_temp_gain = pParam->DGn[s32_dg_idx].f32a_DG_Curve[pParam->DGn[s32_dg_idx].s32_DG_Pts - 1];
                            }

                            /* perform dynamic gain slew control */
                            if (f32_temp_gain >= pState->WPE_DG_G[s32_dg_idx].f32_Slew_End)
                            {
                                WP_Update_Slew(f32_temp_gain, pDG_UI->s32_DG_PSlew_Num, &pState->WPE_DG_G[s32_dg_idx], pState->s32_blocksize);
                            }
                            else
                            {
                                WP_Update_Slew(f32_temp_gain, pDG_UI->s32_DG_NSlew_Num, &pState->WPE_DG_G[s32_dg_idx], pState->s32_blocksize);
                            }

                            WP_Gain(pState->f32pa_Out[OUT_WPE0],
                                    pState->WPE_DG_G[s32_dg_idx].f32_Gain_Proc_Start,
                                    pState->WPE_DG_G[s32_dg_idx].f32_Gain_Proc_End,
                                    pState->s32_blocksize,
                                    pState->f32_GainDivisor,
                                    pState->u32_SamplesPerGain);
                        }
                    }
                    else
                    {
                        eResult = ASD_WP_FAILED;
                        pState->u32_err_num = WP_DG_VIN_START_END_ERR | (s32_dg_idx << ASD_DG_IDX_POS);
                    }
                }
                else
                {
                    eResult = ASD_WP_FAILED;
                    pState->u32_err_num = WP_DG_PTS_ERR | (s32_dg_idx << ASD_DG_IDX_POS);
                }
            }
        }

        s32_Gear_Input = pState->f32pa_In[IN_GEAR][0];
        s32_isMuteEnable = pState->f32pa_In[IN_MUTE][0];

        if (s32_isMuteEnable == 1)
        {
            f32a_WPE_G_Temp_G = 0;
        }
        else
        {
            pWPE_DR = &(pParam->WPE_DRn);

            WP_Gear(s32_Gear_Input, pWPE_DR, &f32a_WPE_G_Temp_G);

            f32a_WPE_G_Temp_G = f32a_WPE_G_Temp_G * powf(10, pWP->f32_WP_Prescaler * 0.05);
        }

        WP_Update_Slew(f32a_WPE_G_Temp_G, pParam->MISC.s32_Mute_Slew_Num, &pState->WPE_Mute_G, pState->s32_blocksize);

        WP_Gain(pState->f32pa_Out[OUT_WPE0],
                pState->WPE_Mute_G.f32_Gain_Proc_Start,
                pState->WPE_Mute_G.f32_Gain_Proc_End,
                pState->s32_blocksize,
                pState->f32_GainDivisor,
                pState->u32_SamplesPerGain);
    }

    if (eResult == ASD_WP_FAILED)
    {
        /* Error: Fill the output buffer with 0 and output the error code */
        pState->f32pa_Out[OUT_DEBUG][0] = (uint32_t)pState->u32_err_num;
        WP_ClrOutBuf(pState);
    }

}

void WP_Disable_Init (SSBlockAlgo* pBlkAlgoInfo)
{
    int32_t      s32_dg_idx             = (int32_t)0;

    ASD_WP_STATE_t * pState = (ASD_WP_STATE_t *)pBlkAlgoInfo->pState;
    ASD_WP_PARAM_t * pParam = pBlkAlgoInfo->pParam;
    float32_t * f32p_audioData =&(pState->f32_Audio_Memory_Start);

    pState->u32_cnt = 0;

    pState->WPE_PITCH.f32_CurrPitch = (float32_t)1.0f;
    pState->WPE_PITCH.f32_NextPitch = (float32_t)1.0f;

    WP_Slew_State_Init (&pState->WPE_Mute_G);

    for (s32_dg_idx = 0; s32_dg_idx < DG_NUM; s32_dg_idx++)
    {
        WP_Slew_State_Init (&(pState->WPE_DG_G[s32_dg_idx]));
    }

    WP_ClrOutBuf(pState);
}

void BPROCESS_ASD_WP_LITE (SSBlockAlgo* pBlkAlgoInfo)
{
    int32_t     s32_Is_Enable   = (int32_t)0;
    int32_t     s32_wpe_idx     = (int32_t)0;
    int32_t     s32_sample      = (int32_t)0;

    int32_t     s32_dg_idx      = (int32_t)0;

    WP_UI_t *   pWP             = 0;
    WP_UI_t *   pWP_next        = 0;
    FlashReaderStateAddress_t * p_flash_Reader;

    ASD_WP_RESULT eResult       =  ASD_WP_SUCCESS;

    /* Cast the state memory */
    ASD_WP_STATE_t * pState = (ASD_WP_STATE_t *)pBlkAlgoInfo->pState;

    /* Cast the parameter memory */
    ASD_WP_PARAM_t * pParam = (ASD_WP_PARAM_t *)pBlkAlgoInfo->pParam;

    float32_t * f32p_audioData = &(pState->f32_Audio_Memory_Start);

    p_flash_Reader = (FlashReaderStateAddress_t *)((int32_t)(pState->f32pa_In[IN_STATE][0]));

    pState->u32a_WPE_State_Addr = p_flash_Reader->u32a_WPStateAddress[0];

    pState->f32pa_Out[OUT_OTA][0] = 1U;
    pState->f32pa_Out[OUT_OTA][1] = (uint32_t)pParam;

    s32_Is_Enable = pState->f32pa_In[IN_EN][0];

#ifdef EVALUATION
    if(++pState->u32EvaluationBlockCount > EVALAUTION_COUNT_BLK)
    {
        s32_Is_Enable = 0;
    }
#endif

    if (s32_Is_Enable == 1)
    {
        switch(pParam->MISC.s32_SamplesPerGain)
        {
            case 0:
                pState->u32_SamplesPerGain = N_SAMPLES_PER_GAIN_1;
                break;
            case 1:
                pState->u32_SamplesPerGain = N_SAMPLES_PER_GAIN_1;
                break;
            case 2:
                pState->u32_SamplesPerGain = N_SAMPLES_PER_GAIN_4;
                break;
            case 3:
                pState->u32_SamplesPerGain = N_SAMPLES_PER_GAIN_8;
                break;
            case 4:
                pState->u32_SamplesPerGain = N_SAMPLES_PER_GAIN_16;
                break;
            default:
                pState->u32_SamplesPerGain = N_SAMPLES_PER_GAIN_1;
                break;
        }

        pState->f32_GainDivisor = pState->f32_blocksize_inv * (float)pState->u32_SamplesPerGain;

        WP_Process(pBlkAlgoInfo, pParam, pState, f32p_audioData);
    }
    else
    {
        WP_Disable_Init (pBlkAlgoInfo);

        for (s32_wpe_idx = 0; s32_wpe_idx < WPE_NUM; s32_wpe_idx++)
        {
            ((WAV_PLAYER_STATE *)(pState->u32a_WPE_State_Addr))->bReadEnable = 0;
            ((WAV_PLAYER_STATE *)(pState->u32a_WPE_State_Addr))->nCurrSampleCnt = 0;
            ((WAV_PLAYER_STATE *)(pState->u32a_WPE_State_Addr))->fPrevPitchFrac = 0;
        }
        WP_ClrOutBuf(pState);
    }

    int32_t s32_temp_value;
    s32_temp_value = (int32_t)0;
    *(uint32_t *)&pState->f32pa_Out[OUT_DEBUG][s32_temp_value] = (uint32_t)pState->GInfo.s32_Module_UID;
    s32_temp_value++;
    *(uint32_t *)&pState->f32pa_Out[OUT_DEBUG][s32_temp_value] = (uint32_t)pState->GInfo.s32_Module_VER;
    s32_temp_value++;
    *(uint32_t *)&pState->f32pa_Out[OUT_DEBUG][s32_temp_value] = (uint32_t)pParam;
    s32_temp_value++;
    *(uint32_t *)&pState->f32pa_Out[OUT_DEBUG][s32_temp_value] = (uint32_t)pState;
    s32_temp_value++;
    *(uint32_t *)&pState->f32pa_Out[OUT_DEBUG][s32_temp_value] = (uint32_t)pState->u32_err_num;
    return;
}


#pragma section("seg_pmco")
void INIT_ASD_WP_LITE (SSBlockAlgo* pBlkAlgoInfo)
{
    int32_t s32_i = (int32_t)0;

    /* Cast the state memory */
    ASD_WP_STATE_t * pState = (ASD_WP_STATE_t *)pBlkAlgoInfo->pState;

    /* Cast the parameter memory */
    ASD_WP_PARAM_t * pParam = (ASD_WP_PARAM_t *)pBlkAlgoInfo->pParam;

    float32_t * f32p_audioData =&(pState->f32_Audio_Memory_Start);

    /* Clear State Memory */
    for (s32_i = 0; s32_i < ASD_WP_STAT_LEN; s32_i++)
    {
        pBlkAlgoInfo->pState[s32_i] = (int32_t)0;
    }

    /* Fill the state memory with useful info */
    pState->GInfo.s32_Module_UID     = pParam->MISC.s32_Module_UID;
    pState->GInfo.s32_Module_VER     = pParam->MISC.s32_Module_VER;
    pState->GInfo.pParam             = pParam;

    /* Fill the input pointer */
    for (int32_t s32_i = 0; s32_i < ASD_IN_NUM ; s32_i++)
    {
        pState->f32pa_In[s32_i] = (float32_t *)&pBlkAlgoInfo->pInputs[s32_i].pSamples[0];
    }

    /* Fill the output pointer */
    for (int32_t s32_i = 0; s32_i < ASD_OUT_NUM; s32_i++)
    {
        pState->f32pa_Out[s32_i] = (float32_t *)&pBlkAlgoInfo->pOutputs[s32_i].pSamples[0];
    }

    pState->WPE_PITCH.f32_CurrPitch = (float32_t)1.0f;
    pState->WPE_PITCH.f32_NextPitch  = (float32_t)1.0f;

    /* Get the block size */
    pState->s32_blocksize = (int32_t)pBlkAlgoInfo->pInputs[0].pBlockProperties->nBlockSize;

    pState->u32_Sinc_Addr = pState->f32pa_In[IN_KS][0];

    pState->f32pa_Out[OUT_OTA][0] = 1U;
    pState->f32pa_Out[OUT_OTA][1] = (uint32_t)pParam;

    /* Clear audio data buffer in state memory */
    for (s32_i = 0; s32_i < 8 * pState->s32_blocksize; s32_i++) {

        f32p_audioData[s32_i] = (float32_t)0.0f;

    }
    /* Clear output audio data buffer */
    WP_ClrOutBuf(pState);

    if (pState->s32_blocksize != 0)
    {
        pState->f32_blocksize_inv = 1.0f / (float32_t)(pState->s32_blocksize);
    }

    /* Init done */
}
