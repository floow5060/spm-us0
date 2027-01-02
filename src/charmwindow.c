#include <common.h>
#include <spm/acdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/charmwindow.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/evt_cam.h>
#include <spm/evt_item.h>
#include <spm/evt_mario.h>
#include <spm/evt_msg.h>
#include <spm/evt_npc.h>
#include <spm/evt_snd.h>
#include <spm/evt_sub.h>
#include <spm/evtmgr_cmd.h>
#include <spm/evtmgr.h>
#include <spm/fadedrv.h>
#include <spm/fontmgr.h>
#include <spm/gxsub.h>
#include <spm/icondrv.h>
#include <spm/item_data.h>
#include <spm/itemdrv.h>
#include <spm/mario_pouch.h>
#include <spm/mario.h>
#include <spm/msgdrv.h>
#include <spm/npcdrv.h>
#include <spm/pausewin.h>
#include <spm/seqdrv.h>
#include <spm/spmario_snd.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <msl/math.h>
#include <wii/wpad.h>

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

typedef struct
{
    s32 itemId;
    s32 weight;
} CharmPrize;
SIZE_ASSERT(CharmPrize, 8)

static CharmPrize prizes[8] = {
    {ITEM_ID_USE_HONOO_SAKURETU, 20},
    {ITEM_ID_USE_POW_BLOCK, 20},
    {ITEM_ID_USE_KACHIKACHI_KOURA, 30},
    {ITEM_ID_USE_BIRIBIRI_KINOKO, 30},
    {ITEM_ID_USE_OBAKE_KINOKO, 20},
    {ITEM_ID_USE_KINOKO_DRINK, 30},
    {ITEM_ID_USE_SUPER_DRINK, 30},
    {ITEM_ID_USE_KINKYU_KINOKO, 20}
};

static NPCTribeAnimDef charmAnims[] = {
    {0, "n_stg2_mistM_1b"},
    {1, "n_stg2_mistM_1b"},
    {2, "n_stg2_mistM_1b"},
    {3, "n_stg2_mistM_1b"},
    {25, "n_stg2_mistM_1a"},
    {26, "n_stg2_mistM_1b"},
    {27, "n_stg2_mistM_1c"},
    {28, "n_stg2_mistM_1d"},
    {29, "n_stg2_mistM_1e"},
    {-1, "n_stg2_mistM_1b"}
};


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

DispCallback fn_8018103C;
s32 fn_801815DC(EvtEntry * script, bool isFirstCall);

// Nonmatching. US0 also calls both getters before updating the display state.
void fn_8018103C(s32 cameraId, void * param)
{
    (void) param;
    marioGetPtr();
    camGetPtr(cameraId);
    f32 distance;
    switch (wp->dispState)
    {
        case 0:
            wp->rouletteAlpha = 0;
            wp->dispState++;
            break;
        case 1:
            wp->rouletteAlpha += 10;
            if (wp->rouletteAlpha > 255)
            {
                wp->rouletteAlpha = 255;
                wp->dispState++;
            }
            break;
        case 10:
            wp->angleSpeed = 0.0f;
            wp->dispState++;
            wp->sfxId = spsndSFXOn("SFX_I_MAJINAI_HATUDOU1");
            break;
        case 11:
            wp->angleSpeed += DEG_TO_RAD(3.0f);
            wp->angle += wp->angleSpeed;
            if (wp->angleSpeed >= DEG_TO_RAD(24.0f))
            {
                wp->angleSpeed = DEG_TO_RAD(24.0f);
                wp->dispState++;
            }
            break;
        case 12:
            wp->angle += wp->angleSpeed;
            break;
        case 20:
            wp->angleSpeed -= DEG_TO_RAD(0.18f);
            if (wp->angleSpeed < 0.4f)
            {
                if (wp->angle >= DEG_TO_RAD(45.0f) * wp->resultSlot)
                    distance = DEG_TO_RAD(45.0f) * wp->resultSlot + 2.0f * PI - wp->angle;
                else
                    distance = DEG_TO_RAD(45.0f) * wp->resultSlot - wp->angle;
                if (distance >= DEG_TO_RAD(324.0f))
                    wp->dispState++;
            }
            wp->angle += wp->angleSpeed;
            break;
        case 21:
            if (wp->angle < DEG_TO_RAD(45.0f) * wp->resultSlot)
                distance = DEG_TO_RAD(45.0f) * wp->resultSlot - wp->angle;
            else
                distance = DEG_TO_RAD(45.0f) * wp->resultSlot + 2.0f * PI - wp->angle;
            wp->angle += distance / 30.0f;
            if (fabs(distance) < 0.01f)
                wp->dispState++;
            break;
        case 30:
            wp->rouletteAlpha = 255;
            wp->selectedY = 100.0f;
            wp->dispState++;
            break;
        case 31:
            wp->rouletteAlpha -= 10;
            if (wp->rouletteAlpha < 0)
                wp->rouletteAlpha = 0;
            wp->selectedY -= 100.0f / 30.0f;
            if (wp->selectedY <= 1.0f)
                wp->dispState++;
            break;
    }

    if (wp->angle > 2.0f * PI)
        wp->angle -= 2.0f * PI;
    f32 angle = wp->angle;
    for (s32 i = 0; i < 8; i++, angle += DEG_TO_RAD(45.0f))
    {
        Vec3 pos;
        pos.x = 100.0f * sinf(angle);
        pos.y = 100.0f * cosf(angle);
        pos.z = 0.0f;
        if (wp->dispState < 30)
        {
            iconDispGxAlpha(1.0f, &pos, 16, (u16) itemDataTable[prizes[i].itemId].iconId,
                            (u8) wp->rouletteAlpha);
        }
        // US0 branches back to the state test for values >= 40. The event stops at 32.
        else if (wp->dispState < 40)
        {
            if (i == (8 - wp->resultSlot) % 8)
            {
                pos.y = wp->selectedY;
                iconDispGxAlpha(1.0f, &pos, 16, (u16) itemDataTable[prizes[i].itemId].iconId,
                                255);
            }
            else
            {
                iconDispGxAlpha(1.0f, &pos, 16, (u16) itemDataTable[prizes[i].itemId].iconId,
                                (u8) wp->rouletteAlpha);
            }
        }
    }

    GXColor colour = {255, 255, 255, 0};
    colour.a = (u8) wp->rouletteAlpha;
    Mtx34 mtx, temp;
    for (s32 i = 0; i < 4; i++)
    {
        PSMTXTrans(mtx, 0.0f, 120.0f, 0.0f);
        PSMTXRotRad(DEG_TO_RAD(i * 90), temp, 'z');
        PSMTXConcat(mtx, temp, mtx);
        PSMTXTrans(temp, -20.0f, 20.0f, 0.0f);
        PSMTXConcat(mtx, temp, mtx);
        iconDispGxCol(mtx, 0x4010, ICON_UNK_ORANGE_THING, colour);
    }
}

