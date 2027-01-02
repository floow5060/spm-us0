#include <common.h>
#include <msl/string.h>
#include <spm/memory.h>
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

EffEntry * fn_800615C4();
EffEntry * fn_800B186C();
EffEntry * fn_800B2B74();
EffEntry * fn_800AE5D8(s32 type);

static inline EffEntry * createStage1Spawner()
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "map_fall_stg1";
    MapFallSpawner * work = (MapFallSpawner *) __memAlloc(HEAP_EFFECT, sizeof(MapFallSpawner));
    entry->userWork = work;
    entry->mainFunc = fn_800AEA7C;
    work->timer = 0.0f;
    return entry;
}

EffEntry * fn_800AE5D8(s32 type)
{
    EffEntry * entry;
    MapFallSpawner * work;
    // Type 0 selects a spawner by map. Unlisted maps have no effect.
    if (type == 0)
    {
        const char * map = gp->mapName;
        if (strncmp(map, "he1", 3) != 0)
        {
            if (strncmp(map, "gn", 2) == 0)
            {
                if (strcmp(map, "gn1_01") == 0 || strcmp(map, "gn1_02") == 0 ||
                    strcmp(map, "gn1_03") == 0 || strcmp(map, "gn2_01") == 0 ||
                    strcmp(map, "gn2_02") == 0 || strcmp(map, "gn2_03") == 0 ||
                    strcmp(map, "gn2_04") == 0)
                    type = 4;
            }
            else if (strncmp(map, "wa", 2) == 0)
            {
                if (strcmp(map, "wa1_27") != 0)
                    type = 5;
            }
            else if (strncmp(map, "an", 2) == 0)
            {
                if (strcmp(map, "an1_01") == 0 || strcmp(map, "an1_02") == 0 ||
                    strcmp(map, "an1_03") == 0 || strcmp(map, "an1_04") == 0 ||
                    strcmp(map, "an1_07") == 0 || strcmp(map, "an1_08") == 0 ||
                    strcmp(map, "an2_08") == 0)
                    type = 6;
            }
            else if (strncmp(map, "ls", 2) == 0)
            {
                if (strcmp(map, "ls1_01") == 0 || strcmp(map, "ls1_02") == 0 ||
                    strcmp(map, "ls1_04") == 0 || strcmp(map, "ls1_06") == 0 ||
                    strcmp(map, "ls1_08") == 0 || strcmp(map, "ls2_01") == 0 ||
                    strcmp(map, "ls2_08") == 0 || strcmp(map, "ls3_01") == 0 ||
                    strcmp(map, "ls4_01") == 0 || strcmp(map, "ls4_06") == 0)
                    type = 7;
            }
            else if (strncmp(map, "aa", 2) == 0 && strcmp(map, "aa4_01") == 0)
                type = 7;
        }
    }
    switch (type)
    {
        // Types 1, 3 and 5 have separate entries in the original jump table.
        case 1:
            return fn_800B186C();
        case 2:
            return createStage1Spawner();
        case 3:
            return fn_800B186C();
        case 4:
        {
            entry = fn_800615C4();
            entry->effName = "map_fall_stg5";
            work = (MapFallSpawner *) __memAlloc(HEAP_EFFECT, sizeof(MapFallSpawner));
            entry->userWork = work;
            if (strcmp(gp->mapName, "gn2_01") == 0)
                entry->mainFunc = fn_800AEDFC;
            else
                entry->mainFunc = fn_800AEC4C;
            work->timer = 0.0f;
            return entry;
        }
        case 5:
            return fn_800B186C();
        case 6:
        {
            entry = fn_800615C4();
            entry->effName = "map_fall1";
            work = (MapFallSpawner *) __memAlloc(HEAP_EFFECT, sizeof(MapFallSpawner));
            entry->userWork = work;
            const char * map = gp->mapName;
            if (strcmp(map, "an1_03") == 0)
                entry->mainFunc = fn_800AF124;
            else if (strcmp(map, "an1_04") == 0)
                entry->mainFunc = fn_800AF2A8;
            else
                entry->mainFunc = fn_800AEFBC;
            work->timer = 0.0f;
            return entry;
        }
        case 7:
            return fn_800B2B74();
        default:
            return NULL;
    }
}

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
