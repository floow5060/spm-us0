#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <wii/mtx.h>
#include <spm/effdrv.h>
#include <spm/eff/eff_spm_hit.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005F998(GXColor color);
void fn_8005FA50(s32 mode);
extern const GXColor lbl_80326588[16]; // four frames per color scheme

s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ s16 type;
/* 0x0E */ s16 frame;
/* 0x10 */ s16 duration; // in frames
/* 0x12 */ s16 scissorId; // -1 for none
/* 0x14 */ s16 anglesA[4]; // in degrees
/* 0x1C */ s16 anglesB[4];
/* 0x24 */ s16 anglesC[3];
/* 0x2A */ u8 unknown_0x2a[0x2c - 0x2a];
/* 0x2C */ s32 cameraId;
} SpmHitWork;
SIZE_ASSERT(SpmHitWork, 0x30)

extern const char * const lbl_803C9BE0[]; // 17 names
EffEntry * fn_800615CC(s32 type);
void fn_8005AF70(s32 scissorId);

static s32 animIds[17]; // the same for all effects of this kind

void fn_80094508(s32 cameraId, void * param);
void fn_80094438(EffEntry * entry, s32 cameraId);
void fn_80094444(EffEntry * entry);

EffEntry * effSpmHitEntry(f32 x, f32 y, f32 z, s16 param_4, u32 param_5)
{
    (void) param_5;
    EffEntry * entry = fn_800615CC(1);
    if (entry == NULL)
        return NULL;
    entry->effName = "spm_hit";
    SpmHitWork * work = (SpmHitWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmHitWork));
    entry->userWork = work;
    entry->mainFunc = fn_80094444;
    entry->flags |= 2;
    work->scissorId = -1;
    work->type = param_4;
    s32 i;
    for (i = 0; i < 17; i++)
        animIds[i] = fn_8005FB4C("hit", lbl_803C9BE0[i]);
    work->frame = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->duration = (s16) fn_8005FD6C((u32) animIds[0] | 0xffff);
    for (i = 0; i < 3; i++)
        work->anglesC[i] = (s16) irand(360);
    for (i = 0; i < 4; i++)
        work->anglesA[i] = (s16) irand(360);
    for (i = 0; i < 4; i++)
        work->anglesB[i] = (s16) irand(360);
    work->cameraId = CAM_ID_9;
    return entry;
}

void fn_80094438(EffEntry * entry, s32 cameraId)
{
    ((SpmHitWork *) entry->userWork)->cameraId = cameraId;
}

void fn_80094444(EffEntry * entry)
{
    SpmHitWork * work = (SpmHitWork *) entry->userWork;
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
    if (work->scissorId >= 0)
        fn_8005AF70(work->scissorId);
    dispEntry(work->cameraId, 13, dispCalcZ(&pos), fn_80094508, entry);
}

void fn_80094508(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    SpmHitWork * work = (SpmHitWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(mtx, move, mtx);

    // The update increments the frame before drawing. Hold the fourth color thereafter.
    s32 frame = work->frame - 1;
    if (frame >= 4)
        frame = 3;
    fn_8005F998(lbl_80326588[(work->type & 3) * 4 + frame]);
    fn_8005FA50(0);

    fn_8005F714(animIds[0], mtx, (f32) (work->frame - 1));
    fn_8005F714(animIds[15], mtx, (f32) (work->frame - 1));
    if (work->type >= 4)
        fn_8005F714(animIds[16], mtx, (f32) (work->frame - 1));

    s32 i;
    for (i = 0; i < 3; i++)
    {
        PSMTXRotRad(DEG_TO_RAD(work->anglesC[i]), move, 'z');
        PSMTXConcat(mtx, move, move);
        s32 pairOffset = 2 * i;
        fn_8005F714(animIds[1 + pairOffset], move, (f32) (work->frame - 1));
        fn_8005F714(animIds[2 + pairOffset], move, (f32) (work->frame - 1));
    }
    for (i = 0; i < 4; i++)
    {
        PSMTXRotRad(DEG_TO_RAD(work->anglesA[i]), move, 'z');
        PSMTXConcat(mtx, move, move);
        fn_8005F714(animIds[7 + i], move, (f32) (work->frame - 1));
    }
    for (i = 0; i < 4; i++)
    {
        PSMTXRotRad(DEG_TO_RAD(work->anglesB[i]), move, 'z');
        PSMTXConcat(mtx, move, move);
        fn_8005F714(animIds[11 + i], move, (f32) (work->frame - 1));
    }

    fn_8005F998((GXColor) {255, 255, 255, 255});
    fn_8005FA50(-1);
}

}
