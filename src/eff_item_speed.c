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
/* 0x00 */ s32 type; // 0 speed, others slow
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 angleZ; // in degrees
/* 0x14 */ f32 scale;
/* 0x18 */ s32 frame;
/* 0x1C */ s32 duration; // in frames
/* 0x20 */ s32 animId;
/* 0x24 */ EffTargetUnion target;
} ItemSpeedWork;
SIZE_ASSERT(ItemSpeedWork, 0x40)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_8005F8D0(s32 mode, GXColor color1, GXColor color2, f32 value);
EffEntry * fn_800A4A64(s32 type, f32 x, f32 y, f32 z, f32 angleZ);
void fn_800A4BA0(EffEntry * entry);
void fn_800A4BAC(EffEntry * entry);
void fn_800A4CC0(s32 cameraId, void * param);

EffEntry * fn_800A4A64(s32 type, f32 x, f32 y, f32 z, f32 angleZ)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "item_speed";
    ItemSpeedWork * work = (ItemSpeedWork *) __memAlloc(HEAP_EFFECT, sizeof(ItemSpeedWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A4BAC;
    entry->flags |= 2;
    work->type = type;
    if (type == 0)
        work->animId = fn_8005FB4C("item_speed", NULL);
    else
        work->animId = fn_8005FB4C("item_slow", NULL);
    work->frame = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = 1.0f;
    work->angleZ = angleZ;
    work->duration = (s32) fn_8005FD6C((u32) work->animId | 0xffff);
    fn_80063080(&work->target);
    return entry;
}

void fn_800A4BA0(EffEntry * entry)
{
    fn_80063094(&((ItemSpeedWork *) entry->userWork)->target);
}

void fn_800A4BAC(EffEntry * entry)
{
    ItemSpeedWork * work = (ItemSpeedWork *) entry->userWork;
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
    f32 scaleX, scaleY, angleY;
    // Both US0 callers set the player target immediately after creation.
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &work->angleZ, 0.0f, 0.5f);
    work->scale = 0.5f * (scaleX + scaleY);
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A4CC0, entry);
}

void fn_800A4CC0(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ItemSpeedWork * work = (ItemSpeedWork *) entry->userWork;
    static const GXColor colors[] = {{253, 71, 3, 255}, {50, 211, 203, 255}};
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, -5.0f);
    PSMTXConcat(mtx, move, mtx);

    static const GXColor gray = {225, 225, 225, 255};
    fn_8005F8D0(17, gray, colors[work->type], 1.0f);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    fn_8005F8D0(-1, gray, gray, 1.0f);
}

}
