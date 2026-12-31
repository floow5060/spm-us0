/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/mapdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>

extern "C" {

s32 fn_800610B4();
EffEntry * fn_800B0ACC(s32 index, f32 x, f32 y, f32 z, f32 destX, f32 destY, f32 destZ, f32 speed);
EffEntry * fn_800B1324(s32 index, f32 x, f32 y, f32 z, f32);
EffEntry * fn_800B1F68(s32 type, f32 x, f32 y, f32 z, f32 scale);

typedef struct
{
    f32 timer;
} MapFallSpawner;
SIZE_ASSERT(MapFallSpawner, 4)

void fn_800AEA7C(EffEntry * entry);
void fn_800AEC4C(EffEntry * entry);
void fn_800AEDFC(EffEntry * entry);
void fn_800AEFBC(EffEntry * entry);
void fn_800AF124(EffEntry * entry);
void fn_800AF2A8(EffEntry * entry);

// NOT_DECOMPILED fn_800AE5D8

void fn_800AEA7C(EffEntry * entry)
{
    MapFallSpawner * work = (MapFallSpawner *) entry->userWork;
    CamEntry * camera = camGetPtr(CAM_ID_3D);
    GXColor blend;
    mapGetBlend(&blend);
    if (blend.a == 0)
        return;
    work->timer -= gp->gameSpeed;
    if (work->timer < 0.0f)
    {
        f32 x = camera->target.x - 500.0f + rand() % 500;
        f32 y = 300.0f + camera->target.y;
        f32 destX, destY;
        f32 z = camera->target.z + irand(500) - 250.0f;
        destX = 500.0f + x;
        destY = y - 500.0f;
        f32 speed = 4.0f;
        fn_800B0ACC(irand(2), x, y, z, destX, destY, z, speed);
        work->timer = irand(60) + 20;
    }
}

void fn_800AEC4C(EffEntry * entry)
{
    MapFallSpawner * work = (MapFallSpawner *) entry->userWork;
    CamEntry * camera = camGetPtr(CAM_ID_3D);
    if (fn_800610B4())
        return;
    work->timer -= gp->gameSpeed;
    if (work->timer < 0.0f)
    {
        f32 x = camera->target.x - 250.0f + rand() % 500;
        f32 y = camera->target.y - 250.0f + rand() % 500;
        f32 z = camera->target.z + irand(500) - 250.0f;
        fn_800B1324(irand(2), x, y, z, 1.0f);
        work->timer = irand(60) + 20;
    }
}

void fn_800AEDFC(EffEntry * entry)
{
    MapFallSpawner * work = (MapFallSpawner *) entry->userWork;
    CamEntry * camera = camGetPtr(CAM_ID_3D);
    if (fn_800610B4())
        return;
    work->timer -= gp->gameSpeed;
    if (work->timer < 0.0f)
    {
        f32 x = camera->target.x - 250.0f + rand() % 500;
        f32 y = camera->target.y - 250.0f + rand() % 500;
        f32 z = camera->target.z + irand(500) - 250.0f;
        if (y > 620.0f)
            fn_800B1324(irand(2), x, y, z, 1.0f);
        work->timer = irand(60) + 20;
    }
}

void fn_800AEFBC(EffEntry * entry)
{
    MapFallSpawner * work = (MapFallSpawner *) entry->userWork;
    CamEntry * camera = camGetPtr(CAM_ID_3D);
    if (fn_800610B4())
        return;
    work->timer -= gp->gameSpeed;
    if (work->timer < 0.0f)
    {
        f32 x = camera->target.x - 500.0f + rand() % 500;
        f32 y = 300.0f + camera->target.y;
        f32 z = camera->target.z + irand(500) - 250.0f;
        f32 destX = 500.0f + x;
        f32 destY = y - 500.0f;
        fn_800B1F68(0, destX, destY, z, 1.0f);
        work->timer = irand(60) + 20;
    }
}

void fn_800AF124(EffEntry * entry)
{
    MapFallSpawner * work = (MapFallSpawner *) entry->userWork;
    CamEntry * camera = camGetPtr(CAM_ID_3D);
    work->timer -= gp->gameSpeed;
    if (work->timer < 0.0f)
    {
        f32 x = camera->target.x - 500.0f + rand() % 500;
        f32 y = 300.0f + camera->target.y;
        f32 z = camera->target.z + irand(500) - 250.0f;
        f32 destX = 500.0f + x;
        f32 destY = y - 500.0f;
        if (y < 2300.0f)
        {
            work->timer = irand(60) + 20;
            return;
        }
        fn_800B1F68(0, destX, destY, z, 1.0f);
        work->timer = irand(60) + 20;
    }
}

void fn_800AF2A8(EffEntry * entry)
{
    MapFallSpawner * work = (MapFallSpawner *) entry->userWork;
    CamEntry * camera = camGetPtr(CAM_ID_3D);
    work->timer -= gp->gameSpeed;
    if (work->timer < 0.0f)
    {
        f32 x = camera->target.x - 500.0f + rand() % 500;
        f32 y = 300.0f + camera->target.y;
        f32 z = camera->target.z + irand(500) - 250.0f;
        f32 destX = 500.0f + x;
        f32 destY = y - 500.0f;
        if (destX > -330.0f)
        {
            work->timer = irand(60) + 20;
            return;
        }
        fn_800B1F68(0, destX, destY, z, 1.0f);
        work->timer = irand(60) + 20;
    }
}

}
