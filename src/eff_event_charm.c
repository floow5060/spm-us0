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
/* 0x00 */ Vec3 position;
/* 0x0C */ s32 type;
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration; // longest animation in frames
/* 0x18 */ s32 animIds[3]; // 0 for none
} EventCharmWork;
SIZE_ASSERT(EventCharmWork, 0x24)

EffEntry * fn_800BD1BC(s32 type, f32 x, f32 y, f32 z);
void fn_800BD3CC(EffEntry * entry);
void fn_800BD454(s32 cameraId, void * param);

EffEntry * fn_800BD1BC(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_charm";
    EventCharmWork * work = (EventCharmWork *) __memAlloc(HEAP_EFFECT, sizeof(EventCharmWork));
    entry->userWork = work;
    entry->mainFunc = fn_800BD3CC;
    entry->flags |= 2;
    work->type = type;
    work->position = (Vec3) {x, y, z};
    switch (type)
    {
        case 0:
            work->animIds[0] = fn_8005FB4C("event_charm", "A");
            work->animIds[1] = 0;
            work->animIds[2] = 0;
            break;
        case 1:
            work->animIds[0] = fn_8005FB4C("event_charm", "A");
            work->animIds[1] = fn_8005FB4C("event_charm", "B");
            work->animIds[2] = 0;
            break;
        case 2:
            work->animIds[0] = fn_8005FB4C("event_charm", "A");
            work->animIds[1] = fn_8005FB4C("event_charm", "B");
            work->animIds[2] = fn_8005FB4C("event_charm", "C");
            break;
        case 3:
            work->animIds[0] = fn_8005FB4C("event_charm", "D");
            work->animIds[1] = 0;
            work->animIds[2] = 0;
            break;
    }
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0]);
    if (work->animIds[1] != 0 && work->duration < (s32) fn_8005FD6C((u32) work->animIds[1]))
        work->duration = (s32) fn_8005FD6C((u32) work->animIds[1]);
    if (work->animIds[2] != 0 && work->duration < (s32) fn_8005FD6C((u32) work->animIds[2]))
        work->duration = (s32) fn_8005FD6C((u32) work->animIds[2]);
    work->frame = 0;
    return entry;
}

void fn_800BD3CC(EffEntry * entry)
{
    EventCharmWork * work = (EventCharmWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&work->position), fn_800BD454, entry);
}

void fn_800BD454(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EventCharmWork * work = (EventCharmWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));
    if (work->animIds[1] != 0)
        fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
    if (work->animIds[2] != 0)
        fn_8005F714(work->animIds[2], mtx, (f32) (work->frame - 1));
}

}
