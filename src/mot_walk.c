/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/casedrv.h>
#include <spm/evt_cam.h>
#include <spm/evt_msg.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/item_data_ids.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_pouch.h>
#include <spm/mario_sbr.h>
#include <spm/mobjdrv.h>
#include <spm/mot_walk.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <msl/math.h>
#include <msl/string.h>

extern "C" {

void fn_80118160(HitObj * floor, u32 interval);

static EVT_BEGIN(stepShake)
    USER_FUNC(evt_cam_shake, LW(0), FLOAT(0.0f), FLOAT(0.4f), FLOAT(0.0f), 100, 0)
    RETURN()
EVT_END()

static const char * normalSteps[8] = {
    "SFX_P_MARIO_MOVE1R", "SFX_P_MARIO_MOVE1L",
    "SFX_P_PEACH_MOVE1R", "SFX_P_PEACH_MOVE1L",
    "SFX_P_KOOPA_MOVE1R", "SFX_P_KOOPA_MOVE1L",
    "SFX_P_LUIGI_MOVE1R", "SFX_P_LUIGI_MOVE1L",
};

static const char * waterSteps[8] = {
    "SFX_P_MARIO_WATER_STEP1R", "SFX_P_MARIO_WATER_STEP1L",
    "SFX_P_PEACH_WATER_STEP1R", "SFX_P_PEACH_WATER_STEP1L",
    "SFX_P_KOOPA_WATER_STEP1R", "SFX_P_KOOPA_WATER_STEP1L",
    "SFX_P_LUIGI_WATER_STEP1R", "SFX_P_LUIGI_WATER_STEP1L",
};

static const char * surfaceSteps[8] = {
    "SFX_P_MARIO_MOVE1R_WATER", "SFX_P_MARIO_MOVE1L_WATER",
    "SFX_P_PEACH_MOVE1R_WATER", "SFX_P_PEACH_MOVE1L_WATER",
    "SFX_P_KOOPA_MOVE1R_WATER", "SFX_P_KOOPA_MOVE1L_WATER",
    "SFX_P_LUIGI_MOVE1R_WATER", "SFX_P_LUIGI_MOVE1L_WATER",
};

// Both walk callbacks pass an even interval of at least two frames.
void fn_80118160(HitObj * floor, u32 interval)
{
    MarioWork * mp = marioGetPtr();
    s32 frame = (s32) mp->motTime;
    s32 sound = -1;
    u32 attr = floor != NULL ? hitGetAttr(floor) : 0;

    if (frame % interval == 0)
    {
        if (mp->miscFlags & 0x800000)
            sound = spsndSFXOn_3D("SFX_F_NORIMONO_MOVE1", &mp->position);
        else if (!(mp->flags & 0x40000000))
        {
            if (attr & 0x100000)
                return;
            if ((attr & 0x80000000) && floor != NULL &&
                strcmp(mobjGetModelName(floor->owner.mobj), "MOBJ_ta3_kaze_aka") == 0)
                return;

            if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
                sound = spsndSFXOn_3D(waterSteps[mp->character * 2], &mp->position);
            else if ((attr & 0x100) || ((mp->miscFlags & 0x4000) && (attr & 0x200)))
                sound = spsndSFXOn_3D(surfaceSteps[mp->character * 2], &mp->position);
            else
                sound = spsndSFXOn_3D(normalSteps[mp->character * 2], &mp->position);
        }

        if (mp->flags & 0x40000000)
        {
            EvtEntry * evt = evtEntry(stepShake, 0, 0);
            evt->lw[0] = 5;
        }
    }
    else if (frame % (interval / 2) == 0)
    {
        if (!(mp->miscFlags & 0x800000) && !(mp->flags & 0x40000000))
        {
            if (attr & 0x100000)
                return;
            if ((attr & 0x80000000) && floor != NULL &&
                strcmp(mobjGetModelName(floor->owner.mobj), "MOBJ_ta3_kaze_aka") == 0)
                return;

            if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
                sound = spsndSFXOn_3D(waterSteps[mp->character * 2 + 1], &mp->position);
            else if ((attr & 0x100) || ((mp->miscFlags & 0x4000) && (attr & 0x200)))
                sound = spsndSFXOn_3D(surfaceSteps[mp->character * 2 + 1], &mp->position);
            else
                sound = spsndSFXOn_3D(normalSteps[mp->character * 2 + 1], &mp->position);
        }
    }

    if ((mp->miscFlags & 0x4000) && sound != 0xffffffff)
        spsndSFX_vol(sound, 88);
}

f32 fn_8011842C(f32 speed, BOOL applyFactor);
f32 fn_80118564();
f32 fn_801185A4();

// All eight US0 calls to the shared speed adjustment are out of line.
// Walking and dashing inline the getters that call it.
#pragma dont_inline on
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

#pragma dont_inline reset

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

void fn_801759D0();
BOOL fn_80125B44();
s32 fn_8016BAC0();
s32 fn_80147D7C();
bool fn_801508B0();
void fn_80148134(MarioWork * mp, s32 mode, BOOL inAir);
void fn_801185E4(MarioWork * mp);
void fn_80118B28(MarioWork * mp);

u32 lbl_803E6B28[8] = {40, 20, 40, 20, 42, 22, 40, 20};

static inline void playSteps(MarioWork * mp, u32 interval)
{
    if (mp->statusFlags & 0x400)
        interval /= 2;
    if ((mp->statusFlags & 0x800) || (mp->effectFlags & 8))
        interval *= 2;
    fn_80118160(mp->hitObjRide, interval + (interval & 1));
}

static inline BOOL canStopWalking(MarioWork * mp)
{
    if (!mp->stickLateralMagnitude && !mp->xzSpeed)
    {
        if (mp->dispDirectionCurrent == mp->dispDirectionTarget ||
            animPoseGetLoopTimes(mp->animPoseIds[fn_80125BBC()]) >= mp->walkStopLoopTime)
            return true;
    }
    return false;
}

void fn_801185E4(MarioWork * mp)
{
    BOOL starting = false;
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->flags &= ~0xf0000;
        mp->miscFlags &= ~1;
        if (mp->flags & 0x100000)
            fn_801759D0();
        if (!mp->moveFramesRemaining)
            mp->xzSpeed = marioGetWalkSpd();
        if (mp->unknown_0x3ac != 1 && mp->unknown_0x3ac != 3)
        {
            if (mp->caught.npc != NULL)
                marioChgPose("N_3");
            else if (mp->flags & 0x8000)
            {
                if (!fn_80125B44())
                    marioChgPose("O_1");
            }
            else if (mp->miscFlags & 0x800000)
                marioChgPose("S_1");
            else
                marioChgPose("W_1");
        }
        if (!(mp->dispFlags & 0x1000000))
            mp->subMotionId = 0;
        mp->motTime = 0.0f;
        mp->miscFlags &= ~0x30000000;
        mp->walkTargetAngle = mp->dispDirectionTarget;
        mp->airTimer = 0.0f;
        starting = true;
    }
    // Allow a turn to reach the next half-loop before returning to the idle pose.
    if (mp->walkTargetAngle != mp->dispDirectionTarget)
    {
        f32 time = 0.25f + animPoseGetLoopTimes(mp->animPoseIds[fn_80125BBC()]);
        s32 loop = (s32) time;
        if (time - loop < 0.5f)
            mp->walkStopLoopTime = 0.5f + loop;
        else
            mp->walkStopLoopTime = 1.0f + loop;
    }
    mp->walkTargetAngle = mp->dispDirectionTarget;
    if (mp->unknown_0x3ac == 3 && strcmp(mp->curPoseName, "W_1") == 0)
        mp->unknown_0x3ac = 0;
    if (mp->unknown_0x3ac == 1 && marioIsAnimFinished())
    {
        mp->unknown_0x3ac = 2;
        marioChgPose("N_3");
    }
    if (mp->unknown_0x3ac == 3 && marioIsAnimFinished())
    {
        mp->unknown_0x3ac = 0;
        marioChgPose("W_1");
    }
    if (mp->unknown_0x248 == 1.0f)
    {
        if (fn_8016BAC0())
        {
            if (strcmp(mp->curPoseName, "W_1") == 0)
                marioChgPose("R_1");
        }
        else if (strcmp(mp->curPoseName, "R_1") == 0)
            marioChgPose("W_1");
    }

    if (fn_80146008())
        return;
    if (!(mp->flags & 0x1000000) || !starting)
    {
        if (fn_80145BDC())
            return;
    }
    if (fn_80147D7C())
        return;
    if (marioEndMotIfJump())
        return;
    if (fn_80145DFC())
        return;
    if (fn_801508B0() && !(mp->statusFlags & 2))
    {
        marioChgMot(MOT_DASH);
        return;
    }
    mp->directionView = mp->stickDirection;
    if (!mp->moveFramesRemaining)
        fn_80148134(mp, 1, false);
    if ((mp->hitObjRide != NULL && !(mp->hitObjRide->flags & 2)) ||
        (mp->miscFlags & 0x8000) || mp->ridePart != NULL)
    {
        u32 interval;
        if (mp->miscFlags & 0x800000)
            interval = 20;
        else if (mp->miscFlags & 0x4000)
            interval = lbl_803E6B28[mp->character * 2] / 2;
        else
        {
            interval = lbl_803E6B28[mp->character * 2];
            if (mp->unknown_0x248 == 1.0f && fn_8016BAC0())
                interval = lbl_803E6B28[mp->character * 2 + 1];
        }
        playSteps(mp, interval);
    }
    mp->motTime += 1.0f;
    if ((mp->flags & 0x8000) && !fn_80125B44())
        marioChgPose("O_1");
    if (canStopWalking(mp))
        marioChgMot(MOT_STAY);
}

