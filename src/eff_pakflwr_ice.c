/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/system.h>

extern "C" {

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ bool active;
/* 0x01 */ u8 frame;
/* 0x02 */ u8 unknown_0x2[2];
/* 0x04 */ Vec3 offset; // relative to the effect
/* 0x10 */ f32 angleZ; // in degrees
/* 0x14 */ Vec3 velocity;
} PakflwrIceParticle;
SIZE_ASSERT(PakflwrIceParticle, 0x20)

typedef struct
{
/* 0x000 */ s32 unknown_0x0;
/* 0x004 */ s32 frame;
/* 0x008 */ u8 unknown_0x8[4];
/* 0x00C */ Vec3 position;
/* 0x018 */ f32 angle; // in degrees
/* 0x01C */ f32 scale;
/* 0x020 */ bool stopping;
/* 0x021 */ u8 unknown_0x21[3];
/* 0x024 */ Vec3 directionA;
/* 0x030 */ Vec3 directionB;

/* 0x03C */ s32 animIdA;
/* 0x040 */ s32 durationA; // in frames
/* 0x044 */ s32 timerA; // until the next particle
/* 0x048 */ s32 countA;
/* 0x04C */ PakflwrIceParticle particlesA[16];

/* 0x24C */ s32 animIdB;
/* 0x250 */ s32 durationB;
/* 0x254 */ s32 timerB;
/* 0x258 */ s32 countB;
/* 0x25C */ PakflwrIceParticle particlesB[8];

/* 0x35C */ s32 animIdC;
/* 0x360 */ s32 durationC;
/* 0x364 */ s32 timerC;
/* 0x368 */ s32 countC;
/* 0x36C */ PakflwrIceParticle particlesC[8];
} PakflwrIceWork;
SIZE_ASSERT(PakflwrIceWork, 0x46c)
OFFSET_ASSERT(PakflwrIceWork, animIdA, 0x3c)
OFFSET_ASSERT(PakflwrIceWork, animIdB, 0x24c)
OFFSET_ASSERT(PakflwrIceWork, animIdC, 0x35c)

void fn_800B8A94(EffEntry * entry, f32 angle);
void fn_800B8B3C(EffEntry * entry);
void fn_800B924C(s32 cameraId, void * param);

// NOT_DECOMPILED fn_800B8828

// Sets the direction in degrees. The y components aren't changed.
void fn_800B8A94(EffEntry * entry, f32 angle)
{
    PakflwrIceWork * work = (PakflwrIceWork *) entry->userWork;
    f32 radians = PI * (angle / 180.0f);
    work->directionA.x = -cosf(radians);
    work->directionA.z = sinf(radians);
    work->directionB.x = -sinf(radians);
    work->directionB.z = cosf(radians);
    work->angle = angle;
}

static inline void startIceParticle(PakflwrIceWork * work, PakflwrIceParticle * particle)
{
    f32 z, x;
    x = 1.6f;
    z = frand(1.0f) - 0.5f;
    particle->active = true;
    particle->velocity.x =
        x * work->directionA.x + z * work->directionB.x;
    particle->velocity.y = frand(0.5f) - 0.25f;
    particle->velocity.z =
        x * work->directionA.z + z * work->directionB.z;
    particle->angleZ = (f32) irand(360);
    particle->offset.x = 0.0f;
    particle->offset.y = 0.0f;
    particle->offset.z = 0.0f;
    particle->frame = 0;
}

// Starts a particle of the layers B and C, which spread out in an arc.
static inline void startIceSpray(PakflwrIceWork * work, PakflwrIceParticle * particle)
{
    f32 z, x, radius, theta;
    theta = 225.0f + irand(60);
    radius = 0.2f * (irand(50) + 10);
    x = radius * -sinf(DEG_TO_RAD(theta));
    z = frand(6.0f) - 3.0f;
    radius *= 1.5f;
    particle->active = true;
    particle->velocity.x = x * work->directionA.x + z * work->directionB.x;
    particle->velocity.y = radius * cosf(DEG_TO_RAD(theta));
    particle->velocity.z = x * work->directionA.z + z * work->directionB.z;
    particle->angleZ = (f32) irand(360);
    particle->offset.x = 0.0f;
    particle->offset.y = 0.0f;
    particle->offset.z = 0.0f;
    particle->frame = 0;
}

static inline void dampIceParticle(PakflwrIceParticle * particle, f32 damping)
{
    particle->velocity.x *= damping;
    particle->velocity.y *= damping;
    particle->velocity.z *= damping;
}

static inline void moveIceParticle(PakflwrIceParticle * particle)
{
    particle->offset.x += particle->velocity.x;
    particle->offset.y += particle->velocity.y;
    particle->offset.z += particle->velocity.z;
    particle->frame++;
}

