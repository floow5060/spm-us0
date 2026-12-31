/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ f32 scaleX;
/* 0x10 */ f32 scaleY;
/* 0x14 */ s32 frame;
/* 0x18 */ s32 durations[3]; // in frames
/* 0x24 */ s32 type; // set, but not used by the other functions
/* 0x28 */ s32 animIds[3]; // A: start, B: loop, C: end
/* 0x34 */ s32 state; // index of the animation, 3 when all are finished
/* 0x38 */ s32 cameraId;
/* 0x3C */ BOOL deleteRequested;
/* 0x40 */ s32 loopState; // 1: end the loop, 2: the last animation is finished
} MiniSpinWork;
SIZE_ASSERT(MiniSpinWork, 0x44)

EffEntry * fn_80251F88(s32 type, f32 x, f32 y, f32 z, f32 scaleX, f32 scaleY, s32 cameraId);
void fn_802520A0(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_802520B4(EffEntry * entry);
void fn_80252260(s32 cameraId, void * param);
void fn_80252324(s32 cameraId, void * param);
s32 fn_802523F4(EffEntry * entry);
void fn_80252400(EffEntry * entry, s32 loopState);

EffEntry * fn_80251F88(s32 type, f32 x, f32 y, f32 z, f32 scaleX, f32 scaleY, s32 cameraId)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "mini_spin";
    MiniSpinWork * work = (MiniSpinWork *) __memAlloc(HEAP_EFFECT, sizeof(MiniSpinWork));
    entry->userWork = work;
    entry->mainFunc = fn_802520B4;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scaleX = scaleX;
    work->scaleY = scaleY;
    work->animIds[0] = fn_8005FB4C("mini_spin", "A");
    work->animIds[1] = fn_8005FB4C("mini_spin", "B");
    work->animIds[2] = fn_8005FB4C("mini_spin", "C");
    work->frame = 0;
    work->durations[0] = (s32) fn_8005FD6C((u32) work->animIds[0]);
    work->durations[1] = (s32) fn_8005FD6C((u32) work->animIds[1]);
    work->durations[2] = (s32) fn_8005FD6C((u32) work->animIds[2]);
    work->state = 0;
    work->cameraId = cameraId;
    work->deleteRequested = false;
    work->loopState = 0;
    return entry;
}

void fn_802520A0(EffEntry * entry, f32 x, f32 y, f32 z)
{
    MiniSpinWork * work = (MiniSpinWork *) entry->userWork;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
}

void fn_802520B4(EffEntry * entry)
{
    MiniSpinWork * work = (MiniSpinWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        // Deleted on the next update
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->deleteRequested = true;
        return;
    }
    switch (work->state)
    {
        case 0:
            if (work->frame > work->durations[0])
            {
                work->frame = 0;
                work->state++;
            }
            break;
        case 1:
            if (work->frame > work->durations[1])
            {
                work->frame = 0;
                if (work->loopState == 1)
                    work->state++;
            }
            break;
        case 2:
            if (work->frame > work->durations[2])
            {
                work->loopState = 2;
                work->state++;
            }
            break;
        case 3:
            if (work->deleteRequested)
            {
                effDelete(entry);
                return;
            }
            return;
    }
    if (work->deleteRequested)
    {
        effDelete(entry);
        return;
    }
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    if (work->cameraId != CAM_ID_2D)
        dispEntry(work->cameraId, 10, dispCalcZ(&pos), fn_80252324, entry);
    else
        dispEntry(work->cameraId, 4, 800.0f, fn_80252260, entry);
}

// State 2 can advance to 3 before drawing. The animation index needs review.
// NOT_DECOMPILED fn_80252260
// NOT_DECOMPILED fn_80252324

s32 fn_802523F4(EffEntry * entry)
{
    return ((MiniSpinWork *) entry->userWork)->loopState;
}

void fn_80252400(EffEntry * entry, s32 loopState)
{
    ((MiniSpinWork *) entry->userWork)->loopState = loopState;
}

}
