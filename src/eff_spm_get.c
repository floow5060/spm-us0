#include <common.h>
#include <spm/camdrv.h>
#include <spm/evt_door.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 angle;
/* 0x14 */ f32 alpha; // 1 until the effect is deleted, then it fades out
/* 0x18 */ s32 frame;
/* 0x1C */ s32 duration; // set, but not used in this file
/* 0x20 */ s32 animIds[4];
} SpmGetWork;
SIZE_ASSERT(SpmGetWork, 0x30)

EffEntry * fn_800615C4();
void fn_80093EC8(s32 cameraId, void * param);
EffEntry * fn_80093C74(s32 type, f32 x, f32 y, f32 z, f32 angle);
void fn_80093DBC(EffEntry * entry);

EffEntry * fn_80093C74(s32 type, f32 x, f32 y, f32 z, f32 angle)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_get";
    SpmGetWork * work = (SpmGetWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmGetWork));
    entry->userWork = work;
    entry->mainFunc = fn_80093DBC;
    entry->flags |= 2;
    work->type = type;
    work->animIds[0] = fn_8005FB4C("get", "A");
    work->animIds[1] = fn_8005FB4C("get", "B");
    work->animIds[2] = fn_8005FB4C("get", "C");
    work->animIds[3] = fn_8005FB4C("get", "D");
    work->frame = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angle = angle;
    work->alpha = 1.0f;
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
    return entry;
}

void fn_80093DBC(EffEntry * entry)
{
    SpmGetWork * work = (SpmGetWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->alpha = 0.98f;
    }
    if (work->alpha < 1.0f)
        work->alpha -= 0.05f;
    if (work->alpha < 0.0f)
    {
        effDelete(entry);
        return;
    }
    work->frame++;

    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    s32 cameraId;
    switch (work->type)
    {
        case 2:
        case 3:
        case 4:
        case 5:
            cameraId = CAM_ID_3D;
            break;
        default:
            cameraId = CAM_ID_7;
            break;
    }
    if (fn_800E1398())
        cameraId = CAM_ID_7;
    dispEntry(cameraId, 13, dispCalcZ(&pos), fn_80093EC8, entry);
}

// NOT_DECOMPILED fn_80093EC8

}
