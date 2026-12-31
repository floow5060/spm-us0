/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <wii/mtx.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/system.h>
#include <spm/mapdrv.h>
#include <spm/spmario_snd.h>
#include <spm/eff/eff_spm_hit.h>
#include <spm/offscreendrv.h>
#include <wii/gx/GXFrameBuf.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ Vec3 scale;
/* 0x18 */ f32 angleY;
/* 0x1C */ f32 angleZ;
/* 0x20 */ s32 animId;
/* 0x24 */ u8 variant;
/* 0x25 */ u8 unknown_0x25_0 : 1;
/* 0x25 */ u8 hitFlag : 1;
/* 0x26 */ s16 duration; // in frames
/* 0x28 */ s16 frame;
/* 0x2A */ s16 limit;
/* 0x2C */ s16 count;
/* 0x2E */ s16 timer;
/* 0x30 */ s16 interval;
/* 0x32 */ s16 scissorId; // -1 for none
/* 0x34 */ EffTargetUnion target;
} ItemBlizzardWork;
SIZE_ASSERT(ItemBlizzardWork, 0x50)
OFFSET_ASSERT(ItemBlizzardWork, duration, 0x26)
OFFSET_ASSERT(ItemBlizzardWork, target, 0x34)

s32 fn_800632E4();
void fn_800A1D8C(s32 cameraId, void * param);
void fn_800A1EC4(s32 cameraId, void * param);
void fn_800A1FCC(s32 cameraId, void * param);
s32 fn_800631F0(EffTargetUnion * target);
EffEntry * fn_800A9AB8(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_8005AF70(s32 scissorId);
void fn_8005FA50(s32 value);

EffEntry * fn_800615CC(s32 type);

typedef struct
{
/* 0x00 */ f32 offsetX; // relative to the effect, like offsetY
/* 0x04 */ f32 offsetY;
/* 0x08 */ f32 speedX;
/* 0x0C */ f32 speedY;
/* 0x10 */ s32 frame; // nonpositive during the initial delay
} ItemBlizzardSub1Particle;
SIZE_ASSERT(ItemBlizzardSub1Particle, 0x14)

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale;
/* 0x14 */ s32 animIdB;
/* 0x18 */ s32 durationB; // in frames
/* 0x1C */ ItemBlizzardSub1Particle particlesB[3];
/* 0x58 */ s32 animIdC;
/* 0x5C */ s32 durationC; // in frames
/* 0x60 */ ItemBlizzardSub1Particle particlesC[3];
/* 0x9C */ s32 animIdD;
/* 0xA0 */ s32 durationD; // in frames
/* 0xA4 */ ItemBlizzardSub1Particle particlesD[2];
/* 0xCC */ s32 scissorId; // -1 for none
} ItemBlizzardSub1Work;
SIZE_ASSERT(ItemBlizzardSub1Work, 0xd0)
OFFSET_ASSERT(ItemBlizzardSub1Work, animIdC, 0x58)
OFFSET_ASSERT(ItemBlizzardSub1Work, animIdD, 0x9c)

EffEntry * fn_800A211C(f32 x, f32 y, f32 z, f32 scale, s32 type, s32 scissorId);
void fn_800A2360(EffEntry * entry);
void fn_800A2680(s32 cameraId, void * param);

s32 fn_8006308C(const EffTargetUnion * target);

typedef struct
{
/* 0x00 */ f32 offsetX; // relative to the effect, like offsetY
/* 0x04 */ f32 offsetY;
/* 0x08 */ f32 speedX;
/* 0x0C */ f32 speedY;
/* 0x10 */ Vec3 scale;
/* 0x1C */ Vec3 rotation; // in degrees
/* 0x28 */ Vec3 rotationSpeed;
} ItemBlizzardSub2Part;
SIZE_ASSERT(ItemBlizzardSub2Part, 0x34)

typedef struct
{
/* 0x00 */ s32 unknown_0x0; // not set
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scaleX;
/* 0x14 */ f32 scaleY;
/* 0x18 */ f32 angleZ; // of the target, in degrees
/* 0x1C */ EffTargetUnion target;
/* 0x38 */ s32 animId;
/* 0x3C */ s32 duration;
/* 0x40 */ s32 frame;
/* 0x44 */ ItemBlizzardSub2Part parts[4];
} ItemBlizzardSub2Work;
SIZE_ASSERT(ItemBlizzardSub2Work, 0x114)
OFFSET_ASSERT(ItemBlizzardSub2Work, animId, 0x38)
OFFSET_ASSERT(ItemBlizzardSub2Work, parts, 0x44)

