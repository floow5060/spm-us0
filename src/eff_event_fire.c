/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/spmario.h>
#include <spm/offscreendrv.h>
#include <wii/gx/GXFrameBuf.h>
#include <msl/string.h>
#include <msl/math.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
s32 fn_800632E4();
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ s16 active;
/* 0x02 */ s16 age; // in frames
/* 0x04 */ f32 y; // above the effect
/* 0x08 */ f32 speed;
/* 0x0C */ f32 size;
/* 0x10 */ f32 maxSize;
/* 0x14 */ f32 rotation; // in degrees
/* 0x18 */ f32 rotationSpeed;
} EventFireParticle;
SIZE_ASSERT(EventFireParticle, 0x1c)

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale;
/* 0x14 */ s16 timer; // until the next particle
/* 0x16 */ s16 billboard; // turns towards the camera, only in map ls1_01
/* 0x18 */ bool stopping;
/* 0x19 */ u8 unknown_0x19[3];
/* 0x1C */ s32 duration; // in frames, 10000 or more means no limit
/* 0x20 */ s32 animIdA;
/* 0x24 */ s32 animIdB; // 0 for type 0
/* 0x28 */ EventFireParticle particles[3];
/* 0x7C */ s32 animIdC;
/* 0x80 */ s16 frame;
/* 0x82 */ u8 unknown_0x82[2];
/* 0x84 */ f32 height; // of layer C
/* 0x88 */ f32 size; // of layer C
} EventFireWork;
SIZE_ASSERT(EventFireWork, 0x8c)
OFFSET_ASSERT(EventFireWork, particles, 0x28)
OFFSET_ASSERT(EventFireWork, animIdC, 0x7c)

EffEntry * fn_800A51B0(s32 type, s32 duration, f32 x, f32 y, f32 z, f32 scale);
void fn_800A5394(EffEntry * entry);
void fn_800A56C8(s32 cameraId, void * param);
void fn_800A5938(s32 cameraId, void * param);

EffEntry * fn_800A51B0(s32 type, s32 duration, f32 x, f32 y, f32 z, f32 scale)
{
    s32 i;
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_fire";
    entry->count = 1;
    EventFireWork * work = (EventFireWork *) __memAlloc(HEAP_EFFECT, sizeof(EventFireWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A5394;
    entry->flags |= 2;
    work->type = type;
    work->position = (Vec3) {x, y, z};
    work->scale = scale;
    work->timer = 0;
    if (duration <= 0)
        duration = 10000;
    work->duration = duration;
    if (type == 0)
    {
        work->animIdA = fn_8005FB4C("event_fire", "A");
        work->animIdB = 0;
        work->animIdC = fn_8005FB4C("event_fire", "B");
    }
    else
    {
        work->animIdA = fn_8005FB4C("map_shadowflare", "A");
        work->animIdB = fn_8005FB4C("map_shadowflare", "B");
        work->animIdC = fn_8005FB4C("map_shadowflare", "C");
    }
    for (i = 0; i < 3; i++)
        work->particles[i].active = 0;
    work->frame = 0;
    work->height = 10.0f;
    work->size = 2.2f;
    work->billboard = 0;
    if (strcmp(gp->mapName, "ls1_01") == 0)
        work->billboard = 1;
    return entry;
}

void fn_800A5394(EffEntry * entry)
{
    s32 i;
    EventFireWork * work = (EventFireWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->stopping = true;
    }
    if (work->duration < 10000 && work->frame > work->duration)
        work->stopping = true;

    if (--work->timer < 0)
    {
        for (i = 0; i < 3; i++)
        {
            if (!work->particles[i].active)
            {
                work->particles[i].active = 1;
                work->particles[i].rotation = frand(360.0f);
                work->particles[i].rotationSpeed = 0.5f * (5.0f + frand(10.0f));
                if (irand(1))
                    work->particles[i].rotationSpeed *= -1.0f;
                work->particles[i].y = 0.0f;
                work->particles[i].speed = 2.0f * ((10.0f + frand(5.0f)) / 40.0f);
                work->particles[i].maxSize = 1.0f + frand(0.5f);
                work->particles[i].age = 0;
                work->timer = 16;
                break;
            }
        }
    }

    // Layer C pulses every 40 frames.
    const f32 minSize = 1.5f;
    const f32 centerSize = 2.2f;
    work->size = (minSize - centerSize) * cosf((PI / 2.0f) * work->frame / 10.0f) + centerSize;
    work->height = 10.0f;
    work->frame++;

    for (i = 0; i < 3; i++)
    {
        if (!work->particles[i].active)
            continue;
        if (work->particles[i].age >= 40)
        {
            work->particles[i].active = 0;
            continue;
        }
        // Grows for 10 frames, then shrinks for 30
        if (work->particles[i].age < 10)
        {
            work->particles[i].size =
                0.1f * ((work->particles[i].maxSize - 0.5f) * work->particles[i].age) + 0.5f;
        }
        else
        {
            work->particles[i].size =
                work->particles[i].maxSize * (1.0f - (work->particles[i].age - 10) / 30.0f);
        }
        work->particles[i].y += work->particles[i].speed;
        work->particles[i].rotation += work->particles[i].rotationSpeed;
        work->particles[i].age++;
    }

    if (work->stopping)
    {
        work->scale -= 1.0f / 60.0f;
        if (work->scale <= 0.0f)
        {
            effDelete(entry);
            return;
        }
    }
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&work->position), fn_800A56C8, entry);
    if (fn_800632E4() >= 0)
        dispEntry(CAM_ID_1, 13, dispCalcZ(&work->position), fn_800A5938, entry);
}

