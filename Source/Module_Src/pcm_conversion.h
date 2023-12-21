/******************************************************************************
Copyright (c) 2021 - Analog Devices Inc. All Rights Reserved.
This software is proprietary & confidential to Analog Devices, Inc.
and its licensors.
******************************************************************************

Title: SigmaStudio for SHARC Application

Description: AVAS-ESE
*****************************************************************************/

#ifndef PCM_CONVERSION_PCM_CONVERSION_H_
#define PCM_CONVERSION_PCM_CONVERSION_H_

#include "adi_types.h"
typedef enum
{
    PACKED_PCM_16 = 16,
    PACKED_PCM_24 = 24,
    PACKED_PCM_32 = 32,
    UNKNOWN_FORMAT = 0
} pcm_format_t;

void multi_sample_fixed_to_float(int32_t *pInput_buffer,
                                 float32_t *pOutput_sample,
                                 pcm_format_t ePCM_format,
                                 uint32_t nNum_channles,
                                 uint32_t nNum_samples);


#endif /* PCM_CONVERSION_PCM_CONVERSION_H_ */
