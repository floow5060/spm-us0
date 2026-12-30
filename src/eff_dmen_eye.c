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
/* 0x00 */ Vec3 position;
/* 0x0C */ s32 animId;
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration; // in frames
/* 0x18 */ EffTargetUnion target;
} DmenEyeWork;
SIZE_ASSERT(DmenEyeWork, 0x34)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
void fn_8005FA50(s32 param_1);
s32 fn_80062FA0(EffTargetUnion * target, s32 param_2, const char * name, Mtx34 mtx);
EffEntry * fn_800B5DCC(f32 x, f32 y, f32 z);
void fn_800B5EA4(EffEntry * entry, s32 evtId, const char * name);
void fn_800B5EB0(EffEntry * entry);
void fn_800B5FAC(s32 cameraId, void * param);

EffEntry * fn_800B5DCC(f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "dmen_eye";
    DmenEyeWork * work = (DmenEyeWork *) __memAlloc(HEAP_EFFECT, sizeof(DmenEyeWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B5EB0;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("dmen_eye", "A");
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    fn_80063080(&work->target);
    fn_80063094(&work->target);
    return entry;
}

void fn_800B5EA4(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((DmenEyeWork *) entry->userWork)->target, evtId, name);
}

void fn_800B5EB0(EffEntry * entry)
{
    DmenEyeWork * work = (DmenEyeWork *) entry->userWork;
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
    // Only the position is used here
    f32 scaleX, scaleY, angleY, angleZ;
    fn_80061DA0(&work->target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &angleZ, 0.0f, 0.0f);
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800B5FAC, entry);
}

void fn_800B5FAC(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    DmenEyeWork * work = (DmenEyeWork *) entry->userWork;
    Mtx34 mtx, move, result, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    if (!fn_80062FA0(&work->target, 6, NULL, mtx))
    {
        PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
        PSMTXConcat(mtx, rotation, mtx);
        fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    }
    else
    {
        // One for each eye
        PSMTXTrans(move, -17.0f, 83.0f, 17.0f);
        PSMTXConcat(mtx, move, result);
        PSMTXConcat(result, rotation, result);
        fn_8005FA50(0);
        fn_8005F714(work->animId, result, (f32) (work->frame - 1));
        fn_8005FA50(-1);

        PSMTXTrans(move, -17.0f, 83.0f, -17.0f);
        PSMTXConcat(mtx, move, result);
        PSMTXConcat(result, rotation, result);
        fn_8005FA50(0);
        fn_8005F714(work->animId, result, (f32) (work->frame - 1));
        fn_8005FA50(-1);
    }
}

}
