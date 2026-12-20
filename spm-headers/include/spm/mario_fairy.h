#pragma once

#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::mario_fairy)

typedef struct
{
/* 0x0 */ u32 itemId;
/* 0x4 */ void * useFunc;
} FairyUseFuncDef;
SIZE_ASSERT(FairyUseFuncDef, 0x8)

DECOMP_STATIC(FairyUseFuncDef fairyUseFuncs[13])

void fn_8012FFD4();
void fn_80130044();
void fn_801300B4();
void fn_80130204(s32 command);
void fn_801302E8(s32 id, s32 command);
void * fn_80130404(s32 id);
s32 fn_8013045C(s32 id);
s32 fn_801305D8(s32 id);
s32 fn_80130648();
s32 marioFairyUse();

CPP_WRAPPER_END()
