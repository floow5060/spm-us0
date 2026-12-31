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
/* 0x000 */ s32 type;
/* 0x004 */ s32 frame;
/* 0x008 */ s32 duration; // >= 1000 emits until soft deletion
/* 0x00C */ Vec3 position;
/* 0x018 */ f32 angle; // in degrees
/* 0x01C */ f32 scale;
/* 0x020 */ bool stopping;
/* 0x021 */ u8 unknown_0x21[0x24 - 0x21];
/* 0x024 */ Vec3 unknown_0x24;
/* 0x030 */ Vec3 unknown_0x30;
/* 0x03C */ BreathGroup16 groupA;
/* 0x24C */ BreathGroup8 groupB;
/* 0x35C */ BreathGroup8 groupC;
} KachikochiBreathWork;
SIZE_ASSERT(KachikochiBreathWork, 0x46c)
OFFSET_ASSERT(KachikochiBreathWork, groupB, 0x24c)
OFFSET_ASSERT(KachikochiBreathWork, groupC, 0x35c)

EffEntry * fn_800BF158(s32 type, s32 duration, f32 x, f32 y, f32 z, f32 scale);
void fn_800BF3C8(EffEntry * entry, f32 angle);
void fn_800BF470(EffEntry * entry);
void fn_800BFB4C(s32 cameraId, void * param);

EffEntry * fn_800BF158(s32 type, s32 duration, f32 x, f32 y, f32 z, f32 scale)
{
    s32 i;
    EffEntry * entry = fn_800615C4();
    entry->effName = "kachikochi_breath";
    KachikochiBreathWork * work =
        (KachikochiBreathWork *) __memAlloc(HEAP_EFFECT, sizeof(KachikochiBreathWork));
    entry->userWork = work;
    entry->mainFunc = fn_800BF470;
    entry->flags |= 2;
    if (duration <= 0)
        duration = 1000;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angle = 0.0f;
    work->type = type;
    work->scale = scale;
    work->duration = duration;
    work->frame = 0;
    work->stopping = false;
    fn_800BF3C8(entry, 0.0f);

    work->groupA.count = 9;
    work->groupB.count = 5;
    work->groupC.count = 5;
    work->scale *= 0.4f;
    for (i = 0; i < work->groupA.count; i++)
        work->groupA.particles[i].active = false;
    for (i = 0; i < work->groupB.count; i++)
        work->groupB.particles[i].active = false;
    for (i = 0; i < work->groupC.count; i++)
        work->groupC.particles[i].active = false;

    // Uses the animations of shinigami_cannon_sub.
    work->groupA.animId = fn_8005FB4C("sinigami_breath", "A");
    work->groupB.animId = fn_8005FB4C("sinigami_breath", "B");
    work->groupC.animId = fn_8005FB4C("sinigami_breath", "C");
    work->groupA.duration = (s32) fn_8005FD6C((u32) work->groupA.animId);
    work->groupB.duration = (s32) fn_8005FD6C((u32) work->groupB.animId);
    work->groupC.duration = (s32) fn_8005FD6C((u32) work->groupC.animId);
    work->groupA.spawnTimer = 0;
    work->groupB.spawnTimer = irand(4) + 4;
    work->groupC.spawnTimer = irand(4) + 4;
    return entry;
}

void fn_800BF3C8(EffEntry * entry, f32 angle)
{
    KachikochiBreathWork * work = (KachikochiBreathWork *) entry->userWork;
    f32 rad = PI * (angle / 180.0f);
    work->unknown_0x24.x = -cosf(rad);
    work->unknown_0x24.z = sinf(rad);
    work->unknown_0x30.x = -sinf(rad);
    work->unknown_0x30.z = cosf(rad);
    work->angle = angle;
}

