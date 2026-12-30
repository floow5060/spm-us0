#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/eff/eff_item_exe.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

void fn_8005F8D0(s32 param_1, GXColor color1, GXColor color2, f32 param_4);
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063094(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
void fn_8005AF70(s32 scissorId);
void fn_800B339C(EffEntry * entry);
void fn_800B33A8(EffEntry * entry, s32 evtId, const char * name);
void fn_800B33B4(EffEntry * entry, s32 scissorId);
void fn_800B33C0(EffEntry * entry);
void fn_800B34EC(s32 cameraId, void * param);

// NOT_DECOMPILED effItemExeEntry

void fn_800B339C(EffEntry * entry)
{
    fn_80063094(&((EffItemExe *) entry->userWork)->target);
}

void fn_800B33A8(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((EffItemExe *) entry->userWork)->target, evtId, name);
}

void fn_800B33B4(EffEntry * entry, s32 scissorId)
{
    ((EffItemExe *) entry->userWork)->scissorNo = scissorId;
}

void fn_800B33C0(EffEntry * entry)
{
    EffItemExe * work = (EffItemExe *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->frmCtr > work->numFrames)
    {
        effDelete(entry);
        return;
    }
    Vec3 pos;
    f32 scaleX, scaleY, angleY, angleZ;
    if (fn_80061DA0(&work->target, 1, &pos.x, &pos.y, &pos.z, &work->pos2, &scaleX, &scaleY, NULL,
                    &angleY, &angleZ, 0.0f, 0.5f))
    {
        work->pos.x = pos.x;
        work->pos.y = pos.y;
        work->pos.z = pos.z;
        work->zRotation1 = angleZ;
        work->scale = scaleX > scaleY ? scaleX : scaleY;
        work->frmCtr++;
        if (work->scissorNo >= 0)
            fn_8005AF70(work->scissorNo);
        dispEntry(work->camId, 10, dispCalcZ(&pos), fn_800B34EC, entry);
    }
}

void fn_800B34EC(s32 cameraId, void * param)
{
    static const GXColor yellow = {255, 232, 5, 255};
    static const GXColor white = {255, 255, 255, 255};
    EffEntry * entry = (EffEntry *) param;
    EffItemExe * work = (EffItemExe *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->pos.x, work->pos.y, work->pos.z);
    PSMTXRotRad(DEG_TO_RAD(work->zRotation1), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, work->pos2.x, work->pos2.y, work->pos2.z + work->zOffset);
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->zRotation2), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    if (work->field0_0x0)
        fn_8005F8D0(17, white, yellow, 1.0f);
    fn_8005F714(work->effSubDatId, mtx, (f32) (work->frmCtr - 1));
    if (work->effSubDatId2 != 0)
    {
        if (work->field0_0x0)
            fn_8005F8D0(17, yellow, white, 1.0f);
        fn_8005F714(work->effSubDatId2, mtx, (f32) (work->frmCtr - 1));
    }
    if (work->field0_0x0)
        fn_8005F8D0(-1, white, white, 1.0f);
}

}
