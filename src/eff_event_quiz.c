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
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ s32 type;
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration; // in frames
/* 0x18 */ s32 animId;
} EventQuizWork;
SIZE_ASSERT(EventQuizWork, 0x1c)

EffEntry * fn_800B4268(s32 type, f32 x, f32 y, f32 z);
void fn_800B4370(EffEntry * entry);
void fn_800B43F8(s32 cameraId, void * param);

EffEntry * fn_800B4268(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_quiz";
    EventQuizWork * work = (EventQuizWork *) __memAlloc(HEAP_EFFECT, sizeof(EventQuizWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B4370;
    entry->flags |= 2;
    work->type = type;
    work->position = (Vec3) {x, y, z};
    work->animId = fn_8005FB4C("event_quiz", "A");
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0;
    return entry;
}

void fn_800B4370(EffEntry * entry)
{
    EventQuizWork * work = (EventQuizWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&work->position), fn_800B43F8, entry);
}

void fn_800B43F8(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    EventQuizWork * work = (EventQuizWork *) entry->userWork;
    Mtx34 mtx;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
