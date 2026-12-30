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
/* 0x14 */ s32 duration; // set, but not used by these functions
/* 0x18 */ EffTargetUnion target;
/* 0x34 */ s32 type;
/* 0x38 */ f32 alpha; // 0 to 1
} ZunbabaWeakPointWork;
SIZE_ASSERT(ZunbabaWeakPointWork, 0x3c)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
s32 fn_80062FA0(EffTargetUnion * target, s32 param_2, const char * name, Mtx34 mtx);
void fn_8005F998(GXColor color);
EffEntry * fn_800C1A34(s32 type, f32 x, f32 y, f32 z);
void fn_800C1B34(EffEntry * entry, s32 evtId, const char * name);
void fn_800C1B40(EffEntry * entry);
void fn_800C1C44(s32 cameraId, void * param);

EffEntry * fn_800C1A34(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "zunbaba_weak_p";
    ZunbabaWeakPointWork * work =
        (ZunbabaWeakPointWork *) __memAlloc(HEAP_EFFECT, sizeof(ZunbabaWeakPointWork));
    entry->userWork = work;
    entry->mainFunc = fn_800C1B40;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("zunbaba_weak_p", "A");
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->type = type;
    work->alpha = 0.0f;
    fn_80063080(&work->target);
    return entry;
}

void fn_800C1B34(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((ZunbabaWeakPointWork *) entry->userWork)->target, evtId, name);
}

void fn_800C1B40(EffEntry * entry)
{
    ZunbabaWeakPointWork * work = (ZunbabaWeakPointWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    // Only the position is used here
    f32 scaleX, scaleY, angleY, angleZ;
    fn_80061DA0(&work->target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &angleY, &angleZ, 0.0f, 0.0f);
    work->frame++;
    work->alpha += 1.0f / 30.0f;
    if (work->alpha > 1.0f)
        work->alpha = 1.0f;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800C1C44, entry);
}

void fn_800C1C44(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ZunbabaWeakPointWork * work = (ZunbabaWeakPointWork *) entry->userWork;
    GXColor color = {255, 255, 255, 0};
    color.a = (u8) (255.0f * work->alpha);
    Mtx34 mtx, move, result, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    if (!fn_80062FA0(&work->target, -1, "antena_light", mtx))
    {
        PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
        PSMTXConcat(mtx, rotation, mtx);
        fn_8005F998(color);
        fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
        fn_8005F998((GXColor) {255, 255, 255, 255});
    }
    else
    {
        PSMTXTrans(move, -12.0f, 24.0f, 0.0f);
        PSMTXConcat(mtx, move, result);
        // Keeps the position only
        result[0][0] = 1.0f;
        result[0][1] = 0.0f;
        result[0][2] = 0.0f;
        result[1][0] = 0.0f;
        result[1][1] = 1.0f;
        result[1][2] = 0.0f;
        result[2][0] = 0.0f;
        result[2][1] = 0.0f;
        result[2][2] = 1.0f;
        PSMTXConcat(result, rotation, result);
        fn_8005F998(color);
        fn_8005F714(work->animId, result, (f32) (work->frame - 1));
        fn_8005F998((GXColor) {255, 255, 255, 255});
    }
}

}
