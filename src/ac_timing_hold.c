/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Reconstructed from US0 action-command callbacks and the existing acdrv interfaces.
*/

#include <common.h>
#include <spm/acdrv.h>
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
    s32 frame;
    f32 value;
    s32 buttonDown;
} HoldPoint;
SIZE_ASSERT(HoldPoint, 0xc)

extern HoldPoint lbl_803B68E0[5];

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ s32 timer;
/* 0x08 */ s32 heldFrames;
/* 0x0C */ s32 buttonDown;
/* 0x10 */ f32 progress;
/* 0x14 */ s32 soundId;
} HoldWork;
SIZE_ASSERT(HoldWork, 0x18)

void fn_80024CB4(AcEntry * entry);
void fn_80024D10(AcEntry * entry);
void fn_80024F7C(AcEntry * entry);
void fn_80024F8C(s32 cameraId, void * param);

void fn_80024CB4(AcEntry * entry)
{
    entry->results = 0;
    entry->acDefEntry = __memAlloc(HEAP_MAP, sizeof(HoldWork));
    HoldWork * work = (HoldWork *) entry->acDefEntry;
    memset(work, 0, sizeof(HoldWork));
    work->state = 0;
}

void fn_80024D10(AcEntry * entry)
{
    HoldWork * work = (HoldWork *) entry->acDefEntry;
    switch (work->state)
    {
        case 0:
            entry->results = 1;
            work->state++;
            break;

        case 1:
            if (++work->timer > 30)
            {
                work->timer = 0;
                work->state = 10;
                work->soundId = spsndSFXOn("SFX_I_AC_GAGE_UP_LP1");
            }
            break;

        case 10:
        {
            if (++work->timer > 300)
            {
                work->state = 20;
                break;
            }

            if (wpadGetButtonsPressed(0) & WPAD_BTN_2)
                work->heldFrames = 0;
            else if (wpadGetButtonsHeld(0) & WPAD_BTN_2)
                work->heldFrames++;
            else
                work->heldFrames = 0;

            HoldPoint * point = lbl_803B68E0;
            f32 change = -0.41f;
            while (work->heldFrames > point->frame)
            {
                point++;
                if (point->frame < 0)
                    break;
            }
            if (point->frame <= 0)
            {
                work->buttonDown = 1;
            }
            else
            {
                work->buttonDown = point->buttonDown;
                HoldPoint * prev = point - 1;
                s32 start = prev->frame;
                change += intplGetValue(0, prev->value, point->value,
                                        work->heldFrames - start, point->frame - start);
            }

            work->progress += change;
            if (work->progress < 0.0f)
                work->progress = 0.0f;
            if (work->progress > 100.0f)
                work->progress = 100.0f;
            spsndSFX_pit(work->soundId, (s16) (4096.0f * work->progress / 100.0f));
            break;
        }

        case 20:
        {
            f32 value = work->progress / 100.0f;
            if (value < 0.25)
                entry->results = 2;
            else if (value < 0.5f)
                entry->results = 3;
            else if (value < 0.75f)
                entry->results = 4;
            else if (value < 1.0f)
                entry->results = 5;
            else
                entry->results = 6;
            spsndSFXOff(work->soundId);
            work->state++;
            break;
        }
        case 21:
            break;
    }
}

void fn_80024F7C(AcEntry * entry)
{
    __memFree(HEAP_MAP, entry->acDefEntry);
}

void fn_80024F8C(s32 cameraId, void * param)
{
    (void) cameraId;
    AcEntry * entry = (AcEntry *) param;
    HoldWork * work = (HoldWork *) entry->acDefEntry;
    fn_8003F81C(0, 4, 0.0f, 0.0f, work->progress / 100.0f, 25.0f, 50.0f, 75.0f,
                entry->colour.a, 1.0f);

    u16 button = (u16) (ICON_BTN_2_UP + (work->buttonDown != 0));
    Vec3 pos;
    pos.x = 0.0f;
    pos.y = 48.0f;
    pos.z = 0.0f;
    iconDispGxAlpha(1.0f, &pos, 0x10, button, entry->colour.a);

    s32 icon = work->buttonDown ? 0x1b : 0x17;
    pos.x = 130.0f;
    pos.y = 20.0f;
    pos.z = 0.0f;
    iconDispGxAlpha(1.0f, &pos, 0x4010, icon, entry->colour.a);
}

}
