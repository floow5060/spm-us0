#ifndef RVL_SDK_OS_FAST_CAST_H
#define RVL_SDK_OS_FAST_CAST_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif

#define OS_GQR_TYPE_U8 4
#define OS_GQR_TYPE_U16 5
#define OS_GQR_TYPE_S8 6
#define OS_GQR_TYPE_S16 7

void OSInitFastCast(void);

void OSSetGQR6(u32 type, u32 scale);

void OSSetGQR7(u32 type, u32 scale);

/******************************************************************************
 *
 * Convert from U8
 *
 ******************************************************************************/
f32 __OSu8tof32(u8* in);

void OSu8tof32(u8* in, volatile f32* out);

/******************************************************************************
 *
 * Convert from U16
 *
 ******************************************************************************/
f32 __OSu16tof32(u16* arg);

void OSu16tof32(u16* in, volatile f32* out);

/******************************************************************************
 *
 * Convert from S16
 *
 ******************************************************************************/
f32 __OSs16tof32(s16* arg);

void OSs16tof32(s16* in, volatile f32* out);

/******************************************************************************
 *
 * Convert from F32
 *
 ******************************************************************************/
u8 __OSf32tou8(f32 arg);

void OSf32tou8(f32* in, volatile u8* out);

u16 __OSf32tou16(f32 arg);

void OSf32tou16(f32* in, volatile u16* out);

s16 __OSf32tos16(f32 arg);

void OSf32tos16(f32* in, volatile s16* out);

#ifdef __cplusplus
}
#endif
#endif
