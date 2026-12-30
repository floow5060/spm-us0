#include <common.h>
#include <spm/animdrv.h>
#include <spm/icondrv.h>
#include <evt_cmd.h>
#include <wii/gx.h>
#include <wii/tpl.h>
#include <spm/acdrv.h>
#include <spm/camdrv.h>
#include <spm/charpixlitemwin.h>
#include <spm/dispdrv.h>
#include <spm/hud.h>
#include <spm/levelupwindow.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <wii/wpad.h>
#include <spm/pausewin.h>

extern "C" {

extern s32 lbl_803EA208[8][4];
extern s32 lbl_803EA288[8][4];
void fn_80186C40(PausewinEntry * entry, u32 id, f32 x, f32 y);
void fn_801874B4(PausewinEntry * entry);
s32 fn_80188DF4(EvtEntry * script, bool isFirstCall);
bool fn_80189B5C();
bool fn_80189BA0();
bool fn_80189BE8();
bool fn_80189C30();
bool fn_80189C78();
bool fn_80189CC0();
bool fn_80189D08();
bool fn_80189D50();
void fn_8018C4C0(PausewinEntry * entry);
void fn_8018DCC8(s32 stage);
void fn_80192758(PausewinEntry * entry);
void fn_80192B84(u32 x, u32 y, u32 width, u32 height);
void fn_801942C8(f32 gameSpeed);

static PluswinWork pluswinWork;
static PluswinWork * pluswinWp = &pluswinWork;

void fn_8017FFE4();
void fn_80180C38();
void fn_8019B030();
void fn_80241208();
void fn_802412D8();
void fn_801D0C34();
void fn_80128F9C();
void fn_8023AAE8(s32 player, s32 value);
void fn_80239180(s32 player);
void fn_80181A18();
void fn_80241FF0();
void fn_801837C8(s32 cameraId, void * param);
FileEntry * fn_801832D8();
s32 fn_8018343C();
bool fn_80185130();
bool fn_8018515C();
bool fn_80185188();
bool fn_801851B4();
bool fn_801851E0();

static PausewinWork * wp;

enum
{
    WINDOW_ACTIVE = 1,
    WINDOW_DELETE_ON_HIDE = 2,
    WINDOW_HIDDEN = 0,
    WINDOW_GROW = 10,
    WINDOW_FADE_IN = 11,
    WINDOW_IDLE = 12,
    WINDOW_FADE_OUT = 20,
    WINDOW_SHRINK = 21,
    WINDOW_MOVE = 30
};

PausewinEntry * pausewinGetEntry(s32 id)
{
    return &wp->entries[id];
}

FileEntry * fn_801832D8()
{
    return wp->pauseTpl;
}

void pausewinInit()
{
    wp = (PausewinWork *) __memAlloc(HEAP_MAIN, sizeof(PausewinWork));
    wp->num = 128;
    wp->entries = (PausewinEntry *) __memAlloc(HEAP_MAIN, wp->num * sizeof(PausewinEntry));
    wp->entryIdQueue = (s32 *) __memAlloc(HEAP_MAIN, wp->num * sizeof(s32));
    for (s32 i = 0; i < wp->num; i++)
        wp->entryIdQueue[i] = -1;
    wp->pauseTpl = NULL;
    wp->entriesUsingPauseTpl = 0;
    wp->pause2Tpl = NULL;
    wp->entriesUsingPause2Tpl = 0;
    wp->unknown_0x39 = 1;
    wp->unknown_0x3a = 1;
    charPixlItemWinInit();
    fn_8017FFE4();
    fn_80180C38();
    fn_8019B030();
    fn_80241208();
}

void pausewinReInit()
{
    for (s32 i = 0; i < wp->num; i++)
        _pausewinDelete(i);
    wp->curMenuId = 0;
    wp->unknown_0x39 = 1;
    wp->unknown_0x3a = 1;
    charPixlItemWinReInit();
    fn_8017FFE4();
    fn_80180C38();
    fn_802412D8();
}

s32 fn_8018343C()
{
    return WPAD_BTN_PLUS;
}

bool pausewinCheckMoveUp()
{
    return (wpadGetButtonsHeldRepeat(0) & WPAD_BTN_RIGHT) != 0;
}

bool pausewinCheckMoveDown()
{
    return (wpadGetButtonsHeldRepeat(0) & WPAD_BTN_LEFT) != 0;
}

bool pausewinCheckMoveLeft()
{
    return (wpadGetButtonsHeldRepeat(0) & WPAD_BTN_UP) != 0;
}

bool pausewinCheckMoveRight()
{
    return (wpadGetButtonsHeldRepeat(0) & WPAD_BTN_DOWN) != 0;
}

bool pausewinCheckPressOk()
{
    return (wpadGetButtonsPressed(0) & WPAD_BTN_2) != 0;
}

bool pausewinCheckPressBack()
{
    return (wpadGetButtonsPressed(0) & WPAD_BTN_1) != 0;
}

void pausewinMain()
{
    pausewinUpdate();
    levelUpWindowMain();
    fn_80181A18();
    fn_80241FF0();

    s32 i;
    PausewinEntry * entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if (!(entry->flags & WINDOW_ACTIVE))
            continue;

        switch (entry->state)
        {
            case WINDOW_HIDDEN:
                break;

            case WINDOW_GROW:
                entry->scale = intplGetValue(11, 0.0f, 1.0f, entry->stateProgress, 8);
                entry->alpha = 0;
                if (++entry->stateProgress > 8)
                {
                    entry->stateProgress = 0;
                    entry->state = WINDOW_FADE_IN;
                }
                break;

            case WINDOW_FADE_IN:
                entry->scale = 1.0f;
                entry->alpha = (u8) intplGetValue(11, 0.0f, 255.0f, entry->stateProgress, 8);
                if (++entry->stateProgress > 8)
                {
                    entry->stateProgress = 0;
                    entry->state = WINDOW_IDLE;
                }
                break;

            case WINDOW_IDLE:
                if (entry->mainFunc != NULL)
                    entry->mainFunc(entry);
                break;

            case WINDOW_FADE_OUT:
                entry->scale = 1.0f;
                entry->alpha = (u8) intplGetValue(11, 255.0f, 0.0f, entry->stateProgress, 8);
                if (++entry->stateProgress > 8)
                {
                    entry->stateProgress = 0;
                    entry->state = WINDOW_SHRINK;
                }
                break;

            case WINDOW_SHRINK:
                entry->scale = intplGetValue(11, 1.0f, 0.0f, entry->stateProgress, 8);
                entry->alpha = 0;
                if (++entry->stateProgress > 8)
                {
                    entry->stateProgress = 0;
                    entry->state = WINDOW_HIDDEN;
                    if (entry->flags & WINDOW_DELETE_ON_HIDE)
                        _pausewinDelete(i);
                }
                break;

            case WINDOW_MOVE:
                entry->pos.x = intplGetValue(11, entry->moveStart.x, entry->moveDest.x,
                                             entry->stateProgress, 8);
                entry->pos.y = intplGetValue(11, entry->moveStart.y, entry->moveDest.y,
                                             entry->stateProgress, 8);
                if (++entry->stateProgress > 8)
                {
                    entry->stateProgress = 0;
                    entry->state = WINDOW_IDLE;
                }
                break;
        }
    }
    dispEntry(CAM_ID_2D, 4, 600.0f, fn_801837C8, NULL);
    dispEntry(CAM_ID_2D, 4, 599.0f, pausewinEntryDisp, NULL);
}

