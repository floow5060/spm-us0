/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/acdrv.h>
#include <spm/animdrv.h>
#include <spm/bgdrv.h>
#include <spm/camdrv.h>
#include <spm/casedrv.h>
#include <spm/debug.h>
#include <spm/dispdrv.h>
#include <spm/dvdmgr.h>
#include <spm/effdrv.h>
#include <spm/envdrv.h>
#include <spm/evtmgr.h>
#include <spm/extdrv.h>
#include <spm/fadedrv.h>
#include <spm/filemgr.h>
#include <spm/fontmgr.h>
#include <spm/framedrv.h>
#include <spm/hitdrv.h>
#include <spm/homebuttondrv.h>
#include <spm/hud.h>
#include <spm/icondrv.h>
#include <spm/imgdrv.h>
#include <spm/itemdrv.h>
#include <spm/lightdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/msgdrv.h>
#include <spm/nandmgr.h>
#include <spm/npcdrv.h>
#include <spm/offscreendrv.h>
#include <spm/pausewin.h>
#include <spm/relmgr.h>
#include <spm/romfont.h>
#include <spm/seqdrv.h>
#include <spm/shadowdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/sptexture.h>
#include <spm/swdrv.h>
#include <spm/system.h>
#include <spm/windowdrv.h>
#include <spm/winmgr.h>
#include <spm/wpadmgr.h>
#include <wii/DEMOInit.h>
#include <wii/dvd.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os.h>
#include <wii/sc.h>
#include <wii/vi.h>
#include <wii/wpad.h>
#include <nw4r/snd.hpp>
#include <msl/string.h>

