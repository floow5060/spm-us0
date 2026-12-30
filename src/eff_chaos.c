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
/* 0x0C */ f32 scale;
/* 0x10 */ s32 frame; // of the current state
/* 0x14 */ s32 duration; // of the current animation, in frames
/* 0x18 */ s32 animId; // A or B, indexed by state
/* 0x1C */ s32 state; // 0 start, 1 loop
/* 0x20 */ s32 type; // 0 start, 1 end
/* 0x24 */ bool deleting; // shrink before deletion
/* 0x28 */ s32 cameraId;
} ChaosWork;
SIZE_ASSERT(ChaosWork, 0x2c)

EffEntry * fn_800AB4E8(s32 type, f32 x, f32 y, f32 z);
void fn_800AB5EC(EffEntry * entry, s32 cameraId);
void fn_800AB62C(EffEntry * entry);
void fn_800AB778(s32 cameraId, void * param);

static const char * names[] = {"chaos_start", "chaos_end"};

EffEntry * fn_800AB4E8(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "chaos";
    ChaosWork * work = (ChaosWork *) __memAlloc(HEAP_EFFECT, sizeof(ChaosWork));
    entry->userWork = work;
    entry->mainFunc = fn_800AB62C;
    entry->flags |= 2;
    work->cameraId = CAM_ID_3D;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->type = type;
    work->state = 0;
    work->frame = 0;
    work->animId = fn_8005FB4C(names[type], "A");
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->deleting = false;
    work->scale = 1.0f;
    return entry;
}

void fn_800AB5EC(EffEntry * entry, s32 cameraId)
{
    ((ChaosWork *) entry->userWork)->cameraId = cameraId;
}

// NOT_DECOMPILED fn_800AB5F8

void fn_800AB62C(EffEntry * entry)
{
    ChaosWork * work = (ChaosWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->deleting = true;
    }
    if (work->deleting)
    {
        work->scale -= 1.0f / 60.0f;
        if (work->scale < 0.0f)
        {
            effDelete(entry);
            return;
        }
    }
    switch (work->state)
    {
        case 0:
            if (work->frame > work->duration)
            {
                work->frame = 0;
                work->animId = fn_8005FB4C(names[work->type], "B");
                work->duration = (s32) fn_8005FD6C((u32) work->animId);
                work->state++;
            }
            break;
        case 1:
            break;
    }
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(work->cameraId, 13, 10.0f + dispCalcZ(&pos), fn_800AB778, entry);
}

void fn_800AB778(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ChaosWork * work = (ChaosWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    if (work->type == 1)
        PSMTXTrans(move, 0.0f, 0.0f, -40.0f);
    else
        PSMTXTrans(move, 0.0f, 0.0f, 0.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
