#include <common.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ s32 animId;
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration;
} ChaosEndWork;
SIZE_ASSERT(ChaosEndWork, 0x18)

EffEntry * fn_8024D674(f32 x, f32 y, f32 z);
void fn_8024D73C(EffEntry * entry);
void fn_8024D7F0(s32 cameraId, void * param);

EffEntry * fn_8024D674(f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "chaos_end";
    ChaosEndWork * work =
        (ChaosEndWork *) __memAlloc(HEAP_EFFECT, sizeof(ChaosEndWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024D73C;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("chaos_end", "C");
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    return entry;
}

void fn_8024D73C(EffEntry * entry)
{
    ChaosEndWork * work = (ChaosEndWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, 10.0f + dispCalcZ(&pos), fn_8024D7F0, entry);
}

void fn_8024D7F0(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    ChaosEndWork * work = (ChaosEndWork *) entry->userWork;
    Mtx34 mtx;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