static inline void drawFireParticle(const EventFireParticle * particle, const s32 & animId,
                                    Mtx34 base, Mtx34 temp, Mtx34 mtx)
{
    PSMTXTrans(temp, 0.0f, particle->y, 0.0f);
    PSMTXConcat(base, temp, mtx);
    PSMTXScale(temp, particle->size, particle->size, 1.0f);
    PSMTXConcat(mtx, temp, mtx);
    PSMTXRotRad(DEG_TO_RAD(particle->rotation), temp, 'z');
    PSMTXConcat(mtx, temp, mtx);
    fn_8005F714(animId, mtx, 0.0f);
}

void fn_800A56C8(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EventFireWork * work = (EventFireWork *) entry->userWork;
    s32 i;
    Mtx34 base, temp, mtx, rotation;
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    if (work->billboard)
    {
        PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
        PSMTXConcat(base, rotation, base);
    }
    PSMTXScale(temp, work->scale, work->scale, 1.0f);
    PSMTXConcat(base, temp, base);

    if (work->type != 0)
    {
        for (i = 0; i < 3; i++)
        {
            if (work->particles[i].active)
                drawFireParticle(&work->particles[i], work->animIdB, base, temp, mtx);
        }
    }
    for (i = 0; i < 3; i++)
    {
        if (work->particles[i].active)
            drawFireParticle(&work->particles[i], work->animIdA, base, temp, mtx);
    }

    PSMTXTrans(temp, 0.0f, work->height, 0.0f);
    PSMTXConcat(base, temp, mtx);
    PSMTXScale(temp, work->size, work->size, 1.0f);
    PSMTXConcat(mtx, temp, mtx);
    fn_8005F714(work->animIdC, mtx, 0.0f);
}

void fn_800A5938(s32 cameraId, void * param)
{
    if (fn_800632E4() != -1)
    {
        u16 left, top, right, bottom;
        sysWaitDrawSync();
        GXClearBoundingBox();
        fn_800A56C8(cameraId, param);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &top, &right, &bottom);
        offscreenAddBoundingBox(fn_800632E4(), left, top, right, bottom);
    }
}

}