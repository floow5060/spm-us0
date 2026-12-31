/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/eff_breath.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <msl/math.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);

typedef struct
{
/* 0x00 */ bool active;
/* 0x01 */ u8 frame;
/* 0x02 */ u8 unknown_0x2[2];
/* 0x04 */ Vec3 position;
/* 0x10 */ Vec3 velocity;
} ShinigamiBreathEmitter;
SIZE_ASSERT(ShinigamiBreathEmitter, 0x1c)

typedef struct
{
/* 0x000 */ s32 animId;
/* 0x004 */ s32 duration; // in frames
/* 0x008 */ s32 count; // of particles
/* 0x00C */ BreathParticle particles[64];
} ShinigamiBreathGroupA;
SIZE_ASSERT(ShinigamiBreathGroupA, 0x80c)

typedef struct
{
/* 0x000 */ s32 animId;
/* 0x004 */ s32 duration; // in frames
/* 0x008 */ s32 count; // of particles
/* 0x00C */ BreathParticle particles[32];
} ShinigamiBreathGroupB;
SIZE_ASSERT(ShinigamiBreathGroupB, 0x40c)

typedef struct
{
/* 0x0000 */ s32 type;
/* 0x0004 */ s32 frame;
/* 0x0008 */ s32 duration; // in frames
/* 0x000C */ Vec3 position;
/* 0x0018 */ f32 angle; // in degrees
/* 0x001C */ f32 verticalAngle;
/* 0x0020 */ bool stopping;
/* 0x0021 */ u8 unknown_0x21[0x24 - 0x21];
/* 0x0024 */ Vec3 unknown_0x24;
/* 0x0030 */ Vec3 unknown_0x30;
/* 0x003C */ s32 emitterDuration;
/* 0x0040 */ s32 emitterCount;
/* 0x0044 */ s32 emitterTimer;
/* 0x0048 */ ShinigamiBreathEmitter emitters[32];
/* 0x03C8 */ ShinigamiBreathGroupA groupA;
/* 0x0BD4 */ ShinigamiBreathGroupB groupB;
/* 0x0FE0 */ ShinigamiBreathGroupB groupC;
} ShinigamiBreathWork;
SIZE_ASSERT(ShinigamiBreathWork, 0x13ec)
OFFSET_ASSERT(ShinigamiBreathWork, groupA, 0x3c8)
OFFSET_ASSERT(ShinigamiBreathWork, groupB, 0xbd4)
OFFSET_ASSERT(ShinigamiBreathWork, groupC, 0xfe0)

EffEntry * fn_8009DC8C(s32 type, s32 duration, f32 x, f32 y, f32 z);
void fn_8009DF18(EffEntry * entry, f32 angle);
void fn_8009DFC0(EffEntry * entry, f32 value);
void fn_8009DFCC(EffEntry * entry);
void fn_8009E3F4(s32 cameraId, void * param);
void fn_8009EB78(ShinigamiBreathWork * work, s32 i);
void fn_8009ECC4(ShinigamiBreathWork * work, s32 i);
void fn_8009E678(ShinigamiBreathWork * work, s32 i, Vec3 * pos, f32 t);
void fn_8009E888(ShinigamiBreathWork * work, s32 i, Vec3 * pos);
void fn_8009EA00(ShinigamiBreathWork * work, s32 i, Vec3 * pos);

EffEntry * fn_8009DC8C(s32 type, s32 duration, f32 x, f32 y, f32 z)
{
    s32 i;
    EffEntry * entry = fn_800615C4();
    entry->effName = "shinigami_breath";
    ShinigamiBreathWork * work =
        (ShinigamiBreathWork *) __memAlloc(HEAP_EFFECT, sizeof(ShinigamiBreathWork));
    entry->userWork = work;
    entry->mainFunc = fn_8009DFCC;
    entry->flags |= 2;
    if (duration <= 0)
        duration = 1000;
    work->position = (Vec3) {x, y, z};
    work->angle = 0.0f;
    work->verticalAngle = 30.0f;
    work->type = type;
    work->duration = duration;
    work->frame = 0;
    work->stopping = false;
    fn_8009DF18(entry, 0.0f);

    work->groupA.count = 64;
    work->groupB.count = 32;
    work->groupC.count = 32;
    work->emitterCount = 32;
    for (i = 0; i < work->groupA.count; i++)
        work->groupA.particles[i].active = false;
    for (i = 0; i < work->groupB.count; i++)
        work->groupB.particles[i].active = false;
    for (i = 0; i < work->groupC.count; i++)
        work->groupC.particles[i].active = false;
    for (i = 0; i < work->emitterCount; i++)
        work->emitters[i].active = false;

    work->groupA.animId = fn_8005FB4C("sinigami_breath", "A");
    work->groupB.animId = fn_8005FB4C("sinigami_breath", "B");
    work->groupC.animId = fn_8005FB4C("sinigami_breath", "C");
    work->groupA.duration = (s32) fn_8005FD6C((u32) work->groupA.animId);
    work->groupB.duration = (s32) fn_8005FD6C((u32) work->groupB.animId);
    work->groupC.duration = (s32) fn_8005FD6C((u32) work->groupC.animId);
    work->emitterTimer = 0;
    work->emitterDuration = 30;
    return entry;
}

