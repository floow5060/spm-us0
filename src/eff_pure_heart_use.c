#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);

typedef struct
{
/* 0x00 */ s32 frame;
/* 0x04 */ s32 duration; // in frames
/* 0x08 */ s32 type;
/* 0x0C */ s32 animId;
/* 0x10 */ Vec3 position;
} PureHeartUseWork;
SIZE_ASSERT(PureHeartUseWork, 0x1c)


void fn_800ACD48(s32 cameraId, void * param);
EffEntry * fn_800ACBB8(s32 type, f32 x, f32 y, f32 z);
void fn_800ACC9C(EffEntry * entry);

EffEntry * fn_800ACBB8(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "pure_heart_use";
    PureHeartUseWork * work = (PureHeartUseWork *) __memAlloc(HEAP_EFFECT, sizeof(PureHeartUseWork));
    entry->userWork = work;
    entry->mainFunc = fn_800ACC9C;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->type = type;
    work->animId = fn_8005FB4C("heart_use", type < 8 ? "A" : "B");
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    return entry;
}

void fn_800ACC9C(EffEntry * entry)
{
    PureHeartUseWork * work = (PureHeartUseWork *) entry->userWork;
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
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800ACD48, entry);
}

// NOT_DECOMPILED fn_800ACD48

}
