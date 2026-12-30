/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/spmario.h>

extern "C" {

typedef struct
{
    f32 unknown_0x0;
    f32 unknown_0x4;
    f32 unknown_0x8;
    f32 unknown_0xc;
    f32 unknown_0x10;
    u8 unknown_0x14[4];
    OSTime time;
    f32 unknown_0x20;
    f32 unknown_0x24;
    f32 unknown_0x28;
    f32 unknown_0x2c;
    f32 unknown_0x30;
} ShiftWork;
SIZE_ASSERT(ShiftWork, 0x38)

static ShiftWork work;
static ShiftWork * wp = &work;

static inline void resetShift()
{
    wp->unknown_0x0 = 0.0f;
    wp->unknown_0x4 = 0.0f;
    wp->unknown_0x8 = 0.0f;
    wp->unknown_0xc = 0.0f;
    wp->unknown_0x10 = 0.0f;
    wp->unknown_0x20 = 300.0f;
    wp->unknown_0x24 = 3.0f;
    wp->unknown_0x28 = 0.002f;
    wp->unknown_0x2c = 0.0f;
    wp->unknown_0x30 = 0.0f;
}
void fn_80053F04();
void fn_80054688();
void fn_8005466C();

void fn_80053F04()
{
    resetShift();
}

// NOT_DECOMPILED fn_80053F68

void fn_8005466C()
{
    wp->time = gp->time;
}

void fn_80054688()
{
    resetShift();
}

}
