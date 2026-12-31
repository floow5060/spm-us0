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
/* 0x00 */ s32 cameraId;
/* 0x04 */ Vec3 position;
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration;
/* 0x18 */ s32 type;
/* 0x1C */ s32 animId;
} MiniLifeWork;
SIZE_ASSERT(MiniLifeWork, 0x20)

EffEntry * fn_8024BFA4(s32 type, f32 x, f32 y, f32 z, s32 cameraId);
void fn_8024C06C(EffEntry * entry);
void fn_8024C164(s32 cameraId, void * param);

EffEntry * fn_8024BFA4(s32 type, f32 x, f32 y, f32 z, s32 cameraId)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "mini_life_1";
    MiniLifeWork * work =
        (MiniLifeWork *) __memAlloc(HEAP_EFFECT, sizeof(MiniLifeWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024C06C;
    entry->flags |= 2;
    work->cameraId = cameraId;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->animId = fn_8005FB4C("mini_life+1", "A");
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    return entry;
}

void fn_8024C06C(EffEntry * entry)
{
    MiniLifeWork * work = (MiniLifeWork *) entry->userWork;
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

    s32 layer, depth;
    if (work->cameraId == CAM_ID_2D)
    {
        layer = 4;
        depth = 800;
    }
    else
    {
        Vec3 pos;
        layer = 10;
        pos.x = work->position.x;
        pos.y = work->position.y;
        pos.z = work->position.z;
        depth = (s32) dispCalcZ(&pos);
    }
    dispEntry(work->cameraId, layer, (f32) depth, fn_8024C164, entry);
}

void fn_8024C164(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    MiniLifeWork * work = (MiniLifeWork *) entry->userWork;
    Mtx34 mtx, scale;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(scale, 2.0f, 2.0f, 1.0f);
    PSMTXConcat(mtx, scale, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