EffEntry * fn_800A28EC(EffTargetUnion * target);
void fn_800A2B40(EffEntry * entry);
void fn_800A2CCC(s32 cameraId, void * param);

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale;
/* 0x14 */ s32 animId;
/* 0x18 */ s32 duration; // in frames
/* 0x1C */ f32 offsetX; // relative to position, like offsetY
/* 0x20 */ f32 offsetY;
/* 0x24 */ f32 speedY;
/* 0x28 */ s32 frame;
} ItemBlizzardSub3Work;
SIZE_ASSERT(ItemBlizzardSub3Work, 0x2c)

EffEntry * fn_800A2EFC(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800A302C(EffEntry * entry);
void fn_800A30E8(s32 cameraId, void * param);

EffEntry * fn_800A14F4(f32 x, f32 y, f32 z, f32 scale, s32 variant, s32 limit, s32 interval,
                       s32 hitFlag);
void fn_800A1678(EffEntry * entry);
void fn_800A1684(EffEntry * entry, s32 evtId, const char * name);
void fn_800A16F8(EffEntry * entry, s32 scissorId);
void fn_800A1704(EffEntry * entry);

EffEntry * fn_800A14F4(f32 x, f32 y, f32 z, f32 scale, s32 variant, s32 limit, s32 interval,
                       s32 hitFlag)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "item_blizzard";
    ItemBlizzardWork * work =
        (ItemBlizzardWork *) __memAlloc(HEAP_EFFECT, sizeof(ItemBlizzardWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A1704;
    entry->flags |= 2;
    work->unknown_0x25_0 = 0;
    work->variant = (u8) variant;
    if (variant == 0)
        work->animId = fn_8005FB4C("item_blizzard", "A");
    else
        work->animId = fn_8005FB4C("item_blizzard", "E");
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angleY = 0.0f;
    work->angleZ = 0.0f;
    work->scale.x = work->scale.y = work->scale.z = scale;
    work->duration = (s16) fn_8005FD6C((u32) work->animId);
    work->limit = (s16) limit;
    work->timer = (s16) interval;
    work->interval = (s16) interval;
    work->count = 0;
    work->frame = 0;
    work->scissorId = -1;
    work->hitFlag = (u8) hitFlag;
    fn_80063080(&work->target);
    if (variant != 3)
        fn_800A1678(entry);
    return entry;
}

void fn_800A1678(EffEntry * entry)
{
    fn_80063094(&((ItemBlizzardWork *) entry->userWork)->target);
}

// Also moves the effect to the target at once.
void fn_800A1684(EffEntry * entry, s32 evtId, const char * name)
{
    ItemBlizzardWork * work = (ItemBlizzardWork *) entry->userWork;
    fn_800630A0(&work->target, evtId, name);
    f32 scaleX, scaleY, angleY, angleZ;
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &angleZ, 0.0f, 0.5f);
}

void fn_800A16F8(EffEntry * entry, s32 scissorId)
{
    ((ItemBlizzardWork *) entry->userWork)->scissorId = (s16) scissorId;
}

void fn_800A1704(EffEntry * entry)
{
    ItemBlizzardWork * work = (ItemBlizzardWork *) entry->userWork;
    Vec3 pos;
    switch (work->variant)
    {
        case 0:
        {
            if (entry->flags & EFF_FLAG_SOFT_DELETED)
            {
                entry->flags &= ~EFF_FLAG_SOFT_DELETED;
                effDelete(entry);
                return;
            }
            if (work->frame > work->duration)
            {
                effDelete(entry);
                return;
            }
            f32 scaleX, scaleY, angleY;
            fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z,
                        NULL, &scaleX, &scaleY, NULL, &angleY, &work->angleZ, 0.0f, 0.5f);
            pos = (Vec3) {work->position.x, work->position.y, work->position.z};
            if (work->frame == 0)
                spsndSFXOn_3D("SFX_I_ICE1_1", &pos);
            work->frame++;
            dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A1D8C, entry);
            break;
        }
        case 1:
        {
            if (entry->flags & EFF_FLAG_SOFT_DELETED)
            {
                entry->flags &= ~EFF_FLAG_SOFT_DELETED;
                effDelete(entry);
                return;
            }
            if (work->count >= work->limit)
            {
                effDelete(entry);
                return;
            }
            if (++work->timer >= work->interval)
            {
                work->timer = 0;
                work->count++;
                f32 x, y, z, scaleX, scaleY, angleY, angleZ;
                if (fn_80061DA0(&work->target, 1, &x, &y, &z, NULL, &scaleX, &scaleY, NULL,
                                &angleY, &angleZ, frand(1.0f) - 0.5f, frand(1.0f)))
                {
                    fn_800A211C(x, y, z, work->scale.x, 0, work->scissorId);
                    effSpmHitEntry(x, y, z, 3, work->hitFlag);
                    pos = (Vec3) {x, y, z};
                    spsndSFXOn_3D("SFX_I_ICE1_2", &pos);
                }
                else
                    effDelete(entry);
            }
            break;
        }
        case 2:
        {
            if (entry->flags & EFF_FLAG_SOFT_DELETED)
            {
                fn_800A28EC(&work->target);
                entry->flags &= ~EFF_FLAG_SOFT_DELETED;
                effDelete(entry);
                return;
            }
            // This variant requires a live target to supply scaleZ. NPCs own
            // this effect through stunEffect and delete it in npcDelete.
            f32 scaleZ;
            fn_80061DA0(&work->target, 0, &work->position.x, &work->position.y, &work->position.z,
                        NULL, &work->scale.x, &work->scale.y, &scaleZ, &work->angleY, &work->angleZ,
                        0.0f, 0.0f);
            if (scaleZ == 0.0f)
                work->scale.z = 1.0f;
            else
                work->scale.z = scaleZ;
            pos = (Vec3) {work->position.x, work->position.y, work->position.z};
            work->frame++;
            if (work->unknown_0x25_0)
            {
                if (work->frame > 1800)
                {
                    effDelete(entry);
                    return;
                }
            }
            else if (work->frame > work->duration)
                work->frame = work->duration;
            dispEntry(fn_800631F0(&work->target), 13, dispCalcZ(&pos), fn_800A1EC4, entry);
            if (fn_800632E4() >= 0)
                dispEntry(CAM_ID_1, 13, dispCalcZ(&pos), fn_800A1FCC, entry);
            break;
        }
        case 3:
        {
            if (entry->flags & EFF_FLAG_SOFT_DELETED)
            {
                entry->flags &= ~EFF_FLAG_SOFT_DELETED;
                effDelete(entry);
                return;
            }
            if (work->count >= work->limit)
            {
                effDelete(entry);
                return;
            }
            if (++work->timer >= work->interval)
            {
                work->timer = 0;
                work->count++;
                f32 scaleX, scaleY, angleY, angleZ;
                f32 dx = frand(1.0f) - 0.5f;
                f32 dy = frand(1.0f);
                fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y,
                            &work->position.z, NULL, &scaleX, &scaleY, NULL, &angleY, &angleZ,
                            dx, dy);
                fn_800A211C(work->position.x, work->position.y, work->position.z,
                            work->scale.x, 1, work->scissorId);
            }
            break;
        }
        case 4:
        {
            if (entry->flags & EFF_FLAG_SOFT_DELETED)
            {
                entry->flags &= ~EFF_FLAG_SOFT_DELETED;
                effDelete(entry);
                return;
            }
            if (++work->timer >= work->interval)
            {
                work->timer = 0;
                work->interval = (s16) (irand(90) + 30);
                work->count++;
                f32 scaleX, scaleY, angleY, angleZ;
                fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y,
                            &work->position.z, NULL, &scaleX, &scaleY, NULL, &angleY, &angleZ,
                            frand(1.0f) - 0.5f, frand(1.0f));
                fn_800A2EFC(0, work->position.x, work->position.y, work->position.z,
                            work->scale.x);
            }
            break;
        }
        case 5:
        {
            if (entry->flags & EFF_FLAG_SOFT_DELETED)
            {
                entry->flags &= ~EFF_FLAG_SOFT_DELETED;
                effDelete(entry);
                return;
            }
            if (work->count >= work->limit)
            {
                effDelete(entry);
                return;
            }
            if (++work->timer >= work->interval)
            {
                work->timer = 0;
                work->count++;
                f32 scaleX, scaleY, angleY, angleZ;
                fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y,
                            &work->position.z, NULL, &scaleX, &scaleY, NULL, &angleY, &angleZ,
                            frand(1.0f) - 0.5f, frand(1.0f));
                fn_800A9AB8(0, work->position.x, work->position.y, work->position.z,
                            1.0f);
            }
            break;
        }
    }
}

