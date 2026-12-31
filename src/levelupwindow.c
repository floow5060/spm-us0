#include <common.h>
#include <spm/acdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/evt_msg.h>
#include <spm/evtmgr.h>
#include <spm/fadedrv.h>
#include <spm/fontmgr.h>
#include <spm/gxsub.h>
#include <spm/levelupwindow.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/msgdrv.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <msl/math.h>
#include <msl/stdio.h>
#include <wii/wpad.h>

extern "C" {

void fn_80127F60(MarioWork * mp);
void fn_80151E0C(s32 value);
void fn_80151DE0();
s32 fn_8023A69C(s32 player, s32 fadeMsec);
s32 fn_8023A828(s32 player, s32 fadeMsec);
void fn_80239084(s32 player, s32 value);
void fn_80239180(s32 fadeMsec);
BOOL fn_80181D88();
EffEntry * fn_800AC138(s32 type, f32 x, f32 y);
BOOL fn_800AC1E0(EffEntry * effect);
DispCallback fn_80180280;
void fn_8017FFE4();
void fn_80180004(PausewinEntry * win);
void fn_80180140(PausewinEntry * win);
BOOL fn_80180ACC();
f32 fn_80180BFC();

static LevelUpWindowWork levelUpWindowWork;
static LevelUpWindowWork * wp = &levelUpWindowWork;
static s32 levelUpWindowState2Timer;

void fn_8017FFE4()
{
    wp->state = 0;
    wp->unknown_0x0 = 0;
    wp->backdropAlpha = 0;
}

void fn_80180004(PausewinEntry * win)
{
    char msg[256];
    Mtx34 translation, scale;
    sprintf(msg, msgSearch("level_up_00"), wp->maxHpIncrease);
    evtMsgFmtInt(msg, wp->maxHpIncrease);
    f32 width = FontGetMessageWidth(msg);
    f32 maxWidth = win->width - 10.0f;
    if (width > maxWidth)
    {
        PSMTXScale(scale, maxWidth / width, 1.0f, 1.0f);
        width = maxWidth;
    }
    else
    {
        PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
    }
    PSMTXTrans(translation, win->pos.x + (win->width - width) / 2.0f, win->pos.y - 2.0f, 0.0f);
    PSMTXConcat(translation, scale, translation);
    FontDrawStart_alpha((u8) win->alpha);
    FontDrawMessageMtx(translation, msg);
}

void fn_80180140(PausewinEntry * win)
{
    char msg[256];
    Mtx34 translation, scale;
    sprintf(msg, msgSearch("level_up_01"), wp->attackIncrease);
    evtMsgFmtInt(msg, wp->attackIncrease);
    f32 width = FontGetMessageWidth(msg);
    f32 maxWidth = win->width - 10.0f;
    if (width > maxWidth)
    {
        PSMTXScale(scale, maxWidth / width, 1.0f, 1.0f);
        width = maxWidth;
    }
    else
    {
        PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
    }
    PSMTXTrans(translation, win->pos.x + (win->width - width) / 2.0f, win->pos.y - 2.0f, 0.0f);
    PSMTXConcat(translation, scale, translation);
    FontDrawStart_alpha((u8) win->alpha);
    FontDrawMessageMtx(translation, msg);
}

// Draws the white backdrop, then the player again on top of it with a dark tint.
void fn_80180280(s32 cameraId, void * param)
{
    (void) param;
    MarioWork * mp = marioGetPtr();
    Mtx34 identity;
    PSMTXIdentity(identity);
    CamEntry * cam = camGetPtr(CAM_ID_2D);
    f32 width, height;
    height = gp->framebufferHeight;
    width = height * cam->aspect;
    GXSetProjection(cam->projMtx, cam->projectionType);
    gxsubInit_Cam(cam);
    gxsubDrawQuadMtx(identity, width, height, (GXColor) {255, 255, 255, (u8) wp->backdropAlpha});
    if (mp->dispFlags & 0x1000000)
        return;

    cam = camGetPtr(cameraId);
    GXSetProjection(cam->projMtx, cam->projectionType);

    // The draw callback must preserve the set of active poses.
    GXColor savedColors[5];
    u32 savedFlags[5];
    for (s32 i = 0; i < 5; i++)
    {
        if (mp->animPoseIds[i] != -1)
        {
            savedColors[i] = animPoseGetMaterialEvtColor(mp->animPoseIds[i]);
            savedFlags[i] = animPoseGetMaterialFlag(mp->animPoseIds[i]);
            animPoseSetMaterialEvtColor(mp->animPoseIds[i],
                (GXColor) {0, 0, 0, (u8) (wp->backdropAlpha * 80 / 255)});
            animPoseSetMaterialFlagOn(mp->animPoseIds[i], 0x2000);
        }
    }

    Vec3 translation;
    translation = mp->modelTranslation;
    // US0 reads the angle again after cos.
    f32 angle = DEG_TO_RAD(mp->unknown_0x170);
    mp->modelTranslation.x += 3.0f * cosf(angle);
    mp->modelTranslation.y += -3.0f;
    angle = DEG_TO_RAD(mp->unknown_0x170);
    mp->modelTranslation.z += 3.0f * sinf(angle);
    fn_80127F60(mp);
    mp->modelTranslation = translation;

    for (s32 i = 0; i < 5; i++)
    {
        if (mp->animPoseIds[i] != -1)
        {
            animPoseSetMaterialEvtColor(mp->animPoseIds[i], savedColors[i]);
            animPoseSetMaterialFlagOff(mp->animPoseIds[i], 0x2000);
            animPoseSetMaterialFlagOn(mp->animPoseIds[i], savedFlags[i]);
        }
    }
}

void levelUpWindowMain()
{
    MarioWork * mp = marioGetPtr();
    MarioPouchWork * pouch = pouchGetPtr();

    switch (wp->state)
    {
        case 0:
            if (!fadeIsFinish())
                break;
            if (seqGetSeq() != SEQ_GAME)
                break;
            if (marioKeyOffChk() || marioCtrlOffChk())
                break;
            if (acIsRunning())
                break;
            if (mp->motionId == MOT_FLIP || mp->motionId == MOT_FAIRY_CHANGE || mp->motionId == MOT_CHAR_CHANGE)
                break;
            if (mp->motionId == MOT_CARRIE_MOUNT || mp->motionId == MOT_CARRIE_DISMOUNT ||
                mp->motionId == MOT_35 || mp->motionId == MOT_FLEEP)
                break;
            if (mp->motionId == MOT_BOTTOMLESS || mp->motionId == MOT_DEATH || mp->motionId == MOT_LIFE_SHROOM)
                break;
            if (fn_80181D88())
                break;
            if (pouchGetLevel() >= 99)
                break;
            if (pouch->xp < pouchGetNextLevelXp())
                break;

            spmarioSystemLevel(2);
            marioKeyOff();
            marioCtrlOff();
            camGetPtr(mp->camId)->flag |= 0x800;
            camGetPtr(CAM_ID_2D)->flag |= 0x4000;
            if (!(mp->dispFlags & 0x1000000))
                fn_80151E0C(9);
            spsndBGMOn(2, "BGM_FF_LEVELUP1");
            fn_8023A69C(0, 250);
            fn_8023A69C(1, 250);
            fn_80239084(0, 250);
            spsndSetFlag(0x80);
            levelUpWindowState2Timer = 180;
            wp->eff = fn_800AC138(0, 0.0f, 0.0f);
            for (s32 i = 0; i < 4; i++)
                wpadRumbleOff(i);
            wp->backdropAlpha = 0;
            wp->state++;
            break;

        case 1:
        {
            wp->backdropAlpha += 12;
            if (wp->backdropAlpha < 255)
                break;
            wp->backdropAlpha = 255;
            if (!fn_800AC1E0(wp->eff))
                break;
            wp->sfxId = spsndSFXOn("SFX_SYS_LEVELUP_FIREWORKS1_2");
            wp->maxHpIncrease = 0;
            wp->attackIncrease = 0;
            pouchSetLevel(pouchGetLevel() + 1);
            if (pouchGetLevel() & 1)
            {
                wp->maxHpIncrease = 0;
                wp->attackIncrease = 1;
            }
            else
            {
                wp->maxHpIncrease = 5;
                wp->attackIncrease = 0;
            }

            s32 hp = pouchGetMaxHp();
            s32 attack = pouchGetAttack();
            pouchSetMaxHp(wp->maxHpIncrease + pouchGetMaxHp());
            pouchAddAttack(wp->attackIncrease);
            pouchSetHp(pouchGetMaxHp());
            if (hp != pouchGetMaxHp())
            {
                wp->pausewinId = pausewinEntry(-200.0f, 0.0f, 400.0f, 32.0f, true, 0,
                                               0, NULL, NULL, fn_80180004, NULL, NULL);
                pausewinAppear(wp->pausewinId);
            }
            else if (attack != pouchGetAttack())
            {
                wp->pausewinId = pausewinEntry(-200.0f, 0.0f, 400.0f, 32.0f, true, 0,
                                               0, NULL, NULL, fn_80180140, NULL, NULL);
                pausewinAppear(wp->pausewinId);
            }
            else
            {
                wp->pausewinId = -1;
            }
            wp->state++;
            break;
        }

        case 2:
            if (--levelUpWindowState2Timer == 0)
            {
                spsndBGMOff_f_d_alt(2, 500);
                fn_8023A828(0, 1000);
                fn_8023A828(1, 1000);
                levelUpWindowState2Timer = -1;
            }
            if (wp->pausewinId != -1)
            {
                if (!pausewinCheckVisible(wp->pausewinId))
                    break;
                if (!(wpadGetButtonsPressed(0) & (WPAD_BTN_1 | WPAD_BTN_2)))
                    break;
                pausewinDelete(wp->pausewinId);
            }
            else if (!(wpadGetButtonsPressed(0) & (WPAD_BTN_1 | WPAD_BTN_2)))
            {
                break;
            }
            effSoftDelete(wp->eff);
            spsndSFXOff(wp->sfxId);
            if (levelUpWindowState2Timer >= 0)
            {
                spsndBGMOff_f_d_alt(2, 500);
                fn_8023A828(0, 1000);
                fn_8023A828(1, 1000);
            }
            fn_80239180(1000);
            spsndClearFlag(0x80);
            wp->state++;
            break;

        case 3:
            wp->backdropAlpha -= 12;
            if (wp->backdropAlpha > 0)
                break;
            wp->backdropAlpha = 0;
            if (!(mp->dispFlags & 0x1000000))
                fn_80151DE0();
            spmarioSystemLevel(0);
            marioKeyOn();
            marioCtrlOn();
            camGetPtr(mp->camId)->flag &= ~0x800;
            camGetPtr(CAM_ID_2D)->flag &= ~0x4000;
            pouch->killsBeforeNextCharm++;
            wp->state = 0;
            break;
    }

    if (wp->state > 0)
        dispEntry(CAM_ID_7, 10, dispCalcZ(&mp->position), fn_80180280, NULL);
}

BOOL fn_80180ACC()
{
    if (wp->state > 0)
        return true;
    if (pouchGetLevel() >= 99)
        return false;
    if (pouchGetXp() >= pouchGetNextLevelXp())
    {
        MarioWork * mp = marioGetPtr();
        if (seqGetSeq() != SEQ_GAME)
            return false;
        if (marioKeyOffChk() || marioCtrlOffChk())
            return false;
        if (acIsRunning())
            return false;
        if (mp->motionId == MOT_FLIP || mp->motionId == MOT_FAIRY_CHANGE || mp->motionId == MOT_CHAR_CHANGE)
            return false;
        if (mp->motionId == MOT_CARRIE_MOUNT || mp->motionId == MOT_CARRIE_DISMOUNT ||
            mp->motionId == MOT_35 || mp->motionId == MOT_FLEEP)
            return false;
        if (mp->motionId == MOT_BOTTOMLESS || mp->motionId == MOT_DEATH || mp->motionId == MOT_LIFE_SHROOM)
            return false;
        return !fn_80181D88();
    }
    return false;
}

f32 fn_80180BFC()
{
    return wp->backdropAlpha / 255.0f;
}

}
