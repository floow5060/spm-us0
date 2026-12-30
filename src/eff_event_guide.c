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
/* 0x0 */ bool active;
/* 0x4 */ s32 frame;
} EventGuideSlot;
SIZE_ASSERT(EventGuideSlot, 0x8)

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ s32 animId;
/* 0x14 */ f32 unknown_0x14;
/* 0x18 */ s32 timer; // frames since the last start of a slot
/* 0x1C */ s32 duration; // of the animation, in frames
/* 0x20 */ EventGuideSlot slots[3];
} EventGuideWork;
SIZE_ASSERT(EventGuideWork, 0x38)
EffEntry * fn_800986AC(s32 type, f32 x, f32 y, f32 z);
void fn_800987BC(EffEntry * entry);
void fn_8009894C(s32 cameraId, void * param);

EffEntry * fn_800986AC(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_guide";
    EventGuideWork * work = (EventGuideWork *) __memAlloc(HEAP_EFFECT, sizeof(EventGuideWork));
    entry->userWork = work;
    entry->mainFunc = fn_800987BC;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("event_guide", "A");
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->unknown_0x14 = 1.0f;
    work->type = type;
    work->timer = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    for (s32 i = 0; i < 3; i++)
    {
        work->slots[i].frame = 0;
        work->slots[i].active = false;
    }
    return entry;
}

void fn_800987BC(EffEntry * entry)
{
    EventGuideWork * work = (EventGuideWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    for (s32 i = 0; i < 3; i++)
    {
        if (!work->slots[i].active)
        {
            if (work->timer < 30)
                continue;
            work->timer = 0;
            work->slots[i].frame = 0;
            work->slots[i].active = true;
        }
        if (work->slots[i].frame > work->duration)
            work->slots[i].active = false;
        work->slots[i].frame++;
    }
    work->timer++;
    work->unknown_0x14 += 0.01f;
    if (work->unknown_0x14 > 1.0f)
        work->unknown_0x14 = 1.0f;

    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&pos), fn_8009894C, entry);
}

void fn_8009894C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EventGuideWork * work = (EventGuideWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    for (s32 i = 0; i < 3; i++)
    {
        if (work->slots[i].active)
            fn_8005F714(work->animId, mtx, (f32) (work->slots[i].frame - 1));
    }
}

}
