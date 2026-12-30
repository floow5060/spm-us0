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
/* 0x00 */ s32 type;
/* 0x04 */ Vec3 position;
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration; // in frames
/* 0x18 */ s32 animIds[5];
/* 0x2C */ f32 angles[4]; // of the first four animations, in degrees
} DotHitWork;
SIZE_ASSERT(DotHitWork, 0x3c)

void fn_8005FA50(s32 mode);
EffEntry * fn_800A4E60(s32 type, f32 x, f32 y, f32 z);
void fn_800A4F8C(EffEntry * entry);
void fn_800A5038(s32 cameraId, void * param);

static const char * names[] = {"D_100", "D_80", "D_60", "D_40", "E"};

EffEntry * fn_800A4E60(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "dot_hit";
    DotHitWork * work = (DotHitWork *) __memAlloc(HEAP_EFFECT, sizeof(DotHitWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A4F8C;
    entry->flags |= 2;
    work->type = type;
    s32 i;
    for (i = 0; i < 5; i++)
        work->animIds[i] = fn_8005FB4C("dot_hit", names[i]);
    work->frame = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
    for (i = 0; i < 4; i++)
        work->angles[i] = frand(360.0f);
    return entry;
}

void fn_800A4F8C(EffEntry * entry)
{
    DotHitWork * work = (DotHitWork *) entry->userWork;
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
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A5038, entry);
}

void fn_800A5038(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    DotHitWork * work = (DotHitWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(mtx, move, mtx);
    fn_8005FA50(0);
    fn_8005F714(work->animIds[4], mtx, (f32) (work->frame - 1));
    for (s32 i = 0; i < 4; i++)
    {
        PSMTXRotRad(DEG_TO_RAD(work->angles[i]), move, 'z');
        PSMTXConcat(mtx, move, move);
        fn_8005F714(work->animIds[i], move, (f32) (work->frame - 1));
    }
    fn_8005FA50(-1);
}

}
