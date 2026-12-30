#include <common.h>
#include <spm/camdrv.h>
#include <wii/mtx.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/system.h>

extern "C" {

EffEntry * fn_800615C4();
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 id);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

typedef struct
{
/* 0x00 */ s32 frame;
/* 0x04 */ s32 duration; // in frames
/* 0x08 */ s32 number; // of the fight, up to three digits
/* 0x0C */ s32 animIdA;
/* 0x10 */ s32 animIdC;
/* 0x14 */ s32 digitAnimIds[3]; // ones, tens, hundreds
/* 0x20 */ s32 state; // 0 loading, 1 waiting, 2 running
/* 0x24 */ bool start; // not set to true by these functions
} SmraFightWork;
SIZE_ASSERT(SmraFightWork, 0x28)

bool fn_80060B40(const char * name);
void fn_8005FB30(bool enable, f32 a, f32 b);
EffEntry * fn_800ABB74(s32 number);
bool fn_800ABBF4(EffEntry * entry);
void fn_800ABC1C(EffEntry * entry);
void fn_800ABE1C(s32 cameraId, void * param);

EffEntry * fn_800ABB74(s32 number)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "smra_fight";
    SmraFightWork * work = (SmraFightWork *) __memAlloc(HEAP_EFFECT, sizeof(SmraFightWork));
    entry->userWork = work;
    entry->mainFunc = fn_800ABC1C;
    entry->flags |= 2;
    work->state = 0;
    work->number = number;
    work->start = false;
    return entry;
}

bool fn_800ABBF4(EffEntry * entry)
{
    SmraFightWork * work = (SmraFightWork *) entry->userWork;
    if (work->state == 1)
    {
        work->state++;
        return true;
    }
    return false;
}

void fn_800ABC1C(EffEntry * entry)
{
    SmraFightWork * work = (SmraFightWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        fn_80060B40(NULL);
        effDelete(entry);
        return;
    }
    switch (work->state)
    {
        case 0:
            if (fn_80060B40("effdata_sub_samurai"))
            {
                // One effect for each number of digits
                if (work->number < 10)
                {
                    work->animIdA = fn_8005FB4C("smra_Fight_X", "A");
                    work->animIdC = fn_8005FB4C("smra_Fight_X", "C");
                    work->digitAnimIds[0] = fn_8005FB4C("smra_Fight_X", "B");
                }
                else if (work->number < 100)
                {
                    work->animIdA = fn_8005FB4C("smra_Fight_XX", "A");
                    work->animIdC = fn_8005FB4C("smra_Fight_XX", "C");
                    work->digitAnimIds[1] = fn_8005FB4C("smra_Fight_XX", "B1");
                    work->digitAnimIds[0] = fn_8005FB4C("smra_Fight_XX", "B2");
                }
                else
                {
                    work->animIdA = fn_8005FB4C("smra_Fight_XXX", "A");
                    work->animIdC = fn_8005FB4C("smra_Fight_XXX", "C");
                    work->digitAnimIds[2] = fn_8005FB4C("smra_Fight_XXX", "B1");
                    work->digitAnimIds[1] = fn_8005FB4C("smra_Fight_XXX", "B2");
                    work->digitAnimIds[0] = fn_8005FB4C("smra_Fight_XXX", "B3");
                }
                work->frame = 0;
                work->duration = (s32) fn_8005FD6C((u32) work->animIdA | 0xffff);
                work->state++;
            }
            break;
        case 1:
            if (work->start)
                work->state++;
            break;
        case 2:
            if (work->frame > work->duration)
            {
                fn_80060B40(NULL);
                effDelete(entry);
                return;
            }
            work->frame++;
            dispEntry(CAM_ID_2D, 4, 800.0f, fn_800ABE1C, entry);
            break;
    }
}

void fn_800ABE1C(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    SmraFightWork * work = (SmraFightWork *) entry->userWork;
    if (fn_80060B40("effdata_sub_samurai"))
    {
        Mtx34 mtx;
        PSMTXScale(mtx, 2.0f, 2.0f, 1.0f);
        fn_8005F714(work->animIdA, mtx, (f32) (work->frame - 1));
        fn_8005F714(work->animIdC, mtx, (f32) (work->frame - 1));

        // The digits are in two rows of five
        s32 digit = work->number % 10;
        fn_8005FB30(true, 0.2f * (digit % 5), 0.5f * -(f32) (digit / 5));
        fn_8005F714(work->digitAnimIds[0], mtx, (f32) (work->frame - 1));
        if (work->number >= 10)
        {
            digit = work->number / 10 % 10;
            fn_8005FB30(true, 0.2f * (digit % 5), 0.5f * -(f32) (digit / 5));
            fn_8005F714(work->digitAnimIds[1], mtx, (f32) (work->frame - 1));
        }
        if (work->number >= 100)
        {
            digit = work->number / 100 % 10;
            fn_8005FB30(true, 0.2f * (digit % 5), 0.5f * -(f32) (digit / 5));
            fn_8005F714(work->digitAnimIds[2], mtx, (f32) (work->frame - 1));
        }
        fn_8005FB30(false, 0.0f, 0.0f);
    }
}

}
