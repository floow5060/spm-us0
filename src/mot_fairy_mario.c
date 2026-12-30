#include <common.h>
#include <spm/animdrv.h>
#include <spm/fairy.h>
#include <spm/item_data_ids.h>
#include <spm/mario_pouch.h>
#include <spm/mot_fairy_mario.h>
#include <wii/wpad.h>

extern "C" {

s32 fn_801666F8();
s32 fn_8016674C();
s32 fn_8016AFD0();
void fn_8016BA34();
f32 fn_8016BA74();
s32 fn_8016BAC0();
void fn_8016C6C4(MarioWork * mp);

// NOT_DECOMPILED fn_80165F60
// NOT_DECOMPILED fn_80166080
// NOT_DECOMPILED fn_801665D4
// NOT_DECOMPILED fn_801666C4

s32 fn_801666F8()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_GRAB)
        return false;
    if (mp->subMotionId < 20 || mp->subMotionId >= 40)
        return false;
    return true;
}

s32 fn_8016674C()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_GRAB)
        return true;
    if (mp->trigFlags & 1)
        return true;
    return mp->motTempS[1] != 3;
}

// NOT_DECOMPILED fn_801667A8
// NOT_DECOMPILED fn_80166BBC
// NOT_DECOMPILED fn_80166DB4
// NOT_DECOMPILED fn_801670CC
// NOT_DECOMPILED fn_801672CC
// NOT_DECOMPILED fn_801677A4
// NOT_DECOMPILED fn_801695C4
// NOT_DECOMPILED fn_801697E8
// NOT_DECOMPILED fn_80169874
// NOT_DECOMPILED fn_80169908
// NOT_DECOMPILED fn_801699F4
// NOT_DECOMPILED fn_80169B98
// NOT_DECOMPILED fn_80169BC0
// NOT_DECOMPILED fn_80169C30
// NOT_DECOMPILED fn_80169D24
// NOT_DECOMPILED fn_8016A3BC
// NOT_DECOMPILED fn_8016A520
// NOT_DECOMPILED fn_8016AD0C
// NOT_DECOMPILED fn_8016AF50

s32 fn_8016AFD0()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_BARRY)
        return false;
    return !(mp->motTime > 30.0f);
}

// NOT_DECOMPILED fn_8016B020
// NOT_DECOMPILED fn_8016B414
// NOT_DECOMPILED fn_8016B4D8
// NOT_DECOMPILED mot_spindash
// NOT_DECOMPILED mot_spindash_post

void fn_8016BA34()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == MOT_SPINDASH && mp->subMotionId < 20)
        mp->subMotionId = 20;
}

f32 fn_8016BA74()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SPINDASH)
        return mp->dispDirectionTarget;
    if (mp->trigFlags & 1)
        return mp->dispDirectionTarget;
    return mp->motTempF[1];
}

s32 fn_8016BAC0()
{
    MarioWork * mp = marioGetPtr();
    if (!marioChkKey() || !marioCtrlOnChk() || (mp->flags & MARIO_FLAG_MOVE_POS))
        return false;
    if (mp->flags & 0x4000)
        return false;
    if (mp->miscFlags & (0x10000 | 2))
        return false;
    if (mp->flags & 0x40000000)
        return false;
    if (mp->motionId >= MOT_35 && mp->motionId <= MOT_67)
        return false;
    if (!pouchCheckPixlSelected(ITEM_ID_FAIRY_SPIN_DASH))
        return false;
    if (mp->flags & 0x40000000)
        return false;
    return (mp->buttonsHeld & WPAD_BTN_1) != 0;
}

// NOT_DECOMPILED fn_8016BBA0
// NOT_DECOMPILED fn_8016BC24
// NOT_DECOMPILED fn_8016BD70
// NOT_DECOMPILED fn_8016BFD8
// NOT_DECOMPILED fn_8016C0EC
// NOT_DECOMPILED fn_8016C118

void fn_8016C6C4(MarioWork * mp)
{
    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_MOVE);
    animPoseSetLocalTimeRate(fairy->animPoseId, 1.0f);
    if (!(mp->miscFlags & 0x800000))
    {
        mp->flags &= ~0x100;
        mp->modelTranslation = (Vec3) {0.0f, 0.0f, 0.0f};
        fairy->flag0 &= ~0x10;
        fairyEnterRunMode(fairy, 2);
    }
}

// NOT_DECOMPILED fn_8016C764
// NOT_DECOMPILED fn_8016CBE8

}
