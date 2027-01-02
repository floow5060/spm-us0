#include <common.h>
#include <msl/math.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/fairy.h>
#include <spm/mario_sbr.h>
#include <spm/mario_hit.h>
#include <spm/spmario_snd.h>
#include <spm/item_data_ids.h>
#include <spm/mario_motion.h>
#include <spm/mobjdrv.h>
#include <spm/mot_fairy_mario.h>
#include <spm/system.h>

extern "C" {

// One entry per character, used by fn_8016F7B0.
typedef struct
{
/* 0x00 */ f32 angles[10];
/* 0x28 */ f32 x;
/* 0x2C */ f32 y;
/* 0x30 */ f32 z;
/* 0x34 */ f32 length1;
/* 0x38 */ f32 length2;
/* 0x3C */ f32 width;
/* 0x40 */ f32 height;
} HammerParams;
SIZE_ASSERT(HammerParams, 0x44)

void fn_8016F49C(MarioWork * mp, const HammerParams * params, s32 index, Vec3 * out, f32 facing);
BOOL fn_8016F8E8(Vec3 * origin, Vec3 * center, Vec3 * extent, f32 * distance, BOOL project,
                 f32 width, f32 height);
BOOL fn_8016FABC(MarioWork * mp, Vec3 * origin, BOOL project, f32 width, f32 height);

s32 fn_8016D8D8();
BOOL fn_8016E028(HitCheckQuery * query, HitObj * hit);

s32 fn_8016D8D8()
{
    MarioWork * mp = marioGetPtr();
    u16 motion = mp->motionId;
    if (motion != MOT_STAY && motion != MOT_WALK && motion != MOT_DASH &&
        motion != MOT_SWIM && motion != MOT_SPACE_SWIM)
        return false;
    if (mp->miscFlags & 0x4000)
        return false;
    marioChgMot(MOT_HAMMER);
    return true;
}

HitObj * fn_8016E110(s32 * frame);
void fn_8016F7B0();
f32 fn_8014FC70(f32 angle, f32 offset);
void fn_801CF934();
EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800C9994(EffEntry * entry);

typedef struct
{
    Vec2 offset[5];
    f32 scale;
} HammerImpact;
SIZE_ASSERT(HammerImpact, 0x2c)

static HammerImpact hammerImpacts[4] = {
    {{{11, 57}, {26, 50}, {33, 25}, {30, 6}, {25, -3}}, 1},
    {{{16, 67}, {31, 50}, {33, 27}, {29, 10}, {25, -3}}, 1},
    {{{34, 73}, {48, 58}, {48, 30}, {48, 10}, {45, -3}}, 1},
    {{{11, 57}, {28, 52}, {33, 25}, {30, 6}, {25, -3}}, 1}
};

static inline bool hammerFacesLeft(f32 angle)
{
    return angle >= 90.0f && angle <= 270.0f;
}

static inline f32 hammerAngle(f32 facing)
{
    MarioWork * mp = marioGetPtr();
    f32 angle = 0.0f;
    if (mp->dispFlags & 0x80000000)
        angle = hammerFacesLeft(mp->dispDirectionCurrent) ? 30.0f : -30.0f;
    if (facing >= 90.0f && facing <= 270.0f)
        return fn_8014F9F4(180.0f + angle);
    return fn_8014F9F4(angle);
}

static inline f32 hammerHitAngle(f32 facing)
{
    f32 offset = (marioGetPtr()->dispFlags & 0x80000000) ? -30.0f : 0.0f;
    if (facing >= 90.0f && facing <= 270.0f)
        return fn_8014FC70(180.0f, offset);
    return fn_8014FC70(0.0f, offset);
}

void mot_hammer(MarioWork * mp)
{
    bool starting = false;
    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_HAMMER);
    if (mp->trigFlags & 1)
    {
        starting = true;
        mp->trigFlags &= ~1;
        mp->flags &= ~0xf0000;
        mp->miscFlags &= ~1;
        mp->flags |= 0x80;
        if (mp->hitObjRide == NULL)
            mp->flags |= 0x100;
        mp->motTempF[1] = hammerAngle(mp->dispDirectionCurrent);
        mp->motTime = 0.0f;
        mp->airTimer = 0.0f;
        mp->subMotionId = 0;
        mp->xzSpeed = 0.0f;
        mp->xzSpeedFactor = 0.0f;
        mp->hitObjLastHammeredWall = NULL;
        mp->hitObjLastHammeredFloor = NULL;
        s32 frame;
        mp->hitObjLastHammeredWall = fn_8016E110(&frame);
        if (mp->hitObjLastHammeredWall != NULL)
        {
            mp->directionView = hammerHitAngle(mp->dispDirectionCurrent);
            mp->motTempF[1] = hammerAngle(mp->dispDirectionCurrent);
        }
        marioChgPose("H_1C");
        if (frame)
        {
            mp->motTempS[0] = frame == 7 ? 3 : frame;
            mp->flags |= 0x800;
        }
        else
            mp->flags &= ~0x800;
        spsndSFXOn_3D("SFX_F_HAMMER_SWING1", &marioGetPtr()->position);
        mp->motTempS[2] = frame;
        fn_8016F7B0();
        fairySetAnim(fairy, "A_1");
        fairy->flag0 |= 0x10;
    }

    mp->dispDirectionCurrent =
        hammerFacesLeft(mp->motTempF[1]) ? 180.0f : 0.0f;
    mp->dispDirectionTarget = mp->dispDirectionCurrent;
    mp->directionWorld = fn_8014FA28(mp->motTempF[1]);
    mp->directionView = mp->directionWorld;
    if (starting)
        return;

    s32 frame = (s32) mp->motTime;
    bool impact = false;
    if (mp->flags & 0x800)
    {
        if (mp->subMotionId == 0)
        {
            if (frame >= mp->motTempS[0])
            {
                frame = mp->motTempS[0];
                impact = true;
            }
        }
        else
            frame = mp->motTempS[0];
    }
    else if (marioIsAnimFinished() && mp->subMotionId == 0)
        impact = true;

    animPoseSetLocalTime(mp->animPoseIds[fn_80125BBC()], frame);
    animPoseSetLocalTime(fairy->animPoseId, frame);
    mp->poseTime = (u16) frame;
    if (impact)
    {
        camShakeInit(0.0f, 3.0f, 0.0f, CAM_ID_3D, 280);
        fn_801CF934();
        mp->subMotionId = 1;
        mp->hitObjHammeredWall = mp->hitObjLastHammeredWall;
        for (s32 i = 0; i < mp->numHitObjHammerWallArray2; i++)
            mp->hitObjHammerWallArray[i] = mp->hitObjHammerWallArray2[i];
        mp->numHitObjHammerWallArray = mp->numHitObjHammerWallArray2;
        mp->hitObjHammeredFloor = mp->hitObjLastHammeredFloor;

        s32 type = -1;
        const HammerImpact * impact = &hammerImpacts[mp->character];
        f32 x, y;
        switch (mp->motTempS[2])
        {
            case 7:
                x = impact->offset[0].x * mp->scale.x;
                y = impact->offset[0].y * mp->scale.y;
                type = 22;
                break;
            case 0:
                x = impact->offset[4].x * mp->scale.x;
                y = impact->offset[4].y * mp->scale.y;
                type = 21;
                break;
            case 6:
                x = impact->offset[3].x * mp->scale.x;
                y = impact->offset[3].y * mp->scale.y;
                type = 21;
                break;
            case 5:
                x = impact->offset[2].x * mp->scale.x;
                y = impact->offset[2].y * mp->scale.y;
                type = 21;
                break;
            case 4:
                x = impact->offset[1].x * mp->scale.x;
                y = impact->offset[1].y * mp->scale.y;
                type = 22;
                break;
        }
        f32 angle = fn_8014FC70(mp->dispDirectionTarget, 0.0f);
        if (type > 0)
        {
            f32 scale = impact->scale;
            if (mp->flags & MARIO_FLAG_BG_MODE)
            {
                x = 0.4f * x;
                y = 0.4f * y;
                scale = 0.4f * scale;
            }
            Vec3 pos, offset;
            f32 sine, cosine;
            sincosf(angle, &sine, &cosine);
            PSVECScale(&mp->gravUnitRight, &offset, x * sine);
            PSVECAdd(&mp->position, &offset, &pos);
            PSVECScale(&mp->gravUnitUp, &offset, y);
            PSVECAdd(&pos, &offset, &pos);
            PSVECScale(&mp->gravUnitForward, &offset, x * cosine);
            PSVECAdd(&pos, &offset, &pos);
            fn_800C9994(fn_800C7B40(type, pos.x, pos.y, pos.z, scale));
        }
        spsndSFXOn_3D("SFX_F_HAMMER_HIT1", &marioGetPtr()->position);
    }
    mp->motTime += fn_801213F4();
    if (mp->motTime <= 20.0f)
        return;
    mp->flags &= ~0x180;
    marioChgMot(MOT_STAY);
    fairy->flag0 &= ~0x10;
}

