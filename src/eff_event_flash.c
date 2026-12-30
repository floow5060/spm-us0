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
/* 0x0C */ s32 type; // 1 is drawn on the 2D camera
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration; // in frames
/* 0x18 */ s32 animId;
} EventFlashWork;
SIZE_ASSERT(EventFlashWork, 0x1c)

EffEntry * fn_800BD574(s32 type, f32 x, f32 y, f32 z);
void fn_800BD67C(EffEntry * entry);
void fn_800BD734(s32 cameraId, void * param);

EffEntry * fn_800BD574(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_flash";
    EventFlashWork * work = (EventFlashWork *) __memAlloc(HEAP_EFFECT, sizeof(EventFlashWork));
    entry->userWork = work;
    entry->mainFunc = fn_800BD67C;
    entry->flags |= 2;
    work->type = type;
    work->position = (Vec3) {x, y, z};
    work->animId = fn_8005FB4C("dimension", "E");
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0;
    return entry;
}

void fn_800BD67C(EffEntry * entry)
{
    EventFlashWork * work = (EventFlashWork *) entry->userWork;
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
    if (work->type == 1)
        dispEntry(CAM_ID_2D, 13, dispCalcZ(&work->position), fn_800BD734, entry);
    else
        dispEntry(CAM_ID_3D, 13, dispCalcZ(&work->position), fn_800BD734, entry);
}

void fn_800BD734(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EventFlashWork * work = (EventFlashWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
