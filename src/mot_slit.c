/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/hitdrv.h>
#include <spm/fairy.h>
#include <spm/item_data_ids.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_sbr.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/math.h>

extern "C" {

s32 fn_801758D0(s32 itemId, s32 command);

void fn_80176200(MarioWork * mp);

bool fn_8012623C();
void fn_80176668();
s32 fn_80175B38();
void fn_80175B5C();
void fn_801759D0();
void fn_80175A0C();
s32 fn_80175B84();
s32 fn_80175C24();
s32 fn_80175BD8();
void fn_80175C78();
void fn_80175CAC();
s32 fn_80175CE0();
s32 fn_80175E3C();
s32 fn_80176190();
void fn_801765C8();
BOOL fn_80175E80(HitObj * hit, Vec3 * pos, f32 direction, f32 angle, f32 distance);
f32 fn_80177CC8();

void fn_80175A64();
void fn_80175D44();

s32 fn_801758D0(s32 itemId, s32 command)
{
    (void) itemId;
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_STAY && mp->motionId != MOT_WALK && mp->motionId != MOT_DASH &&
        mp->motionId != MOT_SWIM && mp->motionId != MOT_SPACE_SWIM && mp->motionId != MOT_SLIT)
        return false;
    if ((mp->flags & 0x100000) && !fn_80175BD8())
    {
        if (fn_80175B38())
            fn_80175C78();
        return true;
    }
    if (mp->dispFlags & 0x1000000)
        return false;
    mp->unknown_0xe7c = command;
    marioChgMot(MOT_SLIT);
    return true;
}

void fn_801759D0()
{
    MarioWork * mp = marioGetPtr();
    marioChgMot2(MOT_SLIT);
    mp->slitState = 20;
}

void fn_80175A0C()
{
    MarioWork * mp = marioGetPtr();
    marioChgMot2(MOT_SLIT);
    mp->slitState = 10;
    mp->flags &= ~0xf0000;
    mp->miscFlags &= ~1;
    mp->miscFlags &= ~MARIO_MISC_FLAG_SWIM;
}

void fn_80175A64()
{
    MarioWork * mp = marioGetPtr();
    marioChgMot2(MOT_SLIT);
    mp->flags &= ~0xf0000;
    mp->miscFlags &= ~1;
    mp->miscFlags &= ~MARIO_MISC_FLAG_SWIM;
}

// NOT_DECOMPILED fn_80175AB4

// US0 calls the player accessor even though this check always succeeds.
s32 fn_80175B38()
{
    marioGetPtr();
    return true;
}

void fn_80175B5C()
{
    MarioWork * mp = marioGetPtr();
    mp->unknown_0x338 = 0;
}

s32 fn_80175B84()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SLIT)
        return false;
    if (mp->slitState >= 80 && mp->slitState <= 104)
        return true;
    return false;
}

s32 fn_80175BD8()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SLIT)
        return false;
    return mp->slitState >= 110;
}

s32 fn_80175C24()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SLIT)
        return false;
    if (mp->slitState >= 80 && mp->slitState < 110)
        return true;
    return false;
}

void fn_80175C78()
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & 0x100000)
        mp->slitState = 110;
}

void fn_80175CAC()
{
    MarioWork * mp = marioGetPtr();
    if (mp->flags & 0x100000)
        mp->slitState = 120;
}

s32 fn_80175CE0()
{
    s32 result = false;
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == MOT_SLIT)
    {
        s32 state = mp->slitState;
        if ((state >= 130 && state <= 132) || (state >= 120 && state <= 122))
            result = true;
    }
    return result;
}

void fn_80175D44()
{
    MarioWork * mp = marioGetPtr();
    if (mp->dispFlags & 0x1000000)
    {
        mp->flags &= ~0x100000;
        if (mp->directionView >= 180.0f)
            mp->dispDirectionTarget = mp->dispDirectionCurrent = 0.0f;
        else
            mp->dispDirectionTarget = mp->dispDirectionCurrent = 180.0f;
        mp->dispFlags &= ~(0x1000000 | 0xc00);
        mp->flags &= ~0x200000;
        mp->hitboxWidth = marioGetHitboxWidth();
        marioPaperOff();
        mapResetPaperAmbColor();
        mp->dispFlags &= ~MARIO_DISP_FLAG_FORCE_FRONT_POSE;
        marioAdjustMoveDir();

        FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_SLIT);
        fairy->flag0 &= ~0x10;
        fairyEnterRunMode(fairy, 2);

        f32 scale;
        if (fn_8012B67C(marioGetHitboxWidth(), &scale))
        {
            mp->scale.x = mp->scale.z = scale;
            mp->flags |= 0x80000000;
        }
    }
}

