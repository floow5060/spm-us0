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

extern "C" {

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005FA50(s32 value);
void fn_800A4360(s32 cameraId, void * param);
void fn_800A48E0(s32 cameraId, void * param);

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);

typedef struct
{
/* 0x00 */ bool active;
/* 0x01 */ u8 unknown_0x1[3];
/* 0x04 */ f32 x; // relative to the effect, like y
/* 0x08 */ f32 y;
/* 0x0C */ s32 frame;
} ItemStarParticleB;
SIZE_ASSERT(ItemStarParticleB, 0x10)

typedef struct
{
/* 0x00 */ bool active;
/* 0x01 */ u8 unknown_0x1[3];
/* 0x04 */ f32 x; // relative to the effect, like y
/* 0x08 */ f32 y;
/* 0x0C */ f32 speedX;
/* 0x10 */ f32 speedY;
/* 0x14 */ s32 frame;
} ItemStarParticleC;
SIZE_ASSERT(ItemStarParticleC, 0x18)

typedef struct
{
/* 0x000 */ s32 type;
/* 0x004 */ Vec3 position;
/* 0x010 */ f32 scale;
/* 0x014 */ f32 angleZ;
/* 0x018 */ s32 animIdA;
/* 0x01C */ f32 offsetX; // relative to position, like offsetY
/* 0x020 */ f32 offsetY;
/* 0x024 */ f32 speedX;
/* 0x028 */ f32 speedY;
/* 0x02C */ s32 frameA;
/* 0x030 */ s32 durationA; // in frames
/* 0x034 */ s32 animIdB;
/* 0x038 */ s32 durationB; // in frames
/* 0x03C */ ItemStarParticleB particlesB[30];
/* 0x21C */ s32 timerB;
/* 0x220 */ s32 animIdC;
/* 0x224 */ s32 durationC; // in frames
/* 0x228 */ ItemStarParticleC particlesC[30];
/* 0x4F8 */ s32 timerC;
/* 0x4FC */ u8 unknown_0x4fc[0x518 - 0x4fc]; // not set here
} ItemStarWork;
SIZE_ASSERT(ItemStarWork, 0x518)
OFFSET_ASSERT(ItemStarWork, animIdC, 0x220)
OFFSET_ASSERT(ItemStarWork, timerC, 0x4f8)

typedef struct
{
/* 0x00 */ f32 x; // relative to the effect, like y
/* 0x04 */ f32 y;
/* 0x08 */ f32 speedX;
/* 0x0C */ f32 speedY;
} ItemStarSubPart;
SIZE_ASSERT(ItemStarSubPart, 0x10)

typedef struct
{
/* 0x00 */ s32 unknown_0x0; // not set here
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale;
/* 0x14 */ f32 angleZ;
/* 0x18 */ s32 animId;
/* 0x1C */ s32 duration; // in frames
/* 0x20 */ s32 frame;
/* 0x24 */ ItemStarSubPart parts[5];
} ItemStarSubWork;
SIZE_ASSERT(ItemStarSubWork, 0x74)

