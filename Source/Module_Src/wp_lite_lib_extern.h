/*****************************************************************************
 *
 *****************************************************************************/
/***********************************CR History********************************
*
*
*/

#ifndef __WP_LIB_EXTERN_H__
#define __WP_LIB_EXTERN_H__
/* Add your custom header content here */

#include "adi_wavplayer_common.h"
#include "adi_types.h"

typedef struct WP_SLEW
{
    float32_t f32_Slew_End;
    float32_t f32_Slew_Start;
    float32_t f32_Segments;
    float32_t f32_Gain_Proc_Start;
    float32_t f32_Gain_Proc_End;
    uint32_t u32_Slew_Num;
    uint32_t u32_Slew_Idx;
    uint32_t u32_Is_Slew_Completed;

}WP_SLEW_t;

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
                   int32_t              s32_BlockSize);


void WP_Reset_Slew (float32_t   f32_Target_In,
                    uint32_t    u32_Slew_Num_In,
                    WP_SLEW_t * pSlew);

void WP_Update_Slew(float32_t   f32_Target_In,
                    float32_t   u32_Slew_Num_In,
                    WP_SLEW_t * pSlew,
                    uint32_t    u32_Block_Size);

void WP_Slew_State_Init (WP_SLEW_t * pSlewState);

#endif /* __WP_LIB_EXTERN_H__ */
