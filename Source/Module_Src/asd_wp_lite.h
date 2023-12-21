/*****************************************************************************
 *
 *****************************************************************************/
/***********************************CR History********************************
*
*
*/

#ifndef __ASD_SP_H__
#define __ASD_SP_H__
/* Add your custom header content here */

#include "adi_wavplayer_common.h"
#include "adi_types.h"
#include "wp_lite_lib_extern.h"

#define WP_PITCH_PTS                (20)
#define DG_PTS                      (20)
#define WP_NUM                      (1)
#define WP_NUM_MIN                  (1)
#define WP_NUM_END                  (-1)
#define WPE_NUM                     (1)
#define DG_NUM                      (4)

#define WP_PITCH_PTS_MIN            (2)
#define DG_PTS_MIN                  (2)

#define WP_PITCH_PTS_MAX            WP_PITCH_PTS
#define DG_PTS_MAX                  DG_PTS

#define ASD_WP_STAT_LEN             (sizeof(ASD_WP_STATE_t)/4)

#define IN_SPEED                    (0)
#define IN_PEDAL                    (1)
#define IN_RPM                      (2)
#define IN_AUX1                     (3)
#define IN_AUX2                     (4)
#define IN_GEAR                     (5)
#define IN_EN                       (6)
#define IN_MUTE                     (7)
#define IN_KS                       (8)
#define IN_STATE                    (9)
#define OUT_WPE0                    (0)
#define OUT_OTA                     (1)
#define OUT_DEBUG                   (2)

#define ASD_IN_NUM                  (10)
#define ASD_OUT_NUM                 (3)

#define VIN_SEL_MIN                 (IN_SPEED + 1)
#define VIN_SEL_MAX                 (IN_AUX2 + 1)

#define BLOCKSIZE_MIN               BLOCKSIZE_12
#define BLOCKSIZE_12                (12)
#define BLOCKSIZE_16                (16)
#define BLOCKSIZE_24                (24)
#define BLOCKSIZE_32                (32)
#define BLOCKSIZE_48                (48)
#define BLOCKSIZE_64                (64)
#define BLOCKSIZE_96                (96)
#define BLOCKSIZE_128               (128)
#define BLOCKSIZE_256               (256)
#define BLOCKSIZE_MAX               BLOCKSIZE_256

#define WPE_GAIN_DISABLE            (0)
#define PITCH_MAX                   (3)
#define PITCH_MIN                   (0.1)

#define SINC_PITCH_OFFSET           (0.3125)
#define N_SAMPLES_PER_GAIN_1        (1)
#define N_SAMPLES_PER_GAIN_4        (4)
#define N_SAMPLES_PER_GAIN_8        (8)
#define N_SAMPLES_PER_GAIN_16       (16)

#define MAX_ADDRESS_COUNT_PER_PIN   (2)

/* Error type or number */
#define  ASD_WP_ERR                 (0x01 << 16)
#define  ASD_WP_IDX_POS             (8)
#define  ASD_DG_IDX_POS             (8)

#define  WPE_FIRST_WP_OUT_OF_RANGE  ((0x01) | ASD_WP_ERR)
#define  WP_NEXT_OUT_OF_RANGE       ((0x02) | ASD_WP_ERR)
#define  WP_IN_LINK_BUT_DISABLED    ((0x03) | ASD_WP_ERR)
#define  WP_VIN_START_END_ERR       ((0x04) | ASD_WP_ERR)
#define  WP_VIN_SPAN_OVERLAP_ERR    ((0x05) | ASD_WP_ERR)
#define  WP_PITCH_PTS_ERR           ((0x06) | ASD_WP_ERR)
#define  WP_PITCH_VALUE_ERR         ((0x07) | ASD_WP_ERR)
#define  WP_VIN_SEL_ERR             ((0x08) | ASD_WP_ERR)
#define  WP_FADE_PTS_ERR            ((0x09) | ASD_WP_ERR)
#define  WP_FADE_END_START_ERR      ((0x0A) | ASD_WP_ERR)
#define  WP_DG_VIN_START_END_ERR    ((0x0D) | ASD_WP_ERR)
#define  WP_DG_PTS_ERR              ((0x0E) | ASD_WP_ERR)
#define  WP_LINK_TABLE_VIN_SEL_ERR  ((0x0F) | ASD_WP_ERR)
#define  WP_NEXT_EQUAL_TO_THIS      ((0x10) | ASD_WP_ERR)

#define  WPE_LINK_EXCCEED_MAX       ((0x11) | ASD_WP_ERR)
#define  DG_MODE_ERR                ((0x12) | ASD_WP_ERR)
#define  AM_MODE_ERR                ((0x13) | ASD_WP_ERR)

#define  ASD_WP_ERR_GO              (0)
#define  ASD_WP_ERR_ASSERT          (1)

#define E_ASD_WP_SUCCESS            (0U)
#define E_ASD_WP_FAILED             (1U)

