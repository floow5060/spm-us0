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
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);

typedef struct
{
/* 0x00 */ s32 type; // index of the animation, 0 to 4
/* 0x04 */ Vec3 position; // of the target, from the first update on
/* 0x10 */ f32 angleZ; // of the target, in degrees
/* 0x14 */ f32 scale; // average of the target's x and y scale
/* 0x18 */ s32 frame;
/* 0x1C */ s32 duration; // in frames
/* 0x20 */ s32 animId;
/* 0x24 */ EffTargetUnion target;
} RoboPcitemGetWork;
SIZE_ASSERT(RoboPcitemGetWork, 0x40)

EffEntry * fn_8024F4D4(s32 type);
void fn_8024F5B8(EffEntry * entry);
void fn_8024F6CC(s32 cameraId, void * param);

static const char * anims[] = {"A", "B", "C", "D", "E"};

EffEntry * fn_8024F4D4(s32 type)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "robo_pcitem_get";
    RoboPcitemGetWork * work =
        (RoboPcitemGetWork *) __memAlloc(HEAP_EFFECT, sizeof(RoboPcitemGetWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024F5B8;
    entry->flags |= 2;
    work->type = type;
    work->animId = fn_8005FB4C("robo_PC-itemget", anims[type]);
    work->frame = 0;
    work->position.x = 0.0f;
    work->position.y = 0.0f;
    work->position.z = 0.0f;
    work->scale = 1.0f;
    work->angleZ = 0.0f;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    fn_80063080(&work->target);
    fn_80063094(&((RoboPcitemGetWork *) entry->userWork)->target);
    return entry;
}

void fn_8024F5B8(EffEntry * entry)
{
    RoboPcitemGetWork * work = (RoboPcitemGetWork *) entry->userWork;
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
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &work->angleZ, 0.0f, 0.5f);
    work->scale = 0.5f * (scaleX + scaleY);
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8024F6CC, entry);
}

void fn_8024F6CC(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    RoboPcitemGetWork * work = (RoboPcitemGetWork *) entry->userWork;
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
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