void mot_hammer_post(MarioWork * mp)
{
    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_HAMMER);
    mp->flags &= ~0x800;
    mp->flags &= ~0x180;
    fairy->flag0 &= ~0x10;
}

BOOL fn_8016E028(HitCheckQuery * query, HitObj * hit)
{
    u32 attr = hit->attr;
    MarioWork * mp = marioGetPtr();
    if (query->user0 & attr)
        return false;
    if (attr & 0x80000)
        return false;
    if (attr & 0x200)
        return false;
    if (attr & 1)
        return false;
    if (!(attr & 0x80000000))
        return true;
    MobjEntry * mobj = hit->owner.mobj;
    if (mobj->flag4 & 0x200)
        return false;
    if (mobj->flag0 & 0x60100)
        return false;
    if ((mp->flags & MARIO_FLAG_BG_MODE) && !(mobj->flag0 & 0x800))
        return false;
    return true;
}

static inline void addScaled(Vec3 * pos, Vec3 * offset, Vec3 * axis, f32 scale)
{
    PSVECScale(axis, offset, scale);
    PSVECAdd(pos, offset, pos);
}

typedef struct
{
    Vec3 offset;
    f32 reach[4];
} HammerRays;
SIZE_ASSERT(HammerRays, 0x1c)

static HammerRays hammerRays = {{0, 0, 0}, {10, 18, 18, 34}};
static HammerRays bowserRays = {{0, 0, 0}, {19, 35, 41, 47}};