void fn_80118B28(MarioWork * mp)
{
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->flags &= ~0xf0000;
        mp->miscFlags &= ~1;
        if (mp->flags & 0x100000)
            fn_801759D0();
        if (mp->flags & 0x8000)
        {
            if (!fn_80125B44())
                marioChgPose("O_1");
        }
        else if (mp->unknown_0x3ac != 1 && mp->unknown_0x3ac != 3)
        {
            if (mp->caught.npc != NULL)
            {
                if (mp->unknown_0x248 == 1.0f)
                    marioChgPose("N_3B");
                else
                    marioChgPose("N_3");
            }
            else if (mp->miscFlags & 0x800000)
                marioChgPose("S_1");
            else if (mp->unknown_0x248 == 1.0f)
                marioChgPose("R_1");
            else
                marioChgPose("W_1");
        }
        if (!mp->moveFramesRemaining)
            mp->xzSpeed = marioGetDashSpd();
        mp->miscFlags &= ~0x30000000;
        mp->airTimer = 0.0f;
    }
    if (mp->unknown_0x3ac == 3 && strcmp(mp->curPoseName, "R_1") == 0)
        mp->unknown_0x3ac = 0;
    if (mp->unknown_0x3ac == 1 && marioIsAnimFinished())
    {
        mp->unknown_0x3ac = 2;
        marioChgPose("N_3B");
    }
    if (mp->unknown_0x3ac == 3 && marioIsAnimFinished())
    {
        mp->unknown_0x3ac = 0;
        marioChgPose("R_1");
    }
    if (mp->unknown_0x248 == 1.0f)
    {
        if (fn_8016BAC0())
        {
            if (strcmp(mp->curPoseName, "R_1") == 0)
                marioChgPose("R_3");
        }
        else if (strcmp(mp->curPoseName, "R_3") == 0)
            marioChgPose("R_1");
    }
    else
    {
        if (fn_8016BAC0())
        {
            if (strcmp(mp->curPoseName, "W_1") == 0)
                marioChgPose("R_1");
        }
        else if (strcmp(mp->curPoseName, "R_1") == 0)
            marioChgPose("W_1");
    }
    if (fn_80146008())
        return;
    if (fn_80145BDC())
        return;
    if (fn_80147D7C())
        return;
    if (marioEndMotIfJump())
        return;
    if (fn_80145DFC())
        return;
    if ((mp->hitObjRide != NULL && !(mp->hitObjRide->flags & 2)) ||
        (mp->miscFlags & 0x8000) || mp->ridePart != NULL)
    {
        u32 interval;
        if (mp->miscFlags & 0x800000)
            interval = 20;
        else
        {
            if (mp->unknown_0x248 == 1.0f)
                interval = lbl_803E6B28[mp->character * 2 + 1];
            else
                interval = lbl_803E6B28[mp->character * 2];
            if (((mp->miscFlags & 0x4000) || fn_8016BAC0()) && !(mp->statusFlags & 0x400))
                interval /= 2;
        }
        playSteps(mp, interval);
    }
    mp->motTime += 1.0f;
    if (mp->flags & MARIO_FLAG_MOVE_POS)
        return;
    if (!fn_801508B0() || (mp->statusFlags & 2))
    {
        marioChgMot(MOT_WALK);
        return;
    }
    mp->directionView = mp->stickDirection;
    if (!mp->moveFramesRemaining)
    {
        fn_80148134(mp, 2, false);
        if (mp->flags & 0x40000000)
        {
            if (mp->stickLateralMagnitude &&
                fabsf(compAngle(mp->stickDirection, mp->unknown_0x3c4)) > 50.0f)
                marioChgPose("Z_2");
            else if (mp->unknown_0x248 == 1.0f)
                marioChgPose("R_1");
            else
                marioChgPose("W_1");
        }
    }
    if ((mp->flags & 0x8000) && !fn_80125B44())
        marioChgPose("O_1");
    if (!mp->stickLateralMagnitude && !mp->xzSpeed)
        marioChgMot(MOT_STAY);
}

