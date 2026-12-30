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
/* 0x0C */ f32 scale;
/* 0x10 */ s32 type;
/* 0x14 */ s32 frame;
/* 0x18 */ s32 duration; // in frames
/* 0x1C */ s32 animId;
} KouraShootWork;
SIZE_ASSERT(KouraShootWork, 0x20)

void fn_800C023C(EffEntry * entry);
void fn_800C02C4(s32 cameraId, void * param);

// NOT_DECOMPILED fn_800C0114

void fn_800C023C(EffEntry * entry)
{
    KouraShootWork * work = (KouraShootWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&work->position), fn_800C02C4, entry);
}

void fn_800C02C4(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    KouraShootWork * work = (KouraShootWork *) entry->userWork;
    Mtx34 trans, scale, mtx;
    PSMTXTrans(trans, work->position.x, work->position.y, work->position.z);
    PSMTXScale(scale, work->scale, work->scale, work->scale);
    PSMTXConcat(trans, scale, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