s32 fn_80175E3C()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == MOT_SLIT && mp->slitState == 10)
        return true;
    return false;
}

BOOL fn_80175E80(HitObj * hit, Vec3 * pos, f32 direction, f32 angle, f32 distance)
{
    MarioWork * mp = marioGetPtr();
    // Test the centre and two side origins with the same ray direction.
    HitCheckQuery query;
    HitCheckQuery * check = &query;
    Vec3 start, offset;
    f32 sine, cosine;
    sincosf(direction, &sine, &cosine);
    PSVECScale(&mp->gravUnitUp, &offset, 11.0f);
    PSVECAdd(pos, &offset, &start);
    check->targetPos = start;
    PSVECScale(&mp->gravUnitRight, &check->targetDir, sine);
    PSVECScale(&mp->gravUnitForward, &offset, cosine);
    PSVECAdd(&check->targetDir, &offset, &check->targetDir);
    check->targetDistance = distance;
    if (!fn_8006EE04(check, hit))
        return false;

    sincosf(reviseAngle(90.0f + angle), &sine, &cosine);
    PSVECScale(&mp->gravUnitRight, &offset, sine);
    PSVECAdd(&start, &offset, &check->targetPos);
    PSVECScale(&mp->gravUnitForward, &offset, cosine);
    PSVECAdd(&check->targetPos, &offset, &check->targetPos);
    check->targetDistance = distance;
    if (!fn_8006EE04(check, hit))
        return false;

    sincosf(reviseAngle(angle - 90.0f), &sine, &cosine);
    PSVECScale(&mp->gravUnitRight, &offset, sine);
    PSVECAdd(&start, &offset, &check->targetPos);
    PSVECScale(&mp->gravUnitForward, &offset, cosine);
    PSVECAdd(&check->targetPos, &offset, &check->targetPos);
    check->targetDistance = distance;
    return fn_8006EE04(check, hit) != 0;
}

// NOT_DECOMPILED fn_80176090

s32 fn_80176190()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_SLIT)
        return false;
    if (mp->slitState != 2 && mp->slitState != 4)
        return false;
    fairyItemIdToPtr(ITEM_ID_FAIRY_SLIT);
    if (!fn_8012623C())
        return false;
    return true;
}

static inline BOOL restoreSlitDisplay(MarioWork * mp, f32 * scale)
{
    mp->hitboxWidth = marioGetHitboxWidth();
    if (mp->directionView >= 180.0f)
        mp->dispDirectionTarget = mp->dispDirectionCurrent = 0.0f;
    else
        mp->dispDirectionTarget = mp->dispDirectionCurrent = 180.0f;
    mp->flags &= ~0x200000;
    mp->dispFlags &= ~(0x1000000 | 0xc00);
    marioPaperOff();
    mapResetPaperAmbColor();
    mp->dispFlags &= ~MARIO_DISP_FLAG_FORCE_FRONT_POSE;
    marioAdjustMoveDir();

    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_SLIT);
    fairy->flag0 &= ~0x10;
    fairyEnterRunMode(fairy, 2);

    return fn_8012B67C(marioGetHitboxWidth(), scale);
}

static inline void applySlitScale(MarioWork * mp, f32 scale)
{
    mp->scale.x = mp->scale.z = scale;
    mp->flags |= 0x80000000;
}

