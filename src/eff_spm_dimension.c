#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/spmario_snd.h>
#include <spm/spmario.h>
#include <spm/offscreendrv.h>
#include <spm/mapdrv.h>
#include <wii/gx/GXFrameBuf.h>
#include <msl/string.h>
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
/* 0x00 */ s32 frame;
/* 0x04 */ s32 state; // number of slits so far
/* 0x08 */ Vec3 position;
/* 0x14 */ f32 angleY;
/* 0x18 */ f32 scale;
/* 0x1C */ s32 animId;
/* 0x20 */ s32 duration; // in frames
/* 0x24 */ EffEntry * child; // the last slit
/* 0x28 */ bool pulsing;
/* 0x29 */ u8 padding_0x29[0x2c - 0x29];
} SpmDimensionWork;
SIZE_ASSERT(SpmDimensionWork, 0x2c)

typedef struct
{
/* 0x0 */ s32 active;
/* 0x4 */ f32 x;
/* 0x8 */ f32 y;
/* 0xC */ s32 frame;
} SpmDimensionSubItem;
SIZE_ASSERT(SpmDimensionSubItem, 0x10)

typedef struct
{
/* 0x00 */ s32 active;
/* 0x04 */ f32 x;
/* 0x08 */ f32 y;
/* 0x0C */ f32 angle;
/* 0x10 */ f32 angleSpeed;
/* 0x14 */ f32 speedY;
/* 0x18 */ s32 frame;
} SpmDimensionSubItem2;
SIZE_ASSERT(SpmDimensionSubItem2, 0x1c)

typedef struct
{
/* 0x00 */ s32 animIds[3];
/* 0x0C */ s32 frame;
/* 0x10 */ s32 state;
/* 0x14 */ Vec3 position;
/* 0x20 */ f32 offsetX;
/* 0x24 */ f32 offsetY;
/* 0x28 */ f32 speedY;
/* 0x2C */ f32 angle; // in degrees
/* 0x30 */ f32 angleSpeed;
/* 0x34 */ SpmDimensionSubItem small[6];
/* 0x94 */ SpmDimensionSubItem2 large[3];
/* 0xE8 */ s32 durations[2]; // in frames, of the first two animations
} SpmDimensionSubWork;
SIZE_ASSERT(SpmDimensionSubWork, 0xf0)

s32 fn_800632E4();
void fn_8005F998(GXColor color);
void fn_800B50B8(EffEntry * entry);
EffEntry * fn_800B4C00(f32 x, f32 y, f32 z, f32 angleY, f32 scale);
EffEntry * fn_800B4CDC(f32 x, f32 y, f32 z, f32 offsetX, f32 offsetY);
void fn_800B4F0C(EffEntry * entry);
void fn_800B5514(s32 cameraId, void * param);
void fn_800B56F0(s32 cameraId, void * param);
void fn_800B59B4(s32 cameraId, void * param);
void fn_800B5A38(s32 cameraId, void * param);
void fn_800B5ABC(EffEntry * entry);