void fn_800A1D8C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ItemBlizzardWork * work = (ItemBlizzardWork *) entry->userWork;
    Mtx34 mtx, temp, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    // Only variant 0 turns towards the camera
    if (work->variant == 0)
        PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(temp, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(mtx, temp, mtx);
    PSMTXScale(temp, work->scale.x, work->scale.y, work->scale.x);
    PSMTXConcat(mtx, temp, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), temp, 'z');
    PSMTXConcat(mtx, temp, mtx);
    if (work->variant != 2)
        fn_8005FA50(0);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    fn_8005FA50(-1);
}

void fn_800A1EC4(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    ItemBlizzardWork * work = (ItemBlizzardWork *) entry->userWork;
    GXColor color;
    mapGetBlend(&color);
    // Hidden together with the map, except on Mario
    if (fn_8006308C(&work->target) == TARGET_MARIO || color.a != 0)
    {
        Mtx34 mtx, temp;
        PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
        PSMTXRotRad(DEG_TO_RAD(work->angleZ), temp, 'z');
        PSMTXConcat(mtx, temp, mtx);
        PSMTXRotRad(DEG_TO_RAD(work->angleY), temp, 'y');
        PSMTXConcat(mtx, temp, mtx);
        PSMTXScale(temp, work->scale.x, work->scale.y, work->scale.z);
        PSMTXConcat(mtx, temp, mtx);
        fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    }
}

