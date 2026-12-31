/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/eff_sub.h>
#include <spm/effdrv.h>
#include <spm/mapdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>

extern "C" {

extern const char * const lbl_803C9EC0[3]; // animation names

EffEntry * fn_800615CC(s32 type);
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005F984(EffSubCallback * callback, void * param);

typedef struct
{
/* 0x0 */ s32 active;
/* 0x4 */ f32 frame;
/* 0x8 */ f32 sampleFrame; // of the main animation, where the particle started
} MapFallTrail;
SIZE_ASSERT(MapFallTrail, 0xc)

typedef struct
{
/* 0x000 */ Vec3 position;
/* 0x00C */ u8 unknown_0xc[0x3c - 0xc];
/* 0x03C */ f32 trailDuration; // in frames
/* 0x040 */ s32 trailAnimId;
/* 0x044 */ MapFallTrail trails[16];
/* 0x104 */ f32 frame;
/* 0x108 */ s32 animId;
/* 0x10C */ f32 duration; // in frames
/* 0x110 */ f32 timer; // until the next trail particle
} MapFallC1Work;
SIZE_ASSERT(MapFallC1Work, 0x114)
OFFSET_ASSERT(MapFallC1Work, frame, 0x104)

EffEntry * fn_800B1324(s32 index, f32 x, f32 y, f32 z, f32);
void fn_800B14D0(EffEntry * entry);
void fn_800B175C(s32 index, Mtx34 src, void * param, f32 time);
void fn_800B1768(s32 cameraId, void * param);

// Both US0 callers pass 1.0f as the final argument. This function ignores it.
// index selects one of three paths. Returns NULL if there is no free entry.
EffEntry * fn_800B1324(s32 index, f32 x, f32 y, f32 z, f32)
{
    EffEntry * entry = fn_800615CC(1);
    if (entry == NULL)
        return NULL;
    entry->effName = "map_fall";
    MapFallC1Work * work = (MapFallC1Work *) __memAlloc(HEAP_EFFECT, sizeof(MapFallC1Work));
    entry->userWork = work;
    entry->mainFunc = fn_800B14D0;
    entry->flags |= 2;
    work->position = (Vec3) {x, y, z};
    work->trailAnimId = fn_8005FB4C("map_fall", "C1");
    work->trailDuration = (f32) (s32) fn_8005FD6C((u32) work->trailAnimId);
    for (s32 i = 0; i < 16; i++)
        work->trails[i].active = 0;
    work->animId = fn_8005FB4C("map_fall", lbl_803C9EC0[index]);
    work->duration = (f32) (s32) fn_8005FD6C((u32) work->animId);
    work->frame = 0.0f;
    work->timer = 0.0f;
    return entry;
}

void fn_800B14D0(EffEntry * entry)
{
    s32 activeCount = 0;
    MapFallC1Work * work = (MapFallC1Work *) entry->userWork;
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    f32 speed = gp->gameSpeed;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }

    // Comes back on the other side when it leaves the view
    if (work->position.x < cam->target.x - 300.0f)
        work->position.x = 300.0f + cam->target.x;
    else if (work->position.x > 300.0f + cam->target.x)
        work->position.x = cam->target.x - 300.0f;
    if (work->position.y < cam->target.y - 300.0f)
        work->position.y = 300.0f + cam->target.y;
    else if (work->position.y > 300.0f + cam->target.y)
        work->position.y = cam->target.y - 300.0f;

    if (work->frame <= work->duration)
    {
        work->timer -= speed;
        if (work->timer <= 0.0f)
        {
            for (s32 i = 0; i < 16; i++)
            {
                if (!work->trails[i].active)
                {
                    work->trails[i].active = 1;
                    work->trails[i].frame = 0.0f;
                    work->trails[i].sampleFrame = work->frame;
                    break;
                }
            }
            work->timer = 3.0f;
        }
    }
    for (s32 i = 0; i < 16; i++)
    {
        if (work->trails[i].active)
        {
            if (work->trails[i].frame > work->trailDuration)
            {
                work->trails[i].active = 0;
            }
            else
            {
                work->trails[i].frame += speed;
                activeCount++;
            }
        }
    }
    // The path runs at twice the speed
    work->frame = (work->frame + speed) + speed;
    if (work->frame > work->duration && activeCount == 0)
    {
        effDelete(entry);
        return;
    }
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&work->position), fn_800B1768, entry);
}

// Passes the matrix of an animation part back to fn_800B1768.
void fn_800B175C(s32 index, Mtx34 src, void * param, f32 time)
{
    (void) index;
    (void) time;
    PSMTXCopy(src, *(Mtx34 *) param);
}

// NOT_DECOMPILED fn_800B1768

}
