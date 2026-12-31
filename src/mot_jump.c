/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/item_data_ids.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_pouch.h>
#include <spm/mot_jump.h>
#include <spm/mot_walk.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>

extern "C" {

void fn_801759D0();
void fn_80111F44();
void fn_801748E4(MarioWork * mp);

extern f32 lbl_803E8A50[10];
extern f32 lbl_803E8A78[10];
extern const char * lbl_803E8AF8[4][4];

static inline f32 springParam(s32 index)
{
    if (marioGetPtr()->motTempS[0])
        return lbl_803E8A78[index];
    return lbl_803E8A50[index];
}
void fn_801730C4();
bool fn_80173CAC();
void fn_80173BA0(MarioWork * mp);
void fn_80174408(MarioWork * mp);
void fn_80174A30(MarioWork * mp);
void fn_80174CB0(MarioWork * mp);

void fn_801730C4()
{
    MarioWork * mp = marioGetPtr();
    mp->flags &= ~0x20000;
    mp->flags |= 0x10000;
    mp->miscFlags &= ~1;
    mp->airTimer = 0.0f;
    mp->jumpPeakAirTime = 0.0f;
    mp->hitObjJumpFrom = mp->hitObjRide;
    clear_hitobj_ride();
    marioSetJumpPara();
    mp->lastJumpStartEndPos = mp->position;
    mp->lastGroundSpeed = mp->xzSpeed;
    if (mp->motionId == MOT_CROUCH)
        mp->lastGroundSpeed = marioGetDashSpd();
}

// NOT_DECOMPILED fn_8017315C

void fn_80173BA0(MarioWork * mp)
{
    if (mp->subMotionId == 6 || mp->subMotionId == 8)
    {
        MarioJumpFallPara * jump = &mp->jumpFallPara;
        if (jump->nextSpeedY > 0.0f)
            jump->nextSpeedY *= 0.5f;
        f32 accel = springParam(5);
        f32 param3 = springParam(6);
        f32 param4 = springParam(7);
        marioSetJumpParaDirect(jump->nextSpeedY, accel, param3, param4);
    }
}

bool fn_80173CAC()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SPRING)
        return true;
    if (mp->subMotionId == 6 || mp->subMotionId == 8)
        return false;
    return true;
}

// NOT_DECOMPILED fn_80173D00

void fn_80174408(MarioWork * mp)
{
    mp->miscFlags &= ~0x10000000;
}

// NOT_DECOMPILED motJumpPlaySfx

void motJumpNpcPlaySfx()
{
    MarioWork * mp = marioGetPtr();
    s32 roll = irand(10000);
    if (!pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A))
    {
        s32 index;
        if (roll < 2500)
            index = 0;
        else if (roll < 5000)
            index = 1;
        else if (roll < 7500)
            index = 2;
        else
            index = 3;
        spsndSFXOn_3D(lbl_803E8AF8[mp->character][index], &mp->position);
    }
}

// NOT_DECOMPILED fn_801745D8

void fn_801748A8(MarioWork * mp);

void fn_801748A8(MarioWork * mp)
{
    if (mp->motionId != MOT_FALL)
    {
        mp->miscFlags &= ~MARIO_MISC_FLAG_WATER_JUMP;
        mp->miscFlags &= ~0x80;
    }
    mp->trigFlags &= ~0x10000;
    mp->miscFlags &= ~0x20000;
    mp->miscFlags &= ~0x2000000;
}

void fn_801748E4(MarioWork * mp)
{
    Vec3 pos;
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->flags |= 0x40000 | 0x80;
        marioClearJumpPara(&mp->jumpFallPara);
        mp->motTime = 3.0f;
        f32 height = PSVECDotProduct(&mp->gravUnitUp, &mp->position);
        mp->jumpFallPara.nextSpeedY = (mp->unknown_0x1ac - height) / mp->motTime;
        mp->subMotionId = 0;
    }
    switch (mp->subMotionId)
    {
        case 0:
            PSVECScale(&mp->gravUnitUp, &pos, mp->jumpFallPara.nextSpeedY * fn_801213F4());
            PSVECAdd(&mp->position, &pos, &mp->position);
            mp->motTime -= fn_801213F4();
            if (mp->motTime <= 0.0f)
            {
                pos.x = PSVECDotProduct(&mp->gravUnitRight, &mp->position);
                pos.z = PSVECDotProduct(&mp->gravUnitForward, &mp->position);
                pos.y = mp->unknown_0x1ac;
                marioApplyGravity(&pos, &mp->position);
                mp->flags &= ~(0x40 | 0x80);
                mp->flags &= ~0x40000;
                if (mp->flags & 0x100000)
                    fn_801759D0();
                else if (mp->dispFlags & 0x1000000)
                    marioChgMot2(MOT_SLIT);
                else
                    fn_80111F44();
            }
            break;
    }
}

void fn_80174A30(MarioWork * mp)
{
    mp->flags &= ~(0x40000 | 0x40);
    mp->flags &= ~0x80;
}

// NOT_DECOMPILED fn_80174A4C

void fn_80174CB0(MarioWork * mp)
{
    if ((u32) mp->sfxIds[1] != 0xffffffff)
    {
        spsndSFXOff(mp->sfxIds[1]);
        mp->sfxIds[1] = -1;
    }
    mp->miscFlags &= ~MARIO_MISC_FLAG_WATER_JUMP;
    mp->miscFlags &= ~0x80;
}

// NOT_DECOMPILED fn_80174D08

// NOT_DECOMPILED fn_80174F7C

}