EffEntry * fn_800B4C00(f32 x, f32 y, f32 z, f32 angleY, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_dimension";
    SpmDimensionWork * work =
        (SpmDimensionWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmDimensionWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B4F0C;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("dimension", "A");
    work->state = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->angleY = angleY;
    work->scale = scale;
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    work->child = NULL;
    work->pulsing = false;
    return entry;
}

EffEntry * fn_800B4CDC(f32 x, f32 y, f32 z, f32 offsetX, f32 offsetY)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_dimension_sub";
    SpmDimensionSubWork * work =
        (SpmDimensionSubWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmDimensionSubWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B50B8;
    entry->flags |= 2;
    work->animIds[0] = fn_8005FB4C("dimension", "B");
    work->animIds[1] = fn_8005FB4C("dimension", "C");
    work->animIds[2] = fn_8005FB4C("dimension", "D");
    work->state = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->offsetX = offsetX;
    work->offsetY = offsetY;
    work->speedY = -0.5f;
    work->angle = (f32) irand(360);
    work->angleSpeed = 4.0f + frand(2.0f);
    if (irand(1))
        work->angleSpeed *= -1.0f;
    work->frame = 0;
    work->durations[0] = (s32) fn_8005FD6C((u32) work->animIds[0]);
    work->durations[1] = (s32) fn_8005FD6C((u32) work->animIds[1]);
    for (s32 i = 0; i < 6; i++)
    {
        work->small[i].active = 0;
        work->small[i].x = 0.0f;
        work->small[i].y = 0.0f;
        work->small[i].frame = 0;
    }
    for (s32 i = 0; i < 3; i++)
    {
        work->large[i].active = 0;
        work->large[i].frame = 0;
    }
    return entry;
}

void fn_800B4F0C(EffEntry * entry)
{
    SpmDimensionWork * work = (SpmDimensionWork *) entry->userWork;
    Vec3 pos;
    GXColor blend;
    mapGetBlend(&blend);
    if (blend.a == 0)
        return;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->frame > work->duration)
    {
        // Starts again
        work->state = 0;
        work->frame = 0;
        return;
    }
    switch (work->state)
    {
        case 0:
        case 1:
        case 2:
        case 3:
            // Four slits, 20 frames apart
            if (work->frame >= 120 + 20 * work->state)
            {
                f32 speedX = frand(3.0f) - 1.5f;
                f32 speedY = frand(6.0f) - 3.0f;
                work->child = fn_800B4CDC(work->position.x, work->position.y, work->position.z,
                                          speedX, speedY);
                Vec3 soundPos;
                soundPos.x = work->position.x;
                soundPos.y = work->position.y;
                soundPos.z = work->position.z;
                spsndSFXOn_3D("SFX_MAP_MAWASU_SLIT1", &soundPos);
                work->state++;
            }
            break;
    }
    work->frame++;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800B5514, entry);
    if (fn_800632E4() >= 0)
        dispEntry(CAM_ID_1, 13, dispCalcZ(&pos), fn_800B59B4, entry);
}

void fn_800B50B8(EffEntry * entry)
{
    SpmDimensionSubWork * work = (SpmDimensionSubWork *) entry->userWork;
    Vec3 pos;
    GXColor blend;
    mapGetBlend(&blend);
    if (blend.a == 0)
        return;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->frame > work->durations[0] + 60)
    {
        effDelete(entry);
        return;
    }

    switch (work->state)
    {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            // Six small items, 5 frames apart
            if (work->frame >= (work->state + 1) * 5)
            {
                work->small[work->state].active = 1;
                work->small[work->state].x = 2.0f * (frand(1.4f) - 0.7f);
                work->small[work->state].y = 1.0f + (work->position.y + work->offsetY);
                work->state++;
            }
            break;
        case 6:
        case 7:
        case 8:
            // Large items follow the small ones in the spawn sequence.
            if (work->frame >= (work->state - 6) * 5 + 45)
            {
                const u32 smallCount = sizeof(work->small) / sizeof(work->small[0]);
                work->large[work->state - smallCount].active = 1;
                work->large[work->state - smallCount].x = 2.0f * (frand(1.4f) - 0.7f);
                work->large[work->state - smallCount].y =
                    work->position.y + work->offsetY - 1.5f - 2.0f * frand(1.4f);
                work->large[work->state - smallCount].speedY = 2.0f * (-0.1f - frand(0.15f));
                work->large[work->state - smallCount].angle = (f32) irand(360);
                work->large[work->state - smallCount].angleSpeed = 4.0f + frand(2.0f);
                if (irand(1))
                    work->large[work->state - smallCount].angleSpeed *= -1.0f;
                work->state++;
            }
            break;
    }

    work->offsetY += work->speedY;
    work->angle += work->angleSpeed;
    for (s32 i = 0; i < 6; i++)
    {
        if (work->small[i].active)
            work->small[i].frame++;
    }
    for (s32 i = 0; i < 3; i++)
    {
        if (work->large[i].active)
        {
            work->large[i].frame++;
            work->large[i].y += work->large[i].speedY;
            work->large[i].angle += work->large[i].angleSpeed;
        }
    }

    work->frame++;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800B56F0, entry);
    if (fn_800632E4() >= 0)
        dispEntry(CAM_ID_1, 13, dispCalcZ(&pos), fn_800B5A38, entry);
}

