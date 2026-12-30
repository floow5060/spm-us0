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
/* 0x00 */ s32 type; // 0 is the guard, all others only the shape of the cage
/* 0x04 */ s32 animIds[4]; // 0 for none
/* 0x14 */ s32 frame; // zeroed by HEAP_EFFECT
/* 0x18 */ s32 duration; // in frames
/* 0x1C */ EffTargetUnion target;
/* 0x38 */ Mtx34 mtx; // of the target
/* 0x68 */ f32 angleZ; // in degrees, of the second animation
} JigenGuardWork;
SIZE_ASSERT(JigenGuardWork, 0x6c)

void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
void fn_8005FA44(s32 param_1);
void fn_8005F998(GXColor color);
void fn_8005FACC(bool enable);
void fn_8005FB24(s32 mode);
s32 fn_800622E0(EffTargetUnion * target, s32 param_2, Mtx34 mtx, void * param_4, void * param_5,
                f32 param_6, f32 param_7, f32 param_8, f32 scaleX, f32 scaleY, f32 scaleZ);
EffEntry * fn_800BA62C(s32 type);
void fn_800BA74C(EffEntry * entry, s32 evtId, const char * name);
void fn_800BA758(EffEntry * entry);
void fn_800BA864(s32 cameraId, void * param);

EffEntry * fn_800BA62C(s32 type)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "jigen_guard";
    JigenGuardWork * work = (JigenGuardWork *) __memAlloc(HEAP_EFFECT, sizeof(JigenGuardWork));
    entry->userWork = work;
    entry->mainFunc = fn_800BA758;
    entry->flags |= 2;
    work->type = type;
    if (type == 0)
    {
        work->animIds[0] = fn_8005FB4C("jigen_guard", "A");
        work->animIds[1] = fn_8005FB4C("jigen_guard", "B");
        work->animIds[2] = fn_8005FB4C("jigen_guard", "C");
        work->animIds[3] = fn_8005FB4C("jigen_guard", "D");
    }
    else
    {
        work->animIds[0] = 0;
        work->animIds[1] = 0;
        work->animIds[2] = fn_8005FB4C("event_cage", "B");
        work->animIds[3] = 0;
    }
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[2] | 0xffff);
    work->angleZ = frand(360.0f);
    fn_80063080(&work->target);
    fn_80063094(&work->target);
    return entry;
}

void fn_800BA74C(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((JigenGuardWork *) entry->userWork)->target, evtId, name);
}

void fn_800BA758(EffEntry * entry)
{
    JigenGuardWork * work = (JigenGuardWork *) entry->userWork;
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
    if (!fn_800622E0(&work->target, 0, work->mtx, NULL, NULL, 0.0f, 0.5f, 0.5f, 1.0f, 1.0f, 1.0f))
        return;
    if (work->type == 1)
        work->mtx[1][3] -= 30.0f;
    Vec3 pos;
    pos = (Vec3) {work->mtx[0][3], work->mtx[1][3], work->mtx[2][3]};
    work->frame++;
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800BA864, entry);
}

void fn_800BA864(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    JigenGuardWork * work = (JigenGuardWork *) entry->userWork;
    if (work->animIds[2] != 0)
    {
        // Drawn in black
        fn_8005FACC(true);
        fn_8005FB24(7);
        fn_8005F998((GXColor) {0, 0, 0, 255});
        fn_8005F714(work->animIds[2], work->mtx, (f32) (work->frame - 1));
        fn_8005FACC(false);
        fn_8005F998((GXColor) {255, 255, 255, 255});
    }
    if (work->animIds[1] != 0)
    {
        Mtx34 mtx;
        PSMTXRotRad(DEG_TO_RAD(work->angleZ), mtx, 'z');
        PSMTXConcat(work->mtx, mtx, mtx);
        fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
    }
    if (work->animIds[0] != 0 || work->animIds[3] != 0)
    {
        fn_8005FA44(1);
        fn_8005F714(work->animIds[0], work->mtx, (f32) (work->frame - 1));
        fn_8005FA44(-1);
        fn_8005F714(work->animIds[3], work->mtx, (f32) (work->frame - 1));
        fn_8005FA44(2);
        fn_8005F714(work->animIds[0], work->mtx, (f32) (work->frame - 1));
        fn_8005FA44(-1);
    }
}

}
