#include <common.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ s32 type; // set, but not used by the other functions
/* 0x04 */ Vec3 position;
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration; // in frames
/* 0x18 */ s32 animId;
} FairynGetWork;
SIZE_ASSERT(FairynGetWork, 0x1c)

EffEntry * fn_8024DB08(s32 type, f32 x, f32 y, f32 z);
void fn_8024DBE0(EffEntry * entry);
void fn_8024DC8C(s32 cameraId, void * param);

EffEntry * fn_8024DB08(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "fairyn_get";
    FairynGetWork * work = (FairynGetWork *) __memAlloc(HEAP_EFFECT, sizeof(FairynGetWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024DBE0;
    entry->flags |= 2;
    work->type = type;
    work->animId = fn_8005FB4C("fairyn_get", "A");
    work->frame = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    return entry;
}

void fn_8024DBE0(EffEntry * entry)
{
    FairynGetWork * work = (FairynGetWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8024DC8C, entry);
}

void fn_8024DC8C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    FairynGetWork * work = (FairynGetWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