// NOT_DECOMPILED fn_801837C8

void pausewinEntryDisp(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    for (s32 i = 0; i < wp->num; i++)
    {
        s32 id = wp->entryIdQueue[i];
        if (id == -1)
            continue;
        PausewinEntry * entry = pausewinGetEntry(id);
        if ((entry->flags & WINDOW_ACTIVE) && entry->alpha != 0 && entry->lateDispFunc != NULL)
            entry->lateDispFunc(entry);
    }
}

// NOT_DECOMPILED pausewinEntry

void pausewinMoveTo(s32 id, f32 x, f32 y)
{
    if (id == -1)
        return;
    PausewinEntry * entry = pausewinGetEntry(id);
    if (!(entry->flags & WINDOW_ACTIVE))
        return;
    entry->moveStart.x = entry->pos.x;
    entry->moveStart.y = entry->pos.y;
    entry->moveDest.x = x;
    entry->moveDest.y = y;
    entry->state = WINDOW_MOVE;
    entry->stateProgress = 0;
}

void pausewinAppear(s32 id)
{
    if (id == -1)
        return;
    PausewinEntry * entry = pausewinGetEntry(id);
    if (!(entry->flags & WINDOW_ACTIVE))
        return;
    entry->state = WINDOW_GROW;
    entry->stateProgress = 0;
}

