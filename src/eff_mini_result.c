/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>

extern "C" {

#define SCORE_DIGIT_COUNT 7
#define SECOND_DIGIT_COUNT 3
#define SCORE_X_OFFSET_UNSET 1000000.0f

EffEntry * fn_800615C4();
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);
void fn_8005FB30(bool enable, f32 a, f32 b);
s32 fn_8005FB4C(const char * name, const char * anim);

typedef struct
{
/* 0x00 */ Vec3 position; // on the screen
/* 0x0C */ s32 type;
/* 0x10 */ s32 animIdA;
/* 0x14 */ s32 frameA; // only advances in state 1
/* 0x18 */ s32 animIdB;
/* 0x1C */ s32 frameB;
/* 0x20 */ s32 animIdsC[8]; // C1 to C8
/* 0x40 */ s32 frameC;
/* 0x44 */ s32 animIdsD[3]; // D1 to D3
/* 0x50 */ s32 frameD;
/* 0x54 */ s32 animIdE;
/* 0x58 */ s32 frameE; // only advances in state 1
/* 0x5C */ s32 digits[SCORE_DIGIT_COUNT]; // the last one is the ones digit
/* 0x78 */ s32 secondDigits[SECOND_DIGIT_COUNT]; // of the number from fn_802511BC
/* 0x84 */ s32 state; // 0 at the start, 1 after fn_80251238
/* 0x88 */ f32 xOffset; // from the first score, leading zeros move it to the left
} MiniResultWork;
SIZE_ASSERT(MiniResultWork, 0x8c)

static const char * animNames[8][14] =
{
    {"A", "B", "C1", "C2", "C3", "C4", "C5", "C6", "C7", "C8",
     "D1", "D2", "D3", "E"},
    {"A_2", "B_2", "C1_2", "C2_2", "C3_2", "C4_2", "C5_2", "C6_2", "C7_2", "C8_2",
     "D1_2", "D2_2", "D3_2", "E_2"},
    {"A_3", "B_3", "C1_3", "C2_3", "C3_3", "C4_3", "C5_3", "C6_3", "C7_3", "C8_3",
     "D1_3", "D2_3", "D3_3", "E_3"},
    {"A_4", "B_4", "C1_4", "C2_4", "C3_4", "C4_4", "C5_4", "C6_4", "C7_4", "C8_4",
     "D1_4", "D2_4", "D3_4", "E_4"},
    {"A_5", "B_5", "C1_5", "C2_5", "C3_5", "C4_5", "C5_5", "C6_5", "C7_5", "C8_5",
     "D1_5", "D2_5", "D3_5", "E_5"},
    {"A_6", "B_6", "C1_6", "C2_6", "C3_6", "C4_6", "C5_6", "C6_6", "C7_6", "C8_6",
     "D1_6", "D2_6", "D3_6", "E_6"},
    {"A_7", "B_7", "C1_7", "C2_7", "C3_7", "C4_7", "C5_7", "C6_7", "C7_7", "C8_7",
     "D1_7", "D2_7", "D3_7", "E_7"},
    {"A_8", "B_8", "C1_8", "C2_8", "C3_8", "C4_8", "C5_8", "C6_8", "C7_8", "C8_8",
     "D1_8", "D2_8", "D3_8", "E_8"}
};

EffEntry * fn_80250E24(s32 type, f32 x, f32 y, f32 z);
void fn_80250FE8(EffEntry * entry, s32 score);
void fn_802511BC(EffEntry * entry, s32 number);
void fn_80251238(EffEntry * entry);
void fn_80251248(EffEntry * entry);
void fn_802512C8(s32 cameraId, void * param);

EffEntry * fn_80250E24(s32 type, f32 x, f32 y, f32 z)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "mini_result";
    MiniResultWork * work = (MiniResultWork *) __memAlloc(HEAP_EFFECT, sizeof(MiniResultWork));
    entry->userWork = work;
    entry->mainFunc = fn_80251248;
    entry->flags |= 2;
    work->type = type;
    work->position.x = x;
    work->position.y = y;
    work->position.z = z;
    for (s32 i = 0; i < SCORE_DIGIT_COUNT; i++)
        work->digits[i] = 0;
    for (s32 i = 0; i < SECOND_DIGIT_COUNT; i++)
        work->secondDigits[i] = 0;
    const char ** anims = animNames[gp->language];
    work->animIdA = fn_8005FB4C("mini_result", anims[0]);
    work->frameA = 0;
    work->animIdB = fn_8005FB4C("mini_result", anims[1]);
    work->frameB = 0;
    for (s32 i = 0; i < 8; i++)
        work->animIdsC[i] = fn_8005FB4C("mini_result", anims[i + 2]);
    work->frameC = 0;
    for (s32 i = 0; i < 3; i++)
        work->animIdsD[i] = fn_8005FB4C("mini_result", anims[i + 10]);
    work->frameD = 0;
    work->animIdE = fn_8005FB4C("mini_result", anims[13]);
    work->frameE = 0;
    work->state = 0;
    work->xOffset = SCORE_X_OFFSET_UNSET;
    return entry;
}

