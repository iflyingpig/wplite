/*******************************************************************************
    Copyright (c) 2020 - Analog Devices Inc. All Rights Reserved.
    This software is proprietary & confidential to Analog Devices, Inc.
    and its licensors.
 ******************************************************************************
 * @file:       adi_wavplayer_common.h
 * @brief:      Data types definitions required by the wavplary driver
 * @version:    $Revision:  $
 * @date:       $Date:  $
 * Developed by:Automotive Software and Systems team, Bangalore, India
 *****************************************************************************/

#ifndef _ADI_WAVPLAYER_COMMON_H_
#define _ADI_WAVPLAYER_COMMON_H_

#include <adi_types.h>

/* enum of possible errors */
typedef enum
{
    NO_ERR,              /* No Error */
    POLL_TIMEOUT,        /* Polling toggle bit failed */
    VERIFY_WRITE,        /* Verifying write to flash failed */
    INVALID_SECTOR,      /* Invalid Sector */
    INVALID_BLOCK,       /* Invalid Block */
    UNKNOWN_COMMAND,     /* Unknown Command */
    PROCESS_COMMAND_ERR, /* Processing command */
    NOT_READ_ERROR,      /* Could not read memory from target */
    DRV_NOTAT_BREAK,     /* The application was not at AFP_BreakReady */
    BUFFER_IS_NULL,      /* Could not allocate storage for the buffer */
    NO_ACCESS_SECTOR,    /* Cannot access the sector( could be locked or something is stored there that should not be touched ) */
    WRITE_ERROR,         /* Error writing to memory */
    NO_MODE_SUPPORT,     /* Not a supported operating mode */
    SETUP_ERROR,         /* Error in setup */
    NUM_ERROR_CODES,
    OUT_OF_RANGE,
    PERMITION_DENY
} ERROR_CODE;

/* Wavplayer State Information */
typedef struct
{
    /*Schematic block size*/
    uint32_t nBlockSize;

    /*WAV player block size set in FW*/
    uint32_t nFWBlockSize;

    /*Enable/disable module*/
    uint32_t bReadEnable;

    /*Enable/disable loopback*/
    uint32_t bLoopBackEn;

    /*FW sets this flag true when end of file is reached*/
    uint32_t bEOF;

    /*FW sets the number of WAV samples parsed in a block*/
    uint32_t nValidSamples;

    /*Serial number of selected file*/
    uint32_t nFileNumber;

    /*wav file length*/
    uint32_t nFileLength;

    /*wav file start address in flash*/
    uint32_t nFileStartAddress;

    /*current flash address*/
    uint32_t nCurrFlashAddress;

    /*number of samples transfered*/
    uint32_t nCurrSampleCnt;

    /* file type - mono(0)/setero(1) */
    uint32_t nFileType;

    /*is data transfer completed*/
    uint32_t bTransferDone;

    /*Pointer to buffer into which DMA writes*/
    int32_t *pIntrmdtBuffer;

    /*pitch factor from pin*/
    float32_t fCurrPitchCoeff;

    /*prev pitch*/
    float32_t fPrevPitchFrac;

} WAV_PLAYER_STATE;

/* Wavplayer Structure */
typedef struct
{
    ERROR_CODE (*pInitWavPlater_State)(); /* parameter: (WAV_PLAYER_STATE *pState, int32_t *pnDataBuffer) */
    ERROR_CODE (*pExtFlash_ReadWave_i)(); /* parameter: (WAV_PLAYER_STATE *pState ) */
    ERROR_CODE (*pExtFlash_Read)();
    ERROR_CODE (*pExtFlash_Read_i)();
    void (*pFuncTriggerSPI)();
} WAV_PLAYER_T;

/*---------------------------------------------------------*/
#endif /* _ADI_WAVPLAYER_COMMON_H_ */