void pausewinDisappear(s32 id)
{
    if (id == -1)
        return;
    PausewinEntry * entry = pausewinGetEntry(id);
    if (!(entry->flags & WINDOW_ACTIVE))
        return;
    entry->state = WINDOW_FADE_OUT;
    entry->stateProgress = 0;
}

void pausewinDelete(s32 id)
{
    if (id == -1)
        return;
    PausewinEntry * entry = pausewinGetEntry(id);
    if (!(entry->flags & WINDOW_ACTIVE))
        return;
    if (entry->state != WINDOW_HIDDEN)
    {
        entry->state = WINDOW_FADE_OUT;
        entry->stateProgress = 0;
        entry->flags |= WINDOW_DELETE_ON_HIDE;
    }
    else
        _pausewinDelete(id);
}

void pausewinGoNeutral(s32 id)
{
    if (id == -1)
        return;
    PausewinEntry * entry = pausewinGetEntry(id);
    if (!(entry->flags & WINDOW_ACTIVE))
        return;
    entry->scale = 1.0f;
    entry->alpha = 255;
    entry->state = WINDOW_IDLE;
    entry->stateProgress = 0;
}

void pausewinHide(s32 id)
{
    if (id == -1)
        return;
    PausewinEntry * entry = pausewinGetEntry(id);
    if (!(entry->flags & WINDOW_ACTIVE))
        return;
    entry->scale = 0.0f;
    entry->alpha = 0;
    entry->state = WINDOW_HIDDEN;
    entry->stateProgress = 0;
}

bool pausewinCheckVisible(s32 id)
{
    if (id == -1)
        return false;
    PausewinEntry * entry = pausewinGetEntry(id);
    if (!(entry->flags & WINDOW_ACTIVE))
        return false;
    if (entry->state >= WINDOW_GROW && entry->state < WINDOW_FADE_OUT)
        return true;
    return false;
}

void _pausewinDelete(s32 id)
{
    if (id == -1)
        return;
    PausewinEntry * entry = pausewinGetEntry(id);
    if (!(entry->flags & WINDOW_ACTIVE))
        return;
    if (entry->deleteFunc != NULL)
        entry->deleteFunc(entry);
    entry->flags = 0;
    for (s32 i = 0; i < wp->num; i++)
    {
        if (wp->entryIdQueue[i] == id)
        {
            wp->entryIdQueue[i] = -1;
            break;
        }
    }
    if (!entry->boxOnly)
    {
        if (entry->textureId < 55)
        {
            wp->entriesUsingPauseTpl--;
            if (wp->entriesUsingPauseTpl == 0 && wp->pauseTpl != NULL)
            {
                fileFree(wp->pauseTpl);
                wp->pauseTpl = NULL;
            }
        }
        else if (entry->textureId < 88)
        {
            wp->entriesUsingPause2Tpl--;
            if (wp->entriesUsingPause2Tpl == 0 && wp->pause2Tpl != NULL)
            {
                fileFree(wp->pause2Tpl);
                wp->pause2Tpl = NULL;
            }
        }
    }
}

// NOT_DECOMPILED pausewinPauseGame

void pausewinUnpauseGame()
{
    MarioWork * mp = marioGetPtr();
    spmarioSystemLevel(0);
    marioKeyOn();
    marioCtrlOn();
    camGetPtr(mp->camId)->flag &= ~0x800;
    acUnpauseAll();
    fn_801D0C34();
    fn_80128F9C();
    camGetPtr(CAM_ID_2D)->flag &= ~0x4000;
    hudUnhide();
    func_80199cb0();
    fn_8023AAE8(0, 250);
    fn_8023AAE8(1, 250);
    fn_8023AAE8(2, 250);
    fn_80239180(250);
    spsndClearFlag(0x80);
}

// NOT_DECOMPILED pausewinUpdate
// NOT_DECOMPILED fn_80184F64

bool fn_80185130()
{
    return pouchCountPixls() != 0;
}

bool fn_8018515C()
{
    return pouchCountCardsKnown() != 0;
}