void fn_80119064(MarioWork * mp);
void fn_80119CB4(MarioWork * mp);
s32 fn_80119D10();

static inline void crouchRayStart(MarioWork * mp, Vec3 * origin, f32 halfWidth, s32 i,
                                  Vec3 * start, Vec3 * offset)
{
    switch (i)
    {
        case 0:
            start->x = origin->x;
            start->y = origin->y;
            start->z = origin->z;
            break;
        case 1:
            PSVECScale(&mp->gravUnitRight, offset, halfWidth);
            PSVECAdd(origin, offset, start);
            break;
        case 2:
            PSVECScale(&mp->gravUnitRight, offset, -halfWidth);
            PSVECAdd(origin, offset, start);
            break;
    }
}

void fn_80119064(MarioWork * mp)
{
    Vec3 start, dir, point, normal, top, offset;
    f32 distance;
    f32 height = fn_80130E40();
    f32 halfWidth = 0.5f * fn_80130D24();
    f32 nearest, projection;

    // Test the centre and both sides along the current gravity axis.
    nearest = projection = 10000.0f;
    for (s32 i = 0; i < 3; i++)
    {
        crouchRayStart(mp, &mp->position, halfWidth, i, &start, &offset);
        dir.x = mp->gravUnitUp.x;
        dir.y = mp->gravUnitUp.y;
        dir.z = mp->gravUnitUp.z;
        distance = 1000.0f;
        if (fn_80132584(&start, &dir, &point, &normal, &distance) != NULL && distance < nearest)
        {
            projection = PSVECDotProduct(&mp->gravUnitUp, &point);
            nearest = distance;
        }
    }
    mp->motTempF[5] = projection;

    PSVECScale(&mp->gravUnitUp, &offset, height);
    PSVECAdd(&mp->position, &offset, &top);
    nearest = 10000.0f;
    projection = -10000.0f;
    for (s32 i = 0; i < 3; i++)
    {
        crouchRayStart(mp, &top, halfWidth, i, &start, &offset);
        PSVECScale(&mp->gravUnitUp, &dir, -1.0f);
        distance = 1000.0f;
        if (fn_80132584(&start, &dir, &point, &normal, &distance) != NULL && distance < nearest)
        {
            projection = PSVECDotProduct(&mp->gravUnitUp, &point);
            nearest = distance;
        }
    }
    mp->motTempF[6] = projection;
}

