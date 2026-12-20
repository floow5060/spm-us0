/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Adapted from pliplupp/spm-decomp, 2246e739 (CC0).
    Stat updates and checks, flip depletion and corrections from US0 analysis.
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/hud.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/windowdrv.h>
#include <wii/os/OSTime.h>
#include <msl/math.h>
#include <msl/string.h>

extern "C" {

bool hudCoinSoundPlayed;
static HudWork work;
static HudWork * wp = &work;

void hudInit()
{
    memset(wp, 0, sizeof(*wp));

    wp->hudMoveSpeed = 1.0f;
    wp->onScreenPos.x = 0.0f;
    wp->onScreenPos.y = 0.0f;
    wp->offScreenPos.x = 0.0f;
    wp->offScreenPos.y = 150.0f;

    hudBlockDisp();

    wp->tabAlphaScl = 0.0f;
    wp->tabDestAlphaScl = 0.0f;
    wp->flipMeterForceDisp = false;
    wp->flipMeterBoxScl = 0.0f;
    memset(wp->flipTimeCells, 0, sizeof(wp->flipTimeCells));
    wp->hpChgBlinkTime = 0;
    wp->coinChgBlinkTime = 0;

    func_8019be84();
    func_8019bea8(0.0f);

    wp->coinRegisterSfxId = -1;
}

// US0 inlines hudUnhide here.
void hudReInit()
{
    hudBlockDisp();

    hudUnhide();

    wp->flags &= ~0x30000;
    wp->unknown_0x004 = 0;

    hudLoadStats();

    wp->flipMeterForceDisp = false;
    wp->flipMeterBoxScl = 0.0f;
    memset(wp->flipTimeCells, 0, sizeof(wp->flipTimeCells));
    wp->hpChgBlinkTime = 0;
    wp->coinChgBlinkTime = 0;
    func_8019bea8(0);
    wp->coinRegisterSfxId = -1;
    wp->flags &= ~0x40000;
}

void hudLoadStats()
{
    HudWork * hud = wp;

    hud->hp = pouchGetHp();
    hud->maxHp = pouchGetMaxHp();
    hud->xp = pouchGetXp();
    hud->coins = pouchGetCoin();
    hud->arcadeTokens = pouchGetArcadeTokens();
}

// The inline float return preserves the rounding used before interpolation.
static inline f32 moveCosine(f32 progress, f32 target)
{
    return cosf(progress * PI / target);
}

void hudMain()
{
    f32 hiddenWeight;
    f32 visibleWeight;
    s32 sequence;
    MarioWork * mario;

    mario = marioGetPtr();
    sequence = seqGetSeq();

    // The motion range MOT_31 through MOT_33 uses a wrapped 16-bit offset.
    switch (sequence)
    {
        case SEQ_MAPCHANGE:
        case SEQ_GAME:
            if (func_80058c80() || (!marioChkKey() && windowCheckOpen()) ||
                mario->motionId == MOT_MEGA_STAR || mario->motionId == MOT_35 ||
                (u16) (mario->motionId + (u16) -MOT_31) <= 2U)
            {
                if (wp->flags & 0x1100)
                {
                    wp->flags |= 0xA00;
                    wp->flags &= ~0x500;
                }
            }
            else
            {
                if (!(wp->flags & 0x1100))
                {
                    wp->flags &= ~0xA00;
                    wp->flags |= 0x500;
                }
            }
            if (wp->flags & 0x1000)
            {
                wp->flags &= ~0xA00;
            }
            if (wp->flags & 0x2000)
            {
                wp->flags &= ~0x500;
            }
            break;
        default:
            if (wp->flags & 0x1100)
            {
                wp->flags |= 0xA00;
                wp->flags &= ~0x500;
            }
    }

    if (wp->flags & 0x400 || wp->flags & 0x800 || wp->flags & 0x4000 || wp->flags & 0x8000)
    {
        f32 target;
        wp->lastHudMoveScl = wp->hudMoveScl;
        if (wp->flags & 0x4400)
        {
            target = 1.0f;
        }
        else
        {
            target = 0.0f;
        }
        wp->hudMoveDestScl = target;
        wp->hudMoveProgress = 0.0f;
        if (wp->flags & 0x4400)
        {
            s32 duration;
            if (camGetPtr(CAM_ID_2D)->flag & 0x10000000)
            {
                duration = 0x20;
            }
            else
            {
                duration = 0x10;
            }
            target = duration / wp->hudMoveSpeed;
        }
        else
        {
            target = 28.0f / wp->hudMoveSpeed;
        }
        wp->hudMoveProgressTarget = target;
        wp->flags &= ~0x400;
        wp->flags &= ~0x800;
        wp->flags &= ~0x4000;
        wp->flags &= ~0x8000;
        if (wp->flags & 2)
        {
            wp->flags &= ~2;
            wp->hudMoveProgress = wp->hudMoveProgressTarget;
            wp->hudMoveScl = wp->hudMoveDestScl;
        }
    }
    if (camGetPtr(CAM_ID_2D)->flag & 0x2000)
    {
        wp->hudMoveProgress = wp->hudMoveProgressTarget;
        wp->hudMoveScl = wp->hudMoveDestScl;
    }

    wp->hudMoveProgress += (60.0f / gp->fps);

    if (wp->hudMoveProgress >= wp->hudMoveProgressTarget)
    {
        wp->hudMoveProgress = wp->hudMoveProgressTarget;
        wp->hudMoveScl = wp->hudMoveDestScl;
    }
    else
    {
        wp->hudMoveScl = (wp->hudMoveDestScl - wp->lastHudMoveScl) *
                             (1.0f - moveCosine(wp->hudMoveProgress, wp->hudMoveProgressTarget)) /
                             2 +
                         wp->lastHudMoveScl;
    }

    visibleWeight = wp->hudMoveScl;
    hiddenWeight = 1.0f - wp->hudMoveScl;
    wp->basePos.x = (wp->onScreenPos.x * visibleWeight) + (wp->offScreenPos.x * hiddenWeight);
    wp->basePos.y = (wp->onScreenPos.y * visibleWeight) + (wp->offScreenPos.y * hiddenWeight);
    hudUpdateStats();

    if (!(wp->flags & 1))
    {
        dispEntry(CAM_ID_2D, 4, 700.0f, hudDisp, NULL);
    }

    if ((wp->flags & 0x40000) && !marioKeyOffChk() && !marioCtrlOffChk() &&
        seqGetSeq() == SEQ_GAME && !spmarioGetSystemLevel())
    {
        wp->countdownDecrementTime += gp->unknown_0x108;
        if (OSTicksToMilliseconds(wp->countdownDecrementTime) > 1000)
        {
            wp->countdownDecrementTime = 0;
            wp->countdownTimer -= 1;
            if (wp->countdownTimer == 30)
            {
                spsndSFXOn("SFX_SYS_100DAN_COUNT30");
            }
            else if (wp->countdownTimer == 20)
            {
                spsndSFXOn("SFX_SYS_100DAN_COUNT20");
            }
            else
            {
                if (wp->countdownTimer == 10)
                {
                    spsndSFXOn("SFX_SYS_100DAN_COUNT20");
                }
                // US0 hudMain +0x4D4 repeats the branch on the same comparison.
                else if (wp->countdownTimer == 10)
                {
                    spsndSFXOn("SFX_SYS_100DAN_COUNT20");
                }
                else if ((wp->countdownTimer <= 9) && (wp->countdownTimer >= 6))
                {
                    spsndSFXOn("SFX_SYS_100DAN_COUNTDOWN1");
                }
                else if ((wp->countdownTimer <= 5) && (wp->countdownTimer >= 1))
                {
                    spsndSFXOn("SFX_SYS_100DAN_COUNTDOWN2");
                }
                else if (wp->countdownTimer == 0)
                {
                    spsndSFXOn("SFX_SYS_100DAN_COUNTDOWN3");
                }
            }
            if (wp->countdownTimer < 0)
            {
                wp->countdownTimer = 0;
                if (wp->countdownCallback != NULL)
                {
                    wp->countdownCallback();
                }
            }
        }
    }
}

void hudGetPos(f32 * x, f32 * y)
{
    *x = wp->basePos.x;
    *y = wp->basePos.y;
}

void hudUnhideAlt()
{
    wp->flags &= ~0xA00;
    wp->flags &= ~0xA000;
    wp->flags |= 0x5000;
}

void hudHide()
{
    wp->flags &= ~0x500;
    wp->flags &= ~0x5000;
    wp->flags |= 0xA000;
}

void func_80199b0c()
{
    wp->flags &= ~0xA00;
    wp->flags &= ~0xA000;
    wp->flags |= 0x5000;
    wp->flags |= 2;
}

void func_80199b5c()
{
    wp->flags &= ~0x500;
    wp->flags &= ~0x5000;
    wp->flags |= 0xA000;
    wp->flags |= 2;
}

void hudUnhide()
{
    if (wp->flags & 0x1000)
    {
        wp->flags &= ~0x1000;
        wp->flags &= ~0xA00;
        wp->flags |= 0x500;
    }
    else if (wp->flags & 0x100)
    {
        wp->flags &= ~0xA00;
        wp->flags |= 0x500;
    }
    if (wp->flags & 0x2000)
    {
        wp->flags &= ~0x2000;
        wp->flags |= 0xA00;
        wp->flags &= ~0x500;
    }
    else if (wp->flags & 0x200)
    {
        wp->flags |= 0xA00;
        wp->flags &= ~0x500;
    }
}

void hudUnblockDisp()
{
    wp->flags &= ~1;
}

void hudBlockDisp()
{
    wp->flags |= 1;
}

void func_80199c9c()
{
    wp->flags |= 0x10000;
}

void func_80199cb0()
{
    wp->flags &= ~0x10000;
}

void hudStartCountdown(u32 length, CountdownDoneCb * cb)
{
    wp->flags |= 0x40000;
    wp->countdownTimer = (s32) length;
    wp->countdownCallback = cb;
    wp->countdownDecrementTime = 0;
}

bool hudCheckStatsDesynced()
{
    HudWork * hud = wp;

    if (hud->hp != pouchGetHp())
        return true;
    if (hud->maxHp != pouchGetMaxHp())
        return true;
    if (hud->coins != pouchGetCoin())
        return true;
    if (hud->xp != pouchGetXp())
        return true;
    return hud->arcadeTokens != pouchGetArcadeTokens();
}

static inline s32 statStep(s32 current, s32 target)
{
    s32 step = target - current;
    if (step != 0)
    {
        step /= 10;
        if (step == 0)
            step = target > current ? 1 : -1;
    }
    return step;
}

void hudUpdateStats()
{
    static u8 coinSoundTimer = 200;
    static u8 updateCounter;

    if (++updateCounter & 1)
        return;

    HudWork * hud = wp;
    s32 hp = pouchGetHp();
    s32 maxHp = pouchGetMaxHp();
    s32 coins = pouchGetCoin();
    s32 xp = pouchGetXp();
    s32 tokens = pouchGetArcadeTokens();

    if (statStep(hud->hp, hp) != 0)
        wp->hpChgBlinkTime = 60;
    if (wp->hpChgBlinkTime > 0)
        wp->hpChgBlinkTime--;

    if (statStep(hud->coins, coins) != 0)
        wp->coinChgBlinkTime = 60;
    if (wp->coinChgBlinkTime > 0)
        wp->coinChgBlinkTime--;

    // The sound handle uses an unsigned all-ones sentinel here.
    if (wp->flags & 0x1100)
    {
        if (statStep(hud->arcadeTokens, tokens) != 0)
        {
            if ((u32) wp->coinRegisterSfxId == 0xffffffff)
                wp->coinRegisterSfxId = spsndSFXOn("SFX_EVT_REGISTER_COIN1");
        }
        else if ((u32) wp->coinRegisterSfxId != 0xffffffff)
        {
            spsndSFXOff(wp->coinRegisterSfxId);
            spsndSFXOn("SFX_EVT_REGISTER_END1");
            wp->coinRegisterSfxId = -1;
        }
    }

    hud->hp += statStep(hud->hp, hp);
    hud->maxHp += statStep(hud->maxHp, maxHp);
    s32 oldCoins = hud->coins;
    hud->coins += statStep(hud->coins, coins);
    hud->xp += statStep(hud->xp, xp);
    hud->arcadeTokens += statStep(hud->arcadeTokens, tokens);

    // Stat updates run every other call. Allow 100 ms between count sounds.
    coinSoundTimer++;
    if (oldCoins != hud->coins && coinSoundTimer >= (100 * gp->fps / 1000) / 2)
    {
        coinSoundTimer = 0;
        if ((wp->flags & 0x1100) && !spsndSFX_chkName("SFX_ITEM_GET_COIN1"))
        {
            spsndSFXOn("SFX_SYS_COUNT_COIN1");
            hudCoinSoundPlayed = true;
        }
    }
    if (coinSoundTimer >= 200)
        coinSoundTimer = 200;
}

// NOT_DECOMPILED hudDisp

void hudRestoreFlipTimeCells()
{
    for (s32 i = 0; i < 10; i++)
    {
        wp->flipTimeCells[i].state = 3;
        wp->flipTimeCells[i].pos = 35.0f;
        wp->flipTimeCells[i].destPos = 9.0f;
        wp->flipTimeCells[i].pauseRelated = i;
    }
}

void hudDepleteFlipTimeCell(s32 idx)
{
    wp->flipTimeCells[idx].deplete = true;
    wp->flipTimeCells[idx].depleteProgress = 0;
}

// NOT_DECOMPILED func_8019b0dc

void func_8019be84()
{
    wp->dangerSfxCtr = 0;
    wp->dangerSfxId = -1;
    wp->inPeril = 0;
}

void func_8019bea8(f32 y)
{
    wp->arcadeTokenYOffset = y;
}
}
