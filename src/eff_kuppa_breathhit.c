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
void fn_8005FA50(s32 mode);

typedef struct
{
/* 0x00 */ s32 type; // set, but not used by the other functions
/* 0x04 */ Vec3 position;
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration; // in frames
/* 0x18 */ s32 animId;
/* 0x1C */ f32 angleZ; // in degrees
/* 0x20 */ f32 scale;
} KuppaBreathHitWork;
SIZE_ASSERT(KuppaBreathHitWork, 0x24)

EffEntry * fn_8024E628(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_8024E740(EffEntry * entry);
void fn_8024E7EC(s32 cameraId, void * param);

EffEntry * fn_8024E628(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "kuppa_breathhit";
    KuppaBreathHitWork * work =
        (KuppaBreathHitWork *) __memAlloc(HEAP_EFFECT, sizeof(KuppaBreathHitWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024E740;
    entry->flags |= 2;
    work->type = type;
    work->animId = fn_8005FB4C("kuppa_breathhit", "A");
    work->frame = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angleZ = frand(360.0f);
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->scale = scale;
    return entry;
}

void fn_8024E740(EffEntry * entry)
{
    KuppaBreathHitWork * work = (KuppaBreathHitWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_8024E7EC, entry);
}

void fn_8024E7EC(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    KuppaBreathHitWork * work = (KuppaBreathHitWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, mtx);
    fn_8005FA50(0);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    fn_8005FA50(-1);
}

}
