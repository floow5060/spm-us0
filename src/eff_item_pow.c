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
/* 0x00 */ s32 type; // 0 POW, others slow
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 angleZ; // of the target, in degrees
/* 0x14 */ f32 scale;
/* 0x18 */ s32 frame; // stays at the duration
/* 0x1C */ s32 duration; // in frames
/* 0x20 */ s32 animId;
/* 0x24 */ s32 delay; // in frames
/* 0x28 */ EffTargetUnion target;
/* 0x44 */ bool flip; // set, but not used by the other functions
} ItemPowWork;
SIZE_ASSERT(ItemPowWork, 0x48)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
EffEntry * fn_800A7F60(s32 type, s32 delay, f32 x, f32 y, f32 z);
void fn_800A8090(EffEntry * entry, s32 delay);
void fn_800A80A4(EffEntry * entry);
void fn_800A8204(s32 cameraId, void * param);

EffEntry * fn_800A7F60(s32 type, s32 delay, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "item_pow";
    ItemPowWork * work = (ItemPowWork *) __memAlloc(HEAP_EFFECT, sizeof(ItemPowWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A80A4;
    entry->flags |= 2;
    work->type = type;
    if (type == 0)
        work->animId = fn_8005FB4C("item_pow", NULL);
    else
        work->animId = fn_8005FB4C("item_slow", NULL);
    work->frame = 0;
    work->delay = delay;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = 1.0f;
    work->angleZ = 0.0f;
    work->duration = (s32) fn_8005FD6C((u32) work->animId | 0xffff);
    fn_80063080(&work->target);
    fn_80063094(&work->target);
    work->flip = false;
    return entry;
}

void fn_800A8090(EffEntry * entry, s32 delay)
{
    ItemPowWork * work = (ItemPowWork *) entry->userWork;
    work->delay = delay;
    work->frame = 0;
}

void fn_800A80A4(EffEntry * entry)
{
    ItemPowWork * work = (ItemPowWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->frame > work->duration)
        work->frame = work->duration;
    // Use the target angle without moving the effect
    f32 x, y, z, scaleX, scaleY, angleY;
    fn_80061DA0(&work->target, 1, &x, &y, &z, NULL, &scaleX, &scaleY, NULL, &angleY, &work->angleZ,
                0.0f, 0.0f);
    work->flip = false;
    if ((work->angleZ == -90.0f || work->angleZ == 180.0f) && !camCheck3d(CAM_ID_3D))
        work->flip ^= 1;
    if (work->delay > 0)
        work->delay--;
    else
        work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_7, 10, dispCalcZ(&pos), fn_800A8204, entry);
}

void fn_800A8204(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ItemPowWork * work = (ItemPowWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
