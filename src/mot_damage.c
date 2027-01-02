#include <common.h>
#include <spm/system.h>
#include <spm/bgdrv.h>
#include <spm/mapdrv.h>
#include <spm/mobjdrv.h>
#include <spm/npcdrv.h>
#include <spm/item_data_ids.h>
#include <spm/mario_pouch.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_sbr.h>
#include <spm/mario_motion.h>
#include <spm/offscreendrv.h>
#include <spm/hitdrv.h>
#include <spm/framedrv.h>
#include <msl/math.h>

extern "C" {

void fn_80058728(f32 value);
void fn_8015F4DC(Vec3 * pos);
BOOL fn_8015F7E4(Vec3 * origin, Vec3 * direction, Vec3 * axis, Vec3 * out, f32 distance);
void fn_80160B94(MarioWork * mp);

static const char * offscreenName = "marioReturn";
static const char * frameName = "mario2";

void fn_8006325C(const char * name);
void fn_80063284(const char * name);
void fn_80074E68(const char * name);
void fn_80074ED0(const char * name);
BOOL fn_8015F4A4(HitCheckQuery * query, HitObj * hitObj);
void fn_8015FDA8(f32 y);
void fn_80160404(const char * name, BOOL enable);
void fn_80130C84();
void fn_80161008(MarioWork * mp);
void fn_80161080(s32 mode);
void fn_8016118C(s32 mode);
void fn_80161488(MarioWork * mp);

// NOT_DECOMPILED fn_8015F378

BOOL fn_8015F4A4(HitCheckQuery * query, HitObj * hitObj)
{
    (void) query;
    return (hitGetAttr(hitObj) & 0xa0080201) == 0;
}

void fn_8015F4DC(Vec3 * pos)
{
    MarioWork * mp = marioGetPtr();
    f32 sine, cosine;
    sincosf(reviseAngle(mp->unknown_0x170 - 90.0f), &sine, &cosine);
    f32 width = marioGetHitboxWidthRaw();

    HitCheckQuery ray;
    Vec3 origin;
    origin.x = pos->x;
    origin.y = 1.0f + pos->y;
    origin.z = pos->z;
    ray.targetPos = origin;
    ray.targetDir = (Vec3) {sine, 0.0f, cosine};
    ray.targetDistance = 10000.0f;
    if (!hitCheckVecFilter(&ray, fn_8015F4A4))
    {
        ray.targetPos.x = origin.x - 0.5f * (sine * width);
        ray.targetPos.y = origin.y;
        ray.targetPos.z = origin.z - 0.5f * (cosine * width);
        ray.targetDir = (Vec3) {sine, 0.0f, cosine};
        ray.targetDistance = width;
        if (hitCheckVecFilter(&ray, fn_8015F4A4))
        {
            pos->x = ray.hitPos.x - sine * width;
            pos->z = ray.hitPos.z - cosine * width;
        }
        else
        {
            Vec3 min, max;
            hitGetMapEntryBbox(0, &min, &max);
            if (fabsf(pos->x - min.x) <= 50.0f)
                pos->x += 50.0f;
        }
    }
    else
    {
        ray.targetPos = origin;
        ray.targetDir = (Vec3) {-sine, 0.0f, -cosine};
        ray.targetDistance = 10000.0f;
        if (!hitCheckVecFilter(&ray, fn_8015F4A4))
        {
            ray.targetPos.x = origin.x + 0.5f * (sine * width);
            ray.targetPos.y = origin.y;
            ray.targetPos.z = origin.z + 0.5f * (cosine * width);
            ray.targetDir = (Vec3) {-sine, 0.0f, -cosine};
            ray.targetDistance = width;
            if (hitCheckVecFilter(&ray, fn_8015F4A4))
            {
                pos->x = ray.hitPos.x + sine * width;
                pos->z = ray.hitPos.z + cosine * width;
            }
            else
            {
                Vec3 min, max;
                hitGetMapEntryBbox(0, &min, &max);
                if (fabsf(pos->x - max.x) <= 50.0f)
                    pos->x -= 50.0f;
            }
        }
    }
}

BOOL fn_8015F7E4(Vec3 * origin, Vec3 * direction, Vec3 * axis, Vec3 * out, f32 distance)
{
    HitCheckRay rays[21];
    HitCheckRay checks[3];
    Vec3 delta;
    f32 offset = 25.0f;
    HitCheckRay * ray;
    s32 i;

    rays[0].query.targetPos = *origin;
    rays[0].query.targetDir = *direction;
    rays[0].query.targetDistance = distance;
    ray = rays + 1;
    for (i = 0; i < 10; i++, ray += 2)
    {
        PSVECScale(axis, &delta, offset);
        PSVECAdd(origin, &delta, &ray[0].query.targetPos);
        ray[0].query.targetDir = *direction;
        ray[0].query.targetDistance = distance;
        PSVECScale(axis, &delta, -offset);
        PSVECAdd(origin, &delta, &ray[1].query.targetPos);
        ray[1].query.targetDir = *direction;
        ray[1].query.targetDistance = distance;
        offset += 25.0f;
    }
    fn_80070F9C(rays, 21, fn_8015F4A4, 250.0f);

    for (i = 0, ray = rays; i < 21; i++, ray++)
    {
        if (ray->hit == NULL || (hitGetAttr(ray->hit) & 0x2004))
            continue;

        // Probe the candidate and both sides of it.
        f32 spacing = marioGetPtr()->motionId == MOT_HAZARD_RESPAWN ? 12.5f : 1.0f;
        s32 j;
        for (j = 0; j < 3; j++)
        {
            if (j == 2)
                PSVECScale(axis, &delta, spacing);
            else if (j == 1)
                PSVECScale(axis, &delta, -spacing);
            else
                PSVECScale(axis, &delta, 0.0f);
            PSVECAdd(&ray->query.targetPos, &delta, &checks[j].query.targetPos);
            checks[j].query.targetPos.y = 26.0f + origin->y;
            checks[j].query.targetDir = ray->query.targetDir;
            checks[j].query.targetDistance = distance;
        }
        fn_80070F9C(checks, 3, fn_8015F4A4, 6.0f);

        for (j = 0; j < 3; j++)
        {
            if (checks[j].hit == NULL)
            {
                if (j != 0)
                    continue;
                break;
            }
            if (hitGetAttr(checks[j].hit) & 0x2004)
                break;
        }
        if (j >= 3)
        {
            *out = checks[0].query.hitPos;
            return true;
        }
    }
    return false;
}

void fn_8015FAA0(Vec3 * pos);

void fn_8015FAA0(Vec3 * pos)
{
    MarioWork * mp = marioGetPtr();
    Vec3 axis, depth, direction, origin, start, hit, offset;
    f32 sine, cosine, distance;
    if (mp->miscFlags & 0x100)
    {
        sincosf(mp->unknown_0x170, &sine, &cosine);
        axis.x = sine;
        axis.y = 0.0f;
        axis.z = cosine;
        Vec3 down = {0.0f, -1.0f, 0.0f};
        direction = down;
        origin.x = mp->respawnPosition.x;
        origin.y = mp->respawnPosition.y + 20.0f;
        origin.z = mp->respawnPosition.z;
        distance = 100.0f;
        if (fn_8015F7E4(&origin, &direction, &axis, &hit, distance))
            *pos = hit;
        else
            *pos = mp->respawnPosition;
        fn_8015F4DC(pos);
        return;
    }

    f32 angle = mp->position.x == mp->respawnPosition.x
                    ? 90.0f
                    : angleABf(mp->position.x, 0.0f, mp->respawnPosition.x, 0.0f);
    sincosf(angle, &sine, &cosine);
    axis.x = sine;
    axis.y = 0.0f;
    axis.z = cosine;
    depth.x = 0.0f;
    depth.y = 0.0f;
    depth.z = 1.0f;
    Vec3 down = {0.0f, -1.0f, 0.0f};
    direction = down;
    origin.x = mp->respawnPosition.x;
    origin.y = mp->respawnPosition.y + 20.0f;
    origin.z = mp->respawnPosition.z;
    for (s32 pass = 0; pass < 2; pass++)
    {
        distance = pass == 0 ? 100.0f : 1000.0f;
        f32 z = 0.0f;
        for (s32 i = 0; i < 8; i++, z += 25.0f)
        {
            s32 count = i == 0 ? 1 : 2;
            for (s32 j = 0; j < count; j++)
            {
                if (j == 0)
                    PSVECScale(&depth, &offset, z);
                else
                    PSVECScale(&depth, &offset, -z);
                PSVECAdd(&origin, &offset, &start);
                if (fn_8015F7E4(&start, &direction, &axis, &hit, distance))
                {
                    *pos = hit;
                    fn_8015F4DC(pos);
                    return;
                }
            }
        }
    }
    SPM_ASSERT_(479, 0, "復帰位置検索失敗? %f %f %f", mp->respawnPosition.x,
                mp->respawnPosition.y, mp->respawnPosition.z);
}

void fn_8015FDA8(f32 y)
{
    marioGetPtr()->motTempF[0] = y;
}

// NOT_DECOMPILED fn_8015FDD8

void fn_80160404(const char * name, BOOL enable)
{
    if (enable)
    {
        marioGetPtr()->offscreenId = offscreenNameToId(name);
        func_8004f5c8(name);
        func_8008f2a4(name);
        fn_8002D78C(name);
        func_801c37e4(name);
        fn_80074E68(name);
        fn_8006325C(name);
    }
    else
    {
        marioGetPtr()->offscreenId = -1;
        func_8004f5f0(name);
        func_8008f324(name);
        fn_8002D7F8(name);
        func_801c3848(name);
        fn_80074ED0(name);
        fn_80063284(name);
    }
}

// NOT_DECOMPILED fn_801604BC

void fn_80160B94(MarioWork * mp)
{
    const char * frame = frameName;
    const char * offscreen = offscreenName;
    BOOL hasFrame = frameNameToPtr(frame) != NULL;
    if (hasFrame)
        frameDeleteEntry(frame);
    if (fn_80035100(offscreen))
    {
        if (mp->offscreenId == offscreenNameToId(offscreen))
            fn_80160404(offscreen, false);
        offscreenDelete(offscreen);
    }
    mp->dispFlags &= ~1;
    fn_80058728(1.0f);
    mp->flags &= ~0x100;
}

// NOT_DECOMPILED fn_80160C4C
void fn_80161008(MarioWork * mp)
{
    (void) mp;
}

// NOT_DECOMPILED fn_8016100C
// NOT_DECOMPILED fn_80161080
// The Life Shroom motion reads the mode from its work values.
static inline void startLifeShroom(s32 mode)
{
    MarioWork * mp = marioGetPtr();
    marioChgMot(MOT_LIFE_SHROOM);
    mp->motTempS[1] = mode;
}

void fn_8016118C(s32 mode)
{
    MarioWork * mp = marioGetPtr();
    if (pouchCheckHaveItem(ITEM_ID_USE_KINKYU_KINOKO))
    {
        pouchRemoveItem(ITEM_ID_USE_KINKYU_KINOKO);
        startLifeShroom(mode);
    }
    else
    {
        // marioTakeDamage passes 0. The two damage motions pass 1 and 2.
        switch (mode)
        {
            case 0:
                marioChgMot(MOT_DEATH);
                break;
            case 1:
            case 2:
            default:
                fn_80161080(mode);
                break;
        }
    }

    clear_hitobj_ride();
    fn_80130AA4();
    fn_80130B98();
    fn_80130C14();
    fn_80130C84();
    mp->hitObjWallFront2D = NULL;
    mp->hitObjWallBack2D = NULL;
    mp->hitObjs2[0] = NULL;
    mp->hitObjs2[1] = NULL;
    mp->hitObjs2[2] = NULL;
}
// NOT_DECOMPILED fn_8016124C

void fn_80161488(MarioWork * mp)
{
    if (!(mp->trigFlags & 1))
        mp->motTempS[0] = 0;
}

}
