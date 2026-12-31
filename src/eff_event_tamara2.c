/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_80063080(EffTargetUnion * target);

typedef struct
{
/* 0x00 */ bool active;
/* 0x01 */ u8 unknown_0x1[3];
/* 0x04 */ s32 frame;
/* 0x08 */ f32 x; // relative to the effect, like y
/* 0x0C */ f32 y;
/* 0x10 */ f32 velocityX;
/* 0x14 */ f32 velocityY;
} EventTamara2Particle;
SIZE_ASSERT(EventTamara2Particle, 0x18)

typedef struct
{
/* 0x000 */ s32 type;
/* 0x004 */ Vec3 position;
/* 0x010 */ f32 scale;
/* 0x014 */ f32 unknown_0x14; // starts at 1
/* 0x018 */ s32 animIdA;
/* 0x01C */ s32 timerA;
/* 0x020 */ s32 durationA; // in frames
/* 0x024 */ EventTamara2Particle particlesA[3];
/* 0x06C */ s32 animIdB;
/* 0x070 */ s32 timerB;
/* 0x074 */ s32 durationB; // in frames
/* 0x078 */ EventTamara2Particle particlesB[6];
/* 0x108 */ s32 animIdsC[2];
/* 0x110 */ s32 durationC; // of the first animation, in frames
/* 0x114 */ s32 frameC;
/* 0x118 */ s32 indexC;
/* 0x11C */ EffTargetUnion target;
} EventTamara2Work;
SIZE_ASSERT(EventTamara2Work, 0x138)
OFFSET_ASSERT(EventTamara2Work, animIdB, 0x6c)
OFFSET_ASSERT(EventTamara2Work, animIdsC, 0x108)
OFFSET_ASSERT(EventTamara2Work, target, 0x11c)

EffEntry * fn_800A60DC(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005F8D0(s32 mode, GXColor color1, GXColor color2, f32 value);
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_800A6510(s32 cameraId, void * param);
void fn_800A6268(EffEntry * entry);

EffEntry * fn_800A60DC(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    s32 i;
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_tamara2";
    EventTamara2Work * work =
        (EventTamara2Work *) __memAlloc(HEAP_EFFECT, sizeof(EventTamara2Work));
    entry->userWork = work;
    entry->mainFunc = fn_800A6268;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->unknown_0x14 = 1.0f;
    work->type = type;
    work->scale = scale;

    work->animIdA = fn_8005FB4C("event_tamara2", "A");
    work->timerA = 0;
    work->durationA = (s32) fn_8005FD6C((u32) work->animIdA);
    for (i = 0; i < 3; i++)
        work->particlesA[i].active = false;

    work->animIdB = fn_8005FB4C("event_tamara2", "B");
    work->timerB = 0;
    work->durationB = (s32) fn_8005FD6C((u32) work->animIdB);
    for (i = 0; i < 6; i++)
        work->particlesB[i].active = false;

    work->animIdsC[0] = fn_8005FB4C("event_tamara2", "C1");
    work->animIdsC[1] = fn_8005FB4C("event_tamara2", "C2");
    work->durationC = (s32) fn_8005FD6C((u32) work->animIdsC[0]);
    work->indexC = 0;
    work->frameC = 0;

    fn_80063080(&work->target);
    return entry;
}

static inline void setParticleMotion(EventTamara2Particle * particle, f32 sine, f32 cosine)
{
    particle->x = 0.0f;
    particle->y = 0.0f;
    particle->velocityX = sine;
    particle->velocityY = cosine;
    particle->active = true;
}

static inline void startParticle(EventTamara2Particle * particle)
{
    f32 sine, cosine;
    sincosf(frand(360.0f), &sine, &cosine);
    particle->frame = 0;
    setParticleMotion(particle, sine, cosine);
}

// The sine and cosine loads in layer B are still in the opposite order from US0.
void fn_800A6268(EffEntry * entry)
{
    s32 i;
    EventTamara2Work * work = (EventTamara2Work *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    // The effect heap initially clears the position and velocity of layer A.
    for (i = 0; i < 3; i++)
    {
        if (!work->particlesA[i].active)
        {
            if (work->timerA < 30)
                continue;
            work->timerA = 0;
            work->particlesA[i].frame = 1;
            work->particlesA[i].active = true;
        }
        if (work->particlesA[i].frame > work->durationA)
        {
            work->particlesA[i].active = false;
            continue;
        }
        if (work->particlesA[i].frame >= 0)
        {
            work->particlesA[i].x += work->particlesA[i].velocityX;
            work->particlesA[i].y += work->particlesA[i].velocityY;
        }
        work->particlesA[i].frame++;
    }
    work->timerA++;

    for (i = 0; i < 6; i++)
    {
        if (!work->particlesB[i].active)
        {
            if (work->timerB < 20)
                continue;
            work->timerB = 0;
            startParticle(&work->particlesB[i]);
        }
        if (work->particlesB[i].frame > work->durationB)
        {
            work->particlesB[i].active = false;
            continue;
        }
        if (work->particlesB[i].frame >= 0)
        {
            work->particlesB[i].x += work->particlesB[i].velocityX;
            work->particlesB[i].y += work->particlesB[i].velocityY;
        }
        work->particlesB[i].frame++;
    }
    work->timerB++;

    switch (work->indexC)
    {
        case 0:
            if (work->frameC > work->durationC)
            {
                work->indexC++;
                work->frameC = 0;
            }
            break;
    }
    work->frameC++;

    work->unknown_0x14 += 0.01f;
    if (work->unknown_0x14 > 1.0f)
        work->unknown_0x14 = 1.0f;

    // Only the position is used here
    f32 scaleX, scaleY, angleY, angleZ;
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &angleZ, 0.0f, 0.0f);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A6510, entry);
}

void fn_800A6510(s32 cameraId, void * param)
{
    s32 i;
    EffEntry * entry = (EffEntry *) param;
    EventTamara2Work * work = (EventTamara2Work *) entry->userWork;
    Mtx34 base, temp, mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(base, rotation, base);
    PSMTXScale(temp, work->scale, work->scale, 1.0f);
    PSMTXConcat(base, temp, base);

    PSMTXTrans(temp, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(base, temp, mtx);
    GXColor white = {255, 255, 255, 255};
    GXColor yellow = {255, 204, 0, 255};
    fn_8005F8D0(17, white, yellow, 3.0f);
    fn_8005F714(work->animIdsC[work->indexC], mtx, (f32) (work->frameC - 1));
    fn_8005F8D0(-1, white, yellow, 3.0f);

    for (i = 0; i < 6; i++)
    {
        if (work->particlesB[i].active && work->particlesB[i].frame > 0)
        {
            PSMTXTrans(temp, work->particlesB[i].x, work->particlesB[i].y, 20.0f);
            PSMTXConcat(base, temp, mtx);
            fn_8005F714(work->animIdB, mtx, (f32) (work->particlesB[i].frame - 1));
        }
    }
    for (i = 0; i < 3; i++)
    {
        if (work->particlesA[i].active && work->particlesA[i].frame > 0)
        {
            PSMTXTrans(temp, 0.0f, 0.0f, 30.0f);
            PSMTXConcat(base, temp, mtx);
            fn_8005F714(work->animIdA, mtx, (f32) (work->particlesA[i].frame - 1));
        }
    }
}

}
