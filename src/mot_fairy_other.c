#include <common.h>
#include <msl/math.h>
#include <spm/fairy.h>
#include <spm/item_data_ids.h>
#include <spm/mario_motion.h>
#include <spm/mobjdrv.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/mot_fairy_mario.h>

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

void fn_8023AAE8(s32 player, s32 value);
HitObj * fn_80135730(Vec3 * pos, f32 speed);
s32 fn_8012A79C(s32 id);
void fn_8015FDA8(f32 y);
s32 fn_8016CD1C();
void fn_8016D70C(MarioWork * mp);
s32 fn_8016D7E4();
s32 fn_8016D860();
void fn_8016D8A4();
s32 fn_8016D8D8();
BOOL fn_8016E028(HitCheckQuery * query, HitObj * hit);
s32 fn_8016FB08();
bool fn_8016FBD4();
s32 fn_80170F68(bool checkOnly);
void fn_801710D0(MarioWork * mp);
s32 fn_801711F0();

// NOT_DECOMPILED fn_8016CCC4
// NOT_DECOMPILED fn_8016CD00

s32 fn_8016CD1C()
{
    MarioWork * mp = marioGetPtr();
    u16 motion = mp->motionId;
    if (motion != MOT_STAY && motion != MOT_WALK && motion != MOT_DASH &&
        motion != MOT_SWIM && motion != MOT_SPACE_SWIM)
        return false;
    marioChgMot(MOT_PICCOLO);
    return true;
}

// NOT_DECOMPILED fn_8016CD7C

void fn_8016D70C(MarioWork * mp)
{
    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_PIKKYORO_A);
    mp->flags &= ~0x100;
    mp->trigFlags &= ~0x900000;
    if (fairy != NULL)
    {
        fairy->flag0 &= ~0x10;
        fairyEnterRunMode(fairy, 2);
    }
    if ((u32) mp->motTempS[2] != 0xffffffff)
    {
        spsndSFXOff(mp->motTempS[2]);
        mp->motTempS[2] = -1;
    }
    fn_8023AAE8(0, 250);
    fn_8023AAE8(1, 250);
    if ((mp->trigFlags & 0x200000) && mp->motionId != MOT_FAIRY_CHANGE)
    {
        mp->trigFlags &= ~0x200000;
        marioChgMotSub(MOT_FAIRY_CHANGE, 0);
        mp->flags |= 0x10000000;
    }
}

s32 fn_8016D7E4()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_PICCOLO)
        return 0;
    if (mp->subMotionId < 10)
        return 1;
    if (mp->subMotionId < 20)
        return 2;
    if (mp->subMotionId < 30)
        return 3;
    return mp->motTempS[4] ? 5 : 4;
}

s32 fn_8016D860()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_PICCOLO)
        return false;
    return mp->subMotionId == 11;
}

void fn_8016D8A4()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == MOT_PICCOLO)
        mp->motTempS[3] = 1;
}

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

// NOT_DECOMPILED mot_hammer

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

// NOT_DECOMPILED fn_8016E110

static inline void addScaled(Vec3 * pos, Vec3 * offset, Vec3 * axis, f32 scale)
{
    PSVECScale(axis, offset, scale);
    PSVECAdd(pos, offset, pos);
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

// NOT_DECOMPILED fn_8016F7B0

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


s32 fn_8016FB08()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_STAY && mp->motionId != MOT_WALK && mp->motionId != MOT_DASH &&
        mp->motionId != MOT_JUMP && mp->motionId != MOT_FALL && mp->motionId != MOT_SWIM &&
        mp->motionId != MOT_SPACE_SWIM)
        return false;
    if (mp->flags & 0x100000)
        return false;
    if (mp->motionId == MOT_JUMP || mp->motionId == MOT_FALL || (mp->motionId <= MOT_DASH && (mp->flags & 0x30000)))
    {
        if (!(mp->flags & 0x80000))
            return false;
        if (mp->airTimer < 10.0f)
            return false;
    }
    marioChgMot(MOT_THUDLEY_AIR);
    return true;
}

bool fn_8016FBD4()
{
    return marioGetPtr()->motionId == MOT_THUDLEY_LAND;
}

// NOT_DECOMPILED fn_8016FC04

s32 fn_80170F68(bool checkOnly)
{
    MarioWork * mp = marioGetPtr();
    Vec3 pos;
    HitObj * hit = fn_80135730(&pos, 1.0f);
    if (hit != NULL)
    {
        mp->hitObjRide = hit;
        mp->hitObjJumpFrom = NULL;
        if (checkOnly)
            return 2;
        mp->position.x = pos.x;
        mp->position.y = pos.y;
        mp->position.z = pos.z;
        mp->motTempF[0] = 0.0f;
        mp->pivotPoint = (Vec3) {0.0f, 0.0f, 0.0f};
        mp->unknown_0x98 = (Vec3) {0.0f, 0.0f, 0.0f};
        mp->airTimer = 0.0f;
        mp->jumpPeakAirTime = 0.0f;
        mp->dispFlags &= ~4;
        mp->flags &= ~0x80;

        u32 attr = hitGetAttr(hit);
        bool respawn = false;
        if ((attr & 4) && fn_8012A79C(0) == 2)
            respawn = true;
        if ((attr & 2) && fn_8012A79C(1) == 2)
            respawn = true;
        if (respawn)
        {
            fn_8015FDA8(mp->position.y);
            marioChgMot(MOT_HAZARD_RESPAWN);
            return 1;
        }
        return 2;
    }
    return 0;
}

void fn_801710D0(MarioWork * mp)
{
    FairyEntry * fairy = fairyItemIdToPtr(ITEM_ID_FAIRY_HIPATTACK);
    marioOfsRotReset();
    mp->airTimer = 0.0f;
    mp->jumpPeakAirTime = 0.0f;
    mp->flags &= ~0xf0000;
    mp->miscFlags &= ~1;
    marioClearJumpPara(&mp->jumpFallPara);
    mp->flags &= ~0x80;
    MarioWork * player = marioGetPtr();
    if ((u32) player->sfxIds[2] != 0xffffffff)
    {
        spsndSFXOff(player->sfxIds[2]);
        player->sfxIds[2] = -1;
    }
    if ((u32) player->sfxIds[3] != 0xffffffff)
    {
        spsndSFXOff(player->sfxIds[3]);
        player->sfxIds[3] = -1;
    }
    fairy->flag0 &= ~0x10;
    fairy->unknown_0x8c = (Vec3) {0.0f, 0.0f, 0.0f};
    fairy->unknown_0x98 = (Vec3) {0.0f, 0.0f, 0.0f};
    fairyEnterRunMode(fairy, 2);
}

s32 fn_801711F0()
{
    MarioWork * mp = marioGetPtr();
    if (mp->motionId != MOT_THUDLEY_AIR)
        return false;
    return mp->subMotionId < 10;
}

}
