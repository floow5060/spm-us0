/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <wii/mtx.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/hitdrv.h>
#include <spm/spmario.h>

extern "C" {

s32 fn_800610B4();
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005FA50(s32 value);
void fn_800B2590(s32 cameraId, void * param);
void fn_800B2A10(s32 cameraId, void * param);

EffEntry * fn_800615CC(s32 type);
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);

typedef struct
{
/* 0x0 */ bool active;
/* 0x1 */ u8 unknown_0x1[3];
/* 0x4 */ f32 x; // relative to the effect, like y
/* 0x8 */ f32 y;
/* 0xC */ f32 frame;
} MapFallTrailParticle;
SIZE_ASSERT(MapFallTrailParticle, 0x10)

typedef struct
{
/* 0x000 */ s32 state;
/* 0x004 */ s32 type;
/* 0x008 */ Vec3 position;
/* 0x014 */ f32 scale;
/* 0x018 */ s32 animIdA; // "D1"
/* 0x01C */ f32 offsetX; // relative to position, like offsetY
/* 0x020 */ f32 offsetY;
/* 0x024 */ f32 speedX;
/* 0x028 */ f32 speedY;
/* 0x02C */ f32 frameA;
/* 0x030 */ f32 durationA; // in frames
/* 0x034 */ bool activeA;
/* 0x035 */ u8 unknown_0x35[3];
/* 0x038 */ s32 animIdB; // "D2"
/* 0x03C */ f32 durationB; // in frames
/* 0x040 */ MapFallTrailParticle particlesB[30];
/* 0x220 */ f32 timerB;
/* 0x224 */ u8 unknown_0x224[0x240 - 0x224]; // not used
} MapFallStg7Work;
SIZE_ASSERT(MapFallStg7Work, 0x240)
OFFSET_ASSERT(MapFallStg7Work, animIdB, 0x38)
OFFSET_ASSERT(MapFallStg7Work, timerB, 0x220)

typedef struct
{
/* 0x0 */ f32 x; // relative to the effect, like y
/* 0x4 */ f32 y;
/* 0x8 */ f32 speedX;
/* 0xC */ f32 speedY;
} MapFallSubPart;
SIZE_ASSERT(MapFallSubPart, 0x10)

typedef struct
{
/* 0x00 */ s32 unknown_0x0; // not set here
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale;
/* 0x14 */ f32 angleZ; // in degrees
/* 0x18 */ s32 animId;
/* 0x1C */ f32 duration; // in frames
/* 0x20 */ f32 frame;
/* 0x24 */ MapFallSubPart parts[5];
} MapFallStg7SubWork;
SIZE_ASSERT(MapFallStg7SubWork, 0x74)

EffEntry * fn_800B1F68(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800B2198(EffEntry * entry);
EffEntry * fn_800B26C8(f32 x, f32 y, f32 z, f32 scale);
void fn_800B2864(EffEntry * entry);

// Type 1 is a separate, smaller effect. Returns NULL if there is no free entry.
EffEntry * fn_800B1F68(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    if (type == 1)
        return fn_800B26C8(x, y, z, scale);

    EffEntry * entry = fn_800615CC(1);
    if (entry == NULL)
        return NULL;
    entry->effName = "map_fall_stg7";
    MapFallStg7Work * work =
        (MapFallStg7Work *) __memAlloc(HEAP_EFFECT, sizeof(MapFallStg7Work));
    entry->userWork = work;
    entry->mainFunc = fn_800B2198;
    entry->flags |= 2;
    work->state = 0;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->animIdA = fn_8005FB4C("map_fall", "D1");
    work->animIdB = fn_8005FB4C("map_fall", "D2");
    work->durationA = 800.0f;
    work->durationB = (f32) (s32) fn_8005FD6C((u32) work->animIdB);
    work->timerB = 0.0f;
    // The effect crosses its origin halfway through the animation.
    work->speedX = 1.75f;
    work->speedY = -1.75f;
    work->offsetX = 0.5f * (-work->speedX * work->durationA);
    work->offsetY = 0.5f * (-work->speedY * work->durationA);
    work->frameA = 0.0f;
    work->activeA = true;
    for (s32 i = 0; i < 30; i++)
        work->particlesB[i].active = false;
    return entry;
}

// The object falls until it is close to the ground. There it breaks into pieces.
void fn_800B2198(EffEntry * entry)
{
    MapFallStg7Work * work = (MapFallStg7Work *) entry->userWork;
    f32 speed = gp->gameSpeed;
    s32 activeCount = 0;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->frameA > work->durationA)
    {
        effDelete(entry);
        return;
    }

    switch (work->state)
    {
        case 0:
        {
            f32 x = work->position.x + work->offsetX + work->speedX * speed;
            f32 y = work->position.y + work->offsetY + work->speedY * speed;
            f32 z = work->position.z;
            f32 distance = 64.0f;
            // Only the distance is used. The original passes one variable for two results.
            f32 ignored, hitZ, normalX, normalY, normalZ;
            HitObj * hit = hitCheckFilter(x, y, z, 0.0f, -1.0f, 0.0f, NULL,
                                          &ignored, &ignored, &hitZ, &distance,
                                          &normalX, &normalY, &normalZ);
            if (hit != NULL && distance < 10.0f)
            {
                fn_800B26C8(x, y, z, work->scale);
                work->state++;
            }
            break;
        }
        case 1:
            work->timerB = 100.0f;
            work->activeA = false;
            break;
    }

    work->offsetX += work->speedX * speed;
    work->offsetY += work->speedY * speed;
    work->frameA += speed;
    work->timerB -= speed;
    if (work->timerB < 0.0f)
    {
        work->timerB = 2.0f;
        for (s32 i = 0; i < 30; i++)
        {
            if (!work->particlesB[i].active)
            {
                work->particlesB[i].active = true;
                work->particlesB[i].frame = 0.0f;
                work->particlesB[i].x = work->offsetX + 0.5f * (frand(30.0f) - 15.0f);
                work->particlesB[i].y = work->offsetY + 0.5f * (frand(30.0f) - 15.0f);
                break;
            }
        }
    }
    for (s32 i = 0; i < 30; i++)
    {
        if (work->particlesB[i].active)
        {
            if (work->particlesB[i].frame > work->durationB)
            {
                work->particlesB[i].active = false;
            }
            else
            {
                work->particlesB[i].frame += speed;
                activeCount++;
            }
        }
    }
    if (work->activeA)
        activeCount++;
    if (activeCount == 0)
    {
        effDelete(entry);
        return;
    }
    if (!fn_800610B4())
    {
        Vec3 pos;
        pos = (Vec3) {work->position.x, work->position.y, work->position.z};
        dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800B2590, entry);
    }
}

