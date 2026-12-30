/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/mario.h>
#include <spm/mario_sbr.h>
#include <spm/mario_motion.h>

extern "C" {

void fn_8017532C(MarioWork * mp);

// NOT_DECOMPILED fn_80174FF8

void fn_8017532C(MarioWork * mp)
{
    mp->miscFlags &= ~(MARIO_MISC_FLAG_SWIM | 0x10000000);
    mp->dispFlags &= ~0x100;
    marioAdjustMoveDir();
    mp->flags &= ~0x80;
    mp->trigFlags &= ~0x10000;
    mp->miscFlags &= ~0x40000;
}

}
