/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/dispdrv.h>
#include <spm/system.h>
#include <msl/string.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>

extern "C" {

#define ROBO_BEAM_PARTICLE_COUNT 64

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005FA5C(s32 value);

typedef struct
{
/* 0x0 */ bool active;
/* 0x2 */ s16 frame;
/* 0x4 */ s16 x; // the position in steps of 0.125
/* 0x6 */ s16 y;
/* 0x8 */ s16 z;
} RoboBeamParticle;
SIZE_ASSERT(RoboBeamParticle, 0xa)

typedef struct
{
/* 0x000 */ s32 type; // 0: robot, otherwise laser of the map
/* 0x004 */ s32 animIdBeam;
/* 0x008 */ s32 animIdEnd; // drawn at both ends
/* 0x00C */ Vec3 start;
/* 0x018 */ Vec3 end;
/* 0x024 */ s32 frame;
/* 0x028 */ bool visible;
/* 0x02C */ f32 unknown_0x2c;
/* 0x030 */ s32 step;
/* 0x034 */ f32 scale; // of the ends
/* 0x038 */ s32 scaleStep;
/* 0x03C */ s32 animIdParticle;
/* 0x040 */ s32 particleTimer;
/* 0x044 */ s32 particleDuration; // in frames
/* 0x048 */ RoboBeamParticle particles[ROBO_BEAM_PARTICLE_COUNT];
/* 0x2C8 */ bool stopping;
/* 0x2C9 */ bool rotateEnd;
/* 0x2CA */ bool outsideWa1_27; // the map isn't wa1_27
} RoboBeamWork;
SIZE_ASSERT(RoboBeamWork, 0x2cc)

EffEntry * fn_800A6A7C(s32 type, f32 startX, f32 startY, f32 startZ, f32 endX, f32 endY, f32 endZ);
void fn_800A6CA0(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_800A6CB4(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_800A6D04(EffEntry * entry);
void fn_800A7040(s32 cameraId, void * param);

EffEntry * fn_800A6A7C(s32 type, f32 startX, f32 startY, f32 startZ, f32 endX, f32 endY, f32 endZ)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "robo_beam";
    RoboBeamWork * work = (RoboBeamWork *) __memAlloc(HEAP_EFFECT, sizeof(RoboBeamWork));
    entry->userWork = work;
    entry->mainFunc = fn_800A6D04;
    entry->flags |= 2;
    work->start.x = startX;
    work->start.y = startY;
    work->start.z = startZ;
    work->end.x = endX;
    work->end.y = endY;
    work->end.z = endZ;
    work->type = type;
    work->visible = true;
    if (type == 0)
    {
        work->animIdBeam = fn_8005FB4C("robo_beem", "A");
        work->animIdEnd = fn_8005FB4C("robo_beem", "B");
        work->animIdParticle = fn_8005FB4C("robo_beem", "D");
    }
    else
    {
        work->animIdBeam = fn_8005FB4C("map_laser", "A");
        work->animIdEnd = fn_8005FB4C("map_laser", "B");
        work->animIdParticle = fn_8005FB4C("map_laser", "D");
    }
    work->frame = 0;
    work->step = 0;
    work->scaleStep = 0;
    work->particleTimer = 0;
    work->particleDuration = (s32) fn_8005FD6C((u32) work->animIdParticle);
    for (s32 i = 0; i < ROBO_BEAM_PARTICLE_COUNT; i++)
        work->particles[i].active = false;
    work->stopping = false;
    work->rotateEnd = false;
    work->outsideWa1_27 = strcmp(gp->mapName, "wa1_27") != 0;
    return entry;
}

void fn_800A6CA0(EffEntry * entry, f32 x, f32 y, f32 z)
{
    RoboBeamWork * work = (RoboBeamWork *) entry->userWork;
    work->start.x = x;
    work->start.y = y;
    work->start.z = z;
}

void fn_800A6CB4(EffEntry * entry, f32 x, f32 y, f32 z)
{
    RoboBeamWork * work = (RoboBeamWork *) entry->userWork;
    work->end.x = x;
    work->end.y = y;
    work->end.z = z;
    if (work->type == 1)
        work->end.y += 2.0f;
    else if (!work->outsideWa1_27)
        work->end.y += 2.0f;
}

extern f32 lbl_8056D8C8;

void fn_800A6D04(EffEntry * entry)
{
    RoboBeamWork * work = (RoboBeamWork *) entry->userWork;
    Vec3 center;
    s32 count = 0;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->stopping = true;
    }

    f32 scales[] = {
        0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f,
        1.0f, 0.9f, 0.8f, 0.7f, 0.6f, 0.5f, 0.4f, 0.3f, 0.2f, 0.1f
    };
    work->scale = scales[work->scaleStep];
    if (++work->scaleStep >= 20)
        work->scaleStep = 0;
    f32 values[] = {1.0f, 0.94f, 0.87f, 0.8f};
    work->unknown_0x2c = values[work->step];
    if (++work->step >= 4)
        work->step = 0;
    work->frame++;

    for (s32 i = 0; i < ROBO_BEAM_PARTICLE_COUNT; i++)
    {
        if (!work->particles[i].active)
        {
            if (!work->visible || work->particleTimer < 3)
                continue;
            work->particleTimer = 0;
            work->particles[i].x = (s16) (8.0f * work->end.x);
            work->particles[i].y = (s16) (8.0f * work->end.y);
            work->particles[i].z = (s16) (8.0f * work->end.z);
            work->particles[i].active = true;
            work->particles[i].frame = 0;
        }
        if (work->particles[i].frame > work->particleDuration)
            work->particles[i].active = false;
        else
        {
            work->particles[i].frame++;
            count++;
        }
    }
    work->particleTimer++;
    if (work->stopping)
    {
        work->visible = false;
        if (!count)
        {
            effDelete(entry);
            return;
        }
    }
    if (work->rotateEnd)
    {
        f32 sinX, cosX, sinY, cosY;
        f32 angle = lbl_8056D8C8;
        angle += 3.0f;
        lbl_8056D8C8 = angle;
        sincosf(angle, &sinX, &cosX);
        sincosf(0.345f * angle, &sinY, &cosY);
        fn_800A6CB4(entry, work->start.x + 100.0f * sinX * cosY,
                    work->start.y + 100.0f * sinY, work->start.z + 100.0f * cosX * cosY);
    }
    center = (Vec3) {0.5f * (work->start.x + work->end.x),
                     0.5f * (work->start.y + work->end.y),
                     0.5f * (work->start.z + work->end.z)};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&center), fn_800A7040, entry);
}

