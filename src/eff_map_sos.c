#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/mario.h>
#include <msl/math.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ Vec3 position;
/* 0x0C */ Vec3 direction; // direction to the player at creation
/* 0x18 */ s32 type;
/* 0x1C */ s32 frame;
/* 0x20 */ s32 duration; // in frames
/* 0x24 */ s32 animId;
} MapSosWork;
SIZE_ASSERT(MapSosWork, 0x28)

void fn_8005F998(GXColor color);
void fn_800BD964(EffEntry * entry);
void fn_800BDA20(s32 cameraId, void * param);

// NOT_DECOMPILED fn_800BD7D4

void fn_800BD964(EffEntry * entry)
{
    MapSosWork * work = (MapSosWork *) entry->userWork;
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
    work->position.x += work->direction.x;
    work->position.y += work->direction.y;
    work->position.z += work->direction.z;
    work->frame++;
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&work->position), fn_800BDA20, entry);
}

void fn_800BDA20(s32 cameraId, void * param)
{
    EffEntry * entry = (EffEntry *) param;
    MapSosWork * work = (MapSosWork *) entry->userWork;
    Mtx34 mtx, rotation;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), rotation, 'y');
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXConcat(mtx, rotation, mtx);
    if (work->frame + 62 >= work->duration)
    {
        // Fades out at the end
        s32 alpha = (u8) (work->duration + 1 - work->frame) * 4;
        if (alpha > 0)
        {
            if (alpha >= 255)
                alpha = 255;
            fn_8005F998((GXColor) {255, 255, 255, (u8) alpha});
            fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
            fn_8005F998((GXColor) {255, 255, 255, 255});
        }
    }
    else
    {
        fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    }
}

}
