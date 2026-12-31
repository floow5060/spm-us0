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
void fn_800631D4(EffTargetUnion * target, s32 fairyId);
void fn_800631E4(EffTargetUnion * target);

typedef struct
{
/* 0x00 */ s32 type; // set, but not used by the other functions
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 angleZ; // of the target, in degrees
/* 0x14 */ f32 scale; // average of the target's x and y scale
/* 0x18 */ u32 frame;
/* 0x1C */ u32 duration; // in frames
/* 0x20 */ s32 animId;
/* 0x24 */ EffTargetUnion target;
/* 0x40 */ bool flipX;
} ItemDokanWork;
SIZE_ASSERT(ItemDokanWork, 0x44)

EffEntry * fn_8024B61C(s32 type, f32 x, f32 y, f32 z);
void fn_8024B728(EffEntry * entry);
void fn_8024B734(EffEntry * entry, s32 fairyId);
void fn_8024B740(EffEntry * entry);
void fn_8024B74C(EffEntry * entry);
void fn_8024B8B4(s32 cameraId, void * param);

EffEntry * fn_8024B61C(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "item_dokan";
    ItemDokanWork * work = (ItemDokanWork *) __memAlloc(HEAP_EFFECT, sizeof(ItemDokanWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024B74C;
    entry->flags |= 2;
    work->type = type;
    work->animId = fn_8005FB4C("item_dokan", "A");
    work->frame = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = 1.0f;
    work->angleZ = 0.0f;
    work->duration = fn_8005FD6C((u32) work->animId);
    fn_80063080(&work->target);
    work->flipX = false;
    return entry;
}

// Mario as target
void fn_8024B728(EffEntry * entry)
{
    fn_80063094(&((ItemDokanWork *) entry->userWork)->target);
}

void fn_8024B734(EffEntry * entry, s32 fairyId)
{
    fn_800631D4(&((ItemDokanWork *) entry->userWork)->target, fairyId);
}

// The guide as target
void fn_8024B740(EffEntry * entry)
{
    fn_800631E4(&((ItemDokanWork *) entry->userWork)->target);
}

void fn_8024B74C(EffEntry * entry)
{
    ItemDokanWork * work = (ItemDokanWork *) entry->userWork;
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
    f32 scaleX, scaleY, angleY;
    if (fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z,
                    NULL, &scaleX, &scaleY, NULL, &angleY, &work->angleZ, 0.0f, 0.0f))
    {
        work->flipX = false;
        if ((work->angleZ == -90.0f || work->angleZ == 180.0f) && !camCheck3d(CAM_ID_3D))
            work->flipX ^= 1;
        work->scale = 0.5f * (scaleX + scaleY);
        Vec3 pos;
        pos = (Vec3) {work->position.x, work->position.y, work->position.z};
        dispEntry(CAM_ID_3D, 10, dispCalcZ(&pos), fn_8024B8B4, entry);
    }
}

void fn_8024B8B4(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ItemDokanWork * work = (ItemDokanWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXConcat(mtx, rotation, mtx);
    if (work->flipX)
    {
        PSMTXScale(move, -1.0f, 1.0f, 1.0f);
        PSMTXConcat(mtx, move, mtx);
    }
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    // US0 applies a zero translation after scaling.
    PSMTXTrans(move, 0.0f, 0.0f, 0.0f);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
