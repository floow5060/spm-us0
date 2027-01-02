/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <wii/mtx.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <spm/spmario.h>

#include <spm/camdrv.h>
#include <spm/dispdrv.h>

extern "C" {

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8009CF50(s32 cameraId, void * param);

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_80063080(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);

typedef struct
{
/* 0x00 */ u16 active;
/* 0x02 */ u8 unknown_0x2[2];
/* 0x04 */ f32 frame; // negative during the initial delay
/* 0x08 */ f32 x; // relative to the effect, like y
/* 0x0C */ f32 y;
/* 0x10 */ f32 speedX;
/* 0x14 */ f32 speedY;
} JigenDarknessParticle;
SIZE_ASSERT(JigenDarknessParticle, 0x18)

typedef struct
{
/* 0x00 */ u16 active;
/* 0x02 */ u8 unknown_0x2[2];
/* 0x04 */ f32 frame;
/* 0x08 */ f32 scale;
/* 0x0C */ f32 angleZ; // in degrees
/* 0x10 */ s32 animIndex; // into animIdsD and durationsD
} JigenDarknessPart;
SIZE_ASSERT(JigenDarknessPart, 0x14)

typedef struct
{
/* 0x000 */ Vec3 position;
/* 0x00C */ f32 scale;
/* 0x010 */ f32 angleY; // of the target, only written
/* 0x014 */ s32 state;
/* 0x018 */ s32 timer; // in updates, for state 1
/* 0x01C */ s32 endMode; // 0 none, 1 with delay, 2 shrinks
/* 0x020 */ s32 animIdA;
/* 0x024 */ f32 durationA; // in frames
/* 0x028 */ s32 restartsA; // only counted
/* 0x02C */ s32 stateA;
/* 0x030 */ JigenDarknessParticle particlesA[8];
/* 0x0F0 */ s32 animIdB;
/* 0x0F4 */ f32 durationB; // in frames
/* 0x0F8 */ s32 restartsB; // only counted
/* 0x0FC */ s32 stateB;
/* 0x100 */ JigenDarknessParticle particlesB[6];
/* 0x190 */ s32 animIdC;
/* 0x194 */ f32 durationC; // in frames
/* 0x198 */ u16 activeC;
/* 0x19A */ u8 unknown_0x19a[2];
/* 0x19C */ f32 frameC;
/* 0x1A0 */ s32 animIdsD[2];
/* 0x1A8 */ f32 durationsD[2]; // in frames
/* 0x1B0 */ s32 timerD; // until the next part
/* 0x1B4 */ s32 stateD;
/* 0x1B8 */ s32 startsD; // only counted
/* 0x1BC */ JigenDarknessPart parts[2];
/* 0x1E4 */ EffTargetUnion target;
} JigenDarknessWork;
SIZE_ASSERT(JigenDarknessWork, 0x200)
OFFSET_ASSERT(JigenDarknessWork, animIdB, 0xf0)
OFFSET_ASSERT(JigenDarknessWork, animIdC, 0x190)
OFFSET_ASSERT(JigenDarknessWork, parts, 0x1bc)
OFFSET_ASSERT(JigenDarknessWork, target, 0x1e4)

// A random start. The particle reaches the center at the end of its time.
static inline void setParticleMotionA(JigenDarknessParticle * particle, f32 duration)
{
    f32 startX = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
    f32 startY = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
    particle->x = startX;
    particle->y = startY;
    particle->speedX = -startX / duration;
    particle->speedY = -startY / duration;
}

// A random position without movement.
static inline void setParticleMotionB(JigenDarknessParticle * particle)
{
    f32 startX = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
    f32 startY = 2.0f * (2.0f * (frand(10.0f) - 5.0f));
    particle->x = startX;
    particle->y = startY;
    particle->speedX = 0.0f;
    particle->speedY = 0.0f;
}

static inline void startPart(JigenDarknessWork * work, s32 i)
{
    work->parts[i].active = 1;
    work->parts[i].frame = 0.0f;
    work->parts[i].scale = 3.0f + frand(3.0f);
    work->parts[i].angleZ = (f32) (irand(3) * 90);
    work->parts[i].animIndex = irand(1);
}

EffEntry * fn_8009C548(s32 type, f32 x, f32 y, f32 z);
void fn_8009C894(EffEntry * entry, s32 evtId, const char * name);
void fn_8009C8A0(EffEntry * entry, s32 param_2);
void fn_8009C8B0(EffEntry * entry);

EffEntry * fn_8009C548(s32 type, f32 x, f32 y, f32 z)
{
    (void) type;
    s32 i;
    EffEntry * entry = fn_800615C4();
    entry->effName = "jigen_darkness";
    JigenDarknessWork * work =
        (JigenDarknessWork *) __memAlloc(HEAP_EFFECT, sizeof(JigenDarknessWork));
    entry->userWork = work;
    entry->mainFunc = fn_8009C8B0;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = 1.0f;
    work->angleY = 0.0f;
    work->state = 0;
    work->timer = 0;

    // The original writes "derkness" in the name of the animations
    work->animIdA = fn_8005FB4C("jigen_derkness", "A");
    work->durationA = (f32) (s32) fn_8005FD6C((u32) work->animIdA);
    work->restartsA = 0;
    work->stateA = 0;
    // These particles reach the center at the end of their time
    for (i = 0; i < 8; i++)
    {
        work->particlesA[i].active = 1;
        setParticleMotionA(&work->particlesA[i], work->durationA);
        work->particlesA[i].frame = (f32) (-i * 12);
    }

    work->animIdB = fn_8005FB4C("jigen_derkness", "B");
    work->durationB = (f32) (s32) fn_8005FD6C((u32) work->animIdB);
    work->restartsB = 0;
    work->stateB = 0;
    // These particles don't move
    for (i = 0; i < 6; i++)
    {
        work->particlesB[i].active = 1;
        setParticleMotionB(&work->particlesB[i]);
        work->particlesB[i].frame = (f32) (-i * 16);
    }

    work->animIdC = fn_8005FB4C("jigen_derkness", "C");
    work->durationC = (f32) (s32) fn_8005FD6C((u32) work->animIdC);
    work->activeC = 0;
    work->stateD = 0;
    work->timerD = 0;
    work->startsD = 0;
    work->animIdsD[0] = fn_8005FB4C("jigen_derkness", "D1");
    work->animIdsD[1] = fn_8005FB4C("jigen_derkness", "D2");
    work->durationsD[0] = (f32) (s32) fn_8005FD6C((u32) work->animIdsD[0]);
    work->durationsD[1] = (f32) (s32) fn_8005FD6C((u32) work->animIdsD[1]);
    work->parts[0].active = 0;
    work->parts[1].active = 0;
    work->endMode = 0;
    fn_80063080(&work->target);
    return entry;
}

void fn_8009C894(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((JigenDarknessWork *) entry->userWork)->target, evtId, name);
}

