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
#include <spm/system.h>

extern "C" {

s32 fn_801758D0(s32 itemId, s32 command);

void fn_80176200(MarioWork * mp);

bool fn_8012623C();
void fn_80176668();
s32 fn_80175B38();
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

// NOT_DECOMPILED fn_80175B5C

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

// NOT_DECOMPILED fn_80176668

// NOT_DECOMPILED fn_8017675C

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
