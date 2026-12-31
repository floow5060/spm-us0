#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/eff/eff_spm_hit.h>
#include <spm/mario.h>
#include <spm/temp_unk.h>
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
/* 0x00 */ s16 type; // 0 one flash, 1 starts volts
/* 0x02 */ u8 hitParam : 1; // for effSpmHitEntry
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scaleX;
/* 0x14 */ f32 scaleY;
/* 0x18 */ f32 angleZ; // of the target, in degrees
/* 0x1C */ f32 angleY; // random, in degrees
/* 0x20 */ s32 animIds[2];
/* 0x28 */ s32 duration; // in frames
/* 0x2C */ s32 frame;
/* 0x30 */ s32 count; // spawn limit for type 1
/* 0x34 */ s32 spawned;
/* 0x38 */ s32 timer;
/* 0x3C */ s32 interval; // in frames
/* 0x40 */ EffTargetUnion target;
/* 0x5C */ s32 scissorId; // -1 for none
} ItemThunderWork;
SIZE_ASSERT(ItemThunderWork, 0x60)

typedef struct
{
/* 0x00 */ f32 x; // relative to the effect
/* 0x04 */ f32 y;
/* 0x08 */ f32 angleY; // in degrees
/* 0x0C */ f32 angleZ; // a multiple of 90 degrees
/* 0x10 */ s32 frame; // nonpositive during the initial delay
} SpmVoltPart;
SIZE_ASSERT(SpmVoltPart, 0x14)

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ f32 dx; // horizontal target offset, -0.5 to 0.5
/* 0x10 */ f32 dy; // 0 to 1
/* 0x14 */ f32 scale;
/* 0x18 */ s32 animId;
/* 0x1C */ s32 duration; // in frames
/* 0x20 */ SpmVoltPart parts[3];
/* 0x5C */ s32 scissorId; // -1 for none
/* 0x60 */ EffTargetUnion target;
} SpmVoltWork;
SIZE_ASSERT(SpmVoltWork, 0x7c)

s32 fn_8006308C(const EffTargetUnion * target);
f32 fn_801263C0();
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_800630A0(EffTargetUnion * target, s32 evtId, const char * name);
void fn_8005FA50(s32 param_1);
void fn_8005AF70(s32 scissorId);
void fn_800A3358(EffEntry * entry, s32 evtId, const char * name);
void fn_800A3364(EffEntry * entry, s32 scissorId);
void fn_800A3370(EffEntry * entry);
void fn_800A35B4(s32 cameraId, void * param);
void fn_800A38E8(EffEntry * entry);
void fn_800A3A80(s32 cameraId, void * param);

EffEntry * effItemThunderEntry(f32 x, f32 y, f32 z, f32 scale, s32 variant, s32 count,
                               s32 interval, s32 hitParam)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "item_thunder";
    ItemThunderWork * work = (ItemThunderWork *) __memAlloc(HEAP_EFFECT, sizeof(ItemThunderWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A3370;
    entry->flags |= 2;
    work->type = (s16) variant;
    work->animIds[0] = fn_8005FB4C("item_thunder", "A1");
    work->animIds[1] = fn_8005FB4C("item_thunder", "A2");
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angleZ = 0.0f;
    work->angleY = frand(360.0f);
    work->scaleY = scale;
    work->scaleX = scale;
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
    work->count = count;
    work->timer = interval;
    work->interval = interval;
    work->spawned = 0;
    work->frame = 0;
    fn_80063080(&work->target);
    effItemThunderSetTargetMario(entry);
    work->scissorId = -1;
    work->hitParam = (u8) hitParam;
    return entry;
}

void effItemThunderSetTargetMario(EffEntry * eff)
{
    fn_80063094(&((ItemThunderWork *) eff->userWork)->target);
}

void fn_800A3358(EffEntry * entry, s32 evtId, const char * name)
{
    fn_800630A0(&((ItemThunderWork *) entry->userWork)->target, evtId, name);
}

void fn_800A3364(EffEntry * entry, s32 scissorId)
{
    ((ItemThunderWork *) entry->userWork)->scissorId = scissorId;
}

void fn_800A3370(EffEntry * entry)
{
    ItemThunderWork * work = (ItemThunderWork *) entry->userWork;
    switch (work->type)
    {
        case 0:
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
            f32 scaleX, scaleY, angleY;
            fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z,
                        NULL, &scaleX, &scaleY, NULL, &angleY, &work->angleZ, 0.0f, 0.0f);
            Vec3 pos;
            pos = (Vec3) {work->position.x, work->position.y, work->position.z};
            work->frame++;
            dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A35B4, entry);
            break;
        }
        case 1:
            if (entry->flags & EFF_FLAG_SOFT_DELETED)
            {
                entry->flags &= ~EFF_FLAG_SOFT_DELETED;
                effDelete(entry);
                return;
            }
            if (work->spawned >= work->count)
            {
                effDelete(entry);
                return;
            }
            if (++work->timer >= work->interval)
            {
                work->timer = 0;
                work->spawned++;
                f32 x, y, z, scaleX, scaleY, angleY, angleZ;
                f32 dx = frand(1.0f) - 0.5f;
                f32 dy = frand(1.0f);
                if (fn_80061DA0(&work->target, 1, &x, &y, &z, NULL, &scaleX, &scaleY,
                                NULL, &angleY, &angleZ, dx, dy))
                {
                    effSpmVoltEntry(dx, dy, &work->target, work->scissorId);
                    effSpmHitEntry(x, y, z, 2, work->hitParam);
                }
                else
                {
                    effDelete(entry);
                }
            }
            break;
    }
}

