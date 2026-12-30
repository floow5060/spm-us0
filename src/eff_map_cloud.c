#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/spmario.h>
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
/* 0x00 */ Vec3 position;
/* 0x0C */ f32 scale;
/* 0x10 */ s32 animId;
/* 0x14 */ s16 duration; // in frames
/* 0x16 */ s16 frame; // zeroed by HEAP_EFFECT
/* 0x18 */ f32 depth; // random depth offset
/* 0x1C */ EffTargetUnion target;
/* 0x38 */ bool updateTarget; // takes the position of the target once
/* 0x39 */ bool flipX;
/* 0x3A */ bool invert;
} MapCloudWork;
SIZE_ASSERT(MapCloudWork, 0x3c)

void fn_8005FA5C(s32 param_1);

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
EffEntry * fn_8009EF5C(s32 type, f32 x, f32 y, f32 z);
void fn_8009F098(EffEntry * entry);
void fn_8009F0D0(EffEntry * entry);
void fn_8009F0F0(EffEntry * entry, f32 scale);
void fn_8009F0FC(EffEntry * entry);
void fn_8009F2D0(s32 cameraId, void * param);

EffEntry * fn_8009EF5C(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "map_cloud";
    MapCloudWork * work = (MapCloudWork *) __memAlloc(HEAP_EFFECT, sizeof(MapCloudWork));
    entry->userWork = work;
    entry->mainFunc = fn_8009F0FC;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->depth = 0.02f * (gp->frameCounter & 15);
    work->scale = 1.0f;
    work->animId = fn_8005FB4C("map_cloud", type == 0 ? "A" : "B");
    work->duration = (s16) fn_8005FD6C((u32) work->animId);
    fn_80063080(&work->target);
    work->invert = false;
    work->flipX = false;
    work->updateTarget = false;
    return entry;
}

void fn_8009F098(EffEntry * entry)
{
    MapCloudWork * work = (MapCloudWork *) entry->userWork;
    fn_80063094(&work->target);
    work->updateTarget = true;
}

void fn_8009F0D0(EffEntry * entry)
{
    MapCloudWork * work = (MapCloudWork *) entry->userWork;
    work->invert ^= 1;
}

void fn_8009F0F0(EffEntry * entry, f32 scale)
{
    ((MapCloudWork *) entry->userWork)->scale = scale;
}

void fn_8009F0FC(EffEntry * entry)
{
    MapCloudWork * work = (MapCloudWork *) entry->userWork;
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
    if (work->updateTarget)
    {
        work->flipX = false;
        if (work->invert)
            work->flipX ^= 1;
        f32 scaleX, scaleY, angleY, angleZ;
        if (fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z,
                        NULL, &scaleX, &scaleY, NULL, &angleY, &angleZ, 0.0f, 0.0f))
        {
            if (angleY > 90.0f || angleY < -90.0f)
                work->flipX ^= 1;
            if ((angleZ == -90.0f || angleZ == 180.0f) && !camCheck3d(CAM_ID_3D))
                work->flipX ^= 1;
        }
        work->updateTarget = false;
    }
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, (s8) (camCheck3d(CAM_ID_3D) ? 7 : 9), dispCalcZ(&pos), fn_8009F2D0, entry);
}

void fn_8009F2D0(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MapCloudWork * work = (MapCloudWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, work->depth);
    PSMTXConcat(mtx, move, mtx);
    if (!camCheck3d(CAM_ID_3D))
        fn_8005FA5C(3);
    if (!work->flipX)
    {
        PSMTXScale(move, -work->scale, work->scale, 1.0f);
        PSMTXConcat(mtx, move, mtx);
    }
    else
    {
        PSMTXScale(move, work->scale, work->scale, 1.0f);
        PSMTXConcat(mtx, move, mtx);
    }
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    fn_8005FA5C(0);
}

}