void fn_8009DF18(EffEntry * entry, f32 angle)
{
    ShinigamiBreathWork * work = (ShinigamiBreathWork *) entry->userWork;
    f32 rad = PI * (angle / 180.0f);
    work->unknown_0x24.x = -cosf(rad);
    work->unknown_0x24.z = sinf(rad);
    work->unknown_0x30.x = -sinf(rad);
    work->unknown_0x30.z = cosf(rad);
    work->angle = angle;
}

void fn_8009DFC0(EffEntry * entry, f32 value)
{
    ((ShinigamiBreathWork *) entry->userWork)->verticalAngle = value;
}

static inline void startEmitter(ShinigamiBreathWork * work, s32 i)
{
    f32 angle = DEG_TO_RAD((work->verticalAngle - irand(20)));
    f32 magnitude = 0.1f * irand(10) + 11.0f;
    f32 speed = magnitude * cosf(angle);
    f32 vertical = magnitude * sinf(angle);
    f32 spread = frand(3.0f) - 1.5f;
    work->emitters[i].active = true;
    work->emitters[i].velocity.x =
        speed * work->unknown_0x24.x + spread * work->unknown_0x30.x;
    work->emitters[i].velocity.y = vertical;
    work->emitters[i].velocity.z =
        speed * work->unknown_0x24.z + spread * work->unknown_0x30.z;
    work->emitters[i].position.x = work->position.x;
    work->emitters[i].position.y = work->position.y;
    work->emitters[i].position.z = work->position.z;
    work->emitters[i].frame = 0;
}

void fn_8009DFCC(EffEntry * entry)
{
    s32 i;
    ShinigamiBreathWork * work = (ShinigamiBreathWork *) entry->userWork;
    s32 activeCount = 0;
    // Once emission stops, only groups A and C keep the effect alive.
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->stopping = true;
    }
    if (work->duration < 1000 && work->frame > work->duration)
        work->stopping = true;

    if (!work->stopping && --work->emitterTimer <= 0)
    {
        bool found = false;
        for (i = 0; i < work->emitterCount; i++)
        {
            if (!work->emitters[i].active)
            {
                found = true;
                break;
            }
        }
        if (found)
        {
            startEmitter(work, i);
            work->emitterTimer = 2;
        }
    }

    for (i = 0; i < work->emitterCount; i++)
    {
        if (work->emitters[i].active)
        {
            if (work->emitters[i].frame > work->emitterDuration)
                work->emitters[i].active = false;
            else
                fn_8009ECC4(work, i);
        }
    }
    for (i = 0; i < work->groupA.count; i++)
    {
        if (work->groupA.particles[i].active)
        {
            if (work->groupA.particles[i].frame > work->groupA.duration)
            {
                work->groupA.particles[i].active = false;
            }
            else
            {
                fn_8009EB78(work, i);
                activeCount++;
            }
        }
    }
    for (i = 0; i < work->groupB.count; i++)
    {
        if (work->groupB.particles[i].active)
        {
            if (work->groupB.particles[i].frame > work->groupB.duration)
            {
                work->groupB.particles[i].active = false;
            }
            else
            {
                updateBreathParticle(&work->groupB.particles[i], 0.9f, false);
            }
        }
    }
    for (i = 0; i < work->groupC.count; i++)
    {
        if (work->groupC.particles[i].active)
        {
            if (work->groupC.particles[i].frame > work->groupC.duration)
            {
                work->groupC.particles[i].active = false;
            }
            else
            {
                updateBreathParticle(&work->groupC.particles[i], 0.9f, false);
                activeCount++;
            }
        }
    }

    if (work->stopping && activeCount == 0)
    {
        effDelete(entry);
        return;
    }
    work->frame++;
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&work->position), fn_8009E3F4, entry);
}

