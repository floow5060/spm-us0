/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Reconstructed from US0 action-command callbacks and the existing acdrv interfaces.
*/

#include <common.h>
#include <spm/acdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <spm/spmario_snd.h>
#include <spm/wpadmgr.h>
#include <msl/string.h>
#include <wii/wpad.h>

extern "C" {

typedef struct
{
    u32 flags;
    s32 button;
} SignalStep;
SIZE_ASSERT(SignalStep, 8)

typedef struct
{
/* 0x00 */ u32 flags;
/* 0x04 */ s32 state;
/* 0x08 */ s32 timer;
/* 0x0C */ s32 numCountdown;
/* 0x10 */ s32 numButton;
/* 0x14 */ s32 hits;
/* 0x18 */ s32 current;
/* 0x1C */ SignalStep timings[1]; // Allocated for numCountdown + numButton steps
} SignalWork;
SIZE_ASSERT(SignalWork, 0x24)

void fn_80022A44(AcEntry * entry);
void fn_80022D7C(AcEntry * entry);
void fn_80022FAC(AcEntry * entry);

static inline SignalWork * allocateSteps(AcEntry * entry, s32 numTiming)
{
    SPM_ASSERT_NM_(63, numTiming > 0);
    u32 size = sizeof(SignalWork) + (numTiming - 1) * sizeof(SignalStep);
    entry->acDefEntry = __memAlloc(HEAP_MAP, size);
    SignalWork * work = (SignalWork *) entry->acDefEntry;
    memset(work, 0, size);
    return work;
}

void fn_80022A44(AcEntry * entry)
{
    s32 stickTbl[] = {WPAD_BTN_RIGHT, WPAD_BTN_LEFT, WPAD_BTN_UP, WPAD_BTN_DOWN};
    s32 numCountdown, numButton;
    entry->results = 0;
    u32 flags = 0;
    switch (entry->type)
    {
        case 2:
            numCountdown = 2;
            numButton = 3;
            break;
        case 3:
        default:
            numCountdown = 3;
            numButton = 1;
            flags = 3;
            break;
    }
    SPM_ASSERT_NM_(166, numButton < (sizeof(stickTbl)/sizeof(stickTbl[0])));
    SignalWork * work = allocateSteps(entry, numCountdown + numButton);
    work->state = 0;
    work->flags = flags;
    work->numCountdown = numCountdown;
    work->numButton = numButton;
    work->current = -1;

    for (s32 i = 0; i < 32; i++)
    {
        s32 a = irand(3);
        s32 b = irand(3);
        s32 button = stickTbl[a];
        stickTbl[a] = stickTbl[b];
        stickTbl[b] = button;
    }

    if (work->numButton > 1)
    {
        for (s32 i = 0; i < 3; i++)
        {
            if (stickTbl[i] == WPAD_BTN_DOWN && stickTbl[i + 1] == WPAD_BTN_UP)
            {
                stickTbl[i] = WPAD_BTN_UP;
                stickTbl[i + 1] = WPAD_BTN_DOWN;
            }
        }
    }

    SignalStep * step = work->timings;
    for (s32 i = 0; i < numCountdown; i++, step++)
        step->button = -1;
    for (s32 i = 0; i < numButton; i++, step++)
        step->button = stickTbl[i];
}

void fn_80022D7C(AcEntry * entry)
{
    SignalWork * work = (SignalWork *) entry->acDefEntry;
    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state = 10;
            break;

        case 10:
        {
            work->timer++;
            if (work->current < 0)
            {
                if (work->timer > 40)
                {
                    work->current = 0;
                    work->timer = 0;
                    spsndSFXOn("SFX_I_AC_COUNT_DOWN1");
                }
                break;
            }

            SignalStep * step = &work->timings[work->current];
            if (work->timer > 40)
            {
                if (!(step->flags & 1))
                {
                    step->flags |= 1;
                    if (step->button != -1)
                        spsndSFXOn("SFX_I_AC_BUTTON_NG1");
                }

                if (work->current < work->numCountdown - 1)
                    spsndSFXOn("SFX_I_AC_COUNT_DOWN1");
                else if (work->current < work->numCountdown + work->numButton - 1)
                    spsndSFXOn("SFX_I_AC_COUNT_DOWN2");

                work->current++;
                work->timer = 0;
                if (work->current >= work->numCountdown + work->numButton)
                {
                    work->current = work->numCountdown + work->numButton;
                    work->state = 11;
                }
                break;
            }

            if (step->button != -1 && !(step->flags & 1) &&
                (step->button & wpadGetButtonsHeld(0)))
            {
                step->flags |= 1;
                if (work->timer < 16)
                {
                    step->flags |= 2;
                    work->hits++;
                    spsndSFXOn("SFX_I_AC_BUTTON_OK1");
                }
                else
                    spsndSFXOn("SFX_I_AC_BUTTON_NG1");
            }
            break;
        }

        case 11:
            if (++work->timer > 10)
                work->state = 20;
            break;
        case 20:
            entry->results = work->hits + 2;
            work->state++;
            break;
        case 21:
            break;
    }
}

void fn_80022FAC(AcEntry * entry)
{
    __memFree(HEAP_MAP, entry->acDefEntry);
}

// NOT_DECOMPILED fn_80022FBC

}