void fn_800B5514(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    SpmDimensionWork * work = (SpmDimensionWork *) entry->userWork;
    GXColor color;
    mapGetBlend(&color);
    if (color.a == 0)
        return;
    Mtx34 mtx, move;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(work->angleY), move, 'y');
    PSMTXConcat(mtx, move, mtx);
    PSMTXTrans(move, 0.0f, 0.0f, 0.0f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scale, work->scale, work->scale);
    PSMTXConcat(mtx, move, mtx);
    if (!work->pulsing)
    {
        fn_8005F998(color);
    }
    else
    {
        // Pulses to red
        f32 value = intplGetValue(11, 0.5f, 1.0f, (s32) (gp->frameCounter % 60), 30);
        color.g = (u8) (color.g * value);
        color.b = (u8) (color.b * value);
        fn_8005F998(color);
    }
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    fn_8005F998((GXColor) {255, 255, 255, 255});
}

void fn_800B56F0(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    SpmDimensionSubWork * work = (SpmDimensionSubWork *) entry->userWork;
    GXColor color;
    mapGetBlend(&color);
    if (color.a == 0)
        return;
    Mtx34 mtx, move, rotation, camRotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), camRotation, 'y');
    fn_8005F998(color);

    // The slit
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, camRotation, mtx);
    PSMTXTrans(move, work->offsetX, work->offsetY, 21.2f);
    PSMTXConcat(mtx, move, mtx);
    PSMTXRotRad(DEG_TO_RAD(work->angle), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));

    // The items already have the height of the slit
    PSMTXTrans(mtx, work->position.x, 0.0f, work->position.z);
    PSMTXConcat(mtx, camRotation, mtx);
    for (s32 i = 0; i < 6; i++)
    {
        if (work->small[i].active)
        {
            PSMTXTrans(move, work->offsetX + work->small[i].x, work->small[i].y, 21.3f);
            PSMTXConcat(mtx, move, move);
            fn_8005F714(work->animIds[1], move, (f32) (work->small[i].frame - 1));
        }
    }
    for (s32 i = 0; i < 3; i++)
    {
        if (work->large[i].active)
        {
            PSMTXTrans(move, work->offsetX + work->large[i].x, work->large[i].y, 21.4f);
            PSMTXConcat(mtx, move, move);
            PSMTXRotRad(DEG_TO_RAD(work->large[i].angle), rotation, 'z');
            PSMTXConcat(move, rotation, move);
            fn_8005F714(work->animIds[2], move, (f32) (work->large[i].frame - 1));
        }
    }
    fn_8005F998((GXColor) {255, 255, 255, 255});
}

void fn_800B59B4(s32 cameraId, void * param)
{
    if (fn_800632E4() != -1)
    {
        u16 left, top, right, bottom;
        sysWaitDrawSync();
        GXClearBoundingBox();
        fn_800B5514(cameraId, param);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &top, &right, &bottom);
        offscreenAddBoundingBox(fn_800632E4(), left, top, right, bottom);
    }
}

void fn_800B5A38(s32 cameraId, void * param)
{
    if (fn_800632E4() != -1)
    {
        u16 left, top, right, bottom;
        sysWaitDrawSync();
        GXClearBoundingBox();
        fn_800B56F0(cameraId, param);
        sysWaitDrawSync();
        GXReadBoundingBox(&left, &top, &right, &bottom);
        offscreenAddBoundingBox(fn_800632E4(), left, top, right, bottom);
    }
}

void fn_800B5ABC(EffEntry * entry)
{
    SpmDimensionWork * work = (SpmDimensionWork *) entry->userWork;
    EffEntry * child = work->child;
    if (child != NULL && (child->flags & EFF_FLAG_IN_USE) &&
        strcmp(child->effName, "spm_dimension_sub") == 0)
        effDelete(child);
    effDelete(entry);
}

}