void fn_800A35B4(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    ItemThunderWork * work = (ItemThunderWork *) entry->userWork;
    Mtx34 mtx, move, part, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    if (work->type == 0)
        PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scaleX, work->scaleY, work->scaleX);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    fn_8005FA50(0);
    fn_8005F714(work->animIds[1], mtx, (f32) (work->frame - 1));
    PSMTXRotRad(DEG_TO_RAD(work->angleY), move, 'y');
    PSMTXConcat(mtx, move, part);
    fn_8005F714(work->animIds[0], part, (f32) (work->frame - 1));
    fn_8005FA50(-1);
}

EffEntry * effSpmVoltEntry(f32 dx, f32 dy, const EffTargetUnion * target, s32 scissorId)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "item_thunderSub1";
    SpmVoltWork * work = (SpmVoltWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmVoltWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A38E8;
    entry->flags |= 2;
    work->dx = dx;
    work->dy = dy;
    work->position.x = work->position.y = work->position.z = 0.0f;
    work->scale = fn_8006308C(target) == TARGET_MARIO ? fn_801263C0() : 1.0f;
    work->animId = fn_8005FB4C("item_thunder", "B");
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    for (s32 i = 0; i < 3; i++)
    {
        work->parts[i].frame = -i * 5;
        work->parts[i].x = 0.0f;
        work->parts[i].y = 0.0f;
        work->parts[i].angleY = frand(360.0f);
        work->parts[i].angleZ = (f32) (irand(3) * 90);
    }
    work->scissorId = scissorId;
    work->target = *target;
    return entry;
}

void fn_800A38E8(EffEntry * entry)
{
    SpmVoltWork * work = (SpmVoltWork *) entry->userWork;
    s32 count = 0;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    for (s32 i = 0; i < 3; i++)
    {
        if (work->parts[i].frame <= work->duration && ++work->parts[i].frame > 0)
            count++;
    }
    if (count == 0)
    {
        effDelete(entry);
        return;
    }
    f32 scale = fn_8006308C(&work->target) == TARGET_MARIO ? fn_801263C0() : 1.0f;
    work->scale += 0.2f * (scale - work->scale);

    f32 scaleX, scaleY, angleY, angleZ;
    if (fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z, NULL,
                    &scaleX, &scaleY, NULL, &angleY, &angleZ, work->dx, work->dy))
    {
        Vec3 pos;
        pos = (Vec3) {work->position.x, work->position.y, work->position.z};
        if (work->scissorId >= 0)
            fn_8005AF70(work->scissorId);
        dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A3A80, entry);
    }
}

void fn_800A3A80(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    SpmVoltWork * work = (SpmVoltWork *) entry->userWork;
    if (marioGetPtr()->dispFlags & 0x40)
        return;
    Mtx34 mtx, move, part, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, 10.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);
    fn_8005FA50(0);
    for (s32 i = 0; i < 3; i++)
    {
        if (work->parts[i].frame > 0)
        {
            PSMTXTrans(move, work->parts[i].x, work->parts[i].y, 0.0f);
            PSMTXConcat(mtx, move, part);
            PSMTXRotRad(DEG_TO_RAD(work->parts[i].angleZ), move, 'z');
            PSMTXConcat(part, move, part);
            PSMTXRotRad(DEG_TO_RAD(work->parts[i].angleY), move, 'y');
            PSMTXConcat(part, move, part);
            fn_8005F714(work->animId, part, (f32) (work->parts[i].frame - 1));
        }
    }
    fn_8005FA50(-1);
}

}