// The particles have absolute positions, so there is no matrix for the effect itself.
void fn_8009E3F4(s32 cameraId, void * param)
{
    s32 i;
    EffEntry * entry = (EffEntry *) param;
    ShinigamiBreathWork * work = (ShinigamiBreathWork *) entry->userWork;
    Mtx34 temp, mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    for (i = 0; i < work->groupA.count; i++)
    {
        if (!work->groupA.particles[i].active)
            continue;
        PSMTXTrans(mtx, work->groupA.particles[i].position.x, work->groupA.particles[i].position.y,
                   work->groupA.particles[i].position.z);
        PSMTXConcat(mtx, rotation, mtx);
        PSMTXRotRad(DEG_TO_RAD(work->groupA.particles[i].angle), temp, 'z');
        PSMTXConcat(mtx, temp, mtx);
        fn_8005F714(work->groupA.animId, mtx, (f32) (work->groupA.particles[i].frame - 1));
    }
    for (i = 0; i < work->groupB.count; i++)
    {
        if (!work->groupB.particles[i].active)
            continue;
        PSMTXTrans(mtx, work->groupB.particles[i].position.x, work->groupB.particles[i].position.y,
                   work->groupB.particles[i].position.z);
        PSMTXConcat(mtx, rotation, mtx);
        PSMTXRotRad(DEG_TO_RAD(work->groupB.particles[i].angle), temp, 'z');
        PSMTXConcat(mtx, temp, mtx);
        fn_8005F714(work->groupB.animId, mtx, (f32) (work->groupB.particles[i].frame - 1));
    }
    for (i = 0; i < work->groupC.count; i++)
    {
        if (!work->groupC.particles[i].active)
            continue;
        PSMTXTrans(mtx, work->groupC.particles[i].position.x, work->groupC.particles[i].position.y,
                   work->groupC.particles[i].position.z);
        PSMTXConcat(mtx, rotation, mtx);
        PSMTXRotRad(DEG_TO_RAD(work->groupC.particles[i].angle), temp, 'z');
        PSMTXConcat(mtx, temp, mtx);
        fn_8005F714(work->groupC.animId, mtx, (f32) (work->groupC.particles[i].frame - 1));
    }
}

// Starts a particle of group A. t blends from a fast, narrow jet (0) to a slower, wider one (1).
void fn_8009E678(ShinigamiBreathWork * work, s32 i, Vec3 * pos, f32 t)
{
    f32 angle0 = DEG_TO_RAD((work->verticalAngle - irand(20)));
    f32 magnitude0 = 0.1f * irand(10) + 11.0f;
    f32 angle1 = DEG_TO_RAD((work->verticalAngle - irand(80)));
    f32 magnitude1 = 0.4f * irand(10) + 6.0f;
    f32 angle = angle0 * (1.0f - t) + angle1 * t;
    f32 magnitude = magnitude0 * (1.0f - t) + magnitude1 * t;
    f32 speed = magnitude * cosf(angle);
    f32 vertical = magnitude * sinf(angle);
    f32 spread = frand(3.0f) - 1.5f;

    work->groupA.particles[i].active = true;
    work->groupA.particles[i].velocity.x =
        speed * work->unknown_0x24.x + spread * work->unknown_0x30.x;
    work->groupA.particles[i].velocity.y = vertical;
    work->groupA.particles[i].velocity.z =
        speed * work->unknown_0x24.z + spread * work->unknown_0x30.z;
    work->groupA.particles[i].angle = (f32) irand(360);
    work->groupA.particles[i].position.x = pos->x - work->groupA.particles[i].velocity.x;
    work->groupA.particles[i].position.y = pos->y - work->groupA.particles[i].velocity.y;
    work->groupA.particles[i].position.z = pos->z - work->groupA.particles[i].velocity.z;
    work->groupA.particles[i].frame = 0;
}

void fn_8009E888(ShinigamiBreathWork * work, s32 i, Vec3 * pos)
{
    f32 angle = DEG_TO_RAD((work->verticalAngle + irand(60) - 30.0f));
    f32 magnitude = 0.2f * (irand(50) + 10);
    f32 speed = magnitude * cosf(angle);
    f32 vertical = magnitude * sinf(angle);
    f32 spread = frand(6.0f) - 3.0f;

    work->groupB.particles[i].active = true;
    work->groupB.particles[i].velocity.x =
        speed * work->unknown_0x24.x + spread * work->unknown_0x30.x;
    work->groupB.particles[i].velocity.y = vertical;
    work->groupB.particles[i].velocity.z =
        speed * work->unknown_0x24.z + spread * work->unknown_0x30.z;
    work->groupB.particles[i].angle = (f32) irand(360);
    work->groupB.particles[i].position.x = pos->x;
    work->groupB.particles[i].position.y = pos->y;
    work->groupB.particles[i].position.z = pos->z;
    work->groupB.particles[i].frame = 0;
}

