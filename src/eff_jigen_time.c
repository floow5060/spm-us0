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
/* 0x00 */ s32 type; // 0 slow, others haste
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 angleY; // of the target, in degrees
/* 0x14 */ s32 animIds[3]; // the third one only for type 0
/* 0x20 */ s32 duration; // in frames
/* 0x24 */ s32 frame;
/* 0x28 */ EffTargetUnion target;
} JigenTimeWork;
SIZE_ASSERT(JigenTimeWork, 0x44)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
EffEntry * fn_8009D274(s32 type, f32 x, f32 y, f32 z);
void fn_8009D3C8(EffEntry * entry, s32 evtId, const char * name);
void fn_8009D3D4(EffEntry * entry);
void fn_8009D4CC(s32 cameraId, void * param);

EffEntry * fn_8009D274(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "jigen_time";
    JigenTimeWork * work = (JigenTimeWork *) __memAlloc(HEAP_EFFECT, sizeof(JigenTimeWork));
    entry->userWork = work;
    entry->mainFunc = fn_8009D3D4;
    entry->flags |= 2;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angleY = 0.0f;
    work->type = type;
    if (type == 0)
    {
        work->animIds[0] = fn_8005FB4C("jigen_slow", "A");
        work->animIds[1] = fn_8005FB4C("jigen_slow", "B");
        work->animIds[2] = fn_8005FB4C("jigen_slow", "C");
    }
    else
    {
        work->animIds[0] = fn_8005FB4C("jigen_haste", "A");
        work->animIds[1] = fn_8005FB4C("jigen_haste", "B");
    }
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
    work->frame = 0;
    fn_80063080(&work->target);
    return entry;
}

void fn_8009D3C8(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((JigenTimeWork *) entry->userWork)->target, evtId, name);
}

void fn_8009D3D4(EffEntry * entry)
{
    JigenTimeWork * work = (JigenTimeWork *) entry->userWork;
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
    f32 scaleX, scaleY, angleZ;
    fn_80061DA0(&work->target, 0, &work->position.x, &work->position.y, &work->position.z, NULL,
                &scaleX, &scaleY, NULL, &work->angleY, &angleZ, 0.0f, 0.5f);
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8009D4CC, entry);
}

void fn_8009D4CC(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    JigenTimeWork * work = (JigenTimeWork *) entry->userWork;
    // Behind the target, also when it is turned around
    f32 depth = -20.0f;
    if ((s32) work->angleY == 180)
        depth *= -1.0f;
    Mtx34 mtx, move, part;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    if (work->type == 0)
    {
        PSMTXRotRad(DEG_TO_RAD(work->angleY), move, 'y');
        PSMTXConcat(mtx, move, part);
        PSMTXTrans(move, 0.0f, 0.0f, depth);
        PSMTXConcat(part, move, part);
        fn_8005F714(work->animIds[0], part, (f32) (work->frame - 1));
        fn_8005F714(work->animIds[1], part, (f32) (work->frame - 1));

        PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), move, 'y');
        PSMTXConcat(mtx, move, part);
        PSMTXTrans(move, 0.0f, 0.0f, depth);
        PSMTXConcat(part, move, part);
        fn_8005F714(work->animIds[2], part, (f32) (work->frame - 1));
    }
    else
    {
        PSMTXRotRad(DEG_TO_RAD(work->angleY), move, 'y');
        PSMTXConcat(mtx, move, part);
        PSMTXTrans(move, 0.0f, 0.0f, depth);
        PSMTXConcat(part, move, part);
        fn_8005F714(work->animIds[0], part, (f32) (work->frame - 1));
        fn_8005F714(work->animIds[1], part, (f32) (work->frame - 1));
    }
}

}