static inline f32 hammerRayAngle(f32 facing)
{
    f32 offset = (marioGetPtr()->dispFlags & 0x80000000) ? -20.0f : 0.0f;
    if (facing >= 90.0f && facing <= 270.0f)
        return fn_8014FC70(180.0f, offset);
    return fn_8014FC70(0.0f, offset);
}

static inline void checkHammerRays(HitCheckRay * rays, s32 count, Vec3 * axis, f32 size,
                                   f32 directionY)
{
    if (0.0f == directionY)
        fn_80070F9C(rays, count, fn_8016E028, size);
    else
        hitCheckVecFilter2(rays, count, fn_8016E028, axis, size);
}

static inline void saveHammerOrigins(MarioWork * mp, HitCheckRay * rays, s32 count)
{
    for (s32 i = 0; i < count; i++)
    {
        mp->hitObjHammerWallArray2[i] = NULL;
        mp->hammerRayOrigins[i] = rays[i].query.targetPos;
    }
}

// Nonmatching. US0 sizes both ray fans from the current hitbox and assumes
// they fit the 16 slots available in MarioWork.
HitObj * fn_8016E110(s32 * frame)
{
    MarioWork * mp = marioGetPtr();
    const HammerRays * params = &hammerRays;
    f32 spacing = 25.0f;
    if (mp->character == PLAYER_BOWSER)
        params = &bowserRays;

    HitCheckRay rays[16], sloped[16];
    Vec3 origin, direction, slope, forward, offset, step;
    f32 sine, cosine;
    sloped[0].query.userWork = NULL;
    rays[0].query.userWork = NULL;
    rays[0].query.user0 = sloped[0].query.user0 = !marioCheck3d() ? 0x20000000u : 0x40000000u;
    s32 i;
    for (i = 1; i < 16; i++)
    {
        rays[i].query.userWork = sloped[i].query.userWork = rays[0].query.userWork;
        rays[i].query.user0 = sloped[i].query.user0 = rays[0].query.user0;
    }

    HitObj * hit = NULL;
    *frame = 0;
    sincosf(hammerRayAngle(mp->dispDirectionCurrent), &sine, &cosine);
    PSVECScale(&mp->gravUnitRight, &forward, sine);
    PSVECScale(&mp->gravUnitForward, &step, cosine);
    PSVECAdd(&forward, &step, &forward);
    f32 height = fn_80130E40();
    f32 x = params->offset.x * mp->scale.x;
    f32 y = params->offset.y * mp->scale.y;
    f32 z = params->offset.z * mp->scale.z;
    if (mp->flags & MARIO_FLAG_BG_MODE)
    {
        x = 0.4f * x;
        y = 0.4f * y;
        z = 0.4f * z;
    }
    PSVECScale(&mp->gravUnitRight, &offset, x);
    addScaled(&offset, &step, &mp->gravUnitUp, y);
    addScaled(&offset, &step, &mp->gravUnitForward, z);

    // Check over the player's head, then sample the arc of the swing.
    f32 angle = 180.0f;
    f32 vertical = -cosf(PI * angle / 180.0f);
    f32 reach;
    if (mp->flags & MARIO_FLAG_BG_MODE)
    {
        reach = 0.4f * params->reach[0];
        PSVECScale(&mp->gravUnitUp, &step, 1.6f + height);
    }
    else
    {
        reach = params->reach[0];
        PSVECScale(&mp->gravUnitUp, &step, 4.0f + height);
    }
    PSVECAdd(&mp->position, &step, &origin);
    PSVECAdd(&origin, &offset, &origin);
    PSVECScale(&forward, &direction, reach * mp->scale.x);
    addScaled(&direction, &step, &mp->gravUnitUp, mp->scale.y * (vertical * reach));
    f32 distance = PSVecMag(&direction);
    PSVECNormalize(&direction, &direction);
    rays[0].query.targetPos = origin;
    rays[0].query.targetDir = direction;
    rays[0].query.targetDistance = distance;
    f32 size = spacing;
    s32 count = 1;
    while (size < 0.5f * fn_80130D24())
    {
        addScaled(&origin, &step, &forward, spacing);
        rays[count].query.targetPos = origin;
        rays[count].query.targetDir = rays[0].query.targetDir;
        rays[count].query.targetDistance = rays[0].query.targetDistance;
        size += spacing;
        count++;
    }
    checkHammerRays(rays, count, &forward, size, direction.y);
    for (i = 0; i < count; i++)
    {
        hit = rays[i].hit;
        if (hit != NULL && !(hitGetAttr(hit) & 1))
        {
            *frame = i > 0 ? 4 : 7;
            saveHammerOrigins(mp, rays, count);
            mp->hitObjHammerWallArray2[0] = hit;
            mp->numHitObjHammerWallArray2 = count;
            return hit;
        }
    }

    {
        angle = 50.0f;
        f32 start = 5.0f * mp->scale.x;
        reach = params->reach[1];
        if (mp->flags & MARIO_FLAG_BG_MODE)
        {
            start = 0.4f * start;
            reach = 0.4f * reach;
        }
        vertical = cosf(PI * angle / 180.0f);
        PSVECScale(&forward, &step, start);
        PSVECAdd(&mp->position, &step, &origin);
        addScaled(&origin, &step, &mp->gravUnitUp, height);
        PSVECAdd(&origin, &offset, &origin);
        PSVECScale(&forward, &direction, reach * mp->scale.x);
        addScaled(&direction, &step, &mp->gravUnitUp, mp->scale.y * (vertical * reach));
        distance = PSVecMag(&direction);
        PSVECNormalize(&direction, &direction);
        rays[0].query.targetPos = origin;
        rays[0].query.targetDir = direction;
        rays[0].query.targetDistance = distance;
        checkHammerRays(rays, 1, &forward, distance, direction.y);
        hit = rays[0].hit;
        if (hit != NULL && !(hitGetAttr(hit) & 1))
        {
            *frame = 4;
            saveHammerOrigins(mp, rays, 1);
            mp->hitObjHammerWallArray2[0] = hit;
            mp->numHitObjHammerWallArray2 = 1;
            return hit;
        }
    }

    {
        // This sweep uses the ray spacing for the filter, not the measured distance.
        angle = 70.0f;
        f32 start = 5.0f * mp->scale.x;
        reach = params->reach[2];
        if (mp->flags & MARIO_FLAG_BG_MODE)
        {
            start = 0.4f * start;
            reach = 0.4f * reach;
        }
        vertical = cosf(PI * angle / 180.0f);
        PSVECScale(&forward, &step, start);
        PSVECAdd(&mp->position, &step, &origin);
        addScaled(&origin, &step, &mp->gravUnitUp, height);
        PSVECAdd(&origin, &offset, &origin);
        PSVECScale(&forward, &direction, reach * mp->scale.x);
        addScaled(&direction, &step, &mp->gravUnitUp, mp->scale.y * (vertical * reach));
        distance = PSVecMag(&direction);
        PSVECNormalize(&direction, &direction);
        rays[0].query.targetPos = origin;
        rays[0].query.targetDir = direction;
        rays[0].query.targetDistance = distance;
        checkHammerRays(rays, 1, &forward, spacing, direction.y);
        hit = rays[0].hit;
        if (hit != NULL && !(hitGetAttr(hit) & 1))
        {
            *frame = 4;
            saveHammerOrigins(mp, rays, 1);
            mp->hitObjHammerWallArray2[0] = hit;
            mp->numHitObjHammerWallArray2 = 1;
            return hit;
        }
    }

    // Pair each horizontal ray with a downward one at the same height.
    f32 start = 5.0f * mp->scale.x;
    reach = params->reach[3];
    f32 threshold = 26.0f;
    if (mp->flags & MARIO_FLAG_BG_MODE)
    {
        reach = 0.4f * reach;
        start = 0.4f * start;
        threshold = 0.4f * threshold;
    }
    PSVECScale(&forward, &step, start);
    PSVECAdd(&mp->position, &step, &origin);
    f32 baseHeight = 11.0f;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        baseHeight = 0.4f * baseHeight;
    addScaled(&origin, &step, &mp->gravUnitUp, baseHeight);
    direction = forward;
    rays[0].query.targetPos = origin;
    rays[0].query.targetDir = direction;
    rays[0].query.targetDistance = reach * mp->scale.x;
    vertical = -cosf(PI * 70.0f / 180.0f);
    PSVECScale(&forward, &slope, reach * mp->scale.x);
    addScaled(&slope, &step, &mp->gravUnitUp, mp->scale.y * (vertical * reach));
    f32 slopeDistance = PSVecMag(&slope);
    PSVECNormalize(&slope, &slope);
    sloped[0].query.targetPos = origin;
    sloped[0].query.targetDir = slope;
    sloped[0].query.targetDistance = slopeDistance;

    size = 11.0f;
    spacing = 25.0f;
    f32 margin = 12.5f;
    if (mp->flags & MARIO_FLAG_BG_MODE)
    {
        size = 0.4f * size;
        spacing = 0.4f * spacing;
        margin = 0.4f * margin;
    }
    reach *= mp->scale.x;
    PSVECScale(&mp->gravUnitUp, &step, spacing);
    count = 1;
    while (size < height + margin)
    {
        PSVECAdd(&origin, &step, &origin);
        rays[count].query.targetPos = origin;
        sloped[count].query.targetPos = origin;
        rays[count].query.targetDir = direction;
        sloped[count].query.targetDir = slope;
        rays[count].query.targetDistance = reach;
        sloped[count].query.targetDistance = slopeDistance;
        size += spacing;
        count++;
    }

    checkHammerRays(rays, count, &forward, size, direction.y);
    direction = mp->gravUnitUp;
    checkHammerRays(sloped, count, &direction, size, direction.y);
    f32 floor = PSVECDotProduct(&mp->gravUnitUp, &mp->position);
    for (i = count - 1; i >= 0; i--)
    {
        if (i != count - 1)
        {
            hit = rays[i].hit;
            if (hit != NULL && !(hitGetAttr(hit) & 1))
            {
                f32 level = PSVECDotProduct(&mp->gravUnitUp, &rays[i].query.hitPos);
                *frame = level - floor > threshold ? 5 : 6;
                saveHammerOrigins(mp, rays, count);
                mp->hitObjHammerWallArray2[0] = hit;
                // Only this horizontal hit writes the active count directly.
                mp->numHitObjHammerWallArray = count;
                return hit;
            }
        }
        if (i > 0)
        {
            hit = sloped[i].hit;
            if (hit != NULL && !(hitGetAttr(hit) & 1))
            {
                f32 level = PSVECDotProduct(&mp->gravUnitUp, &sloped[i].query.hitPos);
                if (mp->character == PLAYER_MARIO || mp->character == PLAYER_LUIGI)
                {
                    if (level - floor > threshold)
                        *frame = level - floor > 50.0f ? 4 : 5;
                    else
                        *frame = 6;
                }
                else
                    *frame = level - floor > threshold ? 5 : 6;
                saveHammerOrigins(mp, sloped, count);
                mp->hitObjHammerWallArray2[0] = hit;
                mp->numHitObjHammerWallArray2 = count;
                return hit;
            }
        }
        else
        {
            if (sloped[i].hit != NULL && !(hitGetAttr(sloped[i].hit) & 1))
                mp->hitObjLastHammeredFloor = sloped[i].hit;
            hit = NULL;
        }
    }
    saveHammerOrigins(mp, rays, count);
    mp->numHitObjHammerWallArray2 = count;
    return hit;
}

