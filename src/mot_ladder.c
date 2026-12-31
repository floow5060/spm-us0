/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_sbr.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

void fn_8011A424();
s32 fn_8011A574(MarioWork * mp);
s32 fn_8011A7AC(MarioWork * mp);
s32 fn_8011AA34(MarioWork * mp);
HitObj * fn_8013934C(Vec3 * pos, f32 * distance, f32 * direction, f32 * height,
                     f32 reach, f32 angle, f32 width);
void fn_801505B0(f32 * direction, f32 * magnitude);
bool fn_80150AB0();

// NOT_DECOMPILED fn_8011A424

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

static inline bool canClimbHigher(f32 y)
{
    MarioWork * mp = marioGetPtr();
    if (y > 0.4f * fn_80130E40() + mp->position.y)
        return true;
    return false;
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
        if (canClimbHigher(height))
            return 1;
        return 2;
    }

    pos = (Vec3) {mp->position.x + dx, mp->position.y, mp->position.z + dz};
    hit = fn_8013934C(&pos, &distance, &direction, &height, 5.0f, angle, width);
    if (hit && (hitGetAttr(hit) & 0x400))
    {
        if (canClimbHigher(height))
            return 1;
        return 2;
    }

    pos = (Vec3) {mp->position.x - dx, mp->position.y, mp->position.z - dz};
    hit = fn_8013934C(&pos, &distance, &direction, &height, 5.0f, angle, width);
    if (hit && (hitGetAttr(hit) & 0x400))
    {
        if (canClimbHigher(height))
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

// NOT_DECOMPILED fn_8011AC20

}
