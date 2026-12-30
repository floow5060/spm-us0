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
/* 0x08 */ s32 unknown_0x8;
/* 0x0C */ Vec3 position;
/* 0x18 */ s32 animId;
} RoboPressWork;
SIZE_ASSERT(RoboPressWork, 0x1c)

void fn_8005FA44(s32 mode);
EffEntry * fn_80099894(f32 x, f32 y, f32 z);
void fn_80099960(EffEntry * entry);
void fn_80099A0C(s32 cameraId, void * param);

EffEntry * fn_80099894(f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "robo_press";
    RoboPressWork * work = (RoboPressWork *) __memAlloc(HEAP_EFFECT, sizeof(RoboPressWork));
    entry->userWork = work;
    entry->mainFunc = fn_80099960;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("robo_press", "A");
    work->unknown_0x8 = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    return entry;
}

void fn_80099960(EffEntry * entry)
{
    RoboPressWork * work = (RoboPressWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_80099A0C, entry);
}

void fn_80099A0C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    RoboPressWork * work = (RoboPressWork *) entry->userWork;
    Mtx34 mtx;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    fn_8005FA44(1);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    fn_8005FA44(2);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    fn_8005FA44(-1);
}

}
