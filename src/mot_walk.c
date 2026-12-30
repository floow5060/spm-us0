/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/mario.h>
#include <spm/mot_walk.h>

extern "C" {

f32 fn_8011842C(f32 speed, BOOL applyFactor);
f32 fn_80118564();
f32 fn_801185A4();

f32 fn_8011842C(f32 speed, BOOL applyFactor)
{
    MarioWork * mp = marioGetPtr();
    if (mp->miscFlags & 0x4000)
        speed *= 0.75f;
    if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
    {
        if (mp->motionId != MOT_SPINDASH)
            speed *= 0.5f;
    }
    else if ((mp->flags & MARIO_FLAG_BG_MODE) || (mp->miscFlags & 0x800))
    {
        speed *= 0.5f;
    }
    if (applyFactor && mp->unknown_0x164 != 0.0f)
        speed *= mp->unknown_0x164;
    speed *= mp->unknown_0x248;
    return speed;
}

// All four US0 speed queries call the shared movement adjustment out of line.
#pragma dont_inline on
f32 marioGetWalkSpd()
{
    MarioWork * mp = marioGetPtr();
    f32 speed = (mp->miscFlags & 0x800000) ? 2.0f : mp->walkSpeed;
    return fn_8011842C(speed, true);
}

f32 marioGetDashSpd()
{
    MarioWork * mp = marioGetPtr();
    f32 speed = (mp->miscFlags & 0x800000) ? 4.0f : mp->dashSpeed;
    return fn_8011842C(speed, true);
}

f32 fn_80118564()
{
    MarioWork * mp = marioGetPtr();
    f32 speed = (mp->miscFlags & 0x800000) ? 2.0f : mp->walkSpeed;
    return fn_8011842C(speed, false);
}

f32 fn_801185A4()
{
    MarioWork * mp = marioGetPtr();
    f32 speed = (mp->miscFlags & 0x800000) ? 4.0f : mp->dashSpeed;
    return fn_8011842C(speed, false);
}
#pragma dont_inline reset

// NOT_DECOMPILED fn_801185E4

// NOT_DECOMPILED fn_80118B28

}