bool fn_80150AB0();
bool fn_80150BA0();
s32 fn_80147E34();
void fn_801730C4();
void fn_80119310(MarioWork * mp);
void fn_801198A0(MarioWork * mp);
void fn_801199D4(MarioWork * mp);

static inline void playCrouchJumpSound()
{
    MarioWork * mp = marioGetPtr();
    if (pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A))
        spsndSFXOn_3D("SFX_P_PIKYO_JUMP1", &mp->position);
    else
    {
        switch (mp->character)
        {
            case PLAYER_MARIO:
                spsndSFXOn_3D("SFX_P_MARIO_JUMP1", &mp->position);
                break;
            case PLAYER_PEACH:
                // US0 uses Luigi's sound here for Peach as well.
                spsndSFXOn_3D("SFX_P_LUIGI_JUMP1", &mp->position);
                break;
            case PLAYER_BOWSER:
                spsndSFXOn_3D("SFX_P_KOOPA_JUMP1", &mp->position);
                break;
            case PLAYER_LUIGI:
                spsndSFXOn_3D("SFX_P_LUIGI_JUMP1", &mp->position);
                break;
        }
    }
}

void fn_80119310(MarioWork * mp)
{
    BOOL downCase = false;
    if (!(mp->flags & 0x20000) && (!marioKeyOffChk() || !marioCtrlOffChk()) &&
        !(mp->flags & MARIO_FLAG_MOVE_POS))
        fn_80148134(mp, fn_801508B0() ? 2 : 1, mp->airTimer > 0.0f);

    if (mp->hitObjRide != NULL)
    {
        if (!(hitGetAttr(mp->hitObjRide) & 0x204) && mp->airTimer == 0.0f && fn_80150AB0())
        {
            if (mp->character == PLAYER_LUIGI && fn_80147E34())
            {
                mp->trigFlags |= 0x40;
                return;
            }
            if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
            {
                marioChgMot(MOT_SWIM);
                return;
            }
            fn_801730C4();
            if (mp->character == PLAYER_PEACH)
                marioChgPose("S_2B");
            playCrouchJumpSound();
            mp->trigFlags |= 0x80000;
            mp->airStartPos = mp->position;
        }
    }
    else if (mp->ridePart != NULL && fn_80150AB0())
    {
        if (mp->character == PLAYER_LUIGI && fn_80147E34())
        {
            mp->trigFlags |= 0x40;
            return;
        }
        if (mp->miscFlags & MARIO_MISC_FLAG_WATER)
        {
            marioChgMot(MOT_SWIM);
            return;
        }
        fn_801730C4();
        playCrouchJumpSound();
        if (mp->character == PLAYER_PEACH)
            marioChgPose("S_2B");
        mp->trigFlags |= 0x80000;
    }

    if (mp->flags & 0x30000)
    {
        if (mp->hitObjHead != NULL)
        {
            fn_801443F0(&mp->jumpFallPara);
            if (mp->jumpFallPara.nextSpeedY >= 0.0f)
            {
                marioSetFallPara();
                mp->lastFallPeakPos = mp->position;
            }
            mp->flags &= ~0x10000;
            mp->flags |= 0x20000;
            if (mp->airTimer <= 3.0f)
            {
                mp->unknown_0x3c4 = mp->directionView;
                mp->unknown_0x3c8 = mp->directionView;
                mp->xzSpeedFactor = 0.0f;
            }
        }
        mp->airTimer += fn_801213F4();
    }
    else if (mp->hitObjRide != NULL && strcmp(mp->curPoseName, "S_2B") == 0)
    {
        if (mp->character == PLAYER_BOWSER)
            marioChgPoseTime("S_2", 6);
        else
            marioChgPoseTime("S_2", 5);
    }

    if (mp->hitObjRide != NULL)
    {
        CaseEntry * entry = caseCheckHitObj(mp->hitObjRide);
        if (entry != NULL && entry->type == CASE_DOWN &&
            ((mp->miscFlags & 0x4000) || !(entry->flags & 0x40)))
            downCase = true;
    }
    if (!fn_80150BA0() || (downCase && mp->pseudoJoystickY > 60))
    {
        f32 height = fn_801311A8();
        if (fabsf(mp->motTempF[5] - mp->motTempF[6]) < height)
        {
            marioChgMot(MOT_STAY);
            return;
        }
        f32 top = mp->hitboxHeight + PSVECDotProduct(&mp->gravUnitUp, &mp->position);
        if (fabsf(mp->motTempF[5] - mp->scale.y * top) < mp->scale.y * (height - mp->hitboxHeight))
            return;

        if (mp->flags & 0x10000)
        {
            marioChgMot2(MOT_JUMP);
            marioChgPose("J_1B");
        }
        else if (mp->flags & 0x20000)
        {
            marioChgMot2(MOT_FALL);
            marioChgPose("J_1C");
        }
        else if (!mp->stickLateralMagnitude && !mp->xzSpeed)
            marioChgMot(MOT_STAY);
        else
            marioChgMot(MOT_WALK);
    }
}

