#include <common.h>
#include <spm/acdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr.h>
#include <spm/fadedrv.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <spm/charmwindow.h>

extern "C" {

void fn_80151E0C(s32 value);
void fn_80151DE0();
s32 fn_8023A69C(s32 player, s32 fadeMsec);
s32 fn_8023A828(s32 player, s32 fadeMsec);
void fn_80239084(s32 player, s32 value);
void fn_80239180(s32 fadeMsec);
BOOL fn_80180ACC();
DispCallback fn_80180C48;
extern EvtScriptCode lbl_803E9278[];
void fn_80180C38();
void fn_80181A18();
BOOL fn_80181D88();
f32 fn_80181EB4();

typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ EvtEntry * evt;
/* 0x08 */ s32 evtId;
/* 0x0C */ u8 unknown_0xc[0x30 - 0xc];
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

// NOT_DECOMPILED fn_80180C48
// NOT_DECOMPILED fn_80180F14
// NOT_DECOMPILED fn_8018103C
// NOT_DECOMPILED fn_801815DC
// NOT_DECOMPILED fn_80181930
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
