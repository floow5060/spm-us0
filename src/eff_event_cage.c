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
/* 0x14 */ s32 duration; // in frames
/* 0x18 */ s32 animIds[2];
} EventCageWork;
SIZE_ASSERT(EventCageWork, 0x20)

void fn_8005F998(GXColor color);
void fn_8005FACC(bool enable);
void fn_8005FB24(s32 mode);
EffEntry * fn_800BDB78(s32 type, f32 x, f32 y, f32 z);
void fn_800BDC98(EffEntry * entry);
void fn_800BDD20(s32 cameraId, void * param);

EffEntry * fn_800BDB78(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_cage";
    EventCageWork * work = (EventCageWork *) __memAlloc(HEAP_EFFECT, sizeof(EventCageWork));
    entry->userWork = work;
    entry->mainFunc = fn_800BDC98;
    entry->flags |= 2;
    work->type = type;
    work->position = (Vec3) {x, y, z};
    work->animIds[0] = fn_8005FB4C("event_cage", "A");
    work->animIds[1] = fn_8005FB4C("event_cage", "B");
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
    work->frame = 0;
    return entry;
}

void fn_800BDC98(EffEntry * entry)
{
    EventCageWork * work = (EventCageWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&work->position), fn_800BDD20, entry);
}

void fn_800BDD20(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EventCageWork * work = (EventCageWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    // B is drawn in black, A in its own colors
    fn_8005FACC(true);
    fn_8005FB24(7);
    fn_8005F998((GXColor) {0, 0, 0, 255});
    fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
    fn_8005F998((GXColor) {255, 255, 255, 255});
    fn_8005FACC(false);
    fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));
}

}