void fn_801198A0(MarioWork * mp)
{
    f32 height = fn_801311A8();
    f32 top = mp->hitboxHeight + PSVECDotProduct(&mp->gravUnitUp, &mp->position);
    if (fabsf(mp->motTempF[5] - mp->scale.y * top) >= mp->scale.y * (height - mp->hitboxHeight))
    {
        if (!mp->stickLateralMagnitude && !mp->xzSpeed)
            marioChgMot(MOT_STAY);
        else
            marioChgMot(MOT_WALK);
    }
    else if (fn_80150BA0())
    {
        mp->subMotionId = 10;
        marioChgPose("S_2");
    }
    else
    {
        if (mp->stickLateralMagnitude)
            marioChgPose("W_1");
        else
            marioChgPose("S_1");
        mp->xzSpeed = 0.0f;
        mp->unknown_0x134.x = -mp->walkSpeed;
        if (mp->stickLateralMagnitude)
            mp->dispDirectionTarget = fn_8014FB94(mp->stickDirection);
    }
}

static inline BOOL canPlaySlideSound(HitObj * floor)
{
    if (floor == NULL)
        return false;
    u32 attr = hitGetAttr(floor);
    if (attr & 0x100000)
        return false;
    if ((attr & 0x80000000) &&
        strcmp(mobjGetModelName(floor->owner.mobj), "MOBJ_ta3_kaze_aka") == 0)
        return false;
    return !pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A);
}

void fn_801199D4(MarioWork * mp)
{
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->flags &= ~0xf0000;
        mp->miscFlags &= ~1;
        mp->motTime = 0.0f;
        mp->airTimer = 0.0f;
        mp->subMotionId = 10;
        switch (mp->character)
        {
            case PLAYER_MARIO:
                mp->hitboxHeight = 24.0f;
                break;
            case PLAYER_PEACH:
                mp->hitboxHeight = 37.0f;
                break;
            case PLAYER_BOWSER:
                mp->hitboxHeight = 48.0f;
                break;
            case PLAYER_LUIGI:
                mp->hitboxHeight = 33.0f;
                break;
        }
        if (mp->flags & MARIO_FLAG_BG_MODE)
            mp->hitboxHeight = 0.4f * mp->hitboxHeight;
        marioChgPose("S_2");
        mp->motTempU[0] = 0xffffffff;
    }
    if (mp->flags & MARIO_FLAG_MOVE_POS)
        return;
    fn_80119064(mp);
    switch (mp->subMotionId)
    {
        case 10:
            fn_80119310(mp);
            break;
        case 20:
            fn_801198A0(mp);
            break;
    }
    if (canPlaySlideSound(mp->hitObjRide))
    {
        if (mp->xzSpeed > 1.5f)
        {
            mp->motTime += 1.0f;
            if ((s32) mp->motTime % 10 == 1)
            {
                // Character changes validate the player ID before applying it.
                const char * sound;
                switch (mp->character)
                {
                    case PLAYER_MARIO:
                        sound = "SFX_P_MARIO_SLIDE2";
                        break;
                    case PLAYER_PEACH:
                        sound = "SFX_P_PEACH_SLIDE2";
                        break;
                    case PLAYER_BOWSER:
                        sound = "SFX_P_KOOPA_SLIDE2";
                        break;
                    case PLAYER_LUIGI:
                        sound = "SFX_P_LUIGI_SLIDE2";
                        break;
                }
                mp->motTempU[0] = (u32) spsndSFXOn_3D(sound, &mp->position);
            }
        }
        else if (mp->motTempU[0] != 0xffffffff)
        {
            func_8023b38c(mp->motTempU[0], 100);
            mp->motTempU[0] = 0xffffffff;
        }
    }
    else
    {
        if (mp->motTempU[0] != 0xffffffff)
            func_8023b38c(mp->motTempU[0], 100);
        mp->motTempU[0] = 0xffffffff;
        mp->motTime = 0.0f;
    }
}

void fn_80119CB4(MarioWork * mp)
{
    if (!(mp->trigFlags & 1))
    {
        mp->hitboxHeight = fn_801311A8();
        if (mp->motTempU[0] != 0xffffffff)
        {
            func_8023b38c(mp->motTempU[0], 100);
        }
        mp->motTempU[0] = 0xffffffff;
    }
}

s32 fn_80119D10()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_CROUCH)
        return 0;
    return mp->subMotionId == 20 ? 2 : 1;
}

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

void fn_80119ED0(MarioWork * mp);