EffEntry * fn_800A3C5C(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800A3F20(EffEntry * entry);
EffEntry * fn_800A45E4(f32 x, f32 y, f32 z, f32 scale);
void fn_800A4750(EffEntry * entry);

// Type 1 is a separate, smaller effect.
EffEntry * fn_800A3C5C(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    s32 i;
    if (type == 1)
        return fn_800A45E4(x, y, z, scale);

    EffEntry * entry = fn_800615C4();
    entry->effName = "item_star";
    ItemStarWork * work = (ItemStarWork *) __memAlloc(HEAP_EFFECT, sizeof(ItemStarWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A3F20;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angleZ = 0.0f;
    work->scale = scale;
    work->animIdA = fn_8005FB4C("item_star", "A");
    work->animIdB = fn_8005FB4C("item_star", "B");
    work->animIdC = fn_8005FB4C("item_star", "C");
    work->durationA = 60;
    work->durationB = (s32) fn_8005FD6C((u32) work->animIdB);
    work->durationC = (s32) fn_8005FD6C((u32) work->animIdC);
    work->timerB = 0;
    work->timerC = 0;
    // The star reaches the effect position halfway through the animation.
    work->speedX = 9.0f;
    work->speedY = -9.0f;
    work->offsetX = 0.5f * (-work->speedX * work->durationA);
    work->offsetY = 0.5f * (-work->speedY * work->durationA);
    work->frameA = 0;
    for (i = 0; i < 30; i++)
        work->particlesB[i].active = false;
    for (i = 0; i < 30; i++)
        work->particlesC[i].active = false;
    return entry;
}

// The star leaves two kinds of particles behind. Those of layer C follow it slowly.
void fn_800A3F20(EffEntry * entry)
{
    s32 i;
    ItemStarWork * work = (ItemStarWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->frameA > work->durationA)
    {
        effDelete(entry);
        return;
    }
    work->offsetX += work->speedX;
    work->offsetY += work->speedY;
    work->frameA++;

    if (--work->timerB < 0)
    {
        work->timerB = 2;
        for (i = 0; i < 30; i++)
        {
            if (!work->particlesB[i].active)
            {
                work->particlesB[i].active = true;
                work->particlesB[i].frame = 0;
                work->particlesB[i].x = work->offsetX + (frand(30.0f) - 15.0f);
                work->particlesB[i].y = work->offsetY + (frand(30.0f) - 15.0f);
                break;
            }
        }
    }
    for (i = 0; i < 30; i++)
    {
        if (work->particlesB[i].active)
        {
            if (work->particlesB[i].frame > work->durationB)
                work->particlesB[i].active = false;
            else
                work->particlesB[i].frame++;
        }
    }

    if (--work->timerC < 0)
    {
        work->timerC = 2;
        for (i = 0; i < 30; i++)
        {
            if (!work->particlesC[i].active)
            {
                work->particlesC[i].active = true;
                work->particlesC[i].frame = 0;
                work->particlesC[i].x = work->offsetX + (frand(20.0f) - 10.0f);
                work->particlesC[i].y = work->offsetY + (frand(20.0f) - 10.0f);
                work->particlesC[i].speedX = 0.2f * work->speedX;
                work->particlesC[i].speedY = 0.2f * work->speedY;
                break;
            }
        }
    }
    for (i = 0; i < 30; i++)
    {
        if (work->particlesC[i].active)
        {
            if (work->particlesC[i].frame > work->durationC)
            {
                work->particlesC[i].active = false;
            }
            else
            {
                work->particlesC[i].x += work->particlesC[i].speedX;
                work->particlesC[i].y += work->particlesC[i].speedY;
                work->particlesC[i].frame++;
            }
        }
    }

    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A4360, entry);
}

void fn_800A4360(s32 cameraId, void * param)
{
    s32 i;
    EffEntry * entry = (EffEntry *) param;
    ItemStarWork * work = (ItemStarWork *) entry->userWork;
    Mtx34 base, temp, mtx, scale, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(base, rotation, base);
    PSMTXTrans(temp, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(base, temp, base);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), temp, 'z');
    PSMTXConcat(base, temp, base);
    // Scale each sprite around its own center.
    PSMTXScale(scale, work->scale, work->scale, 1.0f);
    fn_8005FA50(0);
    for (i = 0; i < 30; i++)
    {
        if (work->particlesB[i].active)
        {
            PSMTXTrans(temp, work->particlesB[i].x, work->particlesB[i].y, 0.0f);
            PSMTXConcat(base, temp, mtx);
            PSMTXConcat(mtx, scale, mtx);
            fn_8005F714(work->animIdB, mtx, (f32) (work->particlesB[i].frame - 1));
        }
    }
    for (i = 0; i < 30; i++)
    {
        if (work->particlesC[i].active)
        {
            PSMTXTrans(temp, work->particlesC[i].x, work->particlesC[i].y, 0.0f);
            PSMTXConcat(base, temp, mtx);
            PSMTXConcat(mtx, scale, mtx);
            fn_8005F714(work->animIdC, mtx, (f32) (work->particlesC[i].frame - 1));
        }
    }
    PSMTXTrans(temp, work->offsetX, work->offsetY, 0.0f);
    PSMTXConcat(base, temp, mtx);
    PSMTXConcat(mtx, scale, mtx);
    fn_8005F714(work->animIdA, mtx, (f32) (work->frameA - 1));
    fn_8005FA50(-1);
}

EffEntry * fn_800A45E4(f32 x, f32 y, f32 z, f32 scale)
{
    s32 i;
    EffEntry * entry = fn_800615C4();
    // The original uses the name of another effect here
    entry->effName = "item_blizzardSub1";
    ItemStarSubWork * work = (ItemStarSubWork *) __memAlloc(HEAP_EFFECT, sizeof(ItemStarSubWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A4750;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->angleZ = 0.0f;
    work->animId = fn_8005FB4C("item_star", "D");
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0;
    for (i = 0; i < 5; i++)
    {
        work->parts[i].x = 0.0f;
        work->parts[i].y = 0.0f;
        work->parts[i].speedX = 2.0f * (frand(3.0f) - 1.5f);
        work->parts[i].speedY = 0.6f * (3.0f + frand(2.0f));
    }
    return entry;
}

void fn_800A4750(EffEntry * entry)
{
    s32 i;
    ItemStarSubWork * work = (ItemStarSubWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->frame > work->duration)
    {
        effDelete(entry);
        return;
    }
    for (i = 0; i < 5; i++)
    {
        work->parts[i].x += work->parts[i].speedX;
        work->parts[i].y += work->parts[i].speedY;
        work->parts[i].speedY -= 0.1f;
    }
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A48E0, entry);
}

void fn_800A48E0(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ItemStarSubWork * work = (ItemStarSubWork *) entry->userWork;
    Mtx34 base, temp, mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(base, rotation, base);
    PSMTXTrans(temp, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(base, temp, base);
    PSMTXScale(temp, work->scale, work->scale, 1.0f);
    PSMTXConcat(base, temp, base);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), temp, 'z');
    PSMTXConcat(base, temp, base);
    fn_8005FA50(0);
    for (s32 i = 0; i < 5; i++)
    {
        PSMTXTrans(temp, work->parts[i].x, work->parts[i].y, 0.0f);
        PSMTXConcat(base, temp, mtx);
        fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    }
    fn_8005FA50(-1);
}

}