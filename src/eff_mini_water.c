#include <common.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ f32 scaleX;
/* 0x10 */ f32 scaleY;
/* 0x14 */ s32 frame;
/* 0x18 */ s32 duration;
/* 0x1C */ s32 type;
/* 0x20 */ s32 animId;
/* 0x24 */ s32 cameraId;
} MiniWaterWork;
SIZE_ASSERT(MiniWaterWork, 0x28)

EffEntry * fn_80251C60(s32 type, f32 x, f32 y, f32 z, f32 scaleX, f32 scaleY, s32 cameraId);
void fn_80251D30(EffEntry * entry);
void fn_80251E0C(s32 cameraId, void * param);
void fn_80251EC4(s32 cameraId, void * param);

EffEntry * fn_80251C60(s32 type, f32 x, f32 y, f32 z, f32 scaleX, f32 scaleY, s32 cameraId)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "mini_water";
    MiniWaterWork * work = (MiniWaterWork *) __memAlloc(HEAP_EFFECT, sizeof(MiniWaterWork));
    entry->userWork = work;
    entry->mainFunc = fn_80251D30;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scaleX = scaleX;
    work->scaleY = scaleY;
    work->animId = fn_8005FB4C("mini_water", "A");
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->cameraId = cameraId;
    return entry;
}

void fn_80251D30(EffEntry * entry)
{
    MiniWaterWork * work = (MiniWaterWork *) entry->userWork;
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
    if (work->cameraId != CAM_ID_2D)
        dispEntry(work->cameraId, 10, dispCalcZ(&pos), fn_80251EC4, entry);
    else
        dispEntry(work->cameraId, 4, 800.0f, fn_80251E0C, entry);
}

void fn_80251E0C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    MiniWaterWork * work = (MiniWaterWork *) entry->userWork;
    Mtx34 mtx, scale;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(scale, 2.0f, 2.0f, 1.0f);
    PSMTXConcat(mtx, scale, mtx);
    PSMTXScale(scale, work->scaleX, work->scaleY, 1.0f);
    PSMTXConcat(mtx, scale, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

void fn_80251EC4(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MiniWaterWork * work = (MiniWaterWork *) entry->userWork;
    Mtx34 mtx, scale, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXScale(scale, work->scaleX, work->scaleY, work->scaleX);
    PSMTXConcat(mtx, scale, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
}

}