static inline void updateSlideSpeed()
{
    MarioWork * mp = marioGetPtr();
    f32 speed, direction;
    f32 maxSpeed = 1.5f * marioGetDashSpd();
    if (mp->hitObjRide != NULL)
    {
        if ((mp->flags & 0x1000000) && mp->unknown_0x23c == 0.0f && mp->unknown_0x244 == 0.0f)
        {
            direction = mp->directionView;
            speed = mp->xzSpeed;
        }
        else
        {
            direction = angleABf(0.0f, 0.0f, -mp->unknown_0x244, -mp->unknown_0x23c);
            f32 slope = DEG_TO_RAD(mp->unknown_0x238);
            speed = maxSpeed * cosf(slope);
        }
    }
    else
    {
        direction = mp->directionView;
        speed = mp->xzSpeed;
    }
    fn_80119D58(speed, direction);
}

void fn_80119ED0(MarioWork * mp)
{
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->flags &= ~0xf0000;
        mp->miscFlags &= ~1;
        mp->motTime = 0.0f;
        mp->airTimer = 0.0f;
        mp->subMotionId = 0;
        switch (mp->character)
        {
            case PLAYER_MARIO:
                mp->hitboxHeight = 34.0f;
                break;
            case PLAYER_PEACH:
                mp->hitboxHeight = 41.0f;
                break;
            case PLAYER_BOWSER:
                mp->hitboxHeight = 50.0f;
                break;
            case PLAYER_LUIGI:
                mp->hitboxHeight = 39.0f;
                break;
        }
        if (mp->flags & MARIO_FLAG_BG_MODE)
            mp->hitboxHeight = 0.4f * mp->hitboxHeight;
        marioChgPose("C_5");
        if (!(mp->flags & 0x1000000))
        {
            mp->dispFlags |= 0x100;
            marioAdjustMoveDir();
        }
        mp->miscFlags |= 0x10000000;
    }

    if (mp->hitObjRide != NULL && marioEndMotIfJump())
        return;
    if (mp->flags & 0x1000000)
    {
        if ((mp->hitObjUnder == NULL || strncmp(hitGetName(mp->hitObjUnder), "ズン_", 5) != 0) &&
            mp->hitObjRide == NULL)
        {
            marioChgMot(MOT_STAY);
            return;
        }
        if (!fn_80150BA0() && mp->stickLateralMagnitude)
        {
            marioChgMot(MOT_WALK);
            return;
        }
        updateSlideSpeed();
        if (mp->xzSpeed)
        {
            mp->directionWorld = 90.0f;
            mp->targetMovingAngle = 90.0f;
        }
    }
    else
    {
        if (!fn_80150BA0())
        {
            marioChgMot(MOT_STAY);
            return;
        }
        updateSlideSpeed();
        if (mp->hitObjRide != NULL && mp->unknown_0x238 < 10.0f && mp->xzSpeed < 0.1f)
        {
            marioChgMot(MOT_CROUCH);
            return;
        }
    }

    if (mp->hitObjRide != NULL && !(hitGetAttr(mp->hitObjRide) & 0x100000))
    {
        mp->motTime += 1.0f;
        if ((s32) mp->motTime % 12 == 1)
        {
            switch (mp->character)
            {
                case PLAYER_MARIO:
                    spsndSFXOn_3D("SFX_P_MARIO_SLIDE1", &mp->position);
                    break;
                case PLAYER_PEACH:
                    spsndSFXOn_3D("SFX_P_PEACH_SLIDE1", &mp->position);
                    break;
                case PLAYER_BOWSER:
                    spsndSFXOn_3D("SFX_P_KOOPA_SLIDE1", &mp->position);
                    break;
                case PLAYER_LUIGI:
                    spsndSFXOn_3D("SFX_P_LUIGI_SLIDE1", &mp->position);
                    break;
            }
        }
    }
}

void fn_8011A380(MarioWork * mp)
{
    mp->dispFlags &= ~0x100;
    mp->hitboxHeight = fn_801311A8();
    mp->miscFlags &= ~0x10000000;
}

bool fn_8011A3C8(f32 y)
{
    MarioWork * mp = marioGetPtr();
    if (y > 0.4f * fn_80130E40() + mp->position.y)
        return true;
    return false;
}

void fn_8011A424();
s32 fn_8011A574(MarioWork * mp);
s32 fn_8011A7AC(MarioWork * mp);
s32 fn_8011AA34(MarioWork * mp);
HitObj * fn_8013934C(Vec3 * pos, f32 * distance, f32 * direction, f32 * height,
                     f32 reach, f32 angle, f32 width);
void fn_801505B0(f32 * direction, f32 * magnitude);

