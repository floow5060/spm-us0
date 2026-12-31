#pragma once

#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

// Shared reconstruction for effects that face the camera and play animation A once.
typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ f32 scale;
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration;
/* 0x18 */ s32 type;
/* 0x1C */ s32 animId;
} BillboardWork;
SIZE_ASSERT(BillboardWork, 0x20)

static inline EffEntry * createBillboard(EffEntry * entry, const char * name, EffFunc * mainFunc,
                                        s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    entry->effName = name;
    BillboardWork * work = (BillboardWork *) __memAlloc(HEAP_EFFECT, sizeof(BillboardWork));
    entry->userWork = work;
    entry->mainFunc = mainFunc;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->animId = fn_8005FB4C(name, "A");
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    return entry;
}

static inline void drawBillboard(s32 cameraId, EffEntry * entry)
{
    BillboardWork * work = (BillboardWork *) entry->userWork;
    Mtx34 rotation, scale, mtx;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXScale(scale, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, scale, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
