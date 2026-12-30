/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/system.h>
#include <msl/math.h>

extern "C" {

void fn_80119D58(f32 speed, f32 direction);
void fn_8011A380(MarioWork * mp);
bool fn_8011A3C8(f32 y);

void fn_80119D58(f32 speed, f32 direction)
{
    MarioWork * mp = marioGetPtr();
    s32 step = 32;
    bool accelerate = false;
    if (mp->hitObjRide == NULL)
        step /= 2;

    mp->unknown_0x3c8 = mp->unknown_0x3c4;
    mp->unknown_0x3c4 = direction;
    if (speed && fabsf(compAngle(mp->unknown_0x3c4, mp->unknown_0x3c8)) < 50.0f)
        accelerate = true;
    else if (speed)
        step *= 2;

    if (accelerate)
    {
        mp->xzSpeedFactor += step;
        if (mp->xzSpeedFactor > 1440.0f)
            mp->xzSpeedFactor = 1440.0f;
    }
    else
    {
        mp->xzSpeedFactor -= step;
        if (mp->xzSpeedFactor < 0.0f)
            mp->xzSpeedFactor = 0.0f;
        else
            mp->unknown_0x3c4 = mp->unknown_0x3c8;
    }
    mp->directionView = mp->unknown_0x3c4;
    mp->xzSpeed = speed * mp->xzSpeedFactor / 1440.0f;
}

// NOT_DECOMPILED fn_80119ED0

void fn_8011A380(MarioWork * mp)
{
    mp->dispFlags &= ~0x100;
    mp->hitboxHeight = fn_801311A8();
    mp->miscFlags &= ~0x10000000;
}

bool fn_8011A3C8(f32 y)
{
    MarioWork * mp = marioGetPtr();
    return y > 0.4f * fn_80130E40() + mp->position.y;
}

}
