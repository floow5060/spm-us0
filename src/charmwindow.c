#include <common.h>
#include <spm/acdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/charmwindow.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/fadedrv.h>
#include <spm/fontmgr.h>
#include <spm/gxsub.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/msgdrv.h>
#include <spm/pausewin.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <msl/math.h>

extern "C" {

void fn_80127F60(MarioWork * mp);
void fn_80151E0C(s32 value);
void fn_80151DE0();
s32 fn_8023A69C(s32 player, s32 fadeMsec);
s32 fn_8023A828(s32 player, s32 fadeMsec);
void fn_80239084(s32 player, s32 value);
void fn_80239180(s32 fadeMsec);
BOOL fn_80180ACC();
DispCallback fn_80180C48;
extern EvtScriptCode lbl_803E9278[];
void fn_80180F14(PausewinEntry * win);
s32 fn_80181930(EvtEntry * script, bool isFirstCall);
void fn_80180C38();
void fn_80181A18();
BOOL fn_80181D88();
f32 fn_80181EB4();

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ EvtEntry * evt;
/* 0x08 */ s32 evtId;
/* 0x0C */ s32 rouletteState;
/* 0x10 */ s32 dispState;
/* 0x14 */ f32 angle; // radians
/* 0x18 */ f32 angleSpeed; // per frame
/* 0x1C */ s32 resultSlot; // 0 to 7 in reverse table order
/* 0x20 */ s16 rouletteAlpha;
/* 0x24 */ f32 selectedY; // height of the chosen item at the end
/* 0x28 */ s32 sfxId;
/* 0x2C */ s32 pausewinId;
/* 0x30 */ s32 backdropAlpha;
/* 0x34 */ u8 unknown_0x34[4];
} CharmWindowWork;
SIZE_ASSERT(CharmWindowWork, 0x38)

static CharmWindowWork charmWindowWork;
static CharmWindowWork * wp = &charmWindowWork;

void fn_80180C38()
{
    wp->state = 0;
}

// Draws the white backdrop, then the player again on top of it with a dark tint.
void fn_80180C48(s32 cameraId, void * param)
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
    // Unlike the level-up window, US0 replaces the translation here.
    // US0 reads the angle again after cos.
    f32 angle = DEG_TO_RAD(mp->unknown_0x170);
    mp->modelTranslation.x = 3.0f * cosf(angle);
    mp->modelTranslation.y = -3.0f;
    angle = DEG_TO_RAD(mp->unknown_0x170);
    mp->modelTranslation.z = 3.0f * sinf(angle);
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

void fn_80180F14(PausewinEntry * win)
{
    Mtx34 translation, scale;
    const char * msg = msgSearch("majinai_roulette_02");
    f32 width = FontGetMessageWidth(msg);
    f32 maxWidth = win->width - 20.0f;
    if (width > maxWidth)
    {
        PSMTXScale(scale, maxWidth / width, 1.0f, 1.0f);
        width = maxWidth;
    }
    else
    {
        PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
    }
    PSMTXTrans(translation, win->pos.x + (win->width - width) / 2.0f,
               win->pos.y - (win->height - 24.0f) / 2.0f, 0.0f);
    PSMTXConcat(translation, scale, translation);
    FontDrawStart_alpha((u8) wp->rouletteAlpha);
    FontDrawMessageMtx(translation, msg);
}

// NOT_DECOMPILED fn_8018103C
// NOT_DECOMPILED fn_801815DC

s32 fn_80181930(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    if (wp->dispState < 22)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_80181958

void fn_80181A18()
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
            if (fn_80180ACC())
                break;
            if (pouch->charmsRemaining == 0 || pouch->killsBeforeNextCharm != 0)
                break;

            pouch->charmsRemaining--;
            pouch->killsBeforeNextCharm = irand(50) + 20;
            spmarioSystemLevel(1);
            marioKeyOff();
            marioCtrlOff();
            camGetPtr(mp->camId)->flag |= 0x800;
            camGetPtr(CAM_ID_2D)->flag |= 0x4000;
            if (!(mp->dispFlags & 0x1000000))
                fn_80151E0C(9);
            fn_8023A69C(0, 1000);
            fn_8023A69C(1, 1000);
            fn_80239084(0, 1000);
            spsndSetFlag(0x80);
            for (s32 i = 0; i < 4; i++)
                wpadRumbleOff(i);
            wp->backdropAlpha = 0;
            wp->state++;
            break;

        case 1:
            wp->backdropAlpha += 12;
            if (wp->backdropAlpha < 255)
                break;
            wp->backdropAlpha = 255;
            wp->evt = evtEntryType(lbl_803E9278, 0, 0, 0);
            wp->evtId = wp->evt->id;
            wp->state++;
            break;

        case 2:
            if (!evtCheckID(wp->evtId))
                wp->state++;
            break;

        case 3:
            wp->state++;
            break;

        case 4:
            fn_8023A828(0, 1000);
            fn_8023A828(1, 1000);
            fn_80239180(1000);
            spsndClearFlag(0x80);
            wp->state++;
            break;

        case 5:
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
            wp->state = 0;
            break;
    }

    if (wp->state > 0)
        dispEntry(CAM_ID_7, 10, dispCalcZ(&mp->position), fn_80180C48, NULL);
}

BOOL fn_80181D88()
{
    MarioPouchWork * pouch = pouchGetPtr();
    if (wp->state > 0)
        return true;
    if (pouch->charmsRemaining == 0)
        return false;
    if (pouch->killsBeforeNextCharm != 0)
        return false;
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
    return !fn_80180ACC();
}

f32 fn_80181EB4()
{
    return wp->backdropAlpha / 255.0f;
}

}
