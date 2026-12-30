#include <common.h>
#include <spm/camdrv.h>
#include <wii/gx.h>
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
/* 0x10 */ f32 angle;
/* 0x14 */ s32 frame;
/* 0x18 */ s32 duration; // in frames
/* 0x1C */ s32 animIds[3];
} SpmUseWork;
SIZE_ASSERT(SpmUseWork, 0x28)

void fn_8005F8D0(s32 param_1, GXColor color1, GXColor color2, f32 param_4);

// Shows "use" for type 0 and "miss" for the others.
EffEntry * fn_800937B4(s32 type, f32 x, f32 y, f32 z, f32 angle);
void fn_800938F0(EffEntry * entry);
void fn_8009399C(s32 cameraId, void * param);

EffEntry * fn_800937B4(s32 type, f32 x, f32 y, f32 z, f32 angle)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_use";
    SpmUseWork * work = (SpmUseWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmUseWork));
    entry->userWork = work;
    entry->mainFunc = fn_800938F0;
    entry->flags |= 2;
    work->type = type;
    if (type == 0)
    {
        work->animIds[0] = fn_8005FB4C("use", "A");
        work->animIds[1] = fn_8005FB4C("use", "B");
        work->animIds[2] = fn_8005FB4C("use", "CD");
    }
    else
    {
        work->animIds[0] = fn_8005FB4C("miss", "A");
        work->animIds[1] = fn_8005FB4C("miss", "B");
        work->animIds[2] = fn_8005FB4C("miss", "C");
    }
    work->frame = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angle = angle;
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
    return entry;
}

void fn_800938F0(EffEntry * entry)
{
    SpmUseWork * work = (SpmUseWork *) entry->userWork;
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
    dispEntry(CAM_ID_7, 13, dispCalcZ(&pos), fn_8009399C, entry);
}

void fn_8009399C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    SpmUseWork * work = (SpmUseWork *) entry->userWork;
    static const GXColor colors[2] = {{255, 179, 0, 255}, {255, 179, 0, 255}};
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angle), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, -5.0f);
    PSMTXConcat(mtx, move, mtx);

    static const GXColor gray = {225, 225, 225, 255};
    if (work->type == 0)
    {
        fn_8005F8D0(17, gray, colors[0], 1.0f);
        fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));
        fn_8005F714(work->animIds[2], mtx, (f32) (work->frame - 1));
        fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
        fn_8005F8D0(-1, gray, gray, 1.0f);
    }
    else
    {
        fn_8005F8D0(17, gray, colors[1], 1.0f);
        fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));
        fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
        fn_8005F8D0(-1, gray, gray, 1.0f);
        fn_8005F714(work->animIds[2], mtx, (f32) (work->frame - 1));
    }
}

}