bool fn_80185188()
{
    return pouchCountRecipesKnown() != 0;
}

bool fn_801851B4()
{
    return pouchCountMapsOwned() != 0;
}

bool fn_801851E0()
{
    return true;
}

// NOT_DECOMPILED pluswinOpen
// NOT_DECOMPILED pluswinClose
// NOT_DECOMPILED pluswinCloseFromSubmenu
// NOT_DECOMPILED pluswinMain

void pluswinCursorDisp(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    if (pluswinWp->cursorOff == 0)
    {
        Vec3 pos = {0.0f, 0.0f, 1.0f};
        pos.x = pluswinWp->cursorPos.x;
        pos.y = pluswinWp->cursorPos.y;
        iconDispGx(1.0f, &pos, 20, 179);
    }
}

// NOT_DECOMPILED fn_801862A4

void fn_80186C40(PausewinEntry * entry, u32 id, f32 x, f32 y)
{
    CamEntry * cam = camGetCurPtr();
    GXTexObj tex;
    TPLGetGXTexObjFromPalette((TPLHeader *) wp->pauseTpl->sp->data, &tex, id);
    GXLoadTexObj(&tex, GX_TEXMAP0);
    f32 width = GXGetTexObjWidth(&tex);
    f32 height = GXGetTexObjHeight(&tex);
    width *= 4.0f;
    height *= 4.0f;
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, false,
                      GX_PTIDENTITY);

    for (s32 i = 0; i < 5; i++)
    {
        for (s32 j = 0; j < 5; j++)
        {
            Mtx34 mtx;
            PSMTXTrans(mtx, x + (entry->pos.x + entry->width * (i - 2)),
                       y + (entry->pos.y - entry->height * (j - 2)), 0.0f);
            PSMTXConcat(cam->viewMtx, mtx, mtx);
            GXLoadPosMtxImm(mtx, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
            GXTexCoord2f32(0.0f, 1.0f);
            GXPosition3f32(width / 2.0f, -height / 2.0f, 0.0f);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(width / 2.0f, height / 2.0f, 0.0f);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(-width / 2.0f, height / 2.0f, 0.0f);
            GXTexCoord2f32(0.0f, 0.0f);
            GXEnd();
        }
    }
}

// NOT_DECOMPILED fn_80186EE4

void fn_801874B4(PausewinEntry * entry)
{
    entry->curMsgLine = 0;
    entry->msgWidth = 0;
    entry->msg = NULL;
    entry->unk_float = 0.0f;
}

// NOT_DECOMPILED pausewinMsgBoxMain
// NOT_DECOMPILED pausewinMsgBoxDisp
// NOT_DECOMPILED fn_80187818
// NOT_DECOMPILED pausewinSetMessage
// NOT_DECOMPILED pausewinSetMessageCard
// NOT_DECOMPILED fn_80187A20
// NOT_DECOMPILED pluswinKeyItemMain
// NOT_DECOMPILED fn_801888F8

