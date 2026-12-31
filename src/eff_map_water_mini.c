#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/eff_sub.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_80060BDC(GXColor * color1, GXColor * color2, f32 x);
s32 fn_80061DA0(EffTargetUnion * target, s32 mode, f32 * x, f32 * y, f32 * z,
                Vec3 * offset, f32 * scaleX, f32 * scaleY, f32 * scaleZ,
                f32 * angleY, f32 * angleZ, f32 dx, f32 dy);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);

typedef struct
{
/* 0x00 */ s32 type; // 0: both animations, 1: only C, 2: only B
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 scaleX;
/* 0x14 */ f32 scaleY;
/* 0x18 */ f32 angleZ; // in degrees
/* 0x1C */ Vec3 offset;
/* 0x28 */ s32 frame;
/* 0x2C */ s32 duration; // in frames, of the shorter animation
/* 0x30 */ s32 animIdA; // in the colors of the map, 0 if none
/* 0x34 */ s32 animIdB; // 0 if none
/* 0x38 */ EffTargetUnion target;
/* 0x54 */ bool startFlip;
/* 0x55 */ bool flip;
/* 0x56 */ bool unknown_0x56; // set, but not used by the other functions
/* 0x57 */ bool updateTarget; // on the next update
} MapWaterMiniWork;
SIZE_ASSERT(MapWaterMiniWork, 0x58)

EffEntry * fn_800A8C7C(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800A8E6C(EffEntry * entry);
void fn_800A8EA4(EffEntry * entry);
void fn_800A9078(s32 cameraId, void * param);

EffEntry * fn_800A8C7C(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "map_water_mini";
    MapWaterMiniWork * work =
        (MapWaterMiniWork *) __memAlloc(HEAP_EFFECT, sizeof(MapWaterMiniWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A8EA4;
    entry->flags |= 2;
    // Callers select 0 (both), 1 (C) or 2 (B).
    work->type = type;
    switch (type)
    {
        case 0:
            work->animIdA = fn_8005FB4C("map_water_mini", "C");
            work->animIdB = fn_8005FB4C("map_water_mini", "B");
            break;
        case 1:
            work->animIdA = fn_8005FB4C("map_water_mini", "C");
            work->animIdB = 0;
            break;
        case 2:
            work->animIdA = 0;
            work->animIdB = fn_8005FB4C("map_water_mini", "B");
            break;
    }
    work->frame = 0;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->offset = (Vec3) {0.0f, 0.0f, 0.0f};
    work->angleZ = 0.0f;
    work->scaleX = work->scaleY = scale;
    work->duration = (s32) fn_8005FD6C((u32) work->animIdA);
    if (work->animIdB && work->duration > (s32) fn_8005FD6C((u32) work->animIdB))
        work->duration = (s32) fn_8005FD6C((u32) work->animIdB);
    fn_80063080(&work->target);
    work->startFlip = false;
    work->flip = false;
    work->unknown_0x56 = true;
    work->updateTarget = false;
    return entry;
}

// Moves the effect to Mario on the next update
void fn_800A8E6C(EffEntry * entry)
{
    MapWaterMiniWork * work = (MapWaterMiniWork *) entry->userWork;
    fn_80063094(&work->target);
    work->updateTarget = true;
}

void fn_800A8EA4(EffEntry * entry)
{
    MapWaterMiniWork * work = (MapWaterMiniWork *) entry->userWork;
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
    if (work->updateTarget)
    {
        work->flip = false;
        if (work->startFlip)
            work->flip ^= 1;
        f32 angleY;
        if (fn_80061DA0(&work->target, 1, &work->position.x, &work->position.y, &work->position.z,
                        &work->offset, &work->scaleX, &work->scaleY, NULL, &angleY, &work->angleZ,
                        0.0f, 0.0f))
        {
            // Both take the smaller scale
            if (work->scaleX > work->scaleY)
                work->scaleX = work->scaleY;
            else
                work->scaleY = work->scaleX;
            if (angleY > 90.0f || angleY < -90.0f)
                work->flip ^= 1;
            if ((work->angleZ == -90.0f || work->angleZ == 180.0f) && !camCheck3d(CAM_ID_3D))
                work->flip ^= 1;
        }
        work->updateTarget = false;
    }
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_800A9078, entry);
}

void fn_800A9078(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MapWaterMiniWork * work = (MapWaterMiniWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXRotRad(DEG_TO_RAD(work->angleZ), move, 'z');
    PSMTXConcat(mtx, move, mtx);
    PSMTXConcat(mtx, rotation, mtx);
    if (!work->flip)
    {
        PSMTXScale(move, -1.0f, 1.0f, 1.0f);
        PSMTXConcat(mtx, move, mtx);
    }
    PSMTXTrans(move, work->offset.x, work->offset.y, 3.0f + work->offset.z);
    PSMTXConcat(mtx, move, mtx);
    PSMTXScale(move, work->scaleX, work->scaleY, work->scaleX);
    PSMTXConcat(mtx, move, mtx);
    if (work->animIdA)
    {
        GXColor color1, color2;
        fn_80060BDC(&color1, &color2, 0.0f);
        effSubSetColorOverride(true, color1, color2);
        fn_8005F714(work->animIdA, mtx, (f32) (work->frame - 1));
        effSubSetColorOverride(false, (GXColor) {255, 255, 255, 255},
                               (GXColor) {255, 255, 255, 255});
    }
    if (work->animIdB)
        fn_8005F714(work->animIdB, mtx, (f32) (work->frame - 1));
}

}
