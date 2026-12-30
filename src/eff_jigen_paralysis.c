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
/* 0x0C */ f32 scaleX;
/* 0x10 */ f32 scaleY;
/* 0x14 */ s32 animIds[3]; // A, B, and C1 or C2
/* 0x20 */ s32 frame; // zeroed by HEAP_EFFECT
/* 0x24 */ s32 duration; // in frames
/* 0x28 */ s32 state; // 1 when C2 is shown
/* 0x2C */ EffTargetUnion target;
/* 0x48 */ bool deleting; // fade before deletion
/* 0x4C */ f32 alpha; // 0 to 1
/* 0x50 */ s32 type;
} JigenParalysisWork;
SIZE_ASSERT(JigenParalysisWork, 0x54)

s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_8005F998(GXColor color);
EffEntry * fn_8009D72C(s32 type, f32 x, f32 y, f32 z);
void fn_8009D8B0(EffEntry * entry);
void fn_8009DAAC(s32 cameraId, void * param);
void fn_8009DB8C(s32 cameraId, void * param);

EffEntry * fn_8009D72C(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "jigen_paralysis";
    JigenParalysisWork * work =
        (JigenParalysisWork *) __memAlloc(HEAP_EFFECT, sizeof(JigenParalysisWork));
    entry->userWork = work;
    entry->mainFunc = fn_8009D8B0;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scaleX = 1.0f;
    work->scaleY = 1.0f;
    work->animIds[0] = fn_8005FB4C("jigen_paralysis", "A");
    work->animIds[1] = fn_8005FB4C("jigen_paralysis", "B");
    work->animIds[2] = fn_8005FB4C("jigen_paralysis", "C1");
    if (type == 0 || type == 2)
    {

        work->duration = (s32) fn_8005FD6C((u32) work->animIds[0]);
        if (work->duration < (s32) fn_8005FD6C((u32) work->animIds[1]))
            work->duration = (s32) fn_8005FD6C((u32) work->animIds[1]);
    }
    else
    {
        work->duration = (s32) fn_8005FD6C((u32) work->animIds[2]);
    }
    fn_80063080(&work->target);
    if (type == 1)
        fn_80063094(&work->target);
    work->state = 0;
    work->deleting = false;
    work->alpha = 1.0f;
    return entry;
}

void fn_8009D8B0(EffEntry * entry)
{
    JigenParalysisWork * work = (JigenParalysisWork *) entry->userWork;
    if (work->type == 0 || work->type == 2)
    {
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
    }
    else
    {
        if (entry->flags & EFF_FLAG_SOFT_DELETED)
        {
            entry->flags &= ~EFF_FLAG_SOFT_DELETED;
            work->deleting = true;
        }
        if (work->deleting)
        {
            work->alpha -= 1.0f / 60.0f;
            if (work->alpha < 0.0f)
            {
                effDelete(entry);
                return;
            }
        }
        switch (work->state)
        {
            case 0:
                if (work->frame > work->duration)
                {
                    work->animIds[2] = fn_8005FB4C("jigen_paralysis", "C2");
                    work->frame = 0;
                    work->state++;
                }
                break;
        }
    }

    f32 angleY, angleZ;
    fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z, NULL,
                &work->scaleX, &work->scaleY, NULL, &angleY, &angleZ, 0.0f, 0.5f);

    if (work->scaleX > work->scaleY)
        work->scaleX = work->scaleY;
    else
        work->scaleY = work->scaleX;
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos),
              work->type == 0 || work->type == 2 ? fn_8009DAAC : fn_8009DB8C, entry);
}

void fn_8009DAAC(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    JigenParalysisWork * work = (JigenParalysisWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    if (work->type == 0)
        fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
    fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));
}

void fn_8009DB8C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    JigenParalysisWork * work = (JigenParalysisWork *) entry->userWork;
    Mtx34 mtx, move;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(move, work->scaleX, work->scaleY, work->scaleX);
    PSMTXConcat(mtx, move, mtx);
    fn_8005F998((GXColor) {255, 255, 255, (u8) (255.0f * work->alpha)});
    fn_8005F714(work->animIds[2], mtx, (f32) (work->frame - 1));
    fn_8005F998((GXColor) {255, 255, 255, 255});
}

}