// After a soft delete, no new particles start. The effect ends when the last one is gone.
void fn_800B8B3C(EffEntry * entry)
{
    s32 i;
    bool found;
    PakflwrIceWork * work = (PakflwrIceWork *) entry->userWork;
    s32 activeCount = 0;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->stopping = true;
    }
    if (!work->stopping)
    {
        if (--work->timerA <= 0)
        {
            found = false;
            for (i = 0; i < work->countA; i++)
            {
                if (!work->particlesA[i].active)
                {
                    found = true;
                    break;
                }
            }
            if (found)
            {
                startIceParticle(work, &work->particlesA[i]);
                work->timerA = irand(2) + 2;
            }
        }
        if (--work->timerB <= 0)
        {
            found = false;
            for (i = 0; i < work->countB; i++)
            {
                if (!work->particlesB[i].active)
                {
                    found = true;
                    break;
                }
            }
            if (found)
            {
                startIceSpray(work, &work->particlesB[i]);
                work->timerB = irand(10) + 4;
            }
        }
        if (--work->timerC <= 0)
        {
            found = false;
            for (i = 0; i < work->countC; i++)
            {
                if (!work->particlesC[i].active)
                {
                    found = true;
                    break;
                }
            }
            if (found)
            {
                startIceSpray(work, &work->particlesC[i]);
                work->timerC = irand(10) + 4;
            }
        }
    }

    for (i = 0; i < work->countA; i++)
    {
        if (work->particlesA[i].active)
        {
            if (work->particlesA[i].frame > work->durationA)
            {
                work->particlesA[i].active = false;
            }
            else
            {
                activeCount++;
                dampIceParticle(&work->particlesA[i], 0.975f);
                work->particlesA[i].velocity.y -= 0.01f;
                moveIceParticle(&work->particlesA[i]);
            }
        }
    }
    for (i = 0; i < work->countB; i++)
    {
        if (work->particlesB[i].active)
        {
            if (work->particlesB[i].frame > work->durationB)
            {
                work->particlesB[i].active = false;
            }
            else
            {
                activeCount++;
                dampIceParticle(&work->particlesB[i], 0.8f);
                work->particlesB[i].velocity.y += 0.01f;
                moveIceParticle(&work->particlesB[i]);
            }
        }
    }
    for (i = 0; i < work->countC; i++)
    {
        if (work->particlesC[i].active)
        {
            if (work->particlesC[i].frame > work->durationC)
            {
                work->particlesC[i].active = false;
            }
            else
            {
                activeCount++;
                dampIceParticle(&work->particlesC[i], 0.8f);
                work->particlesC[i].velocity.y += 0.01f;
                moveIceParticle(&work->particlesC[i]);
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
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800B924C, entry);
}

static inline void calcIceParticleMtx(PakflwrIceParticle * particle, Mtx34 base, Mtx34 rotation,
                                      Mtx34 temp, Mtx34 mtx)
{
    PSMTXTrans(temp, particle->offset.x, particle->offset.y, particle->offset.z);
    PSMTXConcat(base, temp, mtx);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXRotRad(DEG_TO_RAD(particle->angleZ), temp, 'z');
    PSMTXConcat(mtx, temp, mtx);
}

void fn_800B924C(s32 cameraId, void * param)
{
    (void) cameraId;
    s32 i;
    EffEntry * entry = (EffEntry *) param;
    PakflwrIceWork * work = (PakflwrIceWork *) entry->userWork;
    Mtx34 base, temp, mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(work->angle), rotation, 'y');
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXScale(temp, work->scale, work->scale, work->scale);
    PSMTXConcat(base, temp, base);
    for (i = 0; i < work->countA; i++)
    {
        if (work->particlesA[i].active)
        {
            calcIceParticleMtx(&work->particlesA[i], base, rotation, temp, mtx);
            PSMTXScale(temp, 0.3f, 0.3f, 1.0f);
            PSMTXConcat(mtx, temp, mtx);
            fn_8005F714(work->animIdA, mtx, (f32) (work->particlesA[i].frame - 1));
        }
    }
    for (i = 0; i < work->countB; i++)
    {
        if (work->particlesB[i].active)
        {
            calcIceParticleMtx(&work->particlesB[i], base, rotation, temp, mtx);
            fn_8005F714(work->animIdB, mtx, (f32) (work->particlesB[i].frame - 1));
        }
    }
    for (i = 0; i < work->countC; i++)
    {
        if (work->particlesC[i].active)
        {
            calcIceParticleMtx(&work->particlesC[i], base, rotation, temp, mtx);
            fn_8005F714(work->animIdC, mtx, (f32) (work->particlesC[i].frame - 1));
        }
    }
}

}