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
/* 0x10 */ f32 scale;
/* 0x14 */ s32 frame;
/* 0x18 */ s32 duration; // in frames
/* 0x1C */ s32 animIds[2]; // the second one only for the types 0 and 2
/* 0x24 */ f32 angles[2]; // the same, a multiple of 90 degrees
/* 0x2C */ s32 scissorId; // -1 for none
/* 0x30 */ bool faceCamera; // if not, angleY and angleZ are used
/* 0x31 */ u8 flipX;
/* 0x32 */ s16 angleY; // in degrees
/* 0x34 */ s16 angleZ; // in degrees, by the gravity of the player
/* 0x38 */ s32 cameraId;
} SpmExplosionWork;
SIZE_ASSERT(SpmExplosionWork, 0x3c)

void fn_8005AF70(s32 scissorId);
void fn_8005FA44(s32 param_1);
void fn_8005FA50(s32 param_1);
EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800C9A5C(EffEntry * entry, f32 angleY, f32 angleZ, bool flipX);
extern const s16 lbl_80326708[4];
EffEntry * fn_80098A38(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_80098C10(EffEntry * entry, s32 scissorId);
void fn_80098C1C(EffEntry * entry, s32 is3d, s32 gravity, f32 angle);
void fn_80098C5C(EffEntry * entry);
void fn_80098E20(EffEntry * entry, s32 cameraId);
void fn_80098E2C(s32 cameraId, void * param);

static inline void drawExplosionPair(SpmExplosionWork * work, Mtx34 mtx, Mtx34 move)
{
    PSMTXRotRad(DEG_TO_RAD(work->angles[1]), move, 'z');
    PSMTXConcat(mtx, move, move);
    fn_8005F714(work->animIds[1], move, (f32) (work->frame - 1));
    PSMTXRotRad(DEG_TO_RAD(work->angles[0]), move, 'z');
    PSMTXConcat(mtx, move, move);
    fn_8005F714(work->animIds[0], move, (f32) (work->frame - 1));
}

EffEntry * fn_80098A38(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "spm_explosion";
    SpmExplosionWork * work = (SpmExplosionWork *) __memAlloc(HEAP_EFFECT, sizeof(SpmExplosionWork));
    entry->userWork = work;
    entry->mainFunc = fn_80098C5C;
    entry->flags |= 2;
    work->type = type;
    switch (type)
    {
        case 0:
        case 2:
            work->animIds[0] = fn_8005FB4C("explosion", "B");
            work->animIds[1] = fn_8005FB4C("explosion", "C");
            work->angles[0] = (f32) (irand(3) * 90);
            work->angles[1] = (f32) (irand(3) * 90);
            break;
        case 1:
            work->animIds[0] = fn_8005FB4C("map_laser", "C");
            break;
    }
    work->frame = 0;
    work->scale = scale;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->duration = (s32) fn_8005FD6C((u32) work->animIds[0] | 0xffff);
    work->scissorId = -1;
    work->faceCamera = true;
    work->flipX = false;
    work->angleY = 0;
    work->angleZ = 0;
    work->cameraId = CAM_ID_3D;
    return entry;
}

void fn_80098C10(EffEntry * entry, s32 scissorId)
{
    ((SpmExplosionWork *) entry->userWork)->scissorId = scissorId;
}

void fn_80098C1C(EffEntry * entry, s32 is3d, s32 gravity, f32 angle)
{
    (void) is3d;
    SpmExplosionWork * work = (SpmExplosionWork *) entry->userWork;
    work->faceCamera = false;
    work->angleY = (s16) -angle;
    work->angleZ = lbl_80326708[gravity];
}

void fn_80098C5C(EffEntry * entry)
{
    SpmExplosionWork * work = (SpmExplosionWork *) entry->userWork;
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
    // The second effect starts after a quarter of the time
    if (work->type == 2 && work->frame == (work->duration >> 2))
    {
        EffEntry * effect = fn_800C7B40(26, work->position.x, work->position.y, work->position.z,
                                        2.0f * work->scale);
        if (!work->faceCamera)
            fn_800C9A5C(effect, (f32) work->angleY, (f32) work->angleZ, work->flipX);
    }
    work->frame++;

    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    if (work->scissorId >= 0)
        fn_8005AF70(work->scissorId);
    s32 offset = (work->type == 1 && work->frame < 25) ? 4 : (work->type == 2);
    f32 depth = dispCalcZ(&pos);
    depth += offset;
    dispEntry(work->cameraId, 11, depth, fn_80098E2C, entry);
}

void fn_80098E20(EffEntry * entry, s32 cameraId)
{
    ((SpmExplosionWork *) entry->userWork)->cameraId = cameraId;
}

void fn_80098E2C(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    SpmExplosionWork * work = (SpmExplosionWork *) entry->userWork;
    Mtx34 mtx, move, rotation;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    if (work->faceCamera)
    {
        PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
        PSMTXConcat(mtx, rotation, mtx);
    }
    else
    {
        PSMTXRotRad(DEG_TO_RAD(work->angleZ), rotation, 'z');
        PSMTXConcat(mtx, rotation, mtx);
        PSMTXRotRad(DEG_TO_RAD(work->angleY), rotation, 'y');
        PSMTXConcat(mtx, rotation, mtx);
        if (work->flipX)
        {
            PSMTXScale(move, -1.0f, 1.0f, 1.0f);
            PSMTXConcat(mtx, move, mtx);
        }
    }
    PSMTXScale(move, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, move, mtx);

    switch (work->type)
    {
        case 0:
            fn_8005FA50(0);
            drawExplosionPair(work, mtx, move);
            fn_8005FA50(-1);
            break;
        case 2:
            drawExplosionPair(work, mtx, move);
            break;
        case 1:
            fn_8005FA44(1);
            fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));
            fn_8005FA44(2);
            fn_8005F714(work->animIds[0], mtx, (f32) (work->frame - 1));
            fn_8005FA44(-1);
            break;
    }
}

}
