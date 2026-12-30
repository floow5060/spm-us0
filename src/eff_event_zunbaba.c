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
/* 0x10 */ s32 animIds[3]; // type 0 uses the first animation, other types use both remaining animations
/* 0x1C */ s32 duration; // in frames
/* 0x20 */ s32 frame;
} EventZunbabaWork;
SIZE_ASSERT(EventZunbabaWork, 0x24)

void fn_8005FACC(bool enable);
EffEntry * fn_800A04A4(s32 type, f32 x, f32 y, f32 z);
void fn_800A05A4(EffEntry * entry);
void fn_800A0650(s32 cameraId, void * param);

EffEntry * fn_800A04A4(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_zunbaba";
    EventZunbabaWork * work = (EventZunbabaWork *) __memAlloc(HEAP_EFFECT, sizeof(EventZunbabaWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A05A4;
    entry->flags |= 2;
    work->animIds[0] = fn_8005FB4C("event_zunbaba", "A");
    work->animIds[1] = fn_8005FB4C("event_zunbaba", "B");
    work->animIds[2] = fn_8005FB4C("event_zunbaba", "C");
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->type = type;
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
    work->frame = 0;
    return entry;
}

void fn_800A05A4(EffEntry * entry)
{
    EventZunbabaWork * work = (EventZunbabaWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A0650, entry);
}

void fn_800A0650(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EventZunbabaWork * work = (EventZunbabaWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    if (work->type == 0)
        fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));
    else
    {
        fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
        fn_8005FACC(true);
        fn_8005F714(work->animIds[2], mtx, (f32) (work->frame - 1));
        fn_8005FACC(false);
    }
}

}
