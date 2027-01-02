/*
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/wpadmgr.h>
#include <wii/kpad.h>
#include <wii/wpad.h>
#include <msl/math.h>
#include <msl/string.h>

extern "C" {

// .bss
static WpadWork work;

// .sdata
static WpadWork * wp = &work;

WpadWork * wpadGetWork()
{
    return wp;
}

static void * wpad_alloc(u32 size)
{
    return __memAlloc(HEAP_WPAD, size);
}

static bool wpad_free(void * ptr)
{
    // This callback reports failure without freeing the allocation.
    // Whether the library invokes it is unclear.
    (void) ptr;

    return false;
}

void wpadInit()
{
    memset(wp, 0, sizeof(*wp));

    WPADRegisterAllocator(&wpad_alloc, &wpad_free);

    KPADInit();

    for (int i = 0; i < 4; i++)
    {
        KPADCalibrateDPD(i);
        KPADSetPosParam(i, 0.1f, 1.0f);
        KPADSetHoriParam(i, 0.1f, 1.0f);
        KPADSetDistParam(i, 0.1f, 1.0f);
        KPADSetAccParam(i, 0.1f, 1.0f);
        KPADSetBtnRepeat(i, 0.375f, 0.125f);
    }

    KPADSetFSStickClamp(0xf, 0x57); // Nunchuk limits. Gameplay use is unclear.

    for (int i = 0; i < 4; i++)
    {
        wp->rumblePrev[i] = 0;
        wp->enableRumble[i] = 0;
    }

    wp->flags &= ~WPAD_FLAG_ENABLE_CURSOR;

    WPADSetAutoSleepTime(4);
}

void wpadAllRumbleOff(BOOL restart)
{
    // US0 passes this flag on all six exit paths, but always stops all four channels.
    (void) restart;
    for (int i = 0; i < 4; i++)
        WPADControlMotor(i, 0);
}

s32 fn_802DE7B4(s32 controller, KPADStatus * dest, u32 maxStatuses);

#define HAAR_SCALE 1.41421356f // sqrt(2)

static inline void splitAcceleration(const f32 * samples, f32 * low, f32 * high, s32 pairs)
{
    for (s32 i = 0; i < pairs; i++, samples += 2, low++, high++)
    {
        f32 a = samples[0];
        f32 b = samples[1];
        *low = HAAR_SCALE * (a + b) / 2.0f;
        *high = HAAR_SCALE * a - *low;
    }
}

static inline s8 stickX(const KPADStatus * status)
{
    if (status->extensionType == KPAD_EXTENSION_FS)
        return (s8) (127.0f * status->extension.fs.stickPos.x);
    return 0;
}

static inline s8 stickY(const KPADStatus * status)
{
    if (status->extensionType == KPAD_EXTENSION_FS)
        return (s8) (127.0f * status->extension.fs.stickPos.y);
    return 0;
}

void wpadMain()
{
    s32 i, j;
    for (i = 0; i < 4; i++)
        wp->kpadReadRet[i] = fn_802DE7B4(i, wp->statuses[i], WPAD_STATUS_COUNT);

    for (i = 0; i < 4; i++)
    {
        if (wp->statuses[i][0].error == 0 && wp->statuses[i][0].buttonsHeld != 0)
            break;
    }
    if (i < 4)
        gp->lastButtonPressTime = gp->time;

    for (i = 0; i < 4; i++)
    {
        KPADStatus * status = wp->statuses[i];
        if (status->error != 0)
        {
            status->dpdStatus = 0;
            status->pointingPos = (Vec2) {0.0f, 0.0f};
            wp->pointingPos[i] = status->pointingPos;
            continue;
        }
        if (status->dpdStatus == 0)
            status->pointingPos = wp->pointingPos[i];
        else
            wp->pointingPos[i] = status->pointingPos;

        if (wp->flags & WPAD_FLAG_ENABLE_CURSOR)
        {
            if (!WPADIsDpdEnabled(i))
                KPADEnableDPD(i);
        }
        else if (WPADIsDpdEnabled(i))
            KPADDisableDPD(i);
    }

    for (j = 59; j > 0; j--)
    {
        const s32 previous = j - 1;
        for (i = 0; i < 4; i++)
            wp->pastStatuses[i][j] = wp->pastStatuses[i][previous];
    }
    for (i = 0; i < 4; i++)
        wp->pastStatuses[i][0] = wp->statuses[i][0];

    for (i = 0; i < 4; i++)
    {
        KPADStatus * status = wp->statuses[i];
        if (status->error != 0)
            continue;
        if ((status->buttonsHeld & ~WPAD_BTN_REPEAT) != wp->heldButtons[i])
        {
            wp->heldMillis[i] = 0;
            wp->heldSince[i] = gp->time;
        }
        wp->heldMillis[i] = (s32) OSTicksToMilliseconds(gp->time - wp->heldSince[i]);
        wp->heldButtons[i] = status->buttonsHeld & ~WPAD_BTN_REPEAT;
    }

    // Two Haar transform stages. Only the low-frequency output feeds the gesture test.
    f32 samples[60], low[30], high[30];
    for (i = 0; i < 60; i++)
        samples[i] = wp->pastStatuses[0][i].acceleration.y;
    splitAcceleration(samples, low, high, 30);
    for (i = 0; i < 30; i++)
        samples[i] = low[i];
    splitAcceleration(samples, wp->filteredAccelY, high, 15);
    wp->gestureDetected = func_80237750();

    for (i = 0; i < 4; i++)
    {
        u32 buttons = 0;
        if (wp->statuses[i][0].error != 0)
            continue;
        // The directions correspond to a Wii Remote held sideways.
        if (stickX(wp->statuses[i]) < -48)
            buttons |= WPAD_BTN_DOWN;
        if (stickX(wp->statuses[i]) > 48)
            buttons |= WPAD_BTN_UP;
        if (stickY(wp->statuses[i]) < -48)
            buttons |= WPAD_BTN_RIGHT;
        if (stickY(wp->statuses[i]) > 48)
            buttons |= WPAD_BTN_LEFT;
        wp->stickPressed[i] = buttons & (buttons ^ wp->stickHeld[i]);
        wp->stickRepeat[i] = wp->stickPressed[i];
        if (buttons != 0 && buttons == wp->stickHeld[i])
        {
            if (--wp->stickRepeatFrames[i] == 0)
            {
                wp->stickRepeat[i] = buttons;
                wp->stickRepeatFrames[i] = (u32) (gp->fps * 6 / 60);
            }
        }
        else
            wp->stickRepeatFrames[i] = (u32) (gp->fps * 24 / 60);
        wp->stickHeld[i] = buttons;
    }

    if (WPADIsMotorEnabled())
    {
        for (i = 0; i < 4; i++)
        {
            if (wp->statuses[i][0].error != 0)
                continue;
            if (gp->disableRumble[i])
            {
                if (wp->rumblePrev[i] != wp->enableRumble[i])
                {
                    WPADControlMotor(i, 0);
                    wp->enableRumble[i] = false;
                    wp->rumblePrev[i] = false;
                }
            }
            else if (wp->rumblePrev[i] != wp->enableRumble[i])
            {
                switch (wp->enableRumble[i])
                {
                    case false:
                        WPADControlMotor(i, 0);
                        break;
                    case true:
                        WPADControlMotor(i, 1);
                        break;
                }
                wp->rumblePrev[i] = wp->enableRumble[i];
            }
        }
    }
}

void wpadCursorOn()
{
    wp->flags |= WPAD_FLAG_ENABLE_CURSOR;
}

void wpadCursorOff()
{
    wp->flags &= ~WPAD_FLAG_ENABLE_CURSOR;
}

bool wpadGetCursorStatus()
{
    return (wp->flags & WPAD_FLAG_ENABLE_CURSOR) != 0;
}

void wpadRumbleOn(s32 controller)
{
    wp->enableRumble[controller] = true;
}

void wpadRumbleOff(s32 controller)
{
    wp->enableRumble[controller] = false;
}

#ifdef SPM_US0
u8 wpadGetRumbleStatus(s32 controller)
#else
bool wpadGetRumbleStatus(s32 controller)
#endif
{
    return wp->enableRumble[controller];
}

u32 wpadGetButtonsHeld(s32 controller)
{
    return wp->statuses[controller]->buttonsHeld;
}

u32 wpadGetButtonsReleased(s32 controller)
{
    return wp->statuses[controller]->buttonsReleased;
}

u32 wpadGetButtonsPressed(s32 controller)
{
    return wp->statuses[controller]->buttonsPressed;
}

u32 wpadGetButtonsHeldRepeat(s32 controller)
{
    u32 held = wp->statuses[controller][0].buttonsHeld;
    return held & WPAD_BTN_REPEAT ? held : 0;
}

u32 func_802376e4(s32 controller)
{
    if (wp->heldMillis[controller] > 50)
        return wp->heldButtons[controller];
    else
        return 0;
}

void func_80237710(s32 controller)
{
    wp->heldMillis[controller] = 0;
    wp->heldSince[controller] = gp->time;
}

bool func_80237750()
{
    s32 q;
    s32 i;
    s32 count;
    f32 x;

    if (wp->unknown_0x9dc1 != 0 && wp->filteredAccelY[0] <= wp->filteredAccelY[1])
        wp->unknown_0x9dc1 = 0;

    if (wp->unkknown_0x9dbc > 0.0f)
    {
        wp->unkknown_0x9dbc -= 0.2f;
        return 1;
    }

    if (wp->unknown_0x9dc1 != 0)
        return 0;

    for (i = 0; i < 14; i++)
    {
        if (wp->filteredAccelY[i] < wp->filteredAccelY[i + 1])
            break;
    }
    if (i == 0 || i >= 14)
        return 0;

    q = i;

    count = 0;
    for (; i < 14; i++)
    {
        if (wp->filteredAccelY[i] >= wp->filteredAccelY[i + 1])
            break;

        if (fabsf(wp->filteredAccelY[i] - wp->filteredAccelY[i + 1]) <= 0.01f)
        {
            if (++count > 1)
                break;
        }
        else
        {
            count = 0;
        }
    }
    if (i >= 14)
        return 0;

    if (wp->filteredAccelY[i] > wp->filteredAccelY[0])
        return 0;

    if (wp->filteredAccelY[i] - wp->filteredAccelY[q] < 0.1f)
        return 0;

    x = wp->filteredAccelY[0] - wp->filteredAccelY[q];
    if (x < 1.0f)
        return 0;

    wp->unkknown_0x9dbc = x / q;

    if (wp->unkknown_0x9dbc < 0.75f)
    {
        wp->unkknown_0x9dbc = 0.0f;
        return 0;
    }

    if (wp->unkknown_0x9dbc > 3.0f)
        wp->unkknown_0x9dbc *= 1.25f;

    wp->unknown_0x9dc1 = 1;

    return 1;
}
}