void fn_80250FE8(EffEntry * entry, s32 score)
{
    MiniResultWork * work = (MiniResultWork *) entry->userWork;
    for (s32 i = SCORE_DIGIT_COUNT - 1; i >= 0; i--)
    {
        work->digits[i] = score % 10;
        score /= 10;
    }
    if (work->xOffset == SCORE_X_OFFSET_UNSET)
    {
        // The ones digit counts even if it is 0
        s32 first;
        for (first = 0; first < SCORE_DIGIT_COUNT - 1; first++)
        {
            if (work->digits[first] != 0)
                break;
        }
        work->xOffset = (f32) (-first * 8);
    }
}

void fn_802511BC(EffEntry * entry, s32 number)
{
    MiniResultWork * work = (MiniResultWork *) entry->userWork;
    for (s32 i = SECOND_DIGIT_COUNT - 1; i >= 0; i--)
    {
        work->secondDigits[i] = number % 10;
        number /= 10;
    }
}

void fn_80251238(EffEntry * entry)
{
    ((MiniResultWork *) entry->userWork)->state = 1;
}

void fn_80251248(EffEntry * entry)
{
    MiniResultWork * work = (MiniResultWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    work->frameB++;
    work->frameC++;
    work->frameD++;
    if (work->state == 1)
    {
        work->frameA++;
        work->frameE++;
    }
    dispEntry(CAM_ID_2D, 4, 800.0f, fn_802512C8, entry);
}

void fn_802512C8(s32 cameraId, void * param)
{
    (void) cameraId;
    EffEntry * entry = (EffEntry *) param;
    MiniResultWork * work = (MiniResultWork *) entry->userWork;
    Mtx34 mtx, temp;
    s32 i;

    PSMTXTrans(mtx, work->position.x, work->position.y, work->position.z);
    PSMTXScale(temp, 2.0f, 2.0f, 1.0f);
    PSMTXConcat(mtx, temp, mtx);
    for (i = 0; i < SCORE_DIGIT_COUNT - 1; i++)
    {
        if (work->digits[i] != 0)
            break;
    }
    PSMTXTrans(temp, work->xOffset, 0.0f, 0.0f);
    PSMTXConcat(mtx, temp, temp);
    for (; i < SCORE_DIGIT_COUNT; i++)
    {
        s32 digit = work->digits[i];
        fn_8005FB30(true, 0.2f * (digit % 5), 0.5f * -(f32) (digit / 5));
        fn_8005F714(work->animIdsC[i], temp, (f32) (work->frameC - 1));
    }
    fn_8005FB30(false, 0.0f, 0.0f);
    fn_8005F714(work->animIdsC[SCORE_DIGIT_COUNT], temp, (f32) (work->frameC - 1));

    for (i = 0; i < SECOND_DIGIT_COUNT - 1; i++)
    {
        if (work->secondDigits[i] != 0)
            break;
    }
    PSMTXTrans(temp, 0.0f, 0.0f, 0.0f);
    PSMTXConcat(mtx, temp, temp);
    for (; i < SECOND_DIGIT_COUNT; i++)
    {
        s32 digit = work->secondDigits[i];
        fn_8005FB30(true, 0.2f * (digit % 5), 0.5f * -(f32) (digit / 5));
        fn_8005F714(work->animIdsD[i], temp, (f32) (work->frameD - 1));
    }
    fn_8005FB30(false, 0.0f, 0.0f);
    fn_8005F714(work->animIdB, temp, (f32) (work->frameB - 1));
    if (work->state == 1 && work->frameA != 0)
        fn_8005F714(work->animIdA, temp, (f32) (work->frameA - 1));
    if (work->state == 1 && work->frameE != 0)
        fn_8005F714(work->animIdE, temp, (f32) (work->frameE - 1));
}

}