void fn_80176200(MarioWork * mp)
{
    f32 scale;
    mp->dispFlags &= ~1;
    mp->trigFlags &= ~(0x800000 | 0x100000 | 0x10);
    if (mp->slitState <= 2)
    {
        if (!(mp->motTempU[3] & 0x100))
            mp->flags &= ~0x100;
        if (mp->motTempU[3] & 0x10000)
            mp->flags |= 0x10000;
        if (mp->motTempU[3] & 0x20000)
            mp->flags |= 0x20000;
        mp->motTempU[3] = 0;
    }
    else if (mp->motionId == MOT_GLIDE)
        mp->flags &= ~0x100;

    if ((mp->trigFlags & 0x200000) && mp->motionId != MOT_FAIRY_CHANGE)
    {
        mp->trigFlags &= ~0x200000;
        if (!(mp->flags & 0x100000) && (mp->dispFlags & 0x1000000) && restoreSlitDisplay(mp, &scale))
            applySlitScale(mp, scale);
        marioChgMotSub(MOT_FAIRY_CHANGE, 0);
        mp->flags |= 0x10000000;
        return;
    }

    if (mp->motionId == MOT_SLIT || mp->motionId == MOT_STAY || mp->motionId == MOT_WALK ||
        mp->motionId == MOT_DASH || mp->motionId == MOT_12 || mp->motionId == MOT_JUMP ||
        mp->motionId == MOT_SPRING || mp->motionId == MOT_HIT_SUI || mp->motionId == MOT_JUMP_EVT ||
        mp->motionId == MOT_31 || mp->motionId == MOT_32 || mp->motionId == MOT_33)
        return;

    if (!(mp->flags & 0x100000))
    {
        if ((mp->dispFlags & 0x1000000) && restoreSlitDisplay(mp, &scale))
            applySlitScale(mp, scale);
    }
    else
    {
        if (mp->motionId == MOT_FALL || mp->motionId == MOT_11)
            return;
        mp->flags &= ~0x100000;
        if (restoreSlitDisplay(mp, &scale))
            applySlitScale(mp, scale);
    }
}

void fn_801765C8()
{
    MarioWork * mp = marioGetPtr();
    fn_80176668();
    mp->trigFlags &= ~1;
    mp->motionId = MOT_SLIT;
    mp->slitState = 10;
    mp->dispDirectionTarget = mp->dispDirectionCurrent = 270.0f;
    marioChgPose("S_1");
    marioChgPaper("PM_Z_1");
    mp->motTempShort[11] = 0;
    mp->hitboxWidth = 6.0f;
    mp->flags |= 0x100000;
    mp->dispFlags |= 0x1000000;
}

static inline void setPaperBrightness(u8 brightness)
{
    GXColor colour = {brightness, brightness, brightness, 255};
    mapSetPaperAmbColor(colour);
}

void fn_80176668()
{
    MarioWork * mp = marioGetPtr();
    mp->motTempS[1] = 0;
    mp->motTempShort[11] = 0;
    mp->motTempShort[10] = 0;
    mp->motTempShort[13] = 0;
    mp->flags &= ~0xf0000;
    mp->miscFlags &= ~1;
    mp->dispFlags |= MARIO_DISP_FLAG_FORCE_FRONT_POSE;
    mp->dispFlags |= 0x1000000;
    if (mp->animPoseIds[5] == -1)
    {
        setPaperBrightness(168);
        marioPaperOn("p_slit");
    }
    if (mp->character == PLAYER_BOWSER)
        marioChgPose("M_2a");
    else
        marioChgPose("M_2A");
    marioChgPaper("PM_S_1A");
    mp->unknown_0x38c = mp->dispDirectionTarget;
}

s32 fn_80147CBC();
void fn_80148134(MarioWork * mp, s32 mode, BOOL inAir);
bool fn_801508B0();
void fn_801505B0(f32 * direction, f32 * magnitude);
void fn_8017675C(MarioWork * mp);

static inline bool turnSlit()
{
    MarioWork * mp = marioGetPtr();
    f32 target = fn_80177CC8();
    bool finished = false;
    if (mp->dispDirectionCurrent == target)
        finished = true;
    else
    {
        mp->dispDirectionCurrent +=
            (target - mp->dispDirectionCurrent) * 0.35f * fn_801213F4();
        if (fabsf(mp->dispDirectionCurrent - target) <= 1.0f)
        {
            mp->dispDirectionCurrent = target;
            finished = true;
        }
    }
    mp->dispDirectionTarget = mp->dispDirectionCurrent;
    return finished;
}

