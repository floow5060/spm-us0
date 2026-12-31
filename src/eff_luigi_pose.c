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
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);

typedef struct
{
/* 0x00 */ s32 type; // set, but not used by the other functions
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scale;
/* 0x14 */ s32 animIds[2]; // by the state
/* 0x1C */ s32 duration; // of the first animation, in frames
/* 0x20 */ s32 frame; // of the current state
/* 0x24 */ s32 state; // 1 lasts until the effect is deleted
/* 0x28 */ EffTargetUnion target;
} LuigiPoseWork;
SIZE_ASSERT(LuigiPoseWork, 0x44)

EffEntry * fn_8024CE9C(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_8024CF94(EffEntry * entry, s32 evtId, const char * name);
void fn_8024CFA0(EffEntry * entry);
void fn_8024D0B4(s32 cameraId, void * param);

EffEntry * fn_8024CE9C(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "luigi_pose";
    LuigiPoseWork * work = (LuigiPoseWork *) __memAlloc(HEAP_EFFECT, sizeof(LuigiPoseWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024CFA0;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->type = type;
    work->scale = scale;
    work->animIds[0] = fn_8005FB4C("luigi_pose", "A");
    work->animIds[1] = fn_8005FB4C("luigi_pose", "B");
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0]);
    work->state = 0;
    work->frame = 0;
    fn_80063080(&work->target);
    return entry;
}

void fn_8024CF94(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((LuigiPoseWork *) entry->userWork)->target, evtId, name);
}

void fn_8024CFA0(EffEntry * entry)
{
    LuigiPoseWork * work = (LuigiPoseWork *) entry->userWork;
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
                work->state++;
                work->frame = 0;
            }
            break;
    }
    work->frame++;

    // Only the position is used here
    f32 scaleX, scaleY, angleY, angleZ;
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &angleZ, 0.0f, 0.0f);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8024D0B4, entry);
}

void fn_8024D0B4(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    LuigiPoseWork * work = (LuigiPoseWork *) entry->userWork;
    Mtx34 mtx, move, result, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, -10.0f);
    PSMTXConcat(mtx, move, result);
    fn_8005F714(work->animIds[work->state], result, (f32) (work->frame - 1));
}

}
