/*
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

#include <msl/math.h>
#include <spm/dispdrv.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005F998(GXColor color);

typedef struct
{
/* 0x00 */ s8 active;
/* 0x01 */ s8 mode; // 0 burning, 1 and 2 while the fire goes out
/* 0x02 */ s8 age; // in frames
/* 0x03 */ u8 alpha;
/* 0x04 */ f32 y; // relative to the effect
/* 0x08 */ f32 speedY;
/* 0x0C */ f32 scale;
/* 0x10 */ f32 maxScale;
/* 0x14 */ f32 angleZ; // in degrees
/* 0x18 */ f32 angleSpeed;
} EventFireFlame;
SIZE_ASSERT(EventFireFlame, 0x1c)

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale;
/* 0x14 */ s32 timer;
/* 0x18 */ bool stopping;
/* 0x19 */ u8 unknown_0x19[3];
/* 0x1C */ s32 stopCount;
/* 0x20 */ s32 animIdA;
/* 0x24 */ EventFireFlame flames[3];
/* 0x78 */ s32 animIdB;
/* 0x7C */ s16 frame;
/* 0x7E */ u8 unknown_0x7e[2];
/* 0x80 */ f32 offsetYB; // of the picture with animIdB
/* 0x84 */ f32 scaleB;
} EventFireBurstWork;
SIZE_ASSERT(EventFireBurstWork, 0x88)
OFFSET_ASSERT(EventFireBurstWork, animIdB, 0x78)