void fn_8009EA00(ShinigamiBreathWork * work, s32 i, Vec3 * pos)
{
    f32 angle = DEG_TO_RAD((work->verticalAngle + irand(60) - 30.0f));
    f32 magnitude = 0.2f * (irand(50) + 10);
    f32 speed = magnitude * cosf(angle);
    f32 vertical = magnitude * sinf(angle);
    f32 spread = frand(6.0f) - 3.0f;

    work->groupC.particles[i].active = true;
    work->groupC.particles[i].velocity.x =
        speed * work->unknown_0x24.x + spread * work->unknown_0x30.x;
    work->groupC.particles[i].velocity.y = vertical;
    work->groupC.particles[i].velocity.z =
        speed * work->unknown_0x24.z + spread * work->unknown_0x30.z;
    work->groupC.particles[i].angle = (f32) irand(360);
    work->groupC.particles[i].position.x = pos->x;
    work->groupC.particles[i].position.y = pos->y;
    work->groupC.particles[i].position.z = pos->z;
    work->groupC.particles[i].frame = 0;
}

// Moves a particle of group A. It is pushed back towards a height between 30 and 270.
void fn_8009EB78(ShinigamiBreathWork * work, s32 i)
{
    work->groupA.particles[i].velocity.x *= 0.995f;
    work->groupA.particles[i].velocity.y *= 0.995f;
    work->groupA.particles[i].velocity.z *= 0.995f;
    work->groupA.particles[i].velocity.y *= 0.9f + frand(0.07f);
    if (work->groupA.particles[i].position.y > 270.0f)
    {
        work->groupA.particles[i].position.y +=
            0.2f * (270.0f - work->groupA.particles[i].position.y);
        work->groupA.particles[i].velocity.y *= 0.9f;
        work->groupA.particles[i].velocity.y -= 0.2f;
    }
    else if (work->groupA.particles[i].position.y < 30.0f)
    {
        work->groupA.particles[i].position.y +=
            0.2f * (30.0f - work->groupA.particles[i].position.y);
        work->groupA.particles[i].velocity.y *= 0.9f;
        work->groupA.particles[i].velocity.y += 0.2f;
    }
    else
    {
        work->groupA.particles[i].velocity.y += 0.1f;
    }
    work->groupA.particles[i].velocity.y += 0.1f;
    work->groupA.particles[i].position.x += work->groupA.particles[i].velocity.x;
    work->groupA.particles[i].position.y += work->groupA.particles[i].velocity.y;
    work->groupA.particles[i].position.z += work->groupA.particles[i].velocity.z;
    work->groupA.particles[i].frame++;
}

// US0 calls the group B and C spawn functions separately. MWCC currently inlines both.
void fn_8009ECC4(ShinigamiBreathWork * work, s32 i)
{
    s32 j;
    work->emitters[i].velocity.x *= 0.995f;
    work->emitters[i].velocity.y *= 0.995f;
    work->emitters[i].velocity.z *= 0.995f;
    work->emitters[i].velocity.y *= 0.9f + frand(0.07f);
    if (work->emitters[i].position.y > 270.0f)
    {
        work->emitters[i].position.y += 0.2f * (270.0f - work->emitters[i].position.y);
        work->emitters[i].velocity.y *= 0.9f;
        work->emitters[i].velocity.y -= 0.2f;
    }
    else if (work->emitters[i].position.y < 30.0f)
    {
        work->emitters[i].position.y += 0.2f * (30.0f - work->emitters[i].position.y);
        work->emitters[i].velocity.y *= 0.9f;
        work->emitters[i].velocity.y += 0.2f;
    }
    else
    {
        work->emitters[i].velocity.y += 0.1f;
    }
    work->emitters[i].velocity.y += 0.1f;
    work->emitters[i].position.x += work->emitters[i].velocity.x;
    work->emitters[i].position.y += work->emitters[i].velocity.y;
    work->emitters[i].position.z += work->emitters[i].velocity.z;
    work->emitters[i].frame++;

    // At most one new particle per group. Nothing happens if a group is full.
    if (irand(3) == 0 || work->emitters[i].frame == 1)
    {
        for (j = 0; j < work->groupA.count; j++)
        {
            if (!work->groupA.particles[j].active)
            {
                fn_8009E678(work, j, &work->emitters[i].position,
                            (f32) work->emitters[i].frame / work->emitterDuration);
                break;
            }
        }
    }
    if (irand(7) == 0)
    {
        for (j = 0; j < work->groupB.count; j++)
        {
            if (!work->groupB.particles[j].active)
            {
                fn_8009E888(work, j, &work->emitters[i].position);
                break;
            }
        }
    }
    if (irand(7) == 0)
    {
        for (j = 0; j < work->groupC.count; j++)
        {
            if (!work->groupC.particles[j].active)
            {
                fn_8009EA00(work, j, &work->emitters[i].position);
                break;
            }
        }
    }
}

}