s32 fn_801815DC(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    if (isFirstCall)
    {
        wp->rouletteState = 0;
        wp->dispState = 0;
    }
    switch (wp->rouletteState)
    {
        case 0:
        {
            wp->angle = 0.0f;
            wp->rouletteState++;
            wp->rouletteAlpha = 0;
            s32 total = 0;
            for (s32 i = 0; i < 8; i++)
                total += prizes[i].weight;
            s32 roll = irand(total - 1);
            total = 0;
            u8 slot;
            for (slot = 0; slot < 8; slot++)
            {
                total += prizes[slot].weight;
                if (roll < total)
                    break;
            }
            wp->resultSlot = (8 - slot) % 8;
            wp->pausewinId = pausewinEntry(-200.0f, -110.0f, 400.0f, 38.0f, true, 0, 0,
                                          NULL, NULL, fn_80180F14, NULL, NULL);
            pausewinAppear(wp->pausewinId);
            break;
        }
        case 1:
            if (wp->dispState >= 2)
            {
                wp->dispState = 10;
                wp->rouletteState++;
            }
            break;
        case 2:
            if (wp->dispState >= 12)
                wp->rouletteState++;
            break;
        case 3:
            if (wpadGetButtonsPressed(0) & WPAD_BTN_2)
            {
                wp->dispState = 20;
                wp->rouletteState++;
                spsndSFXOff(wp->sfxId);
                spsndSFXOn("SFX_I_MAJINAI_HATUDOU2");
                pausewinDelete(wp->pausewinId);
            }
            break;
        case 4:
            if (wp->dispState >= 22)
            {
                wp->dispState = 30;
                wp->rouletteState++;
            }
            break;
        case 5:
            if (wp->dispState >= 32)
            {
                evtSetValue(script, args[0], prizes[(8 - wp->resultSlot) % 8].itemId);
                return EVT_RET_CONTINUE;
            }
            break;
    }
    dispEntry(CAM_ID_2D, 4, dispCalcZ(&mp->position), fn_8018103C, NULL);
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_80181930(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    if (wp->dispState < 22)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

EffEntry * fn_8024D1A8(s32 type);
void fn_8024D2C0(EffEntry * entry, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);
s32 fn_80181958(EvtEntry * script, bool isFirstCall);

s32 fn_80181958(EvtEntry * script, bool isFirstCall)
{
    if (isFirstCall)
    {
        script->tempS[0] = (s32) fn_8024D1A8(0);
        script->tempS[1] = 120;
    }
    EffEntry * effect = (EffEntry *) script->tempS[0];
    ItemEntry * item = itemNameToPtr("m_item__");
    if (item == NULL)
    {
        effSoftDelete(effect);
        return EVT_RET_CONTINUE;
    }
    if (--script->tempS[1] < 0)
    {
        effSoftDelete(effect);
        return EVT_RET_CONTINUE;
    }
    fn_8024D2C0(effect, item->position.x, item->position.y, item->position.z, 20.0f, 20.0f, 20.0f);
    return EVT_RET_BLOCK_WEAK;
}

static EVT_BEGIN(lbl_803E9278)
    USER_FUNC(evt_sub_animgroup_async, PTR("n_sundale2"))
    USER_FUNC(evt_npc_entry, PTR("sandale__"), PTR("n_sundale2"), 0)
    USER_FUNC(evt_npc_set_position, PTR("sandale__"), 0, -1000, 0)
    USER_FUNC(evt_npc_set_property, PTR("sandale__"), 14, PTR(charmAnims))
    USER_FUNC(evt_npc_set_anim, PTR("sandale__"), 0, 1)
    USER_FUNC(evt_npc_flag8_onoff, PTR("sandale__"), 1, 0xc400004)
    USER_FUNC(evt_npc_flagC_onoff, PTR("sandale__"), 1, 0x400000)
    USER_FUNC(evt_npc_animflag_onoff, PTR("sandale__"), 1, 0x120)
    USER_FUNC(evt_npc_add_flip_part, PTR("sandale__"))
    USER_FUNC(fn_801077B4, PTR("sandale__"), 0)
    USER_FUNC(evt_npc_set_color, PTR("sandale__"), 255, 255, 255, 0)
    USER_FUNC(evt_npc_set_anim, PTR("sandale__"), 0, 1)
    USER_FUNC(evt_cam_get_at, CAM_ID_9, LW(0), LW(1), LW(2))
    USER_FUNC(evt_npc_set_camid, PTR("sandale__"), CAM_ID_9)
    SUB(LW(1), 20)
    USER_FUNC(evt_npc_set_position, PTR("sandale__"), LW(0), LW(1), LW(2))
    USER_FUNC(evt_snd_bgmon, 2, PTR("BGM_EVT_URANAI1"))
    USER_FUNC(evt_sub_intpl_msec_init, 11, 0, 64, 500)
    DO(0)
        USER_FUNC(evt_sub_intpl_msec_get_value)
        USER_FUNC(evt_npc_set_color, PTR("sandale__"), 255, 255, 255, LW(0))
        WAIT_FRM(1)
        IF_EQUAL(LW(1), 0)
            DO_BREAK()
        END_IF()
    WHILE()
    USER_FUNC(evt_npc_set_anim, PTR("sandale__"), 26, 1)
    USER_FUNC(evt_msg_print, 0, PTR("majinai_roulette_01"), 0, 0)
    WAIT_MSEC(500)
    USER_FUNC(evt_msg_continue)
    INLINE_EVT()
        USER_FUNC(fn_80181930)
        USER_FUNC(evt_npc_set_anim, PTR("sandale__"), 27, 1)
    END_INLINE()
    USER_FUNC(evt_npc_set_anim, PTR("sandale__"), 29, 1)
    USER_FUNC(fn_801815DC, LW(10))
    USER_FUNC(evt_npc_set_anim, PTR("sandale__"), 28, 1)
    USER_FUNC(evt_item_get_ptr, PTR("m_item__"), LW(0))
    IF_NOT_EQUAL(LW(0), 0)
        USER_FUNC(evt_item_delete, PTR("m_item__"))
    END_IF()
    USER_FUNC(evt_npc_get_position, PTR("sandale__"), LW(0), LW(1), LW(2))
    USER_FUNC(evt_mario_get_flags, 1, LW(15))
    IF_FLAG(LW(15), 0x400000)
        USER_FUNC(evt_item_entry, PTR("m_item__"), LW(10), 0, LW(0), LW(1), LW(2), 15, 0, 0, 0)
    ELSE()
        USER_FUNC(evt_item_entry, PTR("m_item__"), LW(10), 0, LW(0), LW(1), LW(2), 10, 0, 0, 0)
    END_IF()
    USER_FUNC(evt_snd_sfxon_3d, PTR("SFX_I_MAJINAI_ITEM_APPEAR1"), LW(0), LW(1), LW(2))
    INLINE_EVT()
        USER_FUNC(fn_80181958)
    END_INLINE()
    USER_FUNC(evt_snd_bgmoff_f_d, 2, 1000)
    USER_FUNC(evt_sub_intpl_msec_init, 11, 64, 0, 500)
    DO(0)
        USER_FUNC(evt_sub_intpl_msec_get_value)
        USER_FUNC(evt_npc_set_color, PTR("sandale__"), 255, 255, 255, LW(0))
        WAIT_FRM(1)
        IF_EQUAL(LW(1), 0)
            DO_BREAK()
        END_IF()
    WHILE()
    USER_FUNC(evt_npc_delete, PTR("sandale__"))
    RETURN()
EVT_END()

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
