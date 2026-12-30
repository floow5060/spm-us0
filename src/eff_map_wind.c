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
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ Vec2 offset; // starts half the way before the position
/* 0x18 */ Vec2 velocity;
/* 0x20 */ s32 frame;
/* 0x24 */ s32 duration; // in frames
/* 0x28 */ s32 animId;
} MapWindWork;
SIZE_ASSERT(MapWindWork, 0x2c)

extern const char * const lbl_803C9C68[3];
EffEntry * fn_80097004(s32 type, f32 x, f32 y, f32 z);
void fn_80097190(EffEntry * entry);
void fn_8009725C(s32 cameraId, void * param);

EffEntry * fn_80097004(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "map_wind";
    MapWindWork * work = (MapWindWork *) __memAlloc(HEAP_EFFECT, sizeof(MapWindWork));
    entry->userWork = work;
    entry->mainFunc = fn_80097190;
    entry->flags |= 2;
    work->type = type;
    work->animId = fn_8005FB4C("map_wind", lbl_803C9C68[type]);
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    if (type == 0)
    {
        work->velocity.x = 4.0f;
        work->velocity.y = -3.0f;
    }
    else
    {
        work->velocity.x = 0.0f;
        work->velocity.y = 0.0f;
    }
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->offset.x = 0.5f * -(work->velocity.x * work->duration);
    work->offset.y = 0.5f * -(work->velocity.y * work->duration);
    return entry;
}

void fn_80097190(EffEntry * entry)
{
    MapWindWork * work = (MapWindWork *) entry->userWork;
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
    work->offset.x += work->velocity.x;
    work->offset.y += work->velocity.y;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8009725C, entry);
}

void fn_8009725C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MapWindWork * work = (MapWindWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXTrans(move, work->offset.x, work->offset.y, 0.0f);
    PSMTXConcat(mtx, move, mtx);
    switch (work->type)
    {
        case 0:
            PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
            PSMTXConcat(mtx, rotation, mtx);
            break;
    }
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
