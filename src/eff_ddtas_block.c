/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ s16 x; // in 1/8 units, like the next two
/* 0x02 */ s16 y;
/* 0x04 */ s16 z;
/* 0x06 */ s16 rotationX; // in degrees, like the next two
/* 0x08 */ s16 rotationY;
/* 0x0A */ s16 rotationZ;
/* 0x0C */ s8 velocityX;
/* 0x0D */ s8 velocityY;
/* 0x0E */ s8 velocityZ;
/* 0x0F */ s8 rotationSpeedX;
/* 0x10 */ s8 rotationSpeedY;
/* 0x11 */ s8 rotationSpeedZ;
/* 0x12 */ u8 unknown_0x12;
/* 0x13 */ s8 active;
} DdtasBlockPart;
SIZE_ASSERT(DdtasBlockPart, 0x14)

typedef struct
{
/* 0x000 */ s32 type;
/* 0x004 */ Vec3 position;
/* 0x010 */ f32 scale;
/* 0x014 */ s32 animId;
/* 0x018 */ s32 duration; // in frames
/* 0x01C */ s32 frame;
/* 0x020 */ DdtasBlockPart parts[144];
/* 0xB60 */ s32 count; // of parts in use
} DdtasBlockWork;
SIZE_ASSERT(DdtasBlockWork, 0xb64)
OFFSET_ASSERT(DdtasBlockWork, count, 0xb60)

void fn_800AAE30(EffEntry * entry);
void fn_800AAFB8(s32 cameraId, void * param);

// NOT_DECOMPILED fn_800AAA34

void fn_800AAE30(EffEntry * entry)
{
    DdtasBlockWork * work = (DdtasBlockWork *) entry->userWork;
    s32 i;
    s32 activeCount = 0;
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

    for (i = 0; i < work->count; i++)
    {
        if (work->parts[i].active)
        {
            activeCount++;
            work->parts[i].x += work->parts[i].velocityX;
            work->parts[i].y += work->parts[i].velocityY;
            work->parts[i].z += work->parts[i].velocityZ;
            work->parts[i].rotationX += work->parts[i].rotationSpeedX;
            work->parts[i].rotationY += work->parts[i].rotationSpeedY;
            work->parts[i].rotationZ += work->parts[i].rotationSpeedZ;
            if (work->parts[i].velocityY > -128)
                work->parts[i].velocityY--;
        }
    }
    if (activeCount == 0)
    {
        effDelete(entry);
        return;
    }
    work->frame++;

    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800AAFB8, entry);
}

void fn_800AAFB8(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    DdtasBlockWork * work = (DdtasBlockWork *) entry->userWork;
    Mtx34 base, temp, mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(base, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(base, rotation, base);
    PSMTXScale(temp, work->scale, work->scale, work->scale);
    PSMTXConcat(base, temp, base);
    for (s32 i = 0; i < work->count; i++)
    {
        if (work->parts[i].active)
        {
            PSMTXTrans(temp, 0.125f * work->parts[i].x, 0.125f * work->parts[i].y,
                       0.125f * work->parts[i].z);
            PSMTXConcat(base, temp, mtx);
            PSMTXRotRad(DEG_TO_RAD(work->parts[i].rotationZ), temp, 'z');
            PSMTXConcat(mtx, temp, mtx);
            PSMTXRotRad(DEG_TO_RAD(work->parts[i].rotationY), temp, 'y');
            PSMTXConcat(mtx, temp, mtx);
            PSMTXRotRad(DEG_TO_RAD(work->parts[i].rotationX), temp, 'x');
            PSMTXConcat(mtx, temp, mtx);
            fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
        }
    }
}

}