EffEntry * fn_800D1154(s32 type, f32 x, f32 y, f32 z, f32 scale, s32 unused);
void fn_800D1298(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_800D12CC(EffEntry * entry, f32 * x, f32 * y, f32 * z);
void fn_800D12EC(EffEntry * entry, f32 scale);
void fn_800D12F8(EffEntry * entry);
void fn_800D17D4(s32 cameraId, void * param);

EffEntry * fn_800D1154(s32 type, f32 x, f32 y, f32 z, f32 scale, s32 unused)
{
    // The shell kick passes a second integer argument, always zero in US0.
    (void) unused;
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_fire";
    entry->count = 1;
    EventFireBurstWork * work =
        (EventFireBurstWork *) __memAlloc(HEAP_EFFECT, sizeof(EventFireBurstWork));
    entry->userWork = work;
    entry->mainFunc = fn_800D12F8;
    entry->flags |= 2;
    work->type = type;
    work->position = (Vec3) {x, y, z};
    work->scale = scale;
    work->timer = 0;
    work->animIdA = fn_8005FB4C("event_fire", "A");
    work->animIdB = fn_8005FB4C("event_fire", "B");
    for (s32 i = 0; i < 3; i++)
        work->flames[i].active = 0;
    work->frame = 0;
    work->offsetYB = 10.0f;
    work->scaleB = 2.2f;
    work->stopCount = 0;
    return entry;
}

void fn_800D1298(EffEntry * entry, f32 x, f32 y, f32 z)
{
    EventFireBurstWork * work = (EventFireBurstWork *) entry->userWork;
    work->position = (Vec3) {x, y, z};
}

void fn_800D12CC(EffEntry * entry, f32 * x, f32 * y, f32 * z)
{
    EventFireBurstWork * work = (EventFireBurstWork *) entry->userWork;
    *x = work->position.x;
    *y = work->position.y;
    *z = work->position.z;
}

void fn_800D12EC(EffEntry * entry, f32 scale)
{
    ((EventFireBurstWork *) entry->userWork)->scale = scale;
}

// After a soft delete, two last flames start. The effect ends when all flames are gone.
void fn_800D12F8(EffEntry * entry)
{
    EventFireBurstWork * work = (EventFireBurstWork *) entry->userWork;
    s32 activeCount = 0;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->stopping = true;
        work->timer = 0;
    }

    if (--work->timer < 0)
    {
        for (s32 i = 0; i < 3; i++)
        {
            if (!work->flames[i].active)
            {
                work->flames[i].active = 1;
                if (work->stopping)
                {
                    if (work->stopCount == 0)
                    {
                        work->flames[i].mode = 1;
                        work->flames[i].angleZ = frand(360.0f);
                        work->flames[i].angleSpeed = 360.0f / 7.0f;
                        work->flames[i].y = work->offsetYB;
                        work->flames[i].speedY = 0.0f;
                        work->flames[i].maxScale = 7.0f;
                        work->flames[i].age = 0;
                        work->flames[i].alpha = 255;
                    }
                    else if (work->stopCount == 1)
                    {
                        work->flames[i].mode = 2;
                        work->flames[i].angleZ = frand(360.0f);
                        work->flames[i].angleSpeed = -18.0f;
                        work->flames[i].y = work->offsetYB;
                        work->flames[i].speedY = 0.0f;
                        work->flames[i].maxScale = 4.0f;
                        work->flames[i].age = 0;
                        work->flames[i].alpha = 255;
                    }
                    work->stopCount++;
                    // No more flames after the second one
                    if (work->stopCount >= 2)
                        work->timer = 100000;
                }
                else
                {
                    work->flames[i].mode = 0;
                    work->flames[i].angleZ = frand(360.0f);
                    work->flames[i].angleSpeed = 5.0f + frand(10.0f);
                    if (irand(1))
                        work->flames[i].angleSpeed *= -1.0f;
                    work->flames[i].y = 0.0f;
                    work->flames[i].speedY = 2.0f * ((10.0f + frand(5.0f)) / 20.0f);
                    work->flames[i].maxScale = 1.0f + frand(0.5f);
                    work->flames[i].age = 0;
                    work->flames[i].alpha = 255;
                    work->timer = 8;
                }
                break;
            }
        }
    }

    // The second picture pulsates between 1.5 and 2.9
    work->scaleB = (1.5f - 2.2f) * cosf(PI / 2.0f * work->frame / 5.0f) + 2.2f;
    work->offsetYB = 10.0f;
    work->frame++;

    for (s32 i = 0; i < 3; i++)
    {
        if (!work->flames[i].active)
            continue;
        switch (work->flames[i].mode)
        {
            case 0:
                if (work->flames[i].age >= 20)
                {
                    work->flames[i].active = 0;
                    continue;
                }
                if (work->flames[i].age < 5)
                {
                    work->flames[i].scale =
                        0.5f + (work->flames[i].maxScale - 0.5f) * work->flames[i].age / 5.0f;
                }
                else
                {
                    work->flames[i].scale =
                        work->flames[i].maxScale * (1.0f - (work->flames[i].age - 5) / 15.0f);
                }
                break;
            case 1:
                if (work->flames[i].age >= 7)
                {
                    work->flames[i].active = 0;
                    continue;
                }
                work->flames[i].scale =
                    1.0f + (work->flames[i].maxScale - 1.0f) * work->flames[i].age / 7.0f;
                work->flames[i].alpha = (u8) (255.0f - 255.0f * work->flames[i].age / 7.0f);
                break;
            case 2:
                if (work->flames[i].age >= 20)
                {
                    work->flames[i].active = 0;
                    continue;
                }
                if (work->flames[i].age <= 1)
                {
                    work->flames[i].scale =
                        (work->flames[i].maxScale - 1.0f) * work->flames[i].age + 1.0f;
                }
                else
                {
                    work->flames[i].scale =
                        work->flames[i].maxScale * (1.0f - (work->flames[i].age - 1) / 19.0f);
                }
                break;
        }
        activeCount++;
        work->flames[i].y += work->flames[i].speedY;
        work->flames[i].angleZ += work->flames[i].angleSpeed;
        work->flames[i].age++;
    }

    if (work->stopping && activeCount == 0)
    {
        effDelete(entry);
        return;
    }
    if (work->scale > 0.0f)
        dispEntry(CAM_ID_3D, 10, dispCalcZ(&work->position), fn_800D17D4, entry);
}

void fn_800D17D4(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EventFireBurstWork * work = (EventFireBurstWork *) entry->userWork;
    Mtx34 base, temp, mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(base, rotation, base);
    for (s32 i = 0; i < 3; i++)
    {
        if (work->flames[i].active)
        {
            PSMTXTrans(temp, 0.0f, work->flames[i].y, 0.0f);
            PSMTXConcat(base, temp, mtx);
            PSMTXScale(temp, work->scale * work->flames[i].scale,
                       work->scale * work->flames[i].scale, 1.0f);
            PSMTXConcat(mtx, temp, mtx);
            PSMTXRotRad(DEG_TO_RAD(work->flames[i].angleZ), temp, 'z');
            PSMTXConcat(mtx, temp, mtx);
            fn_8005F998((GXColor) {255, 255, 255, work->flames[i].alpha});
            fn_8005F714(work->animIdA, mtx, 0.0f);
        }
    }
    fn_8005F998((GXColor) {255, 255, 255, 255});
    PSMTXTrans(temp, 0.0f, work->offsetYB, 0.0f);
    PSMTXConcat(base, temp, mtx);
    PSMTXScale(temp, work->scaleB * work->scale, work->scaleB * work->scale, 1.0f);
    PSMTXConcat(mtx, temp, mtx);
    fn_8005F714(work->animIdB, mtx, 0.0f);
}

}