s32 fn_80188DF4(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    pluswinWp->selectedItemId = 50;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED evt_pluswin_get_return_pipe_msg

bool pluswinCheckChapterUnlocked(s32 chapter, s32 level)
{
    s32 threshold = lbl_803EA288[chapter][level];
    if (threshold == -1)
    {
        if (!evtGetValue(NULL, GSWF(1104)))
            return false;
    }
    else if (threshold == -2)
    {
        if (!evtGetValue(NULL, GSWF(1102)))
            return false;
    }
    else if (threshold == -3)
    {
        if (!evtGetValue(NULL, GSWF(1106)))
            return false;
    }
    else if (threshold == -4)
    {
        if (!evtGetValue(NULL, GSWF(1105)))
            return false;
    }
    else if (evtGetValue(NULL, GSW(0)) < threshold)
        return false;
    return true;
}

// NOT_DECOMPILED pluswinChapterWinOpen
// NOT_DECOMPILED pluswinCloseChapters

bool fn_80189B5C()
{
    return evtGetValue(NULL, GSW(0)) >= lbl_803EA208[0][0];
}

bool fn_80189BA0()
{
    return evtGetValue(NULL, GSW(0)) >= lbl_803EA208[1][0];
}

bool fn_80189BE8()
{
    return evtGetValue(NULL, GSW(0)) >= lbl_803EA208[2][0];
}

bool fn_80189C30()
{
    return evtGetValue(NULL, GSW(0)) >= lbl_803EA208[3][0];
}

bool fn_80189C78()
{
    return evtGetValue(NULL, GSW(0)) >= lbl_803EA208[4][0];
}

bool fn_80189CC0()
{
    return evtGetValue(NULL, GSW(0)) >= lbl_803EA208[5][0];
}

bool fn_80189D08()
{
    return evtGetValue(NULL, GSW(0)) >= lbl_803EA208[6][0];
}

bool fn_80189D50()
{
    return evtGetValue(NULL, GSW(0)) >= lbl_803EA208[7][0];
}

// NOT_DECOMPILED fn_80189D98
// NOT_DECOMPILED fn_8018B478
// NOT_DECOMPILED pluswinChapterLevelDisp
// NOT_DECOMPILED pluswinChapterLevelPreviewDisp
// NOT_DECOMPILED pluswinChapterButtonDisp
// NOT_DECOMPILED pluswinChapterTitleDisp
// NOT_DECOMPILED fn_8018BAF0
// NOT_DECOMPILED fn_8018BB70
// NOT_DECOMPILED fn_8018BBF0
// NOT_DECOMPILED fn_8018BC70
// NOT_DECOMPILED fn_8018BCF0
// NOT_DECOMPILED fn_8018C22C

void fn_8018C4C0(PausewinEntry * entry)
{
    (void) entry;
    animPoseRelease(pluswinWp->animPoseId);
    smartFree(pluswinWp->unknown_0x178);
    pluswinWp->animPoseId = -1;
    pluswinWp->unknown_0x178 = NULL;
}

// NOT_DECOMPILED fn_8018C50C
// NOT_DECOMPILED fn_8018D150

void fn_8018DCC8(s32 stage)
{
    AnimWork * anim = animGetPtr();
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(false);
    GXSetAlphaCompare(GX_GEQUAL, 127, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(false, GX_LEQUAL, true);
    anim->unknown_0xe0 = stage;
}

// NOT_DECOMPILED fn_8018DD48
// NOT_DECOMPILED fn_8018E2AC
// NOT_DECOMPILED fn_8018E2B0
// NOT_DECOMPILED fn_8018E4FC
// NOT_DECOMPILED fn_8018ED7C
// NOT_DECOMPILED fn_8018F4AC
// NOT_DECOMPILED fn_8018F740
// NOT_DECOMPILED fn_801901B4
// NOT_DECOMPILED fn_80190424
// NOT_DECOMPILED fn_8019064C
// NOT_DECOMPILED fn_801907CC
// NOT_DECOMPILED fn_80190DBC
// NOT_DECOMPILED fn_80191050
// NOT_DECOMPILED fn_80191D94
// NOT_DECOMPILED fn_80192074

void fn_80192758(PausewinEntry * entry)
{
    (void) entry;
    if (pluswinWp->unknown_0x180 != NULL)
        fileFree(pluswinWp->unknown_0x180);
    pluswinWp->unknown_0x180 = NULL;
}

// NOT_DECOMPILED fn_80192794
// NOT_DECOMPILED fn_801929B4
// NOT_DECOMPILED fn_80192B5C
// NOT_DECOMPILED fn_80192B70

void fn_80192B84(u32 x, u32 y, u32 width, u32 height)
{
    camGetCurPtr();
    if (!(camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9))
        GXSetScissor(x, y, width, height);
    else if (x == 0 && width == 608)
        GXSetScissor(x, y, width, height);
    else
    {
        f32 left = x - 304.0f;
        f32 right = left + width;
        f32 scale = gp->framebufferWidth /
                    (gp->framebufferHeight * camGetPtr(CAM_ID_2D)->aspect);
        left *= scale;
        right *= scale;
        left = 304.0f + left;
        right = 304.0f + right;
        GXSetScissor((u16) left, y, (u16) (right - left), height);
    }
}

// NOT_DECOMPILED fn_80192D00
// NOT_DECOMPILED minuswinOpen
// NOT_DECOMPILED fn_8019301C
// NOT_DECOMPILED fn_80193F84

void fn_801942C8(f32 gameSpeed)
{
    wp->gameSpeedBackup = gameSpeed;
}

}
