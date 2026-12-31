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
EffEntry * fn_800BE188(s32 type, f32 x, f32 y, f32 z);

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ s32 type; // 0 small heart, 1 big heart, 2 failed
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration; // in frames
/* 0x18 */ s32 animId;
} MapCookingWork;
SIZE_ASSERT(MapCookingWork, 0x1c)

void fn_800BE308(EffEntry * entry);
void fn_800BE3C0(s32 cameraId, void * param);

extern const char * const lbl_803CA660[];

static inline EffEntry * createCookingEffect(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "map_cooking";
    MapCookingWork * work = (MapCookingWork *) __memAlloc(HEAP_EFFECT, sizeof(MapCookingWork));
    entry->userWork = work;
    entry->mainFunc = fn_800BE308;
    entry->flags |= 2;
    work->type = type;
    work->position = (Vec3) {x, y, z};
    work->animId = fn_8005FB4C("map_cooking", lbl_803CA660[type]);
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0;
    return entry;
}

EffEntry * fn_800BE188(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = createCookingEffect(type, x, y, z);
    // The big heart also shows the small one.
    if (type == 1)
        createCookingEffect(0, x, y, z);
    return entry;
}

void fn_800BE308(EffEntry * entry)
{
    MapCookingWork * work = (MapCookingWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, (f32) work->type + dispCalcZ(&work->position), fn_800BE3C0, entry);
}

void fn_800BE3C0(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    MapCookingWork * work = (MapCookingWork *) entry->userWork;
    Mtx34 mtx;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
