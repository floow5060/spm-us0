/* This file is not linked into the final DOL. */

#include <common.h>
#include <wii/gx.h>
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
void fn_8005FACC(bool enable);
void fn_8005FB24(s32 value);

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ s32 animId;
/* 0x10 */ s32 type;
/* 0x14 */ s32 frame;
/* 0x18 */ s32 speed;
/* 0x1C */ s32 duration;
/* 0x20 */ bool useWorldPosition;
/* 0x24 */ Vec3 worldPosition;
} Switch3DWork;
SIZE_ASSERT(Switch3DWork, 0x30)

EffEntry * fn_800B7874(s32 type, f32 x, f32 y, f32 z);
void fn_800B79BC(EffEntry * entry);
void fn_800B7A6C(s32 cameraId, void * param);

EffEntry * fn_800B7874(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "3d_switch";
    Switch3DWork * work = (Switch3DWork *) __memAlloc(HEAP_EFFECT, sizeof(Switch3DWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B79BC;
    entry->flags |= 2;
    if (type >= 10)
    {
        work->worldPosition = (Vec3) {x, y, z};
        work->useWorldPosition = true;
        type -= 10;
    }
    work->type = type;
    work->animId = fn_8005FB4C("3D_switch", type != 0 ? "B" : "A");
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->speed = type == 2 ? 2 : 1;
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    return entry;
}

void fn_800B79BC(EffEntry * entry)
{
    Switch3DWork * work = (Switch3DWork *) entry->userWork;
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
    work->frame += work->speed;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_9, 10, dispCalcZ(&pos), fn_800B7A6C, entry);
}

static inline void drawSwitch(Switch3DWork * work, Mtx34 mtx)
{
    fn_8005FACC(true);
    fn_8005FB24(6);
    fn_8005F714(work->animId, mtx, work->frame - 1);
    fn_8005FACC(false);
}

void fn_800B7A6C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    Switch3DWork * work = (Switch3DWork *) entry->userWork;
    CamEntry * cam = camGetPtr(CAM_ID_2D);
    CamEntry saved = *camGetPtr(cameraId);
    Mtx34 mtx, rotation;
    if (work->type == 3)
    {
        PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
        PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
        PSMTXConcat(mtx, rotation, mtx);
        drawSwitch(work, mtx);
        return;
    }

    f32 viewport[6], projection[7];
    GXGetViewportv(viewport);
    GXGetProjectionv(projection);
    GXSetViewport(cam->viewport[0], cam->viewport[1], cam->viewport[2],
                  cam->viewport[3], cam->viewport[4], cam->viewport[5]);
    GXSetProjectionv(cam->projection);
    *camGetPtr(cameraId) = *camGetPtr(CAM_ID_2D);
    if (work->useWorldPosition)
    {
        Vec3 pos;
        getScreenPoint(&work->worldPosition, &pos);
        PSMTXTrans(mtx, pos.x, pos.y, pos.z);
    }
    else
    {
        PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    }
    drawSwitch(work, mtx);
    *camGetPtr(cameraId) = saved;
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    GXSetProjectionv(projection);
}

}