void fn_8011A424()
{
    MarioWork * mp = marioGetPtr();
    if (mp->poseTime % 30 == 0)
    {
        switch (mp->character)
        {
            case PLAYER_MARIO:
                spsndSFXOn_3D("SFX_P_MARIO_STAIRS1L", &mp->position);
                break;
            case PLAYER_PEACH:
                spsndSFXOn_3D("SFX_P_PEACH_STAIRS1L", &mp->position);
                break;
            case PLAYER_LUIGI:
                spsndSFXOn_3D("SFX_P_LUIGI_STAIRS1L", &mp->position);
                break;
        }
    }
    else if (mp->poseTime % 15 == 0)
    {
        switch (mp->character)
        {
            case PLAYER_MARIO:
                spsndSFXOn_3D("SFX_P_MARIO_STAIRS1R", &mp->position);
                break;
            case PLAYER_PEACH:
                spsndSFXOn_3D("SFX_P_PEACH_STAIRS1R", &mp->position);
                break;
            case PLAYER_LUIGI:
                spsndSFXOn_3D("SFX_P_LUIGI_STAIRS1R", &mp->position);
                break;
        }
    }
}

static inline s32 leaveLadder(MarioWork * mp)
{
    mp->directionWorld = mp->stickDirection;
    mp->directionView = mp->stickDirection;
    mp->targetMovingAngle = mp->stickDirection;
    if (reviseAngle(mp->stickDirection - mp->unknown_0x170) > 180.0f)
        mp->dispDirectionCurrent = 0.0f;
    else
        mp->dispDirectionCurrent = 180.0f;
    mp->dispDirectionTarget = mp->dispDirectionCurrent;
    marioChgMot(MOT_STAY);
    return 99;
}

static inline void advanceLadderPose(MarioWork * mp, s32 motion)
{
    if (motion != 0)
    {
        fn_8011A424();
        mp->poseTime++;
    }
}

static inline s32 finishLadderStep(s32 motion)
{
    if (fn_80150AB0() && motion == 0)
    {
        marioSetFallPara();
        marioChgMot(MOT_FALL);
        return 99;
    }
    return 0;
}

static inline bool checkLadder2D(MarioWork * mp, Vec3 * pos, f32 * y, f32 * distance)
{
    *pos = mp->position;
    mp->hitObjWallBack2D =
        fn_8013C93C(pos, y, distance, 1, 1, fn_80130E40(), fn_80130D24());
    if (mp->hitObjWallBack2D == NULL)
    {
        *pos = mp->position;
        mp->hitObjWallFront2D =
            fn_8013D194(pos, y, distance, 1, 1, fn_80130E40(), fn_80130D24());
        if (mp->hitObjWallFront2D == NULL)
            return false;
    }

    return true;
}

s32 fn_8011A574(MarioWork * mp)
{
    Vec3 pos;
    f32 y, direction, magnitude, distance;
    if (!checkLadder2D(mp, &pos, &y, &distance))
        return leaveLadder(mp);

    s32 motion = 0;
    // fn_801505B0 can leave direction unset when magnitude is zero.
    fn_801505B0(&direction, &magnitude);
    if (magnitude)
    {
        f32 dx = sinf(DEG_TO_RAD(direction));
        f32 dy = cosf(DEG_TO_RAD(direction));
        if (dy > 0.0f)
        {
            if (mp->hitObjHead == NULL)
                mp->unknown_0x134.y += dy;
        }
        else
            mp->unknown_0x134.y += dy;
        mp->unknown_0x134.x += dx;
        motion = 2;
        if (fabsf(dy) > 0.1f)
            motion = 1;
        mp->directionView = angleABf(0.0f, 0.0f, dx, 0.0f);
    }
    advanceLadderPose(mp, motion);
    return finishLadderStep(motion);
}

s32 fn_8011A7AC(MarioWork * mp)
{
    Vec3 pos;
    f32 distance, direction, height;
    f32 sine, cosine;
    f32 width = fn_80130D24();
    f32 radius = 0.5f * width;
    sincosf(fn_8014F9F4(90.0f + mp->wallMotionAngle), &sine, &cosine);
    f32 dx = sine * radius;
    f32 dz = cosine * radius;
    f32 angle = fn_8014F9F4(180.0f + mp->wallMotionAngle);

    pos = (Vec3) {mp->position.x, mp->position.y, mp->position.z};
    HitObj * hit = fn_8013934C(&pos, &distance, &direction, &height, 5.0f, angle, width);
    if (hit && (hitGetAttr(hit) & 0x400))
    {
        if (fn_8011A3C8(height))
            return 1;
        return 2;
    }

    pos = (Vec3) {mp->position.x + dx, mp->position.y, mp->position.z + dz};
    hit = fn_8013934C(&pos, &distance, &direction, &height, 5.0f, angle, width);
    if (hit && (hitGetAttr(hit) & 0x400))
    {
        if (fn_8011A3C8(height))
            return 1;
        return 2;
    }

    pos = (Vec3) {mp->position.x - dx, mp->position.y, mp->position.z - dz};
    hit = fn_8013934C(&pos, &distance, &direction, &height, 5.0f, angle, width);
    if (hit && (hitGetAttr(hit) & 0x400))
    {
        if (fn_8011A3C8(height))
            return 1;
        return 2;
    }
    return 0;
}

