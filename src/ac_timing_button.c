/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Reconstructed from US0 action-command callbacks and the existing acdrv interfaces.
*/

#include <common.h>
#include <spm/acdrv.h>
#include <spm/effdrv.h>
#include <spm/icondrv.h>
#include <spm/memory.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <msl/string.h>
#include <wii/mtx.h>
#include <wii/wpad.h>

extern "C" {

typedef struct
{
    s32 active;
    u32 button;
    s32 timer;
    f32 x;
    f32 y;
} ButtonPrompt;
SIZE_ASSERT(ButtonPrompt, 0x14)

extern s32 lbl_803B68A0[5];
extern s32 lbl_803B68B4[5];
extern s32 lbl_803B68C8[6]; // Only the first word of the US0 symbol is read here.
EffEntry * fn_800BDEE0(s32 type, f32 x, f32 y, f32 z);

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ s32 timer;
/* 0x08 */ s32 level;
/* 0x0C */ s32 score;
/* 0x10 */ f32 displayProgress;
/* 0x14 */ f32 progress;
/* 0x18 */ ButtonPrompt prompts[3];
/* 0x54 */ s32 soundId;
} ButtonWork;
SIZE_ASSERT(ButtonWork, 0x58)

void fn_8002434C(AcEntry * entry);
void fn_800243F8(AcEntry * entry);
void fn_80024A10(AcEntry * entry);
void fn_80024A20(s32 cameraId, void * param);

void fn_8002434C(AcEntry * entry)
{
    entry->results = 0;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(ButtonWork));
    ButtonWork * work = (ButtonWork *) entry->acDefEntry;
    memset(work, 0, sizeof(ButtonWork));
    work->prompts[0].button = WPAD_BTN_A;
    work->prompts[0].timer = lbl_803B68C8[0];
    work->prompts[0].x = -70.0f;
    work->prompts[0].y = 64.0f;
    work->prompts[1].button = WPAD_BTN_1;
    work->prompts[1].timer = lbl_803B68C8[0];
    work->prompts[1].x = 25.0f;
    work->prompts[1].y = 64.0f;
    work->prompts[2].button = WPAD_BTN_2;
    work->prompts[2].timer = lbl_803B68C8[0];
    work->prompts[2].x = 80.0f;
    work->prompts[2].y = 64.0f;
}

static inline void scheduleButtons(ButtonWork * work)
{
    s32 i;
    s32 count = 0;
    for (i = 0; i < 3; i++)
    {
        if (work->prompts[i].active)
            count++;
        else if (work->prompts[i].timer > 0)
            count++;
    }
    s32 remaining = lbl_803B68A0[work->level] - count;
    if (work->level < 2 && remaining > 1)
        remaining = 1;
    if (work->progress >= 1.0f)
        remaining = 0;

    if (remaining > 0)
    {
        s32 start = irand(2);
        for (i = 0; i < 3; i++)
        {
            ButtonPrompt * prompt = &work->prompts[(start + i) % 3];
            if (!prompt->active && !prompt->timer)
            {
                prompt->active = 1;
                prompt->timer = (s32) (1.5f * lbl_803B68B4[work->level]);
                if (--remaining <= 0)
                    break;
            }
        }
    }
}