extern "C" {

// .bss
SpmarioGlobals spmario;
static OSThread DVDCheckThread;
static u8 dvdCheckStack[0x1000];
static BOOL rumbleStopPending[4];
static OSTime rumbleStopStart[4];

// .sdata
SpmarioGlobals * gp = &spmario;

// .sbss
static s32 unusedZero;
static s32 startTick;
static bool doResetButtonRestart;
static bool doShutdown;
static bool doHomeButtonRestart;
static bool doReturnToMenu;
static s32 resetCode;
s32 _spmarioSystemLevel;
static OSThread * pMainThread;

void viPostCallback(u32 retraceCount);
static void wiiDvdCheckThread(void * param);
static void wiiRumbleCheck();

// NOT_DECOMPILED spmarioInit

s32 fn_8023F204();
void fn_8019B57C();
void fn_8004E6C4();
void fn_80035578();
void fn_800550F0();
void fn_800844C0();
void fn_800863E8();
void fn_8002B710();
void fn_80066454();
void fn_80067A0C();
void fn_80076D88();
void fn_800594C4();
void fn_800652D4();
void fn_80063694();
void fn_8003B598();
void fn_80061798();
void fn_80235FC8();

// Blanks the screen and stops the controllers, disc and save access before leaving the game.
static inline void prepareToLeave(BOOL restart)
{
    VISetBlack(true);
    VIFlush();
    VIWaitForRetrace();
    VIWaitForRetrace();
    VIWaitForRetrace();
    wpadAllRumbleOff(restart);
    fn_80235FC8();
    DVDMgrDelete();
    if (OSGetCurrentThread() != &DVDCheckThread)
        OSCancelThread(&DVDCheckThread);
    while (nandIsExec())
    {
        nandMain();
        VIWaitForRetrace();
    }
}

// Updates every system for one frame, then handles requests to restart, shut down or exit.
void spmarioMain()
{
    wpadMain();
    if (!fn_8023F204())
    {
        seqMain();
        nandMain();
        fn_8019B57C();
        msgdrvMain();
        fn_8004E6C4();
        fn_80035578();
        animMain();
        fn_800550F0();
        windowMain();
        fn_800844C0();
        hitMain();
        evtmgrMain();
        hitRecalcMatrices();
        fn_800863E8();
        marioMain();
        pouchMain();
        fn_8002B710();
        fn_80066454();
        fn_80067A0C();
        fn_80076D88();
        lightMain();
        offscreenMain();
        itemMain();
        npcMain();
        fn_800594C4();
        iconMain();
        fn_800652D4();
        fn_80063694();
        fn_8003B598();
        hudMain();
        pausewinMain();
        acMain();
        fn_80061798();
        relMain();
    }
    spsndMain();

    // Requests made while the drive reports status -1 are dropped.
    if (DVDGetDriveStatus() == -1 && doResetButtonRestart)
    {
        doResetButtonRestart = false;
        OSSetResetCallback(resetButtonRestart);
    }
    if (doShutdown)
    {
        // The drive status call can run between the two flag checks.
        if (DVDGetDriveStatus() == -1 && doShutdown)
            doShutdown = false;
    }

    if (doResetButtonRestart || doHomeButtonRestart)
    {
        prepareToLeave(true);
        OSRestart(resetCode);
        while (true)
            ;
    }
    if (doShutdown)
    {
        prepareToLeave(false);
        OSShutdownSystem();
        while (true)
            ;
    }
    if (doReturnToMenu)
    {
        prepareToLeave(true);
        OSReturnToMenu();
        while (true)
            ;
    }
}

void spmarioDisp()
{
    camDraw();
    g_bFirstSmartAlloc = false;
}

void spmarioSystemLevel(s32 level)
{
    switch (level)
    {
        case 0:
            _spmarioSystemLevel = level;
            gp->systemLevelFlags &= ~3;
            evtStartAll(0xff);
            break;

        case 1:
            _spmarioSystemLevel = level;
            gp->systemLevelFlags |= 1;
            evtStopAll(7);
            break;

        case 2:
            _spmarioSystemLevel = level;
            gp->systemLevelFlags |= 3;
            evtStopAll(0xff);
            break;
    }
}

s32 spmarioGetSystemLevel()
{
    return _spmarioSystemLevel;
}

s32 fn_8023FA48();

// Registered by spmarioInit in US0. Keep externally visible until that caller is compiled.
void viPostCallback(u32 retraceCount)
{
    (void) retraceCount;
    OSTime now = OSGetTime();
    gp->unknown_0x108 = now - gp->lastSaveLoadTime;
    gp->unknown_0x108 = (OSTime) (gp->gameSpeed * gp->unknown_0x108);
    if (!gp->discIsEjected && fn_8023FA48() == 0)
    {
        gp->timePlayed += gp->unknown_0x108;
        // The play time display stops at 99999:59:59.
        if (gp->timePlayed > OSSecondsToTicks(359999999LL))
            gp->timePlayed = OSSecondsToTicks(359999999LL);
        if (!(gp->systemLevelFlags & 2))
            gp->unknown_0x118[1] += gp->unknown_0x108;
        if (!(gp->systemLevelFlags & 1))
            gp->unknown_0x118[0] += gp->unknown_0x108;
        gp->time += gp->unknown_0x108;
    }
    gp->lastSaveLoadTime = now;
    gp->frameCounter++;
    wiiRumbleCheck();
}

// NOT_DECOMPILED wiiDvdCheckThread

// US0 measures elapsed ticks using the low word of the clock.
static inline OSTime rumbleElapsedMs(OSTime now, OSTime start)
{
    OSTick ticks = (OSTick) now - (OSTick) start;
    return OSTicksToMilliseconds((OSTime) (s32) ticks);
}

// Limits how long each controller may rumble. After 30 seconds of rumble it is forced off for
// another 30 seconds. It is also forced off while the disc is out or the game is stopped.
static void wiiRumbleCheck()
{
    BOOL disable[4] = {0};
    OSTime now = OSGetTime();
    for (s32 i = 0; i < 4; i++)
    {
        if (!gp->rumbleCooldown[i])
        {
            if (wpadGetRumbleStatus(i) == 1)
            {
                if (!gp->rumbleActive[i])
                {
                    gp->rumbleActive[i] = 1;
                    gp->rumbleStart[i] = now;
                }
                if (rumbleElapsedMs(now, gp->rumbleStart[i]) > 30000 &&
                    !gp->rumbleTimedOut[i])
                {
                    gp->rumbleTimedOut[i] = 1;
                    gp->rumbleCooldown[i] = 1;
                    gp->rumbleCooldownStart[i] = now;
                }
                rumbleStopPending[i] = false;
            }
            else if (gp->rumbleActive[i])
            {
                // A pause of up to 100 ms still counts as the same rumble.
                if (!rumbleStopPending[i])
                {
                    rumbleStopPending[i] = true;
                    rumbleStopStart[i] = now;
                }
                if (rumbleStopPending[i] &&
                    rumbleElapsedMs(now, rumbleStopStart[i]) > 100)
                {
                    rumbleStopPending[i] = false;
                    gp->rumbleActive[i] = 0;
                }
            }
        }
        else
        {
            if (rumbleElapsedMs(now, gp->rumbleCooldownStart[i]) > 30000)
            {
                gp->rumbleTimedOut[i] = 0;
                gp->rumbleCooldown[i] = 0;
                gp->rumbleActive[i] = 0;
            }
            disable[i] = true;
        }

        if (gp->discIsEjected)
            disable[i] = true;
        if (fn_8023FA48())
            disable[i] = true;
        if ((u32) _spmarioSystemLevel > 1)
            disable[i] = true;

        if (disable[i])
            gp->disableRumble[i] = true;
        else
            gp->disableRumble[i] = false;
    }
}

void resetButtonRestart()
{
    doResetButtonRestart = true;
}

void shutdownConsole()
{
    doShutdown = true;
}

void homeButtonRestart()
{
    doHomeButtonRestart = true;
}

void returnToWiiMenu()
{
    doReturnToMenu = true;
}
}
