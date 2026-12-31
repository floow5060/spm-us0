#include <common.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>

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
/* 0x14 */ s32 type; // set, but not used by the other functions
/* 0x18 */ s32 animId;
} MiniTimeUpWork;
SIZE_ASSERT(MiniTimeUpWork, 0x1c)

EffEntry * fn_8024BC0C(s32 type, f32 x, f32 y, f32 z);
void fn_8024BCF8(EffEntry * entry);
void fn_8024BD4C(s32 cameraId, void * param);

static const char * anims[] = {"A", "A_2", "A_3", "A_4", "A_5", "A_6", "A_7", "A_8"};

EffEntry * fn_8024BC0C(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "mini_time_up";
    MiniTimeUpWork * work =
        (MiniTimeUpWork *) __memAlloc(HEAP_EFFECT, sizeof(MiniTimeUpWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024BCF8;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->animId = fn_8005FB4C("mini_time_up", anims[gp->language]);
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    return entry;
}

void fn_8024BCF8(EffEntry * entry)
{
    MiniTimeUpWork * work = (MiniTimeUpWork *) entry->userWork;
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
    dispEntry(CAM_ID_2D, 4, 800.0f, fn_8024BD4C, entry);
}

void fn_8024BD4C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    MiniTimeUpWork * work = (MiniTimeUpWork *) entry->userWork;
    Mtx34 mtx, scale;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(scale, 2.0f, 2.0f, 1.0f);
    PSMTXConcat(mtx, scale, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