void fn_800243F8(AcEntry * entry)
{
    ButtonWork * work = (ButtonWork *) entry->acDefEntry;
    s32 i;
    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state = 10;
            work->soundId = spsndSFXOn("SFX_I_AC_GAGE_UP_LP1");
            break;

        case 10:
        {
            if (++work->timer >= 600)
            {
                work->state = 20;
                break;
            }

            // US0 sets level zero here but retains the higher-level scheduling path.
            work->level = 0;
            if (work->level < 1)
            {
                s32 ready = 0;
                for (i = 0; i < 3; i++)
                {
                    if (!work->prompts[i].active && !work->prompts[i].timer)
                        ready++;
                }
                if (work->progress >= 1.0f)
                    ready = 0;
                if (ready == 3)
                {
                    for (i = 0; i < lbl_803B68A0[work->level]; i++)
                    {
                        ButtonPrompt * prompt = &work->prompts[irand(2)];
                        if (!prompt->active)
                        {
                            prompt->active = 1;
                            prompt->timer = (s32) (1.5f * lbl_803B68B4[work->level]);
                        }
                    }
                }
            }
            else if (work->timer % 10 == 0)
                scheduleButtons(work);

            u32 pressed = wpadGetButtonsPressed(0);
            for (i = 0; i < 3; i++)
            {
                ButtonPrompt * prompt = &work->prompts[i];
                if ((pressed & prompt->button) && work->progress < 1.0f)
                {
                    if (prompt->active)
                    {
                        work->score++;
                        spsndSFXOn("SFX_I_AC_BUTTON_OK1");
                        work->progress += 1.0f / 15 * 1.5f;
                        if (work->progress > 1.0f)
                            work->progress = 1.0f;
                        fn_800BDEE0(1, prompt->x, prompt->y, 0.0f);
                    }
                    else
                    {
                        work->score--;
                        spsndSFXOn("SFX_I_AC_BUTTON_NG1");
                        work->progress -= 1.0f / 15 * 1.5f * 0.3f;
                        if (work->progress < 0.0f)
                            work->progress = 0.0f;
                    }
                    prompt->active = 0;
                    prompt->timer = 24;
                }
            }
            if (work->score < 0)
                work->score = 0;
            if (work->score > 15)
                work->score = 15;
            spsndSFX_pit(work->soundId, (s16) (4096 * work->score / 15));

            for (i = 0; i < 3; i++)
            {
                if (work->prompts[i].timer > 0 && --work->prompts[i].timer <= 0)
                {
                    if (work->prompts[i].active)
                    {
                        work->prompts[i].active = 0;
                        work->prompts[i].timer = 24;
                    }
                    else
                        work->prompts[i].timer = 0;
                }
            }
            break;
        }

        case 20:
            spsndSFXOff(work->soundId);
            if (work->progress < 1.0f / 6)
                entry->results = 2;
            else if (work->progress < 2.0f / 6)
                entry->results = 3;
            else if (work->progress < 3.0f / 6)
                entry->results = 4;
            else if (work->progress < 4.0f / 6)
                entry->results = 5;
            else if (work->progress < 5.0f / 6)
                entry->results = 6;
            else
                entry->results = 7;
            work->state++;
            break;

        case 21:
            break;
    }
}

void fn_80024A10(AcEntry * entry)
{
    __memFree(HEAP_MAP, entry->acDefEntry);
}

void fn_80024A20(s32 cameraId, void * param)
{
    (void) cameraId;
    AcEntry * entry = (AcEntry *) param;
    ButtonWork * work = (ButtonWork *) entry->acDefEntry;
    u32 flags = 0;
    GXColor active = {255, 255, 255, 0};
    active.a = entry->colour.a;
    GXColor inactive = {128, 128, 128, entry->colour.a};
    Mtx34 mtx;

    PSMTXTrans(mtx, work->prompts[0].x, work->prompts[0].y, 0.0f);
    iconDispGxCol(mtx, 0x4010, ICON_BTN_A_UP, work->prompts[0].active ? active : inactive);
    PSMTXTrans(mtx, work->prompts[1].x, work->prompts[1].y, 0.0f);
    iconDispGxCol(mtx, 0x4010, ICON_BTN_1_UP, work->prompts[1].active ? active : inactive);
    PSMTXTrans(mtx, work->prompts[2].x, work->prompts[2].y, 0.0f);
    iconDispGxCol(mtx, 0x4010, ICON_BTN_2_UP, work->prompts[2].active ? active : inactive);
    if (work->displayProgress < work->progress)
    {
        work->displayProgress += 0.01f;
        if (work->displayProgress > work->progress)
            work->displayProgress = work->progress;
    }
    else
    {
        work->displayProgress -= 0.01f;
        if (work->displayProgress < work->progress)
            work->displayProgress = work->progress;
    }
    if (work->displayProgress >= 1.0f)
        flags |= 1;
    fn_8003F81C(flags, 4, 0.0f, 0.0f, work->displayProgress, 25.0f, 50.0f, 75.0f,
                entry->colour.a, 1.0f);
}

}