static inline void startSlitExit(MarioWork * mp, FairyEntry * fairy, s32 nextState, f32 * scale)
{
    mp->hitboxWidth = marioGetHitboxWidth();
    if (mp->character == PLAYER_BOWSER)
        marioChgPose("M_2a");
    else
        marioChgPose("M_2A");
    marioChgPaper("PM_S_1C");
    mp->slitState = nextState;
    if (fn_8014F9F4(mp->directionView - mp->unknown_0x170) >= 180.0f)
    {
        mp->dispDirectionTarget = mp->dispDirectionCurrent = 0.0f;
        mp->directionView = fn_8014FB94(0.0f);
    }
    else
    {
        mp->dispDirectionTarget = mp->dispDirectionCurrent = 180.0f;
        mp->directionView = fn_8014FB94(180.0f);
    }
    mp->xzSpeed = 0.0f;
    mp->xzSpeedFactor = 0.0f;
    fairy->flag0 &= ~0x10;
    fairyEnterRunModeAlt(fairy, 1);
    fairy->moveSpeed = 0.0f;
    if (fn_8012B67C(marioGetHitboxWidth(), scale))
        applySlitScale(mp, *scale);
    spsndSFXOn_3D("SFX_F_SLIT_RETURN1", &mp->position);
}

static inline void endSlitDisplay(MarioWork * mp)
{
    mp->dispFlags &= ~(0x1000000 | 0xc00);
    marioPaperOff();
    mapResetPaperAmbColor();
    mp->dispFlags &= ~MARIO_DISP_FLAG_FORCE_FRONT_POSE;
    marioAdjustMoveDir();
}

static inline void saveSlitPosition()
{
    MarioWork * mp = marioGetPtr();
    mp->unknown_0x338 = 1;
    mp->unknown_0x33c.x = mp->position.x;
    mp->unknown_0x33c.y = mp->position.y;
    mp->unknown_0x33c.z = mp->position.z;
}

