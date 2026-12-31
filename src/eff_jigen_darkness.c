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
#include <spm/spmario.h>
#include <wii/gx.h>
#include <spm/gxsub.h>

extern "C" {

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
double tan(double angle);
void fn_8009BF78(s32 cameraId, void * param);

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);

typedef struct
{
/* 0x00 */ s32 active;
/* 0x04 */ f32 frame; // negative during the initial delay
/* 0x08 */ f32 x; // relative to the effect, like y
/* 0x0C */ f32 y;
/* 0x10 */ f32 speedX;
/* 0x14 */ f32 speedY;
} JigenDarknessParticle;
SIZE_ASSERT(JigenDarknessParticle, 0x18)

typedef struct
{
/* 0x00 */ s32 active;
/* 0x04 */ f32 frame;
/* 0x08 */ f32 scale;
/* 0x0C */ f32 angleZ; // in degrees
/* 0x10 */ s32 animIndex; // into animIdsD and durationsD
} JigenDarknessPart;
SIZE_ASSERT(JigenDarknessPart, 0x14)

typedef struct
{
/* 0x00 */ s32 active;
/* 0x04 */ f32 frame; // negative during the initial delay
/* 0x08 */ f32 x; // relative to the effect, like y
/* 0x0C */ f32 y;
/* 0x10 */ f32 radius;
/* 0x14 */ f32 radiusSpeed;
/* 0x18 */ f32 angle; // in degrees
/* 0x1C */ f32 angleSpeed;
} JigenDarknessParticleE;
SIZE_ASSERT(JigenDarknessParticleE, 0x20)

typedef struct
{
/* 0x00 */ u8 unknown_0x0[4];
/* 0x04 */ s32 active;
/* 0x08 */ f32 frame;
/* 0x0C */ f32 x; // relative to the effect, like y
/* 0x10 */ f32 y;
/* 0x14 */ f32 radius;
/* 0x18 */ f32 radiusSpeed;
/* 0x1C */ f32 angle; // in degrees
} JigenDarknessParticleF;
SIZE_ASSERT(JigenDarknessParticleF, 0x20)

typedef struct
{
/* 0x000 */ s32 type;
/* 0x004 */ f32 scale; // starts at 3
/* 0x008 */ bool stopping;
/* 0x009 */ u8 unknown_0x9[3];
/* 0x00C */ Vec3 position;
/* 0x018 */ s32 state;
/* 0x01C */ s32 timer;
/* 0x020 */ s32 animIdA;
/* 0x024 */ f32 durationA; // in frames
/* 0x028 */ s32 restartsA;
/* 0x02C */ s32 stateA;
/* 0x030 */ JigenDarknessParticle particlesA[8];
/* 0x0F0 */ s32 animIdB;
/* 0x0F4 */ f32 durationB; // in frames
/* 0x0F8 */ s32 restartsB;
/* 0x0FC */ s32 stateB;
/* 0x100 */ JigenDarknessParticle particlesB[6];
/* 0x190 */ s32 animIdC;
/* 0x194 */ f32 durationC; // in frames
/* 0x198 */ s32 activeC;
/* 0x19C */ f32 frameC;
/* 0x1A0 */ s32 animIdsD[2];
/* 0x1A8 */ f32 durationsD[2]; // in frames
/* 0x1B0 */ s32 timerD;
/* 0x1B4 */ s32 stateD;
/* 0x1B8 */ s32 startsD;
/* 0x1BC */ JigenDarknessPart parts[2];
/* 0x1E4 */ s32 animIdE;
/* 0x1E8 */ f32 durationE; // in frames
/* 0x1EC */ s32 stateE;
/* 0x1F0 */ s32 restartsE;
/* 0x1F4 */ JigenDarknessParticleE particlesE[8];
/* 0x2F4 */ s32 animIdF;
/* 0x2F8 */ f32 durationF; // that of animation E
/* 0x2FC */ s32 stateF;
/* 0x300 */ s32 finishedF;
/* 0x304 */ JigenDarknessParticleF particlesF[16];
/* 0x504 */ bool flashActive;
/* 0x505 */ GXColor flashColor;
/* 0x509 */ u8 unknown_0x509[3];
/* 0x50C */ f32 flashFrame;
} JigenDarknessWork;
SIZE_ASSERT(JigenDarknessWork, 0x510)
OFFSET_ASSERT(JigenDarknessWork, animIdE, 0x1e4)
OFFSET_ASSERT(JigenDarknessWork, animIdF, 0x2f4)
OFFSET_ASSERT(JigenDarknessWork, flashActive, 0x504)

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

static inline void startPart(JigenDarknessPart * part)
{
    part->active = 1;
    part->frame = 0.0f;
    part->scale = 3.0f + frand(3.0f);
    part->angleZ = (f32) (irand(3) * 90);
    part->animIndex = irand(1);
}