// In 3D the lateral input follows the wall.
s32 fn_8011AA34(MarioWork * mp)
{
    f32 dx, dy;
    f32 wallAngle = mp->wallMotionAngle;
    s32 hit = fn_8011A7AC(mp);
    if (hit == 0)
    {
        mp->hitObjInteract = NULL;
        return leaveLadder(mp);
    }

    s32 motion = 0;
    if (mp->stickLateralMagnitude)
    {
        f32 angle = compAngle(180.0f + mp->stickDirection, wallAngle);
        dx = sinf(DEG_TO_RAD(angle));
        dy = cosf(DEG_TO_RAD(angle));
        if (dy > 0.0f)
        {
            if (mp->hitObjHead == NULL && hit == 1)
                mp->unknown_0x134.y += dy;
        }
        else
            mp->unknown_0x134.y += dy;
        f32 sine, cosine;
        sincosf(90.0f + wallAngle, &sine, &cosine);
        mp->unknown_0x134.x += sine * dx;
        mp->unknown_0x134.z += cosine * dx;
        motion = 2;
        if (fabsf(dy) > 0.1f)
            motion = 1;
        advanceLadderPose(mp, motion);
    }
    return finishLadderStep(motion);
}

void fn_8011AC20(MarioWork * mp);

static EVT_BEGIN(lbl_803E6B48)
    USER_FUNC(evt_msg_print, 0, PTR("koopa_hashigo"), 0, PTR("__mario__"))
    RETURN()
EVT_END()

static inline s32 ladderSide(f32 angle)
{
    f32 delta = compAngle(marioGetPtr()->unknown_0x170, angle);
    f32 diff = fabsf(delta);
    if (diff > 160.0f)
        return 1;
    if (diff > 20.0f)
        return delta >= 0.0f ? 2 : 3;
    return 0;
}

static inline void faceLadder(MarioWork * mp)
{
    if (mp->dispDirectionTarget >= 90.0f && mp->dispDirectionTarget <= 270.0f)
        mp->dispDirectionTarget = mp->dispDirectionCurrent = 180.0f;
    else
        mp->dispDirectionTarget = mp->dispDirectionCurrent = 0.0f;
    if (mp->character == PLAYER_PEACH)
        marioChgPoseTime("C_1", 0);
    else
        marioChgPoseTime("C_2", 0);
}

void fn_8011AC20(MarioWork * mp)
{
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        mp->flags &= ~0xf0000;
        mp->miscFlags &= ~1;
        marioClearJumpPara(&mp->jumpFallPara);
        mp->airTimer = 0.0f;
        mp->subMotionId = 0;
        mp->poseTime = 0;
        mp->xzSpeed = 0.0f;
        mp->xzSpeedFactor = 0.0f;
        mp->axisRotation = (Vec3) {0, 0, 0};
        mp->pivotPoint = (Vec3) {0, 0, 0};
        mp->motTime = 0.0f;
        mp->flags &= ~0xc0;
        mp->miscFlags &= ~0x30000000;
        if (mp->character != PLAYER_BOWSER)
        {
            switch (ladderSide(mp->wallMotionAngle))
            {
                // US0 handles the two facing directions in separate, identical branches.
                case 0:
                    faceLadder(mp);
                    break;
                case 1:
                    faceLadder(mp);
                    break;
                case 2:
                    marioFaceLeft();
                    marioChgPoseTime("C_3", 0);
                    break;
                case 3:
                    marioFaceRight();
                    marioChgPoseTime("C_3", 0);
                    break;
            }
        }
        else
            mp->subMotionId = 50;
    }

    switch (mp->subMotionId)
    {
        case 0:
            mp->xzSpeed = 0.0f;
            mp->directionView = 0.0f;
            mp->subMotionId = !marioCheck3d() ? fn_8011A574(mp) : fn_8011AA34(mp);
            if (mp->subMotionId == 99)
                return;
            animPoseSetLocalTime(mp->animPoseIds[fn_80125BBC()], mp->poseTime);
            break;
        case 1:
        {
            if (mp->hitObjHead != NULL)
            {
                mp->subMotionId = 0;
                break;
            }
            BOOL stop = false;
            if (!marioCheck3d())
            {
                Vec3 pos;
                f32 y, distance;
                if (!checkLadder2D(mp, &pos, &y, &distance))
                    stop = true;
                else if (!fn_8011A3C8(y))
                    stop = true;
            }
            else
            {
                s32 hit = fn_8011A7AC(mp);
                if (hit == 0 || hit == 2)
                    stop = true;
            }
            if (stop)
            {
                mp->subMotionId = 0;
                break;
            }
            fn_80143A04(&mp->jumpFallPara);
            mp->position.y += mp->jumpFallPara.speedY;
            if (mp->jumpFallPara.jumpFallPhase >= mp->jumpFallPara.maxJumpFallPhase)
                mp->subMotionId = 0;
            break;
        }
        case 50:
            marioChgPose("C_4");
            mp->subMotionId++;
            break;
        case 51:
            if (marioIsAnimFinished())
            {
                evtSetValue(NULL, GSWF(400), 1);
                mp->motTempS[0] = evtEntryType(lbl_803E6B48, 0, 0, 0)->id;
                spmarioSystemLevel(2);
                marioKeyOff();
                marioAdjustMoveDir();
                mp->subMotionId++;
            }
            break;
        case 52:
            if (!evtCheckID(mp->motTempS[0]))
            {
                spmarioSystemLevel(0);
                marioKeyOn();
                marioChgMot(MOT_STAY);
            }
            break;
    }
}

}
