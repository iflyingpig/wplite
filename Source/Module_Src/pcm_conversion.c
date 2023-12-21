/******************************************************************************
Copyright (c) 2021 - Analog Devices Inc. All Rights Reserved.
This software is proprietary & confidential to Analog Devices, Inc.
and its licensors.
******************************************************************************

Title: SigmaStudio for SHARC Application

Description: AVAS-ESE
*****************************************************************************/

#include "pcm_conversion.h"
#include <limits.h>

#define     S16toF32Coef  (3.0517578125e-5f)    // 1/32768
#define     S32toF32Coef  (4.656612875245797e-10f)
#define     S24toF32Coef  (1.192093037616377e-7f)

/**
 * @brief:   Convert the type of sample from fixed to float.
 * @details: function to convert a sample from fixed pt to
 *           floating pt format where the input format is
 *           packed 16/24/32 bits, and the output sample is
 *           a float
 *
 * @param:   pInput_buffer   A pointer to the input buffer were the fixed
 *                             pt sample will be retrieved.
 * @param:   pOutput_sample  A pointer to were the floating pt sample will
                               be stored.
 * @param:     ePCM_format     Specifies the format of the fixed pt sample.
 * @param:   nNum_channles   The channel number.
 * @param:   nNum_samples    The sample number.
 * */
#if __ADSP2156x__
void multi_sample_fixed_to_float(int32_t *pInput_buffer,
                                 float32_t *pOutput_sample,
                                 pcm_format_t ePCM_format,
                                 uint32_t nNum_channles,
                                 uint32_t nNum_samples)
{
    uint32_t num_samp,index;
    float32_t fTemp = 0.0;
    int16_t *ps16Inbuf = (int16_t *)pInput_buffer;
    int8_t *ps8Inbuf = (int8_t *)pInput_buffer;
    int16_t i16Temp = 0;
    int32_t s32Temp = 0;
    uint32_t i1,i2,i3;

    num_samp = nNum_channles == 1 ? nNum_samples: nNum_samples*2;

    switch (ePCM_format)
    {
        case PACKED_PCM_16:
            for (index = 0; index < num_samp; index++)
            {
                i16Temp = ps16Inbuf[index];
                fTemp = (float32_t)i16Temp;
                fTemp *= S16toF32Coef;
                pOutput_sample[index] = fTemp;
            }
            break;

        case PACKED_PCM_24:
            for (index = 0; index < num_samp; index++)
            {
                i1 = (ps8Inbuf[index*3+2] << 24) & 0xFF000000;
                i2 = (ps8Inbuf[index*3+1] << 16) & 0x00FF0000;
                i3 = (ps8Inbuf[index*3] << 8) & 0xFF00;
                s32Temp = i1 + i2 + i3;

                fTemp = s32Temp / (float32_t)(INT_MAX - 256);
                pOutput_sample[index] = fTemp;
            }

            break;

        case PACKED_PCM_32:
             for ( int index = 0; index < num_samp; index ++ )
             {
                 pOutput_sample[index] = (float32_t)pInput_buffer[index] * S32toF32Coef;
             }
            break;

        case UNKNOWN_FORMAT:
        default:
            break;
    }
}
#endif
#if __ADSP214xx__
void multi_sample_fixed_to_float(int32_t *pInput_buffer,
                                 float32_t *pOutput_sample,
                                 pcm_format_t ePCM_format,
                                 uint32_t nNum_channles,
                                 uint32_t nNum_samples)
{
    uint32_t bit_mask;
    uint32_t sign_bit;
    uint32_t num_samp;

    num_samp = nNum_channles == 1 ? nNum_samples: nNum_samples*2;

    switch (ePCM_format)
    {
        case PACKED_PCM_16:
            bit_mask = 0x0000ffff;
            sign_bit = 0x1 << (PACKED_PCM_16 -1);
            break;

        case PACKED_PCM_24:
            bit_mask = 0x00ffffff;
            sign_bit = 0x1 << (PACKED_PCM_24 -1);
            break;

        case PACKED_PCM_32:
             for ( int index = 0; index < num_samp; index ++ )
             {
                 pOutput_sample[index] = ((float32_t) ((float32_t)pInput_buffer[index])) * S16toF32Coef;
                 pOutput_sample[index+1] = ((float32_t) ((float32_t)pInput_buffer[index+1])) * S16toF32Coef;
             }
            return;

        case UNKNOWN_FORMAT:
        default:
            return;
    }

    for (int32_t index = 0; index < num_samp; index += 2)
    {
        pInput_buffer[index]   &=bit_mask;
        pInput_buffer[index+1] &=bit_mask;

        pInput_buffer[index]   = (pInput_buffer[index] & sign_bit)   ? (pInput_buffer[index]|(~bit_mask))   : pInput_buffer[index];
        pInput_buffer[index+1] = (pInput_buffer[index+1] & sign_bit) ? (pInput_buffer[index+1]|(~bit_mask)) : pInput_buffer[index+1];

        pOutput_sample[index] = ((float32_t) ((float32_t)pInput_buffer[index])) * S16toF32Coef;
        pOutput_sample[index+1] = ((float32_t) ((float32_t)pInput_buffer[index+1])) * S16toF32Coef;
    }

}
#endif