// A random start on a circle. The particle turns and moves inwards.
static inline void setParticleMotionE(JigenDarknessParticleE * particle)
{
    particle->radius = 60.0f + frand(60.0f);
    particle->radiusSpeed = -1.3f;
    particle->angle = frand(360.0f);
    particle->angleSpeed = -5.0f;
}

EffEntry * fn_8009AFBC(s32 type, f32 x, f32 y, f32 z);
void fn_8009B44C(EffEntry * entry);

EffEntry * fn_8009AFBC(s32 type, f32 x, f32 y, f32 z)
{
    s32 i;
    EffEntry * entry = fn_800615C4();
    entry->effName = "jigen_darkness";
    JigenDarknessWork * work =
        (JigenDarknessWork *) __memAlloc(HEAP_EFFECT, sizeof(JigenDarknessWork));
    entry->userWork = work;
    entry->mainFunc = fn_8009B44C;
    entry->flags |= 2;
    work->type = type;
    work->stopping = false;
    work->scale = 3.0f;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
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

    work->animIdE = fn_8005FB4C("jigen_derkness", "E");
    work->durationE = (f32) (s32) fn_8005FD6C((u32) work->animIdE);
    work->restartsE = 0;
    work->stateE = 0;
    for (i = 0; i < 8; i++)
    {
        work->particlesE[i].active = 0;
        setParticleMotionE(&work->particlesE[i]);
        work->particlesE[i].frame = (f32) (-i * 10);
    }

    work->animIdF = fn_8005FB4C("jigen_derkness", "F");
    // The original uses the duration of animation E here
    work->durationF = (f32) (s32) fn_8005FD6C((u32) work->animIdE);
    work->stateF = 0;
    work->finishedF = 0;
    for (i = 0; i < 16; i++)
    {
        work->particlesF[i].active = 0;
        work->particlesF[i].radius = 5.0f + frand(30.0f);
        work->particlesF[i].radiusSpeed = 6.0f + frand(8.0f);
        work->particlesF[i].angle = frand(360.0f);
        work->particlesF[i].frame = 0.0f;
    }
    work->flashActive = false;
    work->flashFrame = 0.0f;
    return entry;
}

// Type 0 builds the darkness up step by step. The other types let it burst.
void fn_8009B44C(EffEntry * entry)
{
    s32 i;
    JigenDarknessWork * work = (JigenDarknessWork *) entry->userWork;
    if (work->type == 0)
    {
        if (entry->flags & EFF_FLAG_SOFT_DELETED)
        {
            entry->flags &= ~EFF_FLAG_SOFT_DELETED;
            work->stopping = true;
        }
        if (work->stopping)
        {
            work->scale -= 1.0f / 60.0f;
            if (work->scale <= 0.0f)
            {
                work->stateD = 5;
                work->scale = 0.0f;
            }
        }
        switch (work->state)
        {
            case 0:
                if (work->restartsA >= 8 && work->restartsB >= 6)
                {
                    work->activeC = 1;
                    work->state++;
                }
                break;
            case 1:
                work->stateD = 1;
                work->state++;
                break;
            case 2:
                if (work->startsD >= 1)
                {
                    work->stateE = 1;
                    work->state++;
                }
                break;
        }
    }
    else
    {
        if (entry->flags & EFF_FLAG_SOFT_DELETED)
        {
            entry->flags &= ~EFF_FLAG_SOFT_DELETED;
            effDelete(entry);
            return;
        }
        switch (work->state)
        {
            case 0:
                work->stateA = 1;
                work->stateB = 1;
                work->activeC = 0;
                work->stateD = 3;
                work->stateE = 3;
                work->stateF = 1;
                work->state++;
                work->timer = 180;
                work->flashActive = true;
                break;
            case 1:
                if (work->timer > 0)
                    work->timer--;
                else
                    work->stateD = 5;
                break;
        }
    }

    // One red frame, then white that fades out within 60 frames
    if (work->flashActive)
    {
        if (work->flashFrame == 0.0f)
            work->flashColor = (GXColor) {255, 0, 0, 255};
        else
            work->flashColor = (GXColor) {255, 255, 255, 255};
        if (work->flashFrame < 60.0f)
            work->flashColor.a = (u8) (255.0f - 255.0f * work->flashFrame / 60.0f);
        else
            work->flashColor.a = 0;
        work->flashFrame += gp->gameSpeed;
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
            startPart(&work->parts[0]);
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
                        startPart(&work->parts[i]);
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
        {
            if (work->parts[i].frame > work->durationsD[work->parts[i].animIndex])
                work->parts[i].active = 0;
            else
                work->parts[i].frame += gp->gameSpeed;
        }
    }

    switch (work->stateE)
    {
        case 0:
            break;
        case 1:
            for (i = 0; i < 8; i++)
                work->particlesE[i].active = 1;
            work->stateE++;
            break;
        case 2:
            for (i = 0; i < 8; i++)
            {
                if (work->particlesE[i].frame > work->durationE)
                {
                    setParticleMotionE(&work->particlesE[i]);
                    work->particlesE[i].frame = 0.0f;
                    work->restartsE++;
                }
                work->particlesE[i].frame += gp->gameSpeed;
                if (work->particlesE[i].frame > 0.0f)
                {
                    f32 sine, cosine;
                    sincosf(work->particlesE[i].angle, &sine, &cosine);
                    work->particlesE[i].x = sine * work->particlesE[i].radius;
                    work->particlesE[i].y = cosine * work->particlesE[i].radius;
                    work->particlesE[i].angle += gp->gameSpeed * work->particlesE[i].angleSpeed;
                    if (work->particlesE[i].radius > 0.0f)
                    {
                        work->particlesE[i].radius +=
                            gp->gameSpeed * work->particlesE[i].radiusSpeed;
                    }
                }
            }
            break;
        case 3:
            for (i = 0; i < 8; i++)
                work->particlesE[i].active = 0;
            work->stateE++;
            break;
    }

    switch (work->stateF)
    {
        case 0:
            break;
        case 1:
            for (i = 0; i < 16; i++)
                work->particlesF[i].active = 1;
            work->stateF++;
            break;
        case 2:
            for (i = 0; i < 16; i++)
            {
                if (work->particlesF[i].frame > work->durationF)
                {
                    work->particlesF[i].active = 0;
                    work->finishedF++;
                }
                work->particlesF[i].frame += gp->gameSpeed;
                if (work->particlesF[i].frame > 0.0f)
                {
                    f32 sine, cosine;
                    sincosf(work->particlesF[i].angle, &sine, &cosine);
                    work->particlesF[i].x = sine * work->particlesF[i].radius;
                    work->particlesF[i].y = cosine * work->particlesF[i].radius;
                    work->particlesF[i].radius += gp->gameSpeed * work->particlesF[i].radiusSpeed;
                }
            }
            if (work->finishedF == 16)
                work->stateF++;
            break;
        case 3:
            for (i = 0; i < 16; i++)
                work->particlesF[i].active = 0;
            work->stateF++;
            break;
    }

    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8009BF78, entry);
}

