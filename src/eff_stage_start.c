#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005F92C(s32 mode, f32 a, f32 b, f32 c);
void fn_8005F998(GXColor color);
void fn_8005FB30(bool enable, f32 a, f32 b);

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);

typedef struct
{
/* 0x00 */ s32 frame;
/* 0x04 */ s32 duration; // set, but not used by these functions
/* 0x08 */ s32 chapter;
/* 0x0C */ s32 section;
/* 0x10 */ s32 animIds[5]; // the last supplies the lookup handle
/* 0x24 */ u32 handle; // returned by fn_80060298
/* 0x28 */ s32 state; // 0 loading, 1 waiting, 2 running
/* 0x2C */ bool start; // not set to true by these functions
/* 0x2D */ u8 padding_0x2d[0x30 - 0x2d];
/* 0x30 */ f32 alpha; // 0 to 1
/* 0x34 */ s32 endMode; // 0 none, 1 fades out, 2 at once
} StageStartWork;
SIZE_ASSERT(StageStartWork, 0x38)

u32 fn_80060298(u32 handle, s32 target);

bool fn_80060B40(const char * name);
void fn_800B9E8C(s32 cameraId, void * param);
EffEntry * fn_800B9BF0(s32 chapter, s32 section);
bool fn_800B9C8C(EffEntry * entry);
void fn_800B9CB4(EffEntry * entry, s32 mode);
void fn_800B9CC4(EffEntry * entry);

EffEntry * fn_800B9BF0(s32 chapter, s32 section)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "stage_start";
    StageStartWork * work = (StageStartWork *) __memAlloc(HEAP_EFFECT, sizeof(StageStartWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B9CC4;
    entry->flags |= 2;
    work->state = 0;
    work->chapter = chapter;
    work->section = section;
    work->start = false;
    work->alpha = 1.0f;
    work->endMode = 0;
    return entry;
}

bool fn_800B9C8C(EffEntry * entry)
{
    StageStartWork * work = (StageStartWork *) entry->userWork;
    if (work->state == 1)
    {
        work->state++;
        return true;
    }
    return false;
}

void fn_800B9CB4(EffEntry * entry, s32 mode)
{
    ((StageStartWork *) entry->userWork)->endMode = mode + 1;
}

void fn_800B9CC4(EffEntry * entry)
{
    StageStartWork * work = (StageStartWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->endMode = 1;
    }
    switch (work->state)
    {
        case 0:
            if (fn_80060B40("effdata_sub_stage_start"))
            {
                work->animIds[0] = fn_8005FB4C("stage_start", "A");
                work->animIds[1] = fn_8005FB4C("stage_start", "B");
                work->animIds[2] = fn_8005FB4C("stage_start", "C");
                work->animIds[3] = fn_8005FB4C("stage_start", "D");
                work->animIds[4] = fn_8005FB4C("stage_start", "E");
                work->handle = fn_80060298((u32) work->animIds[4], 0);
                work->frame = 0;
                work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
                work->state++;
            }
            break;
        case 1:
            if (work->start)
                work->state++;
            else if (work->endMode != 0)
                work->state++;
            break;
        case 2:
            work->frame++;
            if (work->endMode == 1)
            {
                work->alpha -= 1.0f / 60.0f;
                if (work->alpha <= 0.0f)
                {
                    fn_80060B40(NULL);
                    effDelete(entry);
                    return;
                }
            }
            else if (work->endMode == 2)
            {
                fn_80060B40(NULL);
                effDelete(entry);
                return;
            }
            dispEntry(CAM_ID_2D, 4, -1.0f, fn_800B9E8C, entry);
            break;
    }
}

void fn_800B9E8C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    StageStartWork * work = (StageStartWork *) entry->userWork;
    if (fn_80060B40("effdata_sub_stage_start"))
    {
        Mtx34 mtx;
        fn_8005F998((GXColor) {255, 255, 255, (u8) (255.0f * work->alpha)});
        PSMTXScale(mtx, 2.0f, 2.0f, 1.0f);
        fn_8005F92C((s32) work->handle, 50.0f, 0.01f * -work->frame, 0.0f);
        fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));

        // The digits are in two rows of five
        s32 digit = work->chapter % 10;
        fn_8005FB30(true, 0.2f * (digit % 5), 0.5f * -(f32) (digit / 5));
        fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
        digit = work->section % 10;
        fn_8005FB30(true, 0.2f * (digit % 5), 0.5f * -(f32) (digit / 5));
        fn_8005F714(work->animIds[2], mtx, (f32) (work->frame - 1));

        fn_8005F92C(0, 0.0f, 0.0f, 0.0f);
        fn_8005FB30(false, 0.0f, 0.0f);
        fn_8005F714(work->animIds[3], mtx, (f32) (work->frame - 1));
        fn_8005F998((GXColor) {255, 255, 255, 255});
    }
}

}
