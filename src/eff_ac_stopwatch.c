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
/* 0x00 */ Vec3 position; // on the screen
/* 0x0C */ s32 frame;
/* 0x10 */ s32 duration; // in frames
/* 0x14 */ s32 type;
/* 0x18 */ s32 animId;
} AcStopwatchWork;
SIZE_ASSERT(AcStopwatchWork, 0x1c)

void fn_8005F998(GXColor color);
void fn_8005FACC(bool enable);
void fn_8005FB24(s32 mode);
EffEntry * fn_800BDEE0(s32 type, f32 x, f32 y, f32 z);
void fn_800BDFF4(EffEntry * entry);
void fn_800BE048(s32 cameraId, void * param);

EffEntry * fn_800BDEE0(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "ac_stopwatch";
    AcStopwatchWork * work = (AcStopwatchWork *) __memAlloc(HEAP_EFFECT, sizeof(AcStopwatchWork));
    entry->userWork = work;
    entry->mainFunc = fn_800BDFF4;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    if (type == 0)
        work->animId = fn_8005FB4C("item_stop", "C");
    else if (type == 1)
        work->animId = fn_8005FB4C("item_biribiri", "C");
    else
        work->animId = fn_8005FB4C("item_star", "E");
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    return entry;
}

void fn_800BDFF4(EffEntry * entry)
{
    AcStopwatchWork * work = (AcStopwatchWork *) entry->userWork;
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
    dispEntry(CAM_ID_2D, 4, 800.0f, fn_800BE048, entry);
}

void fn_800BE048(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    AcStopwatchWork * work = (AcStopwatchWork *) entry->userWork;
    Mtx34 mtx, scale;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(scale, 2.0f, 2.0f, 1.0f);
    PSMTXConcat(mtx, scale, mtx);
    if (work->type == 0 || work->type == 1)
    {
        fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    }
    else
    {
        // The star is drawn in black
        fn_8005FACC(true);
        fn_8005F998((GXColor) {0, 0, 0, 255});
        fn_8005FB24(1);
        fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
        fn_8005F998((GXColor) {255, 255, 255, 255});
        fn_8005FACC(false);
    }
}

}