void fn_8016F49C(MarioWork * mp, const HammerParams * params, s32 index, Vec3 * out, f32 facing)
{
    if (index < 0)
        index = 0;
    if (index > 9)
        index = 9;
    f32 angle = params->angles[index];
    Vec3 pos, offset;
    f32 s, c, sa, ca, sb, cb;
    sincosf(facing, &s, &c);
    sincosf(angle, &sa, &ca);

    f32 length;
    f32 x = params->x;
    f32 y = params->y;
    f32 z = params->z;
    if (mp->flags & MARIO_FLAG_BG_MODE)
    {
        x = 0.4f * x;
        y = 0.4f * y;
        z = 0.4f * z;
    }
    PSVECScale(&mp->gravUnitRight, &offset, mp->scale.x * (x * s + z * c));
    PSVECAdd(&mp->position, &offset, &pos);
    addScaled(&pos, &offset, &mp->gravUnitUp, y * mp->scale.y);
    addScaled(&pos, &offset, &mp->gravUnitForward, mp->scale.x * (x * c + z * s));

    length = params->length1;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        length = 0.4f * length;
    addScaled(&pos, &offset, &mp->gravUnitRight, mp->scale.x * (sa * (s * length)));
    addScaled(&pos, &offset, &mp->gravUnitForward, mp->scale.x * (sa * (c * length)));
    addScaled(&pos, &offset, &mp->gravUnitUp, mp->scale.y * (length * -ca));

    // Half of the second length, at a right angle to the first.
    sincosf(90.0f + angle, &sb, &cb);
    length = params->length2;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        length = 0.4f * length;
    addScaled(&pos, &offset, &mp->gravUnitRight, mp->scale.x * (sb * (0.5f * (s * length))));
    addScaled(&pos, &offset, &mp->gravUnitForward, mp->scale.x * (sb * (0.5f * (c * length))));
    addScaled(&pos, &offset, &mp->gravUnitUp, mp->scale.y * ((0.5f * length) * -cb));

    out->x = pos.x;
    out->y = pos.y;
    out->z = pos.z;
}

