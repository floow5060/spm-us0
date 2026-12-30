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
} StageClearWork;
SIZE_ASSERT(StageClearWork, 0x20)

bool fn_80060B40(const char * name);
void fn_8005FA50(s32 mode);
EffEntry * fn_800AF42C(s32 type);
bool fn_800AF4AC(EffEntry * entry);
void fn_800AF4D4(EffEntry * entry);
void fn_800AF628(s32 cameraId, void * param);

EffEntry * fn_800AF42C(s32 type)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "stage_clear";
    StageClearWork * work = (StageClearWork *) __memAlloc(HEAP_EFFECT, sizeof(StageClearWork));
    entry->userWork = work;
    entry->mainFunc = fn_800AF4D4;
    entry->flags |= 2;
    work->type = type;
    work->state = 0;
    work->start = false;
    return entry;
}

bool fn_800AF4AC(EffEntry * entry)
{
    StageClearWork * work = (StageClearWork *) entry->userWork;
    if (work->state == 1)
    {
        work->state++;
        return true;
    }
    return false;
}

void fn_800AF4D4(EffEntry * entry)
{
    StageClearWork * work = (StageClearWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        fn_80060B40(NULL);
        effDelete(entry);
        return;
    }
    switch (work->state)
    {
        case 0:
            if (fn_80060B40("effdata_sub_stage_clear"))
            {
                work->animIds[0] = fn_8005FB4C("stage_clear", "A");
                work->animIds[1] = fn_8005FB4C("stage_clear", "B");
                work->animIds[2] = fn_8005FB4C("stage_clear", "C");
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
            dispEntry(CAM_ID_2D, 4, 800.0f, fn_800AF628, entry);
            break;
    }
}

void fn_800AF628(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    StageClearWork * work = (StageClearWork *) entry->userWork;
    if (fn_80060B40("effdata_sub_stage_clear"))
    {
        Mtx34 mtx;
        PSMTXScale(mtx, 2.0f, 2.0f, 1.0f);
        fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
        fn_8005FA50(1);
        fn_8005F714(work->animIds[2], mtx, (f32) (work->frame - 1));
        fn_8005FA50(-1);
        fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));
    }
}

}
