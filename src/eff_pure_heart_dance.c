#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/dispdrv.h>
#include <spm/eff_sub.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale;
/* 0x14 */ s32 animId;
/* 0x18 */ s32 frame;
/* 0x1C */ s32 duration; // in frames
} PureHeartDanceWork;
SIZE_ASSERT(PureHeartDanceWork, 0x20)

EffEntry * fn_800ADB9C(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800ADD2C(s32 cameraId, void * param);
void fn_800ADC80(EffEntry * entry);

EffEntry * fn_800ADB9C(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    static const char * animations[] = {"A1", "A2", "A3", "A4", "A5", "A6", "A7", "A8"};
    EffEntry * entry = fn_800615C4();
    entry->effName = "pure_heart_dance";
    PureHeartDanceWork * work =
        (PureHeartDanceWork *) __memAlloc(HEAP_EFFECT, sizeof(PureHeartDanceWork));
    entry->userWork = work;
    entry->mainFunc = fn_800ADC80;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->animId = fn_8005FB4C("heart_dance", animations[type]);
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0;
    return entry;
}

void fn_800ADC80(EffEntry * entry)
{
    PureHeartDanceWork * work = (PureHeartDanceWork *) entry->userWork;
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
    dispEntry(CAM_ID_7, 13, dispCalcZ(&pos), fn_800ADD2C, entry);
}

void fn_800ADD2C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    PureHeartDanceWork * work = (PureHeartDanceWork *) entry->userWork;
    Mtx34 mtx, scale;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(scale, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, scale, mtx);
    fn_8005F998(fn_800610CC(work->type & 7));
    fn_8005F714(work->animId, mtx, work->frame - 1);
    fn_8005F998((GXColor) {255, 255, 255, 255});
}

}