static HammerParams marioHammer = {
    {-54, -54, -54, -21, 3, 37, 83, 111, 111, 111}, 2, 23, 0, 29, 25, 15, 12
};
static HammerParams peachHammer = {
    {-86, -60, -31, -3, 20, 49, 76, 110, 110, 110}, -3, 27, 0, 35, 25, 15, 12
};
static HammerParams bowserHammer = {
    {-48, -28, -10, -9, 33, 58, 85, 111, 111, 111}, 3, 31, 0, 50, 25, 15, 12
};
static HammerParams luigiHammer = {
    {-93, -71, -54, -21, 3, 37, 83, 111, 111, 111}, 2, 23, 0, 29, 25, 15, 12
};

void fn_8016F7B0()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_HAMMER)
        return;

    const HammerParams * params;
    switch (mp->character)
    {
        case PLAYER_MARIO:
            params = &marioHammer;
            break;
        case PLAYER_PEACH:
            params = &peachHammer;
            break;
        case PLAYER_BOWSER:
            params = &bowserHammer;
            break;
        case PLAYER_LUIGI:
            params = &luigiHammer;
            break;
        default:
            SPM_ASSERT_NM_(1295, 0)
            break;
    }

    f32 cameraAngle = camGetPtr(mp->camId)->targetAngle;
    f32 facing = reviseAngle(mp->dispDirectionCurrent - 90.0f + cameraAngle);
    s32 frame = mp->poseTime;
    if (frame > 10)
        frame = 9;
    fn_8016F49C(mp, params, frame, &mp->hammerCenter, facing);

    f32 width = params->width;
    f32 height = params->height;
    if (mp->flags & MARIO_FLAG_BG_MODE)
    {
        width = 0.4f * width;
        height = 0.4f * height;
    }
    mp->hammerExtent.x = 0.5f * width * mp->scale.x;
    mp->hammerExtent.y = 0.5f * height * mp->scale.y;
    mp->hammerExtent.z = mp->hammerExtent.x;
}

