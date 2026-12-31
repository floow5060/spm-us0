#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

void fn_8005F998(GXColor color);

static const char * anims[] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "-"};

typedef struct
{
/* 0x00 */ Vec3 position; // on the screen
/* 0x0C */ f32 scale;
/* 0x10 */ s32 frame;
/* 0x14 */ s32 duration;
/* 0x18 */ s32 type;
/* 0x1C */ s32 animId;
/* 0x20 */ GXColor color;
} MiniScoreWork;
SIZE_ASSERT(MiniScoreWork, 0x24)

EffEntry * fn_8024B9F0(s32 type, f32 x, f32 y, f32 z, f32 scale, GXColor color);
void fn_8024BAE0(EffEntry * entry);
void fn_8024BB24(s32 cameraId, void * param);

EffEntry * fn_8024B9F0(s32 type, f32 x, f32 y, f32 z, f32 scale, GXColor color)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "mini_score";
    MiniScoreWork * work =
        (MiniScoreWork *) __memAlloc(HEAP_EFFECT, sizeof(MiniScoreWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024BAE0;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    work->scale = scale;
    work->color = color;
    work->animId = fn_8005FB4C("mini_score", anims[type]);
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId);
    return entry;
}

void fn_8024BAE0(EffEntry * entry)
{
    MiniScoreWork * work = (MiniScoreWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    work->frame++;
    dispEntry(CAM_ID_2D, 4, 800.0f, fn_8024BB24, entry);
}

void fn_8024BB24(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    MiniScoreWork * work = (MiniScoreWork *) entry->userWork;
    Mtx34 mtx, scale;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(scale, 2.0f * work->scale, 2.0f * work->scale, work->scale);
    PSMTXConcat(mtx, scale, mtx);
    fn_8005F998(work->color);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    fn_8005F998((GXColor) {255, 255, 255, 255});
}

}
