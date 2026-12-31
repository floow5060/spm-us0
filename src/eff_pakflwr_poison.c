/*
    This file is not linked into the final DOL.
*/

#include <common.h>
#include <msl/math.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);

typedef struct
{
/* 0x00 */ bool active;
/* 0x01 */ u8 frame;
/* 0x02 */ u8 unknown_0x2[2];
/* 0x04 */ Vec3 offset; // relative to the effect
/* 0x10 */ f32 angleZ; // in degrees
/* 0x14 */ Vec3 velocity;
} PakflwrPoisonParticle;
SIZE_ASSERT(PakflwrPoisonParticle, 0x20)

typedef struct
{
/* 0x000 */ s32 unknown_0x0; // first parameter of the constructor
/* 0x004 */ s32 frame;
/* 0x008 */ Vec3 position;
/* 0x014 */ f32 angle; // in degrees
/* 0x018 */ f32 scale;
/* 0x01C */ bool stopping;
/* 0x01D */ u8 unknown_0x1d[3];
/* 0x020 */ Vec3 directionA;
/* 0x02C */ Vec3 directionB;
/* 0x038 */ s32 animId;
/* 0x03C */ s32 duration; // in frames
/* 0x040 */ s32 timer;
/* 0x044 */ s32 particleCount;
/* 0x048 */ PakflwrPoisonParticle particles[16];
} PakflwrPoisonWork;
SIZE_ASSERT(PakflwrPoisonWork, 0x248)
OFFSET_ASSERT(PakflwrPoisonWork, particles, 0x48)

EffEntry * fn_800B9554(s32 arg, f32 x, f32 y, f32 z, f32 scale);
void fn_800B9704(EffEntry * entry, f32 angle);
void fn_800B97AC(EffEntry * entry);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_800B9A84(s32 cameraId, void * param);

EffEntry * fn_800B9554(s32 arg, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "pakflwr_poison";
    PakflwrPoisonWork * work =
        (PakflwrPoisonWork *) __memAlloc(HEAP_EFFECT, sizeof(PakflwrPoisonWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B97AC;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angle = 0.0f;
    work->unknown_0x0 = arg;
    work->scale = scale;
    work->frame = 0;
    work->stopping = false;
    fn_800B9704(entry, 0.0f);
    work->particleCount = 16;
    for (s32 i = 0; i < work->particleCount; i++)
        work->particles[i].active = false;
    work->animId = fn_8005FB4C("pakflwr_poison", "A");
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->timer = 0;
    return entry;
}

// Sets the direction in degrees. Only the horizontal components are used.
void fn_800B9704(EffEntry * entry, f32 angle)
{
    PakflwrPoisonWork * work = (PakflwrPoisonWork *) entry->userWork;
    f32 radians = PI * (angle / 180.0f);
    work->directionA.x = -cosf(radians);
    work->directionA.z = sinf(radians);
    work->directionB.x = -sinf(radians);
    work->directionB.z = cosf(radians);
    work->angle = angle;
}

// After a soft delete, no new particles start. The effect ends when the last one is gone.
void fn_800B97AC(EffEntry * entry)
{
    s32 i;
    PakflwrPoisonWork * work = (PakflwrPoisonWork *) entry->userWork;
    s32 activeCount = 0;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->stopping = true;
    }
    if (!work->stopping && --work->timer <= 0)
    {
        bool found = false;
        for (i = 0; i < work->particleCount; i++)
        {
            if (!work->particles[i].active)
            {
                found = true;
                break;
            }
        }
        if (found)
        {
            f32 x = frand(1.2f) - 0.6f;
            f32 y = frand(1.2f) - 0.6f;
            f32 z = frand(1.2f) - 0.6f;
            work->particles[i].active = true;
            work->particles[i].velocity.x = x * work->directionA.x + z * work->directionB.x;
            work->particles[i].velocity.y = y;
            work->particles[i].velocity.z = x * work->directionA.z + z * work->directionB.z;
            work->particles[i].angleZ = (f32) irand(360);
            work->particles[i].offset.x = 10.0f * (work->directionA.x + work->directionA.x);
            work->particles[i].offset.y = 0.0f;
            work->particles[i].offset.z = 10.0f * (work->directionA.z + work->directionA.z);
            work->particles[i].frame = 0;
            work->timer = irand(3) + 2;
        }
    }
    for (i = 0; i < work->particleCount; i++)
    {
        if (work->particles[i].active)
        {
            if (work->particles[i].frame > work->duration)
            {
                work->particles[i].active = false;
            }
            else
            {
                activeCount++;
                work->particles[i].velocity.x *= 0.975f;
                work->particles[i].velocity.y *= 0.975f;
                work->particles[i].velocity.z *= 0.975f;
                work->particles[i].offset.x += work->particles[i].velocity.x;
                work->particles[i].offset.y += work->particles[i].velocity.y;
                work->particles[i].offset.z += work->particles[i].velocity.z;
                work->particles[i].frame++;
            }
        }
    }
    if (work->stopping && activeCount == 0)
    {
        effDelete(entry);
        return;
    }
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800B9A84, entry);
}

void fn_800B9A84(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    PakflwrPoisonWork * work = (PakflwrPoisonWork *) entry->userWork;
    Mtx34 base, temp, mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(work->angle), rotation, 'y');
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXScale(temp, work->scale, work->scale, work->scale);
    PSMTXConcat(base, temp, base);
    for (s32 i = 0; i < work->particleCount; i++)
    {
        if (work->particles[i].active)
        {
            PSMTXTrans(temp, work->particles[i].offset.x, work->particles[i].offset.y,
                       work->particles[i].offset.z);
            PSMTXConcat(base, temp, mtx);
            PSMTXConcat(mtx, rotation, mtx);
            PSMTXRotRad(DEG_TO_RAD(work->particles[i].angleZ), temp, 'z');
            PSMTXConcat(mtx, temp, mtx);
            fn_8005F714(work->animId, mtx, (f32) (work->particles[i].frame - 1));
        }
    }
}

}