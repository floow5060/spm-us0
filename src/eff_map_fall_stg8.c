/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005F998(GXColor color);

typedef struct
{
/* 0x00 */ f32 frame;
/* 0x04 */ Vec3 position;
/* 0x10 */ f32 alpha; // 0 to 1
} MapFallStg8Particle;
SIZE_ASSERT(MapFallStg8Particle, 0x14)

typedef struct
{
/* 0x0 */ s32 animId;
/* 0x4 */ f32 duration; // in frames
/* 0x8 */ f32 z; // depends on the map
/* 0xC */ MapFallStg8Particle particles[3];
} MapFallStg8Work;
SIZE_ASSERT(MapFallStg8Work, 0x48)

EffEntry * fn_800B2B74();
void fn_800B2E24(EffEntry * entry);
void fn_800B3104(s32 cameraId, void * param);

EffEntry * fn_800B2B74()
{
    EffEntry * entry = fn_800615C4();
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    entry->effName = "map_fall_stg8";
    MapFallStg8Work * work =
        (MapFallStg8Work *) __memAlloc(HEAP_EFFECT, sizeof(MapFallStg8Work));
    entry->userWork = work;
    entry->mainFunc = fn_800B2E24;
    entry->flags |= 2;
    work->animId = fn_8005FB4C("map_fall", "E");
    work->duration = (f32) (s32) fn_8005FD6C((u32) work->animId);
    work->z = -250.0f;
    // US0 checks "ls1_01" a second time in the next condition, where it can't be true
    if (strcmp(gp->mapName, "ls1_01") == 0)
    {
        work->z = -410.0f;
    }
    else if (strcmp(gp->mapName, "ls2_01") == 0 || strcmp(gp->mapName, "ls3_01") == 0 ||
             strcmp(gp->mapName, "ls4_01") == 0)
    {
        work->z = -460.0f;
    }
    else if (strcmp(gp->mapName, "aa4_01") == 0)
    {
        work->z += 600.0f;
    }
    for (s32 i = 0; i < 3; i++)
    {
        // The animations start at different times. The first particle is near the center.
        work->particles[i].frame = work->duration * (i + 1) / 3.0f;
        if (i == 0)
            work->particles[i].position.x = cam->target.x + irand(200) - 100.0f;
        else
            work->particles[i].position.x = cam->target.x + irand(800) - 400.0f;
        work->particles[i].position.y = cam->target.y + irand(200) - 100.0f;
        work->particles[i].position.z = work->z + i;
        work->particles[i].alpha = 1.0f;
    }
    return entry;
}

// Wrap particles around the camera and fade them at the horizontal edges.
void fn_800B2E24(EffEntry * entry)
{
    MapFallStg8Work * work = (MapFallStg8Work *) entry->userWork;
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    f32 speed = gp->gameSpeed;
    for (s32 i = 0; i < 3; i++)
    {
        if (work->particles[i].position.x < (cam->target.x - 600.0f))
            work->particles[i].position.x = (600.0f + cam->target.x);
        else if (work->particles[i].position.x > (600.0f + cam->target.x))
            work->particles[i].position.x = (cam->target.x - 600.0f);
        if (work->particles[i].position.y < cam->target.y - 200.0f)
            work->particles[i].position.y = 300.0f + cam->target.y;

        if (work->particles[i].frame > work->duration)
        {
            work->particles[i].frame = 0.0f;
            work->particles[i].position.x = cam->target.x + irand(800) - 400.0f;
            work->particles[i].position.y = cam->target.y + irand(200) - 100.0f;
            work->particles[i].position.z = work->z + i;
            work->particles[i].alpha = 1.0f;
        }

        if (work->particles[i].position.x < (cam->target.x - 600.0f) + 128.0f)
            work->particles[i].alpha =
                (work->particles[i].position.x - (cam->target.x - 600.0f)) / 128.0f;
        else if (work->particles[i].position.x > (600.0f + cam->target.x) - 128.0f)
            work->particles[i].alpha =
                ((600.0f + cam->target.x) - work->particles[i].position.x) / 128.0f;
        else
            work->particles[i].alpha = 1.0f;
        if (work->particles[i].alpha < 0.0f)
            work->particles[i].alpha = 0.0f;
        else if (work->particles[i].alpha > 1.0f)
            work->particles[i].alpha = 1.0f;
        work->particles[i].frame += speed;
    }
    Vec3 pos;
    pos = (Vec3) {0.0f, 0.0f, work->z};
    dispEntry(CAM_ID_3D, 9, dispCalcZ(&pos), fn_800B3104, entry);
}

void fn_800B3104(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    f32 speed = gp->gameSpeed;
    MapFallStg8Work * work = (MapFallStg8Work *) entry->userWork;
    for (s32 i = 0; i < 3; i++)
    {
        Mtx34 mtx;
        PSMTXTrans(mtx, work->particles[i].position.x, work->particles[i].position.y,
                   work->particles[i].position.z);
        fn_8005F998((GXColor) {255, 255, 255, (u8) (255.0f * work->particles[i].alpha)});
        fn_8005F714(work->animId, mtx, work->particles[i].frame - speed);
    }
    fn_8005F998((GXColor) {255, 255, 255, 255});
}

}