// Check the hammer bounds against an object standing at origin.
BOOL fn_8016F8E8(Vec3 * origin, Vec3 * center, Vec3 * extent, f32 * distance, BOOL project,
                 f32 width, f32 height)
{
    MarioWork * mp = marioGetPtr();
    f32 dx = center->x - origin->x;
    f32 dy = center->y - origin->y;
    f32 dz = center->z - origin->z;
    if (project)
    {
        f32 sine, cosine;
        sincosf(reviseAngle(90.0f + mp->unknown_0x170), &sine, &cosine);
        f32 projected = dx * sine + dz * cosine;
        *distance = sqrtf(projected * projected + dy * dy);
        f32 xLimit = 0.5f * width + extent->x;
        f32 yLimit;
        if (center->y < origin->y)
            yLimit = extent->y;
        else
            yLimit = extent->y + height;
        if (fabsf(projected) < xLimit && fabsf(dy) < yLimit)
            return true;
    }
    else
    {
        *distance = sqrtf(dx * dx + dy * dy + dz * dz);
        // US0 uses the z extent for x and the x extent for z.
        f32 xLimit = 0.5f * width + extent->z;
        f32 yLimit;
        if (center->y < origin->y)
            yLimit = extent->y;
        else
            yLimit = extent->y + height;
        f32 zLimit = 0.5f * width + extent->x;
        if (fabsf(dx) < xLimit && fabsf(dy) < yLimit && fabsf(dz) < zLimit)
            return true;
    }
    return false;
}

BOOL fn_8016FABC(MarioWork * mp, Vec3 * origin, BOOL project, f32 width, f32 height)
{
    f32 distance;
    if (mp->motionId != MOT_HAMMER)
        return false;
    return fn_8016F8E8(origin, &mp->hammerCenter, &mp->hammerExtent, &distance, project, width,
                       height);
}

}
