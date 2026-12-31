/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_800610B4();
s32 fn_8005FB4C(const char * name, const char * anim);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ f32 speedX;
/* 0x10 */ f32 speedY;
/* 0x14 */ s16 angleY; // in degrees, like angleZ and phase
/* 0x16 */ s16 angleZ;
/* 0x18 */ s16 phase; // controls how the angles change
/* 0x1A */ u8 unknown_0x1a[2];
} MapFallParticle;
SIZE_ASSERT(MapFallParticle, 0x1c)

typedef struct
{
/* 0x0 */ s32 animIds[2];
/* 0x8 */ MapFallParticle particles[3];
} MapFallWork;
SIZE_ASSERT(MapFallWork, 0x5c)

EffEntry * fn_800B186C();
void fn_800B1A90(EffEntry * entry);
void fn_800B1E28(s32 cameraId, void * param);

EffEntry * fn_800B186C()
{
    s32 i;
    EffEntry * entry = fn_800615C4();
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    entry->effName = "map_fall_stg6";
    MapFallWork * work = (MapFallWork *) __memAlloc(HEAP_EFFECT, sizeof(MapFallWork));
    entry->userWork = work;
    entry->mainFunc = fn_800B1A90;
    entry->flags |= 2;
    work->animIds[0] = fn_8005FB4C("map_fall", "B1");
    work->animIds[1] = fn_8005FB4C("map_fall", "B2");
    for (i = 0; i < 3; i++)
    {
        work->particles[i].position.x = cam->target.x + irand(500) - 250.0f;
        work->particles[i].position.y = cam->target.y + irand(500) - 200.0f;
        work->particles[i].position.z = cam->target.z + irand(500) - 250.0f;
        work->particles[i].angleZ = (s16) irand(360);
        work->particles[i].angleY = (s16) irand(360);
        work->particles[i].phase = (s16) (0.1f * irand(100));
        work->particles[i].speedX = frand(5.0f) - 2.5f;
        work->particles[i].speedY = -0.2f - frand(2.5f);
    }
    return entry;
}

// The particles sway while they fall. They come back on the other side of the view.
void fn_800B1A90(EffEntry * entry)
{
    MapFallWork * work = (MapFallWork *) entry->userWork;
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    f32 speed = gp->gameSpeed;
    if (fn_800610B4() != 0)
        return;

    for (s32 i = 0; i < 3; i++)
    {
        f32 gravity = -0.05f;
        f32 drift = 0.2f * sinf(DEG_TO_RAD(work->particles[i].angleZ * 2));
        work->particles[i].speedY += (0.5f * gravity) * speed;
        work->particles[i].speedX += (0.5f * drift) * speed;
        work->particles[i].speedX *= (f32) pow(0.95f, speed);
        work->particles[i].speedY *= (f32) pow(
            0.98f + 0.02f * (f32) sin(DEG_TO_RAD(work->particles[i].angleZ)), speed);

        // Angles wrap on the original platform when narrowed from s32.
        work->particles[i].phase =
            (s16) (s32) (work->particles[i].phase + speed * (irand(50) - 25));
        f32 turnZ = 10.0f * sinf(DEG_TO_RAD(work->particles[i].phase));
        work->particles[i].angleZ =
            (s16) (s32) (work->particles[i].angleZ + speed * (0.5f * turnZ));
        f32 turnY = 10.0f * cosf(DEG_TO_RAD(work->particles[i].phase / 2));
        work->particles[i].angleY =
            (s16) (s32) (work->particles[i].angleY + speed * (0.5f * turnY));

        work->particles[i].position.x += speed * work->particles[i].speedX;
        work->particles[i].position.y += speed * work->particles[i].speedY;
        if (work->particles[i].position.x < cam->target.x - 300.0f)
            work->particles[i].position.x = 300.0f + cam->target.x;
        else if (work->particles[i].position.x > 300.0f + cam->target.x)
            work->particles[i].position.x = cam->target.x - 300.0f;
        if (work->particles[i].position.y < cam->target.y - 200.0f)
            work->particles[i].position.y = 300.0f + cam->target.y;
    }

    Vec3 pos;
    pos = (Vec3) {0.0f, 0.0f, 0.0f};
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&pos), fn_800B1E28, entry);
}

void fn_800B1E28(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    MapFallWork * work = (MapFallWork *) entry->userWork;
    Mtx34 rotation, mtx;
    for (s32 i = 0; i < 3; i++)
    {
        PSMTXTrans(mtx, work->particles[i].position.x, work->particles[i].position.y,
                   work->particles[i].position.z);
        // Project the rotated sprite onto the XY plane.
        mtx[0][2] = 0.0f;
        mtx[1][2] = 0.0f;
        mtx[2][2] = 0.0f;
        PSMTXRotRad(DEG_TO_RAD(work->particles[i].angleZ), rotation, 'z');
        PSMTXConcat(mtx, rotation, mtx);
        PSMTXRotRad(DEG_TO_RAD(work->particles[i].angleY), rotation, 'y');
        PSMTXConcat(mtx, rotation, mtx);
        fn_8005F714(work->animIds[i & 1], mtx, 0.0f);
    }
}

}