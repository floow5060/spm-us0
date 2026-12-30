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
/* 0x00 */ f32 scale;
/* 0x04 */ Vec3 velocity;
/* 0x10 */ s32 animId;
/* 0x14 */ s16 type;
/* 0x16 */ s16 duration; // in frames
/* 0x18 */ s16 frame;
/* 0x1A */ s16 visible;
/* 0x1C */ EffTargetUnion target;
/* 0x38 */ Mtx34 mtx;
} PansyOnpuWork;
SIZE_ASSERT(PansyOnpuWork, 0x68)

void fn_80063080(EffTargetUnion * target);
EffEntry * fn_800B0060(s16 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800B0320(EffEntry * entry);
void fn_800B0430(s32 cameraId, void * param);

static const char * noteNames[] = {"D1", "D2", "D3", "D4"};

EffEntry * fn_800B0060(s16 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "pansy_onpu";
    PansyOnpuWork * work = (PansyOnpuWork *) __memAlloc(HEAP_EFFECT, sizeof(PansyOnpuWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B0320;
    entry->flags |= 2;
    work->type = type;
    work->animId = fn_8005FB4C("pansy_attack", noteNames[irand(3)]);
    PSMTXIdentity(work->mtx);
    work->mtx[0][3] = x;
    work->mtx[1][3] = y;
    work->mtx[2][3] = z;
    work->mtx[0][0] = scale;
    work->mtx[1][1] = scale;
    work->mtx[2][2] = scale;
    work->velocity.x = 1.0f;
    work->velocity.y = 0.0f;
    work->velocity.z = 0.0f;
    work->scale = scale;
    work->visible = true;
    work->duration = (s16) fn_8005FD6C((u32) work->animId);
    work->frame = 0;
    fn_80063080(&work->target);
    return entry;
}

// NOT_DECOMPILED fn_800B01B8

void fn_800B0320(EffEntry * entry)
{
    PansyOnpuWork * work = (PansyOnpuWork *) entry->userWork;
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
    work->velocity.x += 0.04f * -work->velocity.x;
    work->velocity.y += 0.04f * -work->velocity.y;
    work->velocity.z += 0.04f * -work->velocity.z;
    work->mtx[0][3] += work->velocity.x;
    work->mtx[1][3] += work->velocity.y;
    work->mtx[2][3] += work->velocity.z;
    Vec3 pos;
    pos = (Vec3) {work->mtx[0][3], work->mtx[1][3], work->mtx[2][3]};
    work->frame++;
    if (work->visible)
        dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800B0430, entry);
}

void fn_800B0430(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    PansyOnpuWork * work = (PansyOnpuWork *) entry->userWork;
    fn_8005F714(work->animId, work->mtx, (f32) (work->frame - 1));
}

}