void fn_8009C8A0(EffEntry * entry, s32 param_2)
{
    ((JigenDarknessWork *) entry->userWork)->endMode = param_2 + 1;
}

void fn_8009C8B0(EffEntry * entry)
{
    s32 i;
    JigenDarknessWork * work = (JigenDarknessWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->endMode = 1;
    }
    switch (work->state)
    {
        case 0:
            if (work->endMode == 1)
            {
                work->activeC = 1;
                work->stateD = 1;
                work->timer = 120;
                work->state++;
            }
            break;
        case 1:
            if (work->timer > 0)
            {
                work->timer--;
            }
            else
            {
                work->endMode = 2;
                work->state++;
            }
            break;
    }
    if (work->endMode == 2)
    {
        work->scale -= (1.0f / 60.0f) * gp->gameSpeed;
        if (work->scale <= 0.0f)
        {
            work->stateD = 5;
            work->scale = 0.0f;
        }
    }

    switch (work->stateA)
    {
        case 0:
            for (i = 0; i < 8; i++)
            {
                if (work->particlesA[i].frame > work->durationA)
                {
                    setParticleMotionA(&work->particlesA[i], work->durationA);
                    work->particlesA[i].frame = 0.0f;
                    work->restartsA++;
                }
                work->particlesA[i].frame += gp->gameSpeed;
                if (work->particlesA[i].frame > 0.0f)
                {
                    work->particlesA[i].x += work->particlesA[i].speedX;
                    work->particlesA[i].y += work->particlesA[i].speedY;
                }
            }
            break;
        case 1:
            for (i = 0; i < 8; i++)
                work->particlesA[i].active = 0;
            work->stateA++;
            break;
    }
    switch (work->stateB)
    {
        case 0:
            for (i = 0; i < 6; i++)
            {
                if (work->particlesB[i].frame > work->durationB)
                {
                    setParticleMotionB(&work->particlesB[i]);
                    work->particlesB[i].frame = 0.0f;
                    work->restartsB++;
                }
                work->particlesB[i].frame += gp->gameSpeed;
                if (work->particlesB[i].frame > 0.0f)
                {
                    work->particlesB[i].x += work->particlesB[i].speedX;
                    work->particlesB[i].y += work->particlesB[i].speedY;
                }
            }
            break;
        case 1:
            for (i = 0; i < 6; i++)
                work->particlesB[i].active = 0;
            work->stateB++;
            break;
    }
    if (work->activeC)
        work->frameC += gp->gameSpeed;

    switch (work->stateD)
    {
        case 1:
            startPart(work, 0);
            work->stateD++;
            work->timerD = irand(50) + 10;
            break;
        case 2:
            if (work->timerD > 0)
            {
                work->timerD--;
            }
            else
            {
                for (i = 0; i < 2; i++)
                {
                    if (!work->parts[i].active)
                    {
                        startPart(work, i);
                        work->timerD = irand(50) + 10;
                        work->startsD++;
                        break;
                    }
                }
            }
            break;
        case 3:
            for (i = 0; i < 2; i++)
                work->parts[i].active = 0;
            work->stateD++;
            break;
        case 4:
            work->timerD = 60;
            work->stateD = 2;
            break;
        case 5:
        {
            // Waits until the animations of the parts are over
            s32 activeCount = 0;
            for (i = 0; i < 2; i++)
            {
                if (work->parts[i].active &&
                    !(work->parts[i].frame > work->durationsD[work->parts[i].animIndex]))
                {
                    activeCount++;
                }
            }
            if (activeCount == 0)
            {
                effDelete(entry);
                return;
            }
            break;
        }
    }
    for (i = 0; i < 2; i++)
    {
        if (work->parts[i].active)
            work->parts[i].frame += gp->gameSpeed;
    }

    f32 scaleX, scaleY, angleZ;
    fn_80061DA0(&work->target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &work->angleY, &angleZ, 0.0f, 0.5f);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8009CF50, entry);
}

