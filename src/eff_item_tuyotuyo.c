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
/* 0x10 */ f32 angleZ; // of the target, in degrees
/* 0x14 */ f32 scale;
/* 0x18 */ s32 frame;
/* 0x1C */ s32 duration; // in frames
/* 0x20 */ s32 animId;
/* 0x24 */ EffTargetUnion target;
/* 0x40 */ bool flip;
/* 0x44 */ s32 scissorId; // -1 for none
} ItemTuyotuyoWork;
SIZE_ASSERT(ItemTuyotuyoWork, 0x48)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_8005AF70(s32 scissorId);
EffEntry * fn_800AE200(s32 type, f32 x, f32 y, f32 z);
void fn_800AE31C(EffEntry * entry);
void fn_800AE328(EffEntry * entry, s32 scissorId);
void fn_800AE334(EffEntry * entry);
void fn_800AE4A8(s32 cameraId, void * param);

EffEntry * fn_800AE200(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "item_tuyotuyo";
    ItemTuyotuyoWork * work = (ItemTuyotuyoWork *) __memAlloc(HEAP_EFFECT, sizeof(ItemTuyotuyoWork));
    entry->userWork = work;
    entry->mainFunc = fn_800AE334;
    entry->flags |= 2;
    work->type = type;
    work->animId = fn_8005FB4C("item_tuyotuyo", "A");
    work->frame = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = 1.0f;
    work->angleZ = 0.0f;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    fn_80063080(&work->target);
    fn_80063094(&work->target);
    work->flip = false;
    work->scissorId = -1;
    return entry;
}

void fn_800AE31C(EffEntry * entry)
{
    fn_80063094(&((ItemTuyotuyoWork *) entry->userWork)->target);
}

void fn_800AE328(EffEntry * entry, s32 scissorId)
{
    ((ItemTuyotuyoWork *) entry->userWork)->scissorId = scissorId;
}

void fn_800AE334(EffEntry * entry)
{
    ItemTuyotuyoWork * work = (ItemTuyotuyoWork *) entry->userWork;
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
    work->flip = false;
    if ((work->angleZ == -90.0f || work->angleZ == 180.0f) && !camCheck3d(CAM_ID_3D))
        work->flip ^= 1;
    work->scale = 0.5f * (scaleX + scaleY);
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    if (work->scissorId >= 0)
        fn_8005AF70(work->scissorId);
    dispEntry(CAM_ID_7, 10, dispCalcZ(&pos), fn_800AE4A8, entry);
}

void fn_800AE4A8(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ItemTuyotuyoWork * work = (ItemTuyotuyoWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    // US0 computes the camera rotation without applying it.
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    if (work->flip)
    {
        PSMTXScale(move, -1.0f, 1.0f, 1.0f);
        PSMTXConcat(mtx, move, mtx);
    }
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, 0.0f);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
