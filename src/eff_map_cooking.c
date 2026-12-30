#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ s32 type; // 0 small heart, 1 big heart, 2 failed
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration; // in frames
/* 0x18 */ s32 animId;
} MapCookingWork;
SIZE_ASSERT(MapCookingWork, 0x1c)

void fn_800BE308(EffEntry * entry);
void fn_800BE3C0(s32 cameraId, void * param);

// NOT_DECOMPILED fn_800BE188

void fn_800BE308(EffEntry * entry)
{
    MapCookingWork * work = (MapCookingWork *) entry->userWork;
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
    work->frame++;
    dispEntry(CAM_ID_3D, 13, (f32) work->type + dispCalcZ(&work->position), fn_800BE3C0, entry);
}

void fn_800BE3C0(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    MapCookingWork * work = (MapCookingWork *) entry->userWork;
    Mtx34 mtx;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