// Draws the effect and reports the screen area that it covers.
void fn_800A1FCC(s32 cameraId, void * param)
{
    if (fn_800632E4() != -1)
    {
        u16 left, top, right, bottom;
        sysWaitDrawSync();
        GXClearBoundingBox();
        fn_800A1EC4(cameraId, param);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &top, &right, &bottom);
        offscreenAddBoundingBox(fn_800632E4(), left, top, right, bottom);
    }
}

// Returns NULL if there are already too many effects of this kind.
EffEntry * fn_800A211C(f32 x, f32 y, f32 z, f32 scale, s32 type, s32 scissorId)
{
    s32 i;
    EffEntry * entry = fn_800615CC(1);
    if (entry == NULL)
        return NULL;
    entry->effName = "item_blizzardSub1";
    ItemBlizzardSub1Work * work =
        (ItemBlizzardSub1Work *) __memAlloc(HEAP_EFFECT, sizeof(ItemBlizzardSub1Work));
    entry->userWork = work;
    entry->mainFunc = fn_800A2360;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->animIdB = fn_8005FB4C("item_blizzard", "B");
    work->durationB = (s32) fn_8005FD6C((u32) work->animIdB);
    work->animIdC = fn_8005FB4C("item_blizzard", "C");
    work->durationC = (s32) fn_8005FD6C((u32) work->animIdC);
    work->animIdD = fn_8005FB4C("item_blizzard", "D");
    work->durationD = (s32) fn_8005FD6C((u32) work->animIdD);
    // The particles start one after another
    for (i = 0; i < 3; i++)
    {
        work->particlesB[i].frame = -i * 5;
        work->particlesB[i].offsetX = 0.0f;
        work->particlesB[i].offsetY = 0.0f;
        work->particlesB[i].speedX = frand(3.0f) - 1.5f;
        work->particlesB[i].speedY = frand(3.0f) - 1.5f;
    }
    for (i = 0; i < 3; i++)
    {
        work->particlesC[i].frame = -i * 5;
        work->particlesC[i].offsetX = 0.0f;
        work->particlesC[i].offsetY = 0.0f;
        work->particlesC[i].speedX = frand(3.0f) - 1.5f;
        work->particlesC[i].speedY = frand(3.0f) - 1.5f;
    }
    for (i = 0; i < 2; i++)
    {
        work->particlesD[i].frame = -i * 10;
        work->particlesD[i].offsetX = 0.0f;
        work->particlesD[i].offsetY = 0.0f;
        work->particlesD[i].speedX = frand(3.0f) - 1.5f;
        work->particlesD[i].speedY = frand(3.0f) - 1.5f;
    }
    work->scissorId = scissorId;
    return entry;
}

