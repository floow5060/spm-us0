#include <common.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005FB30(bool enable, f32 a, f32 b);

typedef struct
{
/* 0x00 */ Vec3 position; // on the screen
/* 0x0C */ s32 frame;
/* 0x10 */ s32 duration; // in frames
/* 0x14 */ s32 round; // up to three digits
/* 0x18 */ s32 animId;
/* 0x1C */ s32 digitAnimIds[3]; // from the left
} MiniRoundstartWork;
SIZE_ASSERT(MiniRoundstartWork, 0x28)

static const char * animNames[8][7] =
{
    {"A", "B1", "B2", "B3", "C1", "C2", "D"},
    {"A_2", "B1_2", "B2_2", "B3_2", "C1_2", "C2_2", "D_2"},
    {"A_3", "B1_3", "B2_3", "B3_3", "C1_3", "C2_3", "D_3"},
    {"A_4", "B1_4", "B2_4", "B3_4", "C1_4", "C2_4", "D_4"},
    {"A_5", "B1_5", "B2_5", "B3_5", "C1_5", "C2_5", "D_5"},
    {"A_6", "B1_6", "B2_6", "B3_6", "C1_6", "C2_6", "D_6"},
    {"A_7", "B1_7", "B2_7", "B3_7", "C1_7", "C2_7", "D_7"},
    {"A_8", "B1_8", "B2_8", "B3_8", "C1_8", "C2_8", "D_8"}
};

static const char ** anims; // row of the current language, set by the constructor

EffEntry * fn_8024C1F8(s32 round, f32 x, f32 y, f32 z);
void fn_8024C384(EffEntry * entry);
void fn_8024C3D8(s32 cameraId, void * param);

// The digits are in two rows of five
static inline void selectDigit(s32 digit)
{
    fn_8005FB30(true, 0.2f * (digit % 5), 0.5f * -(f32) (digit / 5));
}

EffEntry * fn_8024C1F8(s32 round, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "mini_roundstart";
    MiniRoundstartWork * work =
        (MiniRoundstartWork *) __memAlloc(HEAP_EFFECT, sizeof(MiniRoundstartWork));
    entry->userWork = work;
    entry->mainFunc = fn_8024C384;
    entry->flags |= 2;
    work->round = round;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    anims = animNames[gp->language];
    work->animId = fn_8005FB4C("mini_roundstart", anims[0]);
    // One set of animations for each number of digits
    if (round < 10)
    {
        work->digitAnimIds[0] = fn_8005FB4C("mini_roundstart", anims[6]);
    }
    else if (round < 100)
    {
        work->digitAnimIds[0] = fn_8005FB4C("mini_roundstart", anims[4]);
        work->digitAnimIds[1] = fn_8005FB4C("mini_roundstart", anims[5]);
    }
    else
    {
        work->digitAnimIds[0] = fn_8005FB4C("mini_roundstart", anims[1]);
        work->digitAnimIds[1] = fn_8005FB4C("mini_roundstart", anims[2]);
        work->digitAnimIds[2] = fn_8005FB4C("mini_roundstart", anims[3]);
    }
    work->frame = 0;
    work->duration = (s32) fn_8005FD6C((u32) work->animId | 0xffff);
    return entry;
}

void fn_8024C384(EffEntry * entry)
{
    MiniRoundstartWork * work = (MiniRoundstartWork *) entry->userWork;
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
    work->frame++;
    dispEntry(CAM_ID_2D, 4, 800.0f, fn_8024C3D8, entry);
}

void fn_8024C3D8(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    MiniRoundstartWork * work = (MiniRoundstartWork *) entry->userWork;
    Mtx34 mtx, scale;
    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(scale, 2.0f, 2.0f, 1.0f);
    PSMTXConcat(mtx, scale, mtx);
    fn_8005F714(work->animId, mtx, (f32) (work->frame - 1));
    if (work->round < 10)
    {
        selectDigit(work->round);
        fn_8005F714(work->digitAnimIds[0], mtx, (f32) (work->frame - 1));
    }
    else if (work->round < 100)
    {
        selectDigit(work->round / 10 % 10);
        fn_8005F714(work->digitAnimIds[0], mtx, (f32) (work->frame - 1));
        selectDigit(work->round % 10);
        fn_8005F714(work->digitAnimIds[1], mtx, (f32) (work->frame - 1));
    }
    else
    {
        selectDigit(work->round / 100 % 10);
        // The original looks this animation up again, using the current language row
        work->digitAnimIds[0] = fn_8005FB4C("mini_roundstart", anims[1]);
        fn_8005F714(work->digitAnimIds[0], mtx, (f32) (work->frame - 1));
        selectDigit(work->round / 10 % 10);
        fn_8005F714(work->digitAnimIds[1], mtx, (f32) (work->frame - 1));
        selectDigit(work->round % 10);
        fn_8005F714(work->digitAnimIds[2], mtx, (f32) (work->frame - 1));
    }
    fn_8005FB30(false, 0.0f, 0.0f);
}

}