#define WPE0_INDEX                  (0)
#define SINC_PITCH_SHIFT_NUM        (7)
#define SINC_PITCH_SHIFT_OFFSET     (6)
#define SINC_TABLE_RESOLUTION       (100)
#define PCM_DATA_SIZE               (2)
#define NULL ((void*)0)
#define SPI_Handler_NOT_Enable      (111)

typedef enum SSResult
{
    ASD_WP_SUCCESS             = E_ASD_WP_SUCCESS,
    ASD_WP_FAILED              = E_ASD_WP_FAILED
} ASD_WP_RESULT;

typedef struct WP_UI
{
    int32_t        s32_WP_Enable;                       /* SP enable */
    float32_t      f32_WP_VIN_Start;                    /* SP working range start */
    float32_t      f32_WP_VIN_End;                      /* SP working range end */
    int32_t        s32_WP_Audio_Addr;                   /* SP audio file start offset */
    int32_t        s32_WP_Audio_Len;                    /* SP audio file length */
    int32_t        s32_WP_VIN_Select;                   /* SP main vehicle input */
    float32_t      f32_WP_Prescaler;                    /* Audio pre-scaler gain */
    int32_t        s32_WP_Pitch_Pts;                    /* Pitch table points */
    float32_t      f32a_WP_Pitch_Curve[WP_PITCH_PTS];   /* Pitch table */
}WP_UI_t;

typedef struct DG_UI
{
    int32_t         s32_DG_Enable;                      /* Gain enable */
    int32_t         s32_DG_Pts;                         /* Gain table points */
    int32_t         s32_DG_VIN_Select;                  /* Gain table vehicle input */
    float32_t       f32a_DG_Curve[DG_PTS];              /* Gain table */
    int32_t         s32_DG_PSlew_Num;                   /* Positive slew number */
    int32_t         s32_DG_NSlew_Num;                   /* Negative slew number */
}DG_UI_t;

typedef struct WPE_DR_UI
{
    float32_t       f32_WPE_DGain;                      /* Gear D gain */
    float32_t       f32_WPE_RGain;                      /* Gear R gain */
    float32_t       f32_WPE_NGain;                      /* Gear N gain */
}WPE_DR_UI_t;

typedef struct MISC_UI
{
    int32_t         s32_Mute_Slew_Num;                  /* Mute slew number */
    int32_t         s32_Module_UID;                     /* Module ID */
    int32_t         s32_Module_VER;                     /* Module Version */
    int32_t         s32_SamplesPerGain;
}MISC_UI_t;

typedef struct ASD_WP_PARAM
{
    WP_UI_t         WPn;
    DG_UI_t         DGn[DG_NUM];
    WPE_DR_UI_t     WPE_DRn;
    MISC_UI_t       MISC;
}ASD_WP_PARAM_t;

typedef struct ASD_WP_GINFO
{
    int32_t             s32_Module_UID;
    int32_t             s32_Module_VER;
    ASD_WP_PARAM_t *    pParam;
}ASD_WP_GINFO_t;

typedef struct WPE_PITCH
{
    float32_t   f32_CurrPitch;
    float32_t   f32_NextPitch;
}WPE_PITCH_t;

typedef  enum E_GEAR_STATE
{
    GEAR_STATE_P,
    GEAR_STATE_R,
    GEAR_STATE_D,
    GEAR_STATE_N,
}E_GEAR_STATE_t;

typedef struct ASD_WP_STATE
{
    ASD_WP_GINFO_t      GInfo;
    uint32_t            u32_err_num;
    uint32_t            u32_cnt;
    float32_t *         f32pa_In[ASD_IN_NUM];
    float32_t *         f32pa_Out[ASD_OUT_NUM];
    int32_t             s32_blocksize;
    float32_t           f32_blocksize_inv;
    float32_t           f32_WPE_Prescaler;
    WPE_PITCH_t         WPE_PITCH;

    WP_SLEW_t           WPE_DG_G[DG_NUM];
    WP_SLEW_t           WPE_Mute_G;
    uint32_t            u32_Sinc_Addr;
    uint32_t            u32a_WPE_State_Addr;
    /* Make state memory size is modified accordingly in
     * .SSG file .SSG file .SSG file!! */
    float32_t           f32_GainDivisor;
    uint32_t            u32_SamplesPerGain;
#ifdef EVALUATION
    uint32_t            u32EvaluationBlockCount;
#endif
    float32_t		    f32_Audio_Memory_Start;//must place in the last of state
}ASD_WP_STATE_t;                                     

typedef struct FlashReaderStateAddress
{
    /*the count of the output wp state address*/
    uint32_t     u32_WPStateAddressCount;
    /*the address array of the WP state*/
    uint32_t    u32a_WPStateAddress[MAX_ADDRESS_COUNT_PER_PIN];
} FlashReaderStateAddress_t;

#endif /* __ASD_SP_H__ */
