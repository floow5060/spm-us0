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
/* 0x00 */ s32 frame;
/* 0x04 */ s32 duration; // in frames
/* 0x08 */ s32 type;
/* 0x0C */ s32 animIds[3];
/* 0x18 */ s32 state; // 0 loading, 1 waiting, 2 running
/* 0x1C */ bool start; // not set to true by these functions
} PureHeartGetWork;
SIZE_ASSERT(PureHeartGetWork, 0x20)

void fn_8005FA50(s32 mode);
bool fn_80060B40(const char * name);
void fn_8005FB30(bool enable, f32 a, f32 b);
EffEntry * fn_800ACE50(s32 type);
BOOL fn_800ACED0(EffEntry * entry);
void fn_800ACEF8(EffEntry * entry);
void fn_800AD040(s32 cameraId, void * param);

EffEntry * fn_800ACE50(s32 type)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "pure_heart_get";
    PureHeartGetWork * work = (PureHeartGetWork *) __memAlloc(HEAP_EFFECT, sizeof(PureHeartGetWork));
    entry->userWork = work;
    entry->mainFunc = fn_800ACEF8;
    entry->flags |= 2;
    work->type = type;
    work->state = 0;
    work->start = false;
    return entry;
}

BOOL fn_800ACED0(EffEntry * entry)
{
    PureHeartGetWork * work = (PureHeartGetWork *) entry->userWork;
    if (work->state == 1)
    {
        work->state++;
        return true;
    }
    return false;
}

void fn_800ACEF8(EffEntry * entry)
{
    PureHeartGetWork * work = (PureHeartGetWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    switch (work->state)
    {
        case 0:
            if (fn_80060B40("effdata_sub_pure_heart_get"))
            {
                work->animIds[0] = fn_8005FB4C("pure_heart_get", "A");
                work->animIds[1] = fn_8005FB4C("pure_heart_get", "B");
                work->animIds[2] = fn_8005FB4C("pure_heart_get", "C");
                work->frame = 0;
                work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
                work->state++;
            }
            break;
        case 1:
            if (work->start)
                work->state++;
            break;
        case 2:
            if (work->frame > work->duration)
            {
                fn_80060B40(NULL);
                effDelete(entry);
                return;
            }
            work->frame++;
            dispEntry(CAM_ID_2D, 4, 800.0f, fn_800AD040, entry);
            break;
    }
}

void fn_800AD040(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    PureHeartGetWork * work = (PureHeartGetWork *) entry->userWork;
    if (fn_80060B40("effdata_sub_pure_heart_get"))
    {
        Mtx34 mtx;
        PSMTXScale(mtx, 2.0f, 2.0f, 1.0f);
        fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
        fn_8005FA50(1);
        fn_8005FB30(true, 0.0f, 0.02f * -(f32) work->frame);
        fn_8005F714(work->animIds[2], mtx, (f32) (work->frame - 1));
        fn_8005FB30(false, 0.0f, 0.0f);
        fn_8005FA50(-1);
        fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));
    }
}

}