void fn_8017675C(MarioWork * mp)
{
    f32 scale;
    if (!mp->stickLateralMagnitude)
        mp->trigFlags &= ~0x8000;
    if (mp->trigFlags & 1)
    {
        mp->trigFlags &= ~1;
        fn_80176668();
        mp->slitState = 0;
        mp->airTimer = 0.0f;
    }

    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_SLIT);
    if ((mp->flags & 0x100000) && !(mp->flags & 0x200000) &&
        !(mp->flags & MARIO_FLAG_MOVE_POS) && !(mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM) &&
        (mp->slitState == 20 || mp->slitState == 21))
        fn_80148134(mp, 2, false);

    switch (mp->slitState)
    {
        case 0:
            mp->motTempS[1] = 0;
            mp->slitState = 2;
            mp->xzSpeed = 0.0f;
            mp->xzSpeedFactor = 0.0f;
            mp->dispDirectionCurrent = mp->dispDirectionTarget;
            marioAdjustMoveDir();
            mp->motTempU[3] = (mp->flags & 0x30000) | (mp->flags & 0x100);
            if (!mp->hitObjRide)
                mp->flags |= 0x100;
            mp->flags &= ~0x30000;
            fairyEnterRunModeAlt(fairy, 1);
            fairy->moveSpeed = 0.0f;
            spsndSFXOn_3D("SFX_F_SLIT_TURN1", &mp->position);
            break;

        case 2:
            if (!fn_8012623C())
                break;
            mp->flags |= 0x100000;
            mp->slitState = 4;
            mp->hitboxWidth = 6.0f;
            mp->dispDirectionTarget = mp->dispDirectionCurrent = 270.0f;
            mp->dispFlags |= MARIO_DISP_FLAG_INVISIBLE;
            fairySetAnim(fairy, "A_1");
            fairy->flag0 |= 0x10;
            fairyEnterRunMode(fairy, 2);
            // fall through
        case 4:
            mp->xzSpeed = 0.0f;
            if (!(mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM))
                marioChgPose("S_1");
            marioChgPaper("PM_Z_1");
            mp->slitState = 10;
            mp->motTempShort[11] = 0;
            if (!(mp->motTempU[3] & 0x100))
                mp->flags &= ~0x100;
            if (mp->motTempU[3] & 0x10000)
                mp->flags |= 0x10000;
            if (mp->motTempU[3] & 0x20000)
                mp->flags |= 0x20000;
            mp->motTempU[3] = 0;
            // fall through
        case 10:
        {
            if (mp->moveFramesRemaining)
            {
                if (!(mp->trigFlags & 0x8000) && !(mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM))
                    marioChgPose("W_1");
                marioChgPaper("PM_S_1D");
                if (fn_8014F9F4(mp->directionView - mp->unknown_0x170) <= 180.0f)
                    mp->motTempShort[13] = 1;
                else
                    mp->motTempShort[13] = 2;
                turnSlit();
                mp->dispFlags &= ~MARIO_DISP_FLAG_INVISIBLE;
                break;
            }
            if (turnSlit())
                mp->dispFlags |= MARIO_DISP_FLAG_INVISIBLE;
            if (fn_80147CBC())
            {
                mp->trigFlags |= 0x800000;
                fn_80175C78();
                break;
            }
            if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
            {
                mp->xzSpeed = 0.0f;
                mp->xzSpeedFactor = 0.0f;
                break;
            }
            if (marioEndMotIfJump())
            {
                mp->slitState = 20;
                mp->dispDirectionCurrent = fn_80177CC8();
                mp->slitState = 10;
                mp->dispFlags &= ~MARIO_DISP_FLAG_INVISIBLE;
                return;
            }
            if (!mp->stickLateralMagnitude)
            {
                mp->xzSpeed = 0.0f;
                mp->xzSpeedFactor = 0.0f;
                if (mp->motTempS[1] == 0)
                {
                    marioChgPose("S_1");
                    marioChgPaper("PM_Z_1");
                }
                break;
            }

            // US0 reloads speed from the global player in each walking and turning path.
            mp->xzSpeed = marioGetPtr()->xzSpeed;
            if (!(mp->trigFlags & 0x8000))
                marioChgPose("W_1");
            f32 angle = fn_8014F9F4(mp->stickDirection - mp->unknown_0x170);
            if (angle >= 315.0f || angle <= 45.0f || (angle >= 135.0f && angle <= 225.0f))
                marioChgPaper("PM_S_1E");
            else
            {
                marioChgPaper("PM_S_1D");
                if (fn_8014F9F4(mp->directionView - mp->unknown_0x170) <= 180.0f)
                {
                    mp->motTempShort[13] = 1;
                    mp->unknown_0x38c = 180.0f;
                }
                else
                {
                    mp->motTempShort[13] = 2;
                    mp->unknown_0x38c = 0.0f;
                }
            }
            mp->slitState = 20;
            mp->dispFlags &= ~MARIO_DISP_FLAG_INVISIBLE;
            break;
        }
    }

    switch (mp->slitState)
    {
        case 20:
        {
            turnSlit();
            if (mp->motTempShort[10] > 0)
            {
                mp->motTempShort[10] = 0;
                marioChgPaper("PM_S_1D");
                mp->dispDirectionCurrent = fn_80177CC8();
            }
            if (fn_80147CBC())
            {
                mp->trigFlags |= 0x800000;
                fn_80175C78();
                break;
            }
            if (!(mp->flags & 0x30000))
                marioEndMotIfJump();
            if (marioChkKey())
            {
                if (!mp->stickLateralMagnitude)
                {
                    mp->xzSpeed = 0.0f;
                    mp->xzSpeedFactor = 0.0f;
                    if (++mp->motTempShort[11] >= 6)
                        mp->slitState = 4;
                    break;
                }
                mp->motTempShort[11] = 0;
                if (!(mp->trigFlags & 0x8000))
                    marioChgPose(fn_801508B0() ? "R_1" : "W_1");
                mp->directionView = mp->stickDirection;
                mp->xzSpeed = marioGetPtr()->xzSpeed;
            }
            f32 angle = fn_8014F9F4(mp->stickDirection - mp->unknown_0x170);
            if (angle >= 315.0f || angle <= 45.0f || (angle >= 135.0f && angle <= 225.0f))
            {
                marioChgPaper("PM_S_1E");
                mp->motTempShort[11] = 6;
                mp->motTempShort[13] = 0;
                mp->dispDirectionCurrent =
                    fn_8014F9F4(mp->directionView - mp->unknown_0x170) <= 180.0f ? 260.0f : 280.0f;
            }
            else
            {
                marioChgPaper("PM_S_1D");
                f32 direction = fn_8014F9F4(mp->directionView - mp->unknown_0x170);
                if (mp->motTempShort[13] == 0)
                    mp->motTempShort[13] = (s16) (direction >= 180.0f ? 2 : 1);
                if (mp->motTempShort[13] == 1)
                {
                    if (direction >= 180.0f)
                    {
                        marioChgPaper("PM_S_2");
                        mp->motTempShort[10] = 6;
                        mp->slitState = 21;
                        mp->motTempShort[13] = 2;
                        mp->xzSpeed = marioGetPtr()->xzSpeed;
                        mp->unknown_0x38c = 0.0f;
                        mp->unknown_0x3c8 = mp->directionView;
                        mp->unknown_0x3c4 = mp->directionView;
                    }
                }
                else if (mp->motTempShort[13] == 2 && direction <= 180.0f)
                {
                    marioChgPaper("PM_S_2");
                    mp->motTempShort[10] = 6;
                    mp->slitState = 21;
                    mp->motTempShort[13] = 1;
                    mp->xzSpeed = marioGetPtr()->xzSpeed;
                    mp->unknown_0x38c = 180.0f;
                    mp->unknown_0x3c8 = mp->directionView;
                    mp->unknown_0x3c4 = mp->directionView;
                }
            }
            break;
        }

        case 21:
            if (fn_80147CBC())
            {
                mp->trigFlags |= 0x800000;
                fn_80175C78();
                break;
            }
            if (!(mp->flags & 0x30000) && marioEndMotIfJump())
            {
                marioChgPaper("PM_S_1D");
                mp->slitState = 20;
                mp->dispDirectionCurrent = fn_80177CC8();
                break;
            }
            if (--mp->motTempShort[10] <= 0)
            {
                marioChgPaper("PM_S_1D");
                mp->slitState = 20;
                mp->dispDirectionCurrent = fn_80177CC8();
            }
            break;
    }

    // A sustained push against a narrow passage changes the movement state.
    if ((mp->flags & 0x100000) && mp->slitState < 110)
    {
        if (mp->hitObjPush)
        {
            if (mp->hitObjRide && mp->motionId == MOT_SLIT)
            {
                if (hitGetAttr(mp->hitObjPush) & 0x10)
                {
                    f32 angle = fn_8014F9F4(mp->stickDirection - mp->unknown_0x170);
                    if (angle > 90.0f && angle < 270.0f)
                        mp->motTempF[2] = 180.0f;
                    else
                        mp->motTempF[2] = 0.0f;
                    if (++mp->motTempS[1] >= sysMsec2Frame(50))
                    {
                        mp->directionView = fn_8014F9F4(mp->motTempF[2] + mp->unknown_0x170);
                        mp->motTempS[1] = 0;
                        if (fn_80175E80(mp->hitObjPush, &mp->position, mp->directionView,
                                        mp->directionWorld, 20.0f))
                            mp->slitState = 80;
                    }
                }
                else
                    mp->motTempS[1] = 0;
            }
        }
        else
        {
            bool pushing = false;
            if (mp->hitObjRide && mp->motionId == MOT_SLIT && !(mp->flags & 0x200000))
            {
                if (mp->hitObjWallBack2D && (hitGetAttr(mp->hitObjWallBack2D) & 0x10))
                {
                    f32 direction, magnitude;
                    fn_801505B0(&direction, &magnitude);
                    if (fabsf(compAngle(0.0f, direction)) < 5.0f)
                    {
                        pushing = true;
                        if (++mp->motTempS[1] >= sysMsec2Frame(50))
                        {
                            mp->motTempS[1] = 0;
                            mp->motTempF[2] = 0.0f;
                            mp->directionView = 0.0f;
                            f32 reach = 10.0f + mp->wallBackDistance;
                            if (fn_80175E80(mp->hitObjWallBack2D, &mp->position, 0.0f,
                                            0.0f, reach))
                                mp->slitState = 90;
                        }
                    }
                }
                if (!pushing && mp->hitObjWallFront2D && (hitGetAttr(mp->hitObjWallFront2D) & 0x10))
                {
                    f32 direction, magnitude;
                    fn_801505B0(&direction, &magnitude);
                    if (fabsf(compAngle(0.0f, direction)) > 175.0f)
                    {
                        pushing = true;
                        if (++mp->motTempS[1] >= sysMsec2Frame(50))
                        {
                            mp->motTempS[1] = 0;
                            mp->motTempF[2] = 180.0f;
                            mp->directionView = 180.0f;
                            f32 reach = 10.0f + mp->wallFrontDistance;
                            if (fn_80175E80(mp->hitObjWallFront2D, &mp->position, 180.0f,
                                            180.0f, reach))
                                mp->slitState = 90;
                        }
                    }
                }
            }
            if ((mp->slitState < 100 || mp->slitState > 104) &&
                mp->hitObjRide && (hitGetAttr(mp->hitObjRide) & 0x10))
            {
                mp->motTempS[1] += 3;
                marioChgPaper("PM_S_1H");
                if (mp->motTempS[1] >= 15 && mp->motionId == MOT_SLIT)
                    mp->slitState = 100;
            }
            else if (!pushing && --mp->motTempS[1] < 0)
                mp->motTempS[1] = 0;
        }
    }

    switch (mp->slitState)
    {
        case 80:
            mp->flags |= 0x10000000;
            if (mp->motTempF[2] == 0.0f)
                marioChgPaper("PM_S_1F");
            else
                marioChgPaper("PM_S_1G");
            mp->slitTimer = 20.0f;
            mp->xzSpeed = 2.0f * mp->hitboxWidth / mp->slitTimer;
            mp->slitState = 81;
            mp->flags |= 0x400;
            mp->flags |= 0x200000;
            break;
        case 81:
            mp->slitTimer -= 1.0f;
            if (mp->slitTimer <= 0.0f)
                mp->slitState = 82;
            break;
        case 82:
            mp->flags &= ~0x400;
            mp->flags &= ~0x200000;
            mp->flags &= ~0x10000000;
            mp->slitState = 20;
            break;
    }

    switch (mp->slitState)
    {
        case 90:
        {
            mp->flags |= 0x10000000;
            mp->dispFlags &= ~MARIO_DISP_FLAG_INVISIBLE;
            f32 distance;
            if (mp->motTempF[2] == 0.0f)
            {
                marioChgPaper("PM_S_1F");
                distance = mp->wallBackDistance;
            }
            else
            {
                marioChgPaper("PM_S_1G");
                distance = mp->wallFrontDistance;
            }
            mp->slitTimer = 30.0f;
            mp->xzSpeed = mp->motTempF[4] = (2.0f * marioGetHitboxWidth() + distance) / mp->slitTimer;
            mp->slitState++;
            mp->flags |= 0x400;
            mp->flags |= 0x200000;
            break;
        }
        case 91:
            mp->xzSpeed = mp->motTempF[4] * fn_801213F4();
            mp->slitTimer -= fn_801213F4();
            if (mp->slitTimer <= 0.0f)
                mp->slitState++;
            break;
        case 92:
            mp->flags &= ~0x400;
            mp->flags &= ~0x200000;
            mp->flags &= ~0x10000000;
            mp->slitState = 20;
            break;
    }

    switch (mp->slitState)
    {
        case 100:
            mp->flags |= 0x10000000;
            marioChgPaper("PM_S_1H");
            mp->slitTimer = sysMsec2Frame(500);
            mp->xzSpeed = 0.0f;
            mp->xzSpeedFactor = 0.0f;
            mp->slitState = 101;
            saveSlitPosition();
            // fall through
        case 101:
            mp->slitState = 102;
            mp->slitTimer = 15.0f;
            mp->flags |= 0x100;
            marioSetFallPara();
            mp->flags &= ~0x10000;
            mp->flags |= 0xa0000;
            // fall through
        case 102:
            mp->dispDirectionCurrent =
                fn_8014F9F4(mp->directionView - mp->unknown_0x170) <= 180.0f ? 260.0f : 280.0f;
            mp->slitTimer -= 1.0f;
            if (mp->slitTimer > 0.0f)
                break;
            mp->slitState = 103;
            mp->flags &= ~0x100;
            mp->flags &= ~0x10000000;
            // fall through
        case 103:
            if (!mp->hitObjRide)
                break;
            mp->flags &= ~0xf0000;
            mp->slitState = 104;
            // fall through
        case 104:
            mp->slitState = 20;
            break;
    }

    switch (mp->slitState)
    {
        case 110:
            mp->dispFlags &= ~MARIO_DISP_FLAG_INVISIBLE;
            mp->flags &= ~(0x100000 | 0x200000);
            startSlitExit(mp, fairy, 111, &scale);
            break;
        case 111:
            if (fn_8012623C())
                mp->slitState = 112;
            break;
        case 112:
            mp->flags &= ~0x200000;
            endSlitDisplay(mp);
            if (mp->trigFlags & 0x100000)
            {
                mp->trigFlags &= ~0x100000;
                marioChgMot(MOT_CHAR_CHANGE);
                mp->flags |= 0x10000000;
            }
            else if (mp->trigFlags & 0x200000)
            {
                mp->trigFlags &= ~0x200000;
                marioChgMot(MOT_FAIRY_CHANGE);
                mp->flags |= 0x10000000;
            }
            else if (mp->trigFlags & 0x800000)
            {
                mp->trigFlags &= ~0x800000;
                if (mp->motTempU[3] & 0x20000)
                {
                    mp->flags &= ~0x100;
                    mp->flags |= 0x20000;
                    marioSetFallPara();
                    marioChgMot(MOT_GLIDE);
                }
                else
                    marioChgMotCharAbility();
            }
            else if (mp->trigFlags & 0x10)
            {
                mp->trigFlags &= ~0x10;
                marioChgMot(MOT_TALK);
            }
            else
                marioChgMotSub(MOT_STAY, 0);
            fairyEnterRunMode(fairy, 2);
            break;

        case 120:
            mp->dispFlags &= ~MARIO_DISP_FLAG_INVISIBLE;
            mp->flags &= ~0x200000;
            mp->flags &= ~0x10000000;
            mp->flags &= ~0x400;
            mp->flags &= ~0x100000;
            startSlitExit(mp, fairy, 121, &scale);
            break;
        case 121:
            if (fn_8012623C())
                mp->slitState = 122;
            break;
        case 122:
            mp->flags &= ~0x200000;
            endSlitDisplay(mp);
            marioChgMot(MOT_STAY);
            fairyEnterRunMode(fairy, 2);
            break;

        case 130:
            mp->dispFlags &= ~MARIO_DISP_FLAG_INVISIBLE;
            mp->flags &= ~0x100000;
            startSlitExit(mp, fairy, 131, &scale);
            break;
        case 131:
            if (fn_8012623C())
                mp->slitState = 132;
            break;
        case 132:
            mp->flags &= ~0x200000;
            mp->flags &= ~0x400;
            endSlitDisplay(mp);
            marioChgMot(MOT_STAY);
            fairyEnterRunMode(fairy, 2);
            break;
    }
}

