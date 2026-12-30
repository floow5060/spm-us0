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
/* 0x0C */ s32 frame; // of the current state
/* 0x10 */ s32 duration; // of the current animation, in frames
/* 0x14 */ s32 animId; // A1, B1 or C1, indexed by state
/* 0x18 */ s32 state; // 0 start, 1 loop, 2 end
/* 0x1C */ s32 type;
/* 0x20 */ bool end;
/* 0x24 */ s32 limit; // for the loop, in frames, -1 for none
} EventEnmagicWork;
SIZE_ASSERT(EventEnmagicWork, 0x28)

EffEntry * fn_800AB1F0(s32 type, s32 limit, f32 x, f32 y, f32 z);
void fn_800AB2C0(EffEntry * entry);
void fn_800AB2D0(EffEntry * entry);
void fn_800AB424(s32 cameraId, void * param);

EffEntry * fn_800AB1F0(s32 type, s32 limit, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_enmagic";
    EventEnmagicWork * work = (EventEnmagicWork *) __memAlloc(HEAP_EFFECT, sizeof(EventEnmagicWork));
    entry->userWork = work;
    entry->mainFunc = fn_800AB2D0;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->type = type;
    work->state = 0;
    work->frame = 0;
    work->animId = fn_8005FB4C("event_enmagic", "A1");
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->end = false;
    work->limit = limit;
    return entry;
}

void fn_800AB2C0(EffEntry * entry)
{
    ((EventEnmagicWork *) entry->userWork)->end = true;
}

void fn_800AB2D0(EffEntry * entry)
{
    EventEnmagicWork * work = (EventEnmagicWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    switch (work->state)
    {
        case 0:
            if (work->frame > work->duration)
            {
                work->frame = 0;
                work->animId = fn_8005FB4C("event_enmagic", "B1");
                work->duration = (s32) fn_8005FD6C((u32) work->animId);
                work->state++;
            }
            break;
        case 1:
            if (work->end || (work->limit != -1 && work->frame > work->limit))
            {
                work->frame = 0;
                work->animId = fn_8005FB4C("event_enmagic", "C1");
                work->duration = (s32) fn_8005FD6C((u32) work->animId);
                work->state++;
            }
            break;
    }
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800AB424, entry);
}

void fn_800AB424(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EventEnmagicWork * work = (EventEnmagicWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, 0.0f);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
