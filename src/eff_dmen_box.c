#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();

typedef struct
{
/* 0x00 */ s32 type;
/* 0x04 */ s32 frame;
/* 0x08 */ Vec3 position;
/* 0x14 */ Vec3 scale;
/* 0x20 */ bool drawFaces;
/* 0x21 */ bool deleting; // fades out
/* 0x22 */ u8 padding_0x22[0x24 - 0x22];
/* 0x24 */ f32 alpha; // 0 to 1
} DmenBoxWork;
SIZE_ASSERT(DmenBoxWork, 0x28)

void fn_800C0E74(s32 cameraId, void * param);
void fn_800C1358(s32 cameraId, void * param);
EffEntry * fn_800C0C00(s32 type, f32 x, f32 y, f32 z, f32 x2, f32 y2, f32 z2);
void fn_800C0D70(EffEntry * entry, bool drawFaces);
void fn_800C0D7C(EffEntry * entry);

EffEntry * fn_800C0C00(s32 type, f32 x, f32 y, f32 z, f32 x2, f32 y2, f32 z2)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "dmen_box";
    DmenBoxWork * work = (DmenBoxWork *) __memAlloc(HEAP_EFFECT, sizeof(DmenBoxWork));
    entry->userWork = work;
    entry->mainFunc = fn_800C0D7C;
    entry->flags |= 2;
    work->type = type;
    work->position = (Vec3) {x, y, z};
    work->scale = (Vec3) {x2, y2, z2};
    work->frame = 0;
    work->drawFaces = true;
    work->deleting = false;
    work->alpha = 1.0f;
    return entry;
}

// NOT_DECOMPILED fn_800C0D50

void fn_800C0D70(EffEntry * entry, bool drawFaces)
{
    ((DmenBoxWork *) entry->userWork)->drawFaces = drawFaces;
}

void fn_800C0D7C(EffEntry * entry)
{
    DmenBoxWork * work = (DmenBoxWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->deleting = true;
    }
    if (work->deleting)
    {
        work->alpha -= 1.0f / 60.0f;
        if (work->alpha <= 0.0f)
        {
            effDelete(entry);
            return;
        }
    }
    work->frame++;
    dispEntry(CAM_ID_3D, (s8) (work->alpha == 1.0f ? 4 : 10), dispCalcZ(&work->position), fn_800C0E74,
              entry);
    dispEntry(CAM_ID_3D, 10, dispCalcZ(&work->position), fn_800C1358, entry);
}

// NOT_DECOMPILED fn_800C0E74
// NOT_DECOMPILED fn_800C1358

}