void fn_800B2590(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    MapFallStg7Work * work = (MapFallStg7Work *) entry->userWork;
    f32 speed = gp->gameSpeed;
    Mtx34 base, temp, mtx, scale;
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    // Scale each sprite around its own center.
    PSMTXScale(scale, work->scale, work->scale, 1.0f);
    for (s32 i = 0; i < 30; i++)
    {
        if (work->particlesB[i].active)
        {
            PSMTXTrans(temp, work->particlesB[i].x, work->particlesB[i].y, 0.0f);
            PSMTXConcat(base, temp, mtx);
            PSMTXConcat(mtx, scale, mtx);
            fn_8005F714(work->animIdB, mtx, work->particlesB[i].frame - speed);
        }
    }
    if (work->activeA)
    {
        PSMTXTrans(temp, work->offsetX, work->offsetY, 0.0f);
        PSMTXConcat(base, temp, mtx);
        PSMTXConcat(mtx, scale, mtx);
        fn_8005F714(work->animIdA, mtx, work->frameA - speed);
    }
}

// Returns NULL if there is no free entry.
EffEntry * fn_800B26C8(f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615CC(1);
    if (entry == NULL)
        return NULL;
    entry->effName = "map_fall_stg7_sub1";
    MapFallStg7SubWork * work =
        (MapFallStg7SubWork *) __memAlloc(HEAP_EFFECT, sizeof(MapFallStg7SubWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B2864;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->angleZ = 0.0f;
    work->animId = fn_8005FB4C("map_fall", "D3");
    work->duration = (f32) (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0.0f;
    for (s32 i = 0; i < 5; i++)
    {
        work->parts[i].x = 0.0f;
        work->parts[i].y = 0.0f;
        work->parts[i].speedX = 2.0f * (frand(3.0f) - 1.5f);
        work->parts[i].speedY = 0.6f * (3.0f + frand(2.0f));
    }
    return entry;
}

void fn_800B2864(EffEntry * entry)
{
    MapFallStg7SubWork * work = (MapFallStg7SubWork *) entry->userWork;
    f32 speed = gp->gameSpeed;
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
    for (s32 i = 0; i < 5; i++)
    {
        work->parts[i].x += speed * work->parts[i].speedX;
        work->parts[i].y += speed * work->parts[i].speedY;
        work->parts[i].speedY -= 0.1f * speed;
    }
    work->frame += speed;
    if (fn_800610B4())
        return;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800B2A10, entry);
}

void fn_800B2A10(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MapFallStg7SubWork * work = (MapFallStg7SubWork *) entry->userWork;
    f32 speed = gp->gameSpeed;
    Mtx34 base, temp, mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(base, rotation, base);
    PSMTXTrans(temp, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(base, temp, base);
    PSMTXScale(temp, work->scale, work->scale, 1.0f);
    PSMTXConcat(base, temp, base);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), temp, 'z');
    PSMTXConcat(base, temp, base);
    fn_8005FA50(0);
    for (s32 i = 0; i < 5; i++)
    {
        PSMTXTrans(temp, work->parts[i].x, work->parts[i].y, 0.0f);
        PSMTXConcat(base, temp, mtx);
        fn_8005F714(work->animId, mtx, work->frame - speed);
    }
    fn_8005FA50(-1);
}

}