// Draws from back to front: B and C at -10, D, then A from 10 on.
void fn_8009CF50(s32 cameraId, void * param)
{
    s32 i;
    EffEntry * entry = (EffEntry *) param;
    JigenDarknessWork * work = (JigenDarknessWork *) entry->userWork;
    Mtx34 base, temp, part, scaled, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(base, rotation, base);
    PSMTXScale(temp, work->scale, work->scale, 1.0f);
    PSMTXConcat(base, temp, scaled);

    if (work->scale != 0.0f)
    {
        for (i = 0; i < 6; i++)
        {
            if (work->particlesB[i].active && work->particlesB[i].frame > 0.0f)
            {
                PSMTXTrans(temp, work->particlesB[i].x, work->particlesB[i].y, -10.0f);
                PSMTXConcat(scaled, temp, temp);
                fn_8005F714(work->animIdB, temp, work->particlesB[i].frame - 1.0f);
            }
        }
    }
    if (work->scale != 0.0f && work->activeC)
    {
        PSMTXTrans(temp, 0.0f, 0.0f, -10.0f);
        PSMTXConcat(scaled, temp, temp);
        fn_8005F714(work->animIdC, temp, work->frameC - 1.0f);
    }
    // This layer has its own scale
    for (i = 0; i < 2; i++)
    {
        if (work->parts[i].active)
        {
            PSMTXTrans(temp, 0.0f, 0.0f, -10.0f);
            PSMTXConcat(base, temp, part);
            PSMTXScale(temp, work->parts[i].scale, work->parts[i].scale, 1.0f);
            PSMTXConcat(part, temp, part);
            PSMTXRotRad(DEG_TO_RAD(work->parts[i].angleZ), temp, 'z');
            PSMTXConcat(part, temp, part);
            fn_8005F714(work->animIdsD[work->parts[i].animIndex], part,
                        work->parts[i].frame - 1.0f);
        }
    }
    if (work->scale != 0.0f)
    {
        for (i = 0; i < 8; i++)
        {
            if (work->particlesA[i].active && work->particlesA[i].frame > 0.0f)
            {
                PSMTXTrans(temp, work->particlesA[i].x, work->particlesA[i].y, 0.1f * i + 10.0f);
                PSMTXConcat(scaled, temp, temp);
                fn_8005F714(work->animIdA, temp, work->particlesA[i].frame - 1.0f);
            }
        }
    }
}

}