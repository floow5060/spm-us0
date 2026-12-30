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
/* 0x10 */ f32 scale;
/* 0x14 */ s32 animId;
/* 0x18 */ s32 duration; // in frames
/* 0x1C */ s32 frame;
/* 0x20 */ u8 unknown_0x20[4];
/* 0x24 */ EffTargetUnion target;
} EventTamara3Work;
SIZE_ASSERT(EventTamara3Work, 0x40)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
EffEntry * fn_800A67BC(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800A689C(EffEntry * entry);
void fn_800A6994(s32 cameraId, void * param);

EffEntry * fn_800A67BC(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "event_tamara3";
    EventTamara3Work * work = (EventTamara3Work *) __memAlloc(HEAP_EFFECT, sizeof(EventTamara3Work));
    entry->userWork = work;
    entry->mainFunc = fn_800A689C;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->type = type;
    work->scale = scale;
    work->animId = fn_8005FB4C("event_tamara3", "A");
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0;
    fn_80063080(&work->target);
    return entry;
}

void fn_800A689C(EffEntry * entry)
{
    EventTamara3Work * work = (EventTamara3Work *) entry->userWork;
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
    // Only the position is used here
    f32 scaleX, scaleY, angleY, angleZ;
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &angleZ, 0.0f, 0.0f);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A6994, entry);
}

void fn_800A6994(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    EventTamara3Work * work = (EventTamara3Work *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
