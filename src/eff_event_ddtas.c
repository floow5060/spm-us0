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
/* 0x00 */ s32 animIds[2];
/* 0x08 */ s32 duration; // in frames
/* 0x0C */ s32 frame; // zeroed by HEAP_EFFECT
/* 0x10 */ Vec3 position;
} EventDdtasWork;
SIZE_ASSERT(EventDdtasWork, 0x1c)

void fn_8005FACC(bool param_1);

void fn_800B3880(EffEntry * entry);
EffEntry * fn_800B3778(s32 unused, f32 x, f32 y, f32 z);
void fn_800B3930(s32 cameraId, void * param);
void fn_800B39E0(s32 cameraId, void * param);

EffEntry * fn_800B3778(s32 unused, f32 x, f32 y, f32 z)
{
    (void) unused;
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_ddtas";
    EventDdtasWork * work = (EventDdtasWork *) __memAlloc(HEAP_EFFECT, sizeof(EventDdtasWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B3880;
    entry->flags |= 2;
    work->animIds[0] = fn_8005FB4C("event_ddtas", "A");
    work->animIds[1] = fn_8005FB4C("event_ddtas", "B");
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
    work->position = (Vec3) {x, y, z};
    return entry;
}

// NOT_DECOMPILED fn_800B3880

void fn_800B3930(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EventDdtasWork * work = (EventDdtasWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    fn_8005FACC(true);
    fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
    fn_8005FACC(false);
}

void fn_800B39E0(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EventDdtasWork * work = (EventDdtasWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));
}

}