void fn_800A2360(EffEntry * entry)
{
    s32 i;
    ItemBlizzardSub1Work * work = (ItemBlizzardSub1Work *) entry->userWork;
    s32 activeCount = 0;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    for (i = 0; i < 3; i++)
    {
        if (work->particlesB[i].frame <= work->durationB)
        {
            work->particlesB[i].frame++;
            if (work->particlesB[i].frame > 0)
            {
                work->particlesB[i].offsetX += work->particlesB[i].speedX;
                work->particlesB[i].offsetY += work->particlesB[i].speedY;
                work->particlesB[i].speedY -= 0.05f;
                activeCount++;
            }
        }
    }
    for (i = 0; i < 3; i++)
    {
        if (work->particlesC[i].frame <= work->durationC)
        {
            work->particlesC[i].frame++;
            if (work->particlesC[i].frame > 0)
            {
                work->particlesC[i].offsetX += work->particlesC[i].speedX;
                work->particlesC[i].offsetY += work->particlesC[i].speedY;
                work->particlesC[i].speedY -= 0.05f;
                activeCount++;
            }
        }
    }
    for (i = 0; i < 2; i++)
    {
        if (work->particlesD[i].frame <= work->durationD)
        {
            work->particlesD[i].frame++;
            if (work->particlesD[i].frame > 0)
            {
                work->particlesD[i].offsetX += work->particlesD[i].speedX;
                work->particlesD[i].offsetY += work->particlesD[i].speedY;
                work->particlesD[i].speedY -= 0.05f;
                activeCount++;
            }
        }
    }
    if (activeCount == 0)
    {
        effDelete(entry);
        return;
    }
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    if (work->scissorId >= 0)
        fn_8005AF70(work->scissorId);
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A2680, entry);
}

void fn_800A2680(s32 cameraId, void * param)
{
    s32 i;
    EffEntry * entry = (EffEntry *) param;
    ItemBlizzardSub1Work * work = (ItemBlizzardSub1Work *) entry->userWork;
    Mtx34 base, temp, mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(base, rotation, base);
    PSMTXTrans(temp, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(base, temp, base);
    PSMTXScale(temp, work->scale, work->scale, 1.0f);
    PSMTXConcat(base, temp, base);
    if (work->type == 0)
        fn_8005FA50(0);
    for (i = 0; i < 3; i++)
    {
        if (work->particlesB[i].frame > 0)
        {
            PSMTXTrans(temp, work->particlesB[i].offsetX, work->particlesB[i].offsetY, 0.0f);
            PSMTXConcat(base, temp, mtx);
            fn_8005F714(work->animIdB, mtx, (f32) (work->particlesB[i].frame - 1));
        }
    }
    for (i = 0; i < 3; i++)
    {
        if (work->particlesC[i].frame > 0)
        {
            PSMTXTrans(temp, work->particlesC[i].offsetX, work->particlesC[i].offsetY, 0.0f);
            PSMTXConcat(base, temp, mtx);
            fn_8005F714(work->animIdC, mtx, (f32) (work->particlesC[i].frame - 1));
        }
    }
    for (i = 0; i < 2; i++)
    {
        if (work->particlesD[i].frame > 0)
        {
            PSMTXTrans(temp, work->particlesD[i].offsetX, work->particlesD[i].offsetY, 0.0f);
            PSMTXConcat(base, temp, mtx);
            fn_8005F714(work->animIdD, mtx, (f32) (work->particlesD[i].frame - 1));
        }
    }
    fn_8005FA50(-1);
}

// Four turning pieces fly away from the target. Returns NULL if there are already too many effects.
EffEntry * fn_800A28EC(EffTargetUnion * target)
{
    s32 i;
    EffEntry * entry = fn_800615CC(1);
    if (entry == NULL)
        return NULL;
    entry->effName = "item_blizzardSub2";
    ItemBlizzardSub2Work * work =
        (ItemBlizzardSub2Work *) __memAlloc(HEAP_EFFECT, sizeof(ItemBlizzardSub2Work));
    entry->userWork = work;
    entry->mainFunc = fn_800A2B40;
    entry->flags |= 2;
    work->target = *target;
    work->animId = fn_8005FB4C("item_blizzard", "F");
    work->duration = 200;
    work->frame = 0;
    for (i = 0; i < 4; i++)
    {
        work->parts[i].scale.x = 1.0f;
        work->parts[i].scale.y = 1.0f;
        work->parts[i].scale.z = 1.0f;
        work->parts[i].rotation.x = frand(360.0f);
        work->parts[i].rotation.y = frand(360.0f);
        work->parts[i].rotation.z = frand(360.0f);
        work->parts[i].rotationSpeed.x = frand(8.0f) - 4.0f;
        work->parts[i].rotationSpeed.y = frand(8.0f) - 4.0f;
        work->parts[i].rotationSpeed.z = frand(8.0f) - 4.0f;
        work->parts[i].speedX = 15.0f * (frand(0.5f) - 0.25f);
        work->parts[i].speedY = 15.0f * (0.2f + frand(0.25f));
        work->parts[i].offsetX = 4.0f * work->parts[i].speedX;
        // The original also uses speedX here, not speedY
        work->parts[i].offsetY = 4.0f * work->parts[i].speedX;
    }
    f32 angleY;
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z, NULL,
                &work->scaleX, &work->scaleY, NULL, &angleY, &work->angleZ, 0.0f, 0.5f);
    return entry;
}

