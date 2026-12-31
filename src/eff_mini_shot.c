#include <common.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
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
/* 0x0C */ f32 angleZ; // in degrees
/* 0x10 */ f32 scale;
/* 0x14 */ s32 animId;
/* 0x18 */ s32 frame;
/* 0x1C */ s32 duration; // in frames
/* 0x20 */ s32 cameraId;
} MiniShotWork;
SIZE_ASSERT(MiniShotWork, 0x24)

EffEntry * fn_8024CABC(s32 type, f32 x, f32 y, f32 z, f32 scale, s32 cameraId);
void fn_8024CBF4(EffEntry * entry);
void fn_8024CCD0(s32 cameraId, void * param);
void fn_8024CDB0(s32 cameraId, void * param);

EffEntry * fn_8024CABC(s32 type, f32 x, f32 y, f32 z, f32 scale, s32 cameraId)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "mini_shot";
    MiniShotWork * work = (MiniShotWork *) __memAlloc(HEAP_EFFECT, sizeof(MiniShotWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024CBF4;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("mini_shot",
                               type == 0 ? "A" : type == 1 ? "B" : type == 2 ? "C" : "D");
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->angleZ = frand(360.0f);
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->cameraId = cameraId;
    return entry;
}

void fn_8024CBF4(EffEntry * entry)
{
    MiniShotWork * work = (MiniShotWork *) entry->userWork;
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
    // The original uses the 3D drawing for the 2D camera, the reverse of mini_spin
    if (work->cameraId == CAM_ID_2D)
        dispEntry(work->cameraId, 10, dispCalcZ(&pos), fn_8024CDB0, entry);
    else
        dispEntry(work->cameraId, 4, 800.0f, fn_8024CCD0, entry);
}

void fn_8024CCD0(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    MiniShotWork * work = (MiniShotWork *) entry->userWork;
    Mtx34 mtx, move;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, 2.0f, 2.0f, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

void fn_8024CDB0(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MiniShotWork * work = (MiniShotWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXScale(move, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