void fn_800BF470(EffEntry * entry)
{
    KachikochiBreathWork * work = (KachikochiBreathWork *) entry->userWork;
    s32 i;
    s32 activeCount = 0;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->stopping = true;
    }
    if (work->duration < 1000 && work->frame > work->duration)
        work->stopping = true;
    if (!work->stopping)
    {
        if (--work->groupA.spawnTimer <= 0)
        {
            bool found = false;
            for (i = 0; i < work->groupA.count; i++)
            {
                if (!work->groupA.particles[i].active)
                {
                    found = true;
                    break;
                }
            }
            if (found)
            {
                f32 speed = 8.0f;
                f32 spread = frand(3.0f) - 1.5f;
                f32 vertical = 0.1f;
                f32 height = 0.0f;
                work->groupA.particles[i].active = true;
                work->groupA.particles[i].velocity.x =
                    speed * work->unknown_0x24.x + spread * work->unknown_0x30.x;
                work->groupA.particles[i].velocity.y = vertical;
                work->groupA.particles[i].velocity.z =
                    speed * work->unknown_0x24.z + spread * work->unknown_0x30.z;
                work->groupA.particles[i].angle = irand(360);
                work->groupA.particles[i].position.x = 0.0f;
                work->groupA.particles[i].position.y = height;
                work->groupA.particles[i].position.z = 0.0f;
                work->groupA.particles[i].frame = 0;
                work->groupA.spawnTimer = irand(2) + 2;
            }
        }
        if (--work->groupB.spawnTimer <= 0)
        {
            bool found = false;
            for (i = 0; i < work->groupB.count; i++)
            {
                if (!work->groupB.particles[i].active)
                {
                    found = true;
                    break;
                }
            }
            if (found)
            {
                f32 angle = 225.0f + irand(60);
                f32 magnitude = 0.2f * (irand(50) + 10);
                f32 speed = magnitude * -sinf(DEG_TO_RAD(angle));
                f32 vertical = magnitude * cosf(DEG_TO_RAD(angle));
                f32 spread = frand(6.0f) - 3.0f;
                work->groupB.particles[i].active = true;
                work->groupB.particles[i].velocity.x =
                    speed * work->unknown_0x24.x + spread * work->unknown_0x30.x;
                work->groupB.particles[i].velocity.y = vertical;
                work->groupB.particles[i].velocity.z =
                    speed * work->unknown_0x24.z + spread * work->unknown_0x30.z;
                work->groupB.particles[i].angle = irand(360);
                work->groupB.particles[i].position.x = 0.0f;
                work->groupB.particles[i].position.y = 0.0f;
                work->groupB.particles[i].position.z = 0.0f;
                work->groupB.particles[i].frame = 0;
                work->groupB.spawnTimer = irand(10) + 4;
            }
        }
        if (--work->groupC.spawnTimer <= 0)
        {
            bool found = false;
            for (i = 0; i < work->groupC.count; i++)
            {
                if (!work->groupC.particles[i].active)
                {
                    found = true;
                    break;
                }
            }
            if (found)
            {
                f32 angle = 225.0f + irand(60);
                f32 magnitude = 0.2f * (irand(50) + 10);
                f32 speed = magnitude * -sinf(DEG_TO_RAD(angle));
                f32 vertical = magnitude * cosf(DEG_TO_RAD(angle));
                f32 spread = frand(6.0f) - 3.0f;
                work->groupC.particles[i].active = true;
                work->groupC.particles[i].velocity.x =
                    speed * work->unknown_0x24.x + spread * work->unknown_0x30.x;
                work->groupC.particles[i].velocity.y = vertical;
                work->groupC.particles[i].velocity.z =
                    speed * work->unknown_0x24.z + spread * work->unknown_0x30.z;
                work->groupC.particles[i].angle = irand(360);
                work->groupC.particles[i].position.x = 0.0f;
                work->groupC.particles[i].position.y = 0.0f;
                work->groupC.particles[i].position.z = 0.0f;
                work->groupC.particles[i].frame = 0;
                work->groupC.spawnTimer = irand(10) + 4;
            }
        }
    }

    for (i = 0; i < work->groupA.count; i++)
    {
        if (!work->groupA.particles[i].active)
            continue;
        if (work->groupA.particles[i].frame > work->groupA.duration)
        {
            work->groupA.particles[i].active = false;
            continue;
        }
        updateBreathParticle(&work->groupA.particles[i], 0.995f, false);
        activeCount++;
    }

    for (i = 0; i < work->groupB.count; i++)
    {
        if (!work->groupB.particles[i].active)
            continue;
        if (work->groupB.particles[i].frame > work->groupB.duration)
        {
            work->groupB.particles[i].active = false;
            continue;
        }
        updateBreathParticle(&work->groupB.particles[i], 0.9f, false);
        activeCount++;
    }

    for (i = 0; i < work->groupC.count; i++)
    {
        if (!work->groupC.particles[i].active)
            continue;
        if (work->groupC.particles[i].frame > work->groupC.duration)
        {
            work->groupC.particles[i].active = false;
            continue;
        }
        updateBreathParticle(&work->groupC.particles[i], 0.9f, true);
        activeCount++;
    }

    if (work->stopping && activeCount == 0)
    {
        effDelete(entry);
        return;
    }
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800BFB4C, entry);
}

void fn_800BFB4C(s32 cameraId, void * param)
{
    (void) cameraId;
    s32 i;
    EffEntry * entry = (EffEntry *) param;
    KachikochiBreathWork * work = (KachikochiBreathWork *) entry->userWork;
    Mtx34 base, temp, mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(work->angle), rotation, 'y');
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXScale(temp, work->scale, work->scale, work->scale);
    PSMTXConcat(base, temp, base);

    for (i = 0; i < work->groupA.count; i++)
    {
        if (!work->groupA.particles[i].active)
            continue;
        drawBreathParticle(&work->groupA.particles[i], work->groupA.animId,
                           base, rotation, temp, mtx);
    }
    for (i = 0; i < work->groupB.count; i++)
    {
        if (!work->groupB.particles[i].active)
            continue;
        drawBreathParticle(&work->groupB.particles[i], work->groupB.animId,
                           base, rotation, temp, mtx);
    }
    for (i = 0; i < work->groupC.count; i++)
    {
        if (!work->groupC.particles[i].active)
            continue;
        drawBreathParticle(&work->groupC.particles[i], work->groupC.animId,
                           base, rotation, temp, mtx);
    }
}

}