void fn_800A2B40(EffEntry * entry)
{
    s32 i;
    ItemBlizzardSub2Work * work = (ItemBlizzardSub2Work *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    work->frame++;
    for (i = 0; i < 4; i++)
    {
        work->parts[i].offsetX += work->parts[i].speedX;
        work->parts[i].offsetY += work->parts[i].speedY;
        work->parts[i].speedY -= 0.15f;
        work->parts[i].rotation.x += work->parts[i].rotationSpeed.x;
        work->parts[i].rotation.y += work->parts[i].rotationSpeed.y;
        work->parts[i].rotation.z += work->parts[i].rotationSpeed.z;
    }
    if (work->frame > work->duration)
    {
        effDelete(entry);
        return;
    }
    // The original counts twice per update, so the effect lasts about 100 frames
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A2CCC, entry);
}

void fn_800A2CCC(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ItemBlizzardSub2Work * work = (ItemBlizzardSub2Work *) entry->userWork;
    GXColor color;
    mapGetBlend(&color);
    // Hidden together with the map, except on Mario
    if (fn_8006308C(&work->target) != TARGET_MARIO && color.a == 0)
        return;
    Mtx34 base, temp, mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(base, rotation, base);
    PSMTXScale(temp, work->scaleX, work->scaleY, work->scaleX);
    PSMTXConcat(base, temp, base);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), temp, 'z');
    PSMTXConcat(base, temp, base);
    fn_8005FA50(0);
    for (s32 i = 0; i < 4; i++)
    {
        PSMTXTrans(temp, work->parts[i].offsetX, work->parts[i].offsetY, 0.0f);
        PSMTXConcat(base, temp, mtx);
        PSMTXScale(temp, work->parts[i].scale.x, work->parts[i].scale.y, work->parts[i].scale.z);
        PSMTXConcat(mtx, temp, mtx);
        PSMTXRotRad(DEG_TO_RAD(work->parts[i].rotation.x), temp, 'x');
        PSMTXConcat(mtx, temp, mtx);
        PSMTXRotRad(DEG_TO_RAD(work->parts[i].rotation.y), temp, 'y');
        PSMTXConcat(mtx, temp, mtx);
        PSMTXRotRad(DEG_TO_RAD(work->parts[i].rotation.z), temp, 'z');
        PSMTXConcat(mtx, temp, mtx);
        fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    }
    fn_8005FA50(-1);
}

// A single animation that sinks at a constant speed.
EffEntry * fn_800A2EFC(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "item_blizzardSub3";
    ItemBlizzardSub3Work * work =
        (ItemBlizzardSub3Work *) __memAlloc(HEAP_EFFECT, sizeof(ItemBlizzardSub3Work));
    entry->userWork = work;
    entry->mainFunc = fn_800A302C;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->animId = fn_8005FB4C("item_blizzard", "C");
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0;
    work->offsetX = 0.0f;
    work->offsetY = 0.0f;
    work->speedY = -frand(0.5f) - 1.0f;
    return entry;
}

void fn_800A302C(EffEntry * entry)
{
    ItemBlizzardSub3Work * work = (ItemBlizzardSub3Work *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->frame > work->duration)
    {
        effDelete(entry);
        return;
    }
    work->frame++;
    work->offsetY += work->speedY;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A30E8, entry);
}

void fn_800A30E8(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ItemBlizzardSub3Work * work = (ItemBlizzardSub3Work *) entry->userWork;
    Mtx34 base, temp, mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(base, work->position.x + work->offsetX, work->position.y + work->offsetY,
               work->position.z);
    PSMTXConcat(base, rotation, base);
    PSMTXTrans(temp, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(base, temp, base);
    PSMTXScale(temp, work->scale, work->scale, 1.0f);
    PSMTXConcat(base, temp, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
