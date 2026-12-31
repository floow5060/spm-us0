/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/system.h>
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
} EventTamara1Particle;
SIZE_ASSERT(EventTamara1Particle, 0x18)

typedef struct
{
/* 0x000 */ s32 type;
/* 0x004 */ Vec3 position;
/* 0x010 */ f32 scale;
/* 0x014 */ f32 unknown_0x14; // starts at 1
/* 0x018 */ s32 animIdsA[2];
/* 0x020 */ s32 durationA; // of the first animation, in frames
/* 0x024 */ s32 frameA;
/* 0x028 */ s32 indexA;
/* 0x02C */ s32 animIdB;
/* 0x030 */ s32 timerB;
/* 0x034 */ s32 durationB; // in frames
/* 0x038 */ EventTamara1Particle particlesB[6];
/* 0x0C8 */ s32 animIdC;
/* 0x0CC */ s32 timerC;
/* 0x0D0 */ s32 durationC; // in frames
/* 0x0D4 */ EventTamara1Particle particlesC[11];
/* 0x1DC */ EffTargetUnion target;
} EventTamara1Work;
SIZE_ASSERT(EventTamara1Work, 0x1f8)
OFFSET_ASSERT(EventTamara1Work, animIdC, 0xc8)
OFFSET_ASSERT(EventTamara1Work, target, 0x1dc)

EffEntry * fn_800A59BC(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_800A5EDC(s32 cameraId, void * param);
void fn_800A5B74(EffEntry * entry);

EffEntry * fn_800A59BC(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    s32 i;
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_tamara1";
    EventTamara1Work * work =
        (EventTamara1Work *) __memAlloc(HEAP_EFFECT, sizeof(EventTamara1Work));
    entry->userWork = work;
    entry->mainFunc = fn_800A5B74;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->unknown_0x14 = 1.0f;
    work->type = type;
    work->scale = scale;

    work->animIdsA[0] = fn_8005FB4C("event_tamara1", "A1");
    work->animIdsA[1] = fn_8005FB4C("event_tamara1", "A2");
    work->durationA = (s32) fn_8005FD6C((u32) work->animIdsA[0]);
    work->indexA = 0;
    work->frameA = 0;

    work->animIdB = fn_8005FB4C("event_tamara1", "B");
    work->timerB = 0;
    work->durationB = (s32) fn_8005FD6C((u32) work->animIdB);
    for (i = 0; i < 6; i++)
        work->particlesB[i].active = false;

    work->animIdC = fn_8005FB4C("event_tamara1", "C");
    work->timerC = 0;
    work->durationC = (s32) fn_8005FD6C((u32) work->animIdC);
    for (i = 0; i < 11; i++)
        work->particlesC[i].active = false;

    fn_80063080(&work->target);
    return entry;
}

static inline void setParticleMotion(EventTamara1Particle * particle, s32 duration,
                                     f32 sine, f32 cosine)
{
    particle->x = -sine * duration;
    particle->y = -cosine * duration;
    particle->velocityX = sine;
    particle->velocityY = cosine;
    particle->active = true;
}

static inline void startParticle(EventTamara1Particle * particle, s32 duration)
{
    f32 sine, cosine;
    sincosf(frand(360.0f), &sine, &cosine);
    particle->frame = 0;
    setParticleMotion(particle, duration, sine, cosine);
}

// The particles start in a circle around the effect and move to its center.
void fn_800A5B74(EffEntry * entry)
{
    s32 i;
    EventTamara1Work * work = (EventTamara1Work *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    switch (work->indexA)
    {
        case 0:
            if (work->frameA > work->durationA)
            {
                work->indexA++;
                work->frameA = 0;
            }
            break;
    }
    work->frameA++;

    // New particles only start during the first animation
    for (i = 0; i < 6; i++)
    {
        if (work->indexA == 0 && !work->particlesB[i].active)
        {
            if (work->timerB < 6)
                continue;
            work->timerB = 0;
            startParticle(&work->particlesB[i], work->durationB);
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

    for (i = 0; i < 11; i++)
    {
        if (work->indexA == 0 && !work->particlesC[i].active)
        {
            if (work->timerC < 6)
                continue;
            work->timerC = 0;
            startParticle(&work->particlesC[i], work->durationC);
        }
        if (work->particlesC[i].frame > work->durationC)
        {
            work->particlesC[i].active = false;
            continue;
        }
        if (work->particlesC[i].frame >= 0)
        {
            work->particlesC[i].x += work->particlesC[i].velocityX;
            work->particlesC[i].y += work->particlesC[i].velocityY;
        }
        work->particlesC[i].frame++;
    }
    work->timerC++;

    work->unknown_0x14 += 0.01f;
    if (work->unknown_0x14 > 1.0f)
        work->unknown_0x14 = 1.0f;

    // Only the position is used here
    f32 scaleX, scaleY, angleY, angleZ;
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &angleZ, 0.0f, 0.0f);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A5EDC, entry);
}

void fn_800A5EDC(s32 cameraId, void * param)
{
    s32 i;
    EffEntry * entry = (EffEntry *) param;
    EventTamara1Work * work = (EventTamara1Work *) entry->userWork;
    Mtx34 base, temp, mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(base, rotation, base);
    PSMTXScale(temp, work->scale, work->scale, 1.0f);
    PSMTXConcat(base, temp, base);
    fn_8005F714(work->animIdsA[work->indexA], base, (f32) (work->frameA - 1));
    for (i = 0; i < 6; i++)
    {
        if (work->particlesB[i].active && work->particlesB[i].frame > 0)
        {
            PSMTXTrans(temp, work->particlesB[i].x, work->particlesB[i].y, 0.0f);
            PSMTXConcat(base, temp, mtx);
            fn_8005F714(work->animIdB, mtx, (f32) (work->particlesB[i].frame - 1));
        }
    }
    for (i = 0; i < 11; i++)
    {
        if (work->particlesC[i].active && work->particlesC[i].frame > 0)
        {
            PSMTXTrans(temp, work->particlesC[i].x, work->particlesC[i].y, 0.0f);
            PSMTXConcat(base, temp, mtx);
            fn_8005F714(work->animIdC, mtx, (f32) (work->particlesC[i].frame - 1));
        }
    }
}

}