f32 fn_80177CC8()
{
    MarioWork * mp = marioGetPtr();
    if (!(mp->flags & 0x100000))
        return mp->dispDirectionCurrent;
    if (mp->slitState == 10)
    {
        CamEntry * cam = camGetPtr(mp->camId);
        if (!marioCheck3d())
            return 270.0f;
        switch (mp->gravityType)
        {
            case MARIO_GRAVITY_DOWN:
            case MARIO_GRAVITY_UP:
                return 270.0f - (angleABf(cam->pos.x, cam->pos.z, mp->position.x, mp->position.z) -
                                 mp->unknown_0x170);
            default:
                return 270.0f;
        }
    }
    if (!marioCheck3d())
    {
        switch (mp->gravityType)
        {
            case MARIO_GRAVITY_UP:
            case MARIO_GRAVITY_LEFT:
                if (mp->motTempShort[13] == 1)
                    return 280.0f;
                if (mp->motTempShort[13] == 2)
                    return 260.0f;
                break;
        }
    }
    else
    {
        switch (mp->gravityType)
        {
            case MARIO_GRAVITY_LEFT:
            case MARIO_GRAVITY_RIGHT:
                if (mp->motTempShort[13] == 1)
                    return 280.0f;
                if (mp->motTempShort[13] == 2)
                    return 260.0f;
                break;
        }
    }
    if (mp->motTempShort[13] == 1)
        return 260.0f;
    return 280.0f;
}

}