void fn_800A7040(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    RoboBeamWork * work = (RoboBeamWork *) entry->userWork;
    Mtx34 mtx, scale, move, rotation;
    Vec3 side, direction, up;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');

    if (work->outsideWa1_27)
        fn_8005FA5C(4);
    for (s32 i = 0; i < ROBO_BEAM_PARTICLE_COUNT; i++)
    {
        if (work->particles[i].active)
        {
            PSMTXTrans(mtx, 0.125f * work->particles[i].x, 0.125f * work->particles[i].y,
                       0.125f * work->particles[i].z);
            fn_8005F714(work->animIdParticle, mtx, (f32) (work->particles[i].frame - 1));
        }
    }
    fn_8005FA5C(0);
    if (!work->visible)
        return;

    // The beam is stretched along its Y axis and turned to the camera around it
    direction.x = -(work->end.x - work->start.x);
    direction.y = -(work->end.y - work->start.y);
    direction.z = -(work->end.z - work->start.z);
    f32 length = (7.0f + PSVecMag(&direction)) / 20.0f;
    PSVECNormalize(&direction, &direction);
    PSVECScale(&direction, &direction, length);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 1.0f;
    PSMTXMultVec(rotation, &up, &up);
    PSVECCrossProduct(&direction, &up, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&direction, &side, &up);
    PSVECNormalize(&up, &up);
    mtx[0][0] = side.x;
    mtx[1][0] = side.y;
    mtx[2][0] = side.z;
    mtx[0][1] = direction.x;
    mtx[1][1] = direction.y;
    mtx[2][1] = direction.z;
    mtx[0][2] = up.x;
    mtx[1][2] = up.y;
    mtx[2][2] = up.z;
    mtx[0][3] = work->start.x;
    mtx[1][3] = work->start.y;
    mtx[2][3] = work->start.z;
    fn_8005F714(work->animIdBeam, mtx, (f32) (work->frame - 1));

    PSMTXTrans(mtx, work->start.x, work->start.y, work->start.z);
    PSMTXConcat(mtx, rotation, mtx);
    PSMTXScale(scale, work->scale, work->scale, 1.0f);
    PSMTXConcat(mtx, scale, mtx);
    fn_8005F714(work->animIdEnd, mtx, (f32) (work->frame - 1));

    PSMTXTrans(mtx, work->end.x, work->end.y, work->end.z);
    PSMTXConcat(mtx, rotation, mtx);
    if (work->type == 0)
    {
        PSMTXTrans(move, 0.0f, 0.0f, -10.0f);
        PSMTXConcat(mtx, move, mtx);
    }
    PSMTXConcat(mtx, scale, mtx);
    fn_8005F714(work->animIdEnd, mtx, (f32) (work->frame - 1));
}

}
