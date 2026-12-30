#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/eff/eff_map_block_del.h>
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
/* 0x00 */ s32 animId;
/* 0x04 */ s32 duration; // in frames
/* 0x08 */ s32 frame;
/* 0x0C */ f32 scale;
/* 0x10 */ Vec3 position;
} MapBlockDelWork;
SIZE_ASSERT(MapBlockDelWork, 0x1c)

void fn_800B5C5C(EffEntry * entry);
void fn_800B5CE4(s32 cameraId, void * param);

EffEntry * effMapBlockDelEntry(f32 x, f32 y, f32 z, f32 scale, s32 variant)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "map_block_del";
    MapBlockDelWork * work = (MapBlockDelWork *) __memAlloc(HEAP_EFFECT, sizeof(MapBlockDelWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B5C5C;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("map_block_del", variant == 0 ? "A" : "C");
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0;
    work->position = (Vec3) {x, y, z};
    work->scale = scale;
    return entry;
}

void fn_800B5C5C(EffEntry * entry)
{
    MapBlockDelWork * work = (MapBlockDelWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&work->position), fn_800B5CE4, entry);
}

void fn_800B5CE4(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MapBlockDelWork * work = (MapBlockDelWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, 3.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