void fn_8009BF78(s32 cameraId, void * param)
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
    if (work->scale != 0.0f && work->activeC)
    {
        PSMTXTrans(temp, 0.0f, 0.0f, -10.0f);
        PSMTXConcat(scaled, temp, temp);
        fn_8005F714(work->animIdC, temp, work->frameC - 1.0f);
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
    if (work->scale != 0.0f)
    {
        for (i = 0; i < 8; i++)
        {
            if (work->particlesE[i].active && work->particlesE[i].frame > 0.0f)
            {
                PSMTXTrans(temp, work->particlesE[i].x, work->particlesE[i].y, 10.0f);
                PSMTXConcat(scaled, temp, temp);
                fn_8005F714(work->animIdE, temp, work->particlesE[i].frame - 1.0f);
            }
        }
    }

    // The flash covers the whole screen. Its alpha is 0 before it starts and after it ends.
    if (work->scale != 0.0f)
    {
        CamEntry * cam = camGetPtr(cameraId);
        GXColor color = work->flashColor;
        f32 width = 608.0f;
        f32 height = 480.0f;
        gxsubInit_Cam(cam);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetZCompLoc(true);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetZMode(false, GX_ALWAYS, false);
        GXSetChanMatColor(GX_COLOR0A0, color);
        if (cam->projectionType == GX_PERSPECTIVE)
        {
            // The distance at which 480 units fill the height of the picture
            PSMTXTrans(temp, 0.0f, 0.0f,
                       -height / 2.0f / (f32) tan(DEG_TO_RAD(cam->fovY / 2.0f)));
        }
        else
        {
            PSMTXTrans(temp, 0.0f, 0.0f, -100.0f);
            PSMTXScale(part, (cam->right - cam->left) / width, (cam->top - cam->bottom) / height,
                       1.0f);
            PSMTXConcat(temp, part, temp);
        }
        GXLoadPosMtxImm(temp, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
        GXPosition3f32(width / 2.0f, -height / 2.0f, 0.0f);
        GXPosition3f32(width / 2.0f, height / 2.0f, 0.0f);
        GXPosition3f32(-width / 2.0f, height / 2.0f, 0.0f);
        GXEnd();
    }

    if (work->scale != 0.0f)
    {
        for (i = 0; i < 16; i++)
        {
            if (work->particlesF[i].active && work->particlesF[i].frame > 0.0f)
            {
                PSMTXTrans(temp, work->particlesF[i].x, work->particlesF[i].y, 10.0f);
                PSMTXConcat(base, temp, temp);
                fn_8005F714(work->animIdF, temp, work->particlesF[i].frame - 1.0f);
            }
        }
    }
}

}