#include <common.h>
#include <msl/math.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <spm/animdrv.h>
#include <spm/icondrv.h>
#include <evt_cmd.h>
#include <wii/gx.h>
#include <wii/tpl.h>
#include <spm/acdrv.h>
#include <spm/fadedrv.h>
#include <spm/fontmgr.h>
#include <spm/gxsub.h>
#include <spm/hitdrv.h>
#include <spm/item_data.h>
#include <spm/item_event_data.h>
#include <spm/mario_motion.h>
#include <spm/seqdrv.h>
#include <spm/camdrv.h>
#include <spm/charpixlitemwin.h>
#include <spm/dispdrv.h>
#include <spm/hud.h>
#include <spm/levelupwindow.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/memory.h>
#include <spm/msgdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <wii/os/OSTime.h>
#include <wii/wpad.h>
#include <spm/pausewin.h>

extern "C" {

extern s32 lbl_803EA208[8][4];
extern s32 lbl_803EA288[8][4];
void fn_80186C40(PausewinEntry * entry, u32 id, f32 x, f32 y);
void fn_801874B4(PausewinEntry * entry);
s32 fn_80188DF4(EvtEntry * script, bool isFirstCall);
bool fn_80189B5C();
void fn_8018C22C();
void fn_8018F4AC();
void fn_80190DBC();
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
void fn_801942C8(f32 gameSpeed);

typedef struct
{
/* 0x00 */ Vec2 pos;
/* 0x08 */ f32 width;
/* 0x0C */ f32 height;
/* 0x10 */ s32 priority;
/* 0x14 */ BOOL boxOnly;
/* 0x18 */ s32 textureId;
/* 0x1C */ PausewinFunc * initFunc;
/* 0x20 */ PausewinFunc * mainFunc;
/* 0x24 */ PausewinFunc * dispFunc;
/* 0x28 */ PausewinFunc * lateDispFunc;
/* 0x2C */ PausewinFunc * deleteFunc;
} PluswinEntryDef;
SIZE_ASSERT(PluswinEntryDef, 0x30)

extern PluswinEntryDef lbl_803E9D40[11];
extern const GXColor lbl_80333BF0[9][2];

static char numberText[256];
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

extern const char * lbl_803E9CF8[4][2];
extern const char * lbl_803E9D18[10];
s32 fn_80146418();
s32 fn_80061C60();
s32 fn_8016D7E4();
s32 fn_80195034(bool immediate);
void fn_801951D4(s32 * index, s32 * itemId);
void fn_80146958(s32 charMode);
s32 fn_80193F84();
const char * fn_80184F64(s32 value, s32 length);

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

static inline void sortPauseWindows()
{
    s32 count = 0;
    PausewinEntry * entry = wp->entries;
    for (s32 i = 0; i < wp->num; i++, entry++)
    {
        if (entry->flags & WINDOW_ACTIVE)
            wp->entryIdQueue[count++] = i;
    }
    for (s32 i = 0; i < count - 1; i++)
    {
        for (s32 j = i + 1; j < count; j++)
        {
            s32 a = wp->entryIdQueue[i];
            s32 b = wp->entryIdQueue[j];
            if (wp->entries[a].priority > wp->entries[b].priority)
            {
                wp->entryIdQueue[i] = b;
                wp->entryIdQueue[j] = a;
            }
        }
    }
    for (; count < wp->num; count++)
        wp->entryIdQueue[count] = -1;
}

s32 pausewinEntry(f32 x, f32 y, f32 width, f32 height, BOOL boxOnly, s32 textureId,
                  s32 priority, PausewinFunc * initFunc, PausewinFunc * mainFunc,
                  PausewinFunc * dispFunc, PausewinFunc * lateDispFunc, PausewinFunc * deleteFunc)
{
    GXTexObj tex = {};
    s32 i;
    PausewinEntry * entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if (!(entry->flags & WINDOW_ACTIVE))
            break;
    }
    SPM_ASSERT_(714, i < wp->num, "多すぎ")

    if (!boxOnly)
    {
        const char * languages[] = {"jp", "us", "uk", "ge", "fr", "sp", "it", "du"};
        if (textureId < 55)
        {
            if (wp->pauseTpl == NULL)
                wp->pauseTpl = fileAllocf(FILETYPE_TPL, "%s/win/%s/pause.tpl",
                                          getSpmarioDVDRoot(), languages[gp->language]);
            wp->entriesUsingPauseTpl++;
        }
        else if (textureId < 88)
        {
            if (wp->pause2Tpl == NULL)
                wp->pause2Tpl = fileAllocf(FILETYPE_TPL, "%s/win/pause2.tpl", getSpmarioDVDRoot());
            wp->entriesUsingPause2Tpl++;
        }
    }

    memset(entry, 0, sizeof(PausewinEntry));
    entry->flags = WINDOW_ACTIVE;
    entry->state = 0;
    entry->stateProgress = 0;
    entry->id = (u16) i;
    entry->pos.x = x;
    entry->pos.y = y;
    entry->width = width;
    entry->height = height;
    entry->originalPos.x = entry->pos.x;
    entry->originalPos.y = entry->pos.y;
    entry->scale = 0.0f;
    entry->colour = (GXColor) {255, 255, 255, 255};
    entry->alpha = 0;
    entry->textureId = textureId;
    entry->priority = priority;
    entry->boxOnly = boxOnly;
    if (!boxOnly)
    {
        if (textureId < 55)
        {
            if (wp->pauseTpl != NULL)
                TPLGetGXTexObjFromPalette((TPLHeader *) wp->pauseTpl->sp->data, &tex,
                                          (u32) textureId);
        }
        else if (textureId < 88)
        {
            if (wp->pause2Tpl != NULL)
                TPLGetGXTexObjFromPalette((TPLHeader *) wp->pause2Tpl->sp->data, &tex,
                                          (u32) (textureId - 55));
        }
        entry->width = GXGetTexObjWidth(&tex);
        entry->height = GXGetTexObjHeight(&tex);
    }
    entry->initFunc = initFunc;
    entry->mainFunc = mainFunc;
    entry->dispFunc = dispFunc;
    entry->lateDispFunc = lateDispFunc;
    entry->deleteFunc = deleteFunc;
    if (initFunc != NULL)
        initFunc(entry);
    sortPauseWindows();
    return i;
}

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

void fn_801D0C2C();
void fn_801516F8();
void fn_8023A9F4(s32 player, s32 volume, s32 msec);
void fn_80239084(s32 volume, s32 msec);

static inline bool isPauseMotionRestricted()
{
    // US0 tests the inclusive range with a wrapped 16-bit offset.
    u16 motionId = marioGetPtr()->motionId;
    return (u16) (motionId + (u16) -MOT_31) <= MOT_33 - MOT_31;
}

void pausewinPauseGame()
{
    MarioWork * mp = marioGetPtr();
    spmarioSystemLevel(2);
    marioKeyOff();
    marioCtrlOff();
    camGetPtr(mp->camId)->flag |= 0x800;
    acPauseAll();
    msgWindow_ForceCloseAll();
    fn_801D0C2C();

    if (mp->hitObjRide != NULL && !(mp->miscFlags & MARIO_MISC_FLAG_WATER) &&
        !(mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM))
    {
        if (!isPauseMotionRestricted())
        {
            if (mp->caught.npc != NULL)
                marioChgPose("N_4");
            else
                marioChgPose("S_1");
        }
    }

    for (s32 i = 0; i < 4; i++)
        wpadRumbleOff(i);
    camGetPtr(CAM_ID_2D)->flag |= 0x4000;
    hudUnhideAlt();
    func_80199c9c();
    fn_8023A9F4(0, 50, 250);
    fn_8023A9F4(1, 50, 250);
    fn_8023A9F4(2, 50, 250);
    fn_80239084(50, 250);
    spsndSetFlag(0x80);
    fn_801516F8();
}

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

static bool quickMenuPressed()
{
    static s32 button1Frames;
    static s32 button2Frames;
    if (wpadGetButtonsPressed(0) & WPAD_BTN_1)
        button1Frames = 3;
    if (wpadGetButtonsPressed(0) & WPAD_BTN_2)
        button2Frames = 2;
    if (button1Frames && button2Frames)
    {
        button1Frames = button2Frames = 0;
        return true;
    }
    if (button1Frames)
        button1Frames--;
    if (button2Frames)
        button2Frames--;
    return false;
}

void pausewinUpdate()
{
    if (gp->flags & 8)
        return;
    if (seqGetSeq() != SEQ_GAME)
        return;

    switch (wp->curMenuId)
    {
        case 0:
            if (!fadeIsFinish() || marioKeyOffChk() || marioCtrlOffChk() || !fn_80146418() ||
                fn_80061C60() || !charPixlItemWinIsClosed())
                break;
            wp->currentPixl = pouchGetCurPixl();
            if (wpadGetButtonsPressed(0) & WPAD_BTN_MINUS)
            {
                if (fn_8016D7E4())
                    break;
                if (strcmp(gp->mapName, "he3_08") == 0 && evtGetValue(NULL, GSW(0)) < 35)
                {
                    const char * name = hitGetName(marioGetPtr()->hitObjRide);
                    if (strcmp(name, "A2D_dai") == 0 || strcmp(name, "A3D_dai") == 0)
                        break;
                }
                pausewinPauseGame();
                minuswinOpen();
                wp->curMenuId = 60;
            }
            // WPAD_BTN_PLUS is bit 4.
            else if (((wpadGetButtonsPressed(0) >> 4) & 1) != 0)
            {
                pausewinPauseGame();
                pluswinOpen(PLUSWIN_BTN_CHARS, false);
                wp->curMenuId = 50;
                wp->charPixlItemWinOpen = false;
            }
            else if (quickMenuPressed() && pouchCountChars() && fn_801467C0() &&
                     !isPauseMotionRestricted())
            {
                pausewinPauseGame();
                charPixlItemWinOpen(0, false);
                wp->curMenuId = 10;
                wp->charPixlItemWinOpen = true;
            }
            break;

        case 10:
            switch (charPixlItemWinGetNextWindow())
            {
                case -1:
                    if (wp->charPixlItemWinOpen)
                    {
                        fn_80195034(false);
                        pausewinUnpauseGame();
                        wp->curMenuId = 0;
                    }
                    else
                    {
                        pluswinOpen(fn_80195034(true), true);
                        wp->curMenuId = 50;
                    }
                    break;
                case -2:
                    pluswinOpen(fn_80195034(true), true);
                    wp->curMenuId = 50;
                    wp->charPixlItemWinOpen = false;
                    break;
                case 1:
                    fn_801951D4(&wp->selectedIndex, &wp->useItemId);
                    fn_80195034(false);
                    wp->curMenuId = 20;
                    break;
                case 2:
                    fn_801951D4(&wp->selectedIndex, &wp->useItemId);
                    fn_80195034(false);
                    wp->curMenuId = 30;
                    break;
                case 3:
                    fn_801951D4(&wp->selectedIndex, &wp->useItemId);
                    fn_80195034(false);
                    wp->curMenuId = 40;
                    break;
            }
            break;

        case 20:
        {
            s32 character = wp->useItemId - ITEM_ID_CHAR_MARIO;
            if (lbl_803E9CF8[character][0] != NULL)
                animGroupBaseAsync(lbl_803E9CF8[character][0], 2, NULL);
            if (lbl_803E9CF8[character][1] != NULL)
                animGroupBaseAsync(lbl_803E9CF8[character][1], 2, NULL);
            fn_80146958(wp->useItemId - ITEM_ID_CHAR_MARIO);
            pausewinUnpauseGame();
            wp->curMenuId = 0;
            break;
        }

        case 30:
            if (wp->currentPixl != pouchGetCurPixl())
            {
                if (!animGroupBaseAsync(itemDataTable[pouchGetCurPixl()].animPoseName, 2, NULL))
                    break;
                marioChangePixl(wp->currentPixl, pouchGetCurPixl());
            }
            pausewinUnpauseGame();
            wp->curMenuId = 0;
            break;

        case 40:
            if (wp->useItemId == 0)
            {
                pausewinUnpauseGame();
                wp->curMenuId = 0;
                break;
            }
            spmarioSystemLevel(1);
            if (wp->useItemId >= ITEM_ID_USE_HONOO_SAKURETU && wp->useItemId < ITEM_ID_CHAR_MARIO)
                pouchRemoveItem(wp->useItemId);
            wp->gameSpeedBackup = gp->gameSpeed;
            gp->gameSpeed = 1.0f;
            wp->itemUseEvt = evtEntryType(getItemUseEvt(wp->useItemId), 0, 0, 0);
            wp->itemUseEvt->lw[5] = wp->useItemId;
            wp->itemUseEvtId = wp->itemUseEvt->id;
            wp->curMenuId++;
            break;

        case 41:
            if (!evtCheckID(wp->itemUseEvtId))
            {
                if (gp->gameSpeed == 1.0f && wp->gameSpeedBackup != 1.0f)
                    gp->gameSpeed = wp->gameSpeedBackup;
                pausewinUnpauseGame();
                wp->curMenuId = 0;
            }
            break;

        case 50:
            switch (pluswinMain())
            {
                case -1:
                    pluswinClose(0);
                    pausewinUnpauseGame();
                    wp->curMenuId = 0;
                    break;
                case -2:
                    pluswinCloseFromSubmenu(wp->subMenuOpenButtonIdx);
                    wp->curMenuId = 40;
                    break;
                case -3:
                    pluswinCloseFromSubmenu(wp->subMenuOpenButtonIdx);
                    pausewinUnpauseGame();
                    wp->curMenuId = 0;
                    break;
                case 1:
                    pluswinClose(1);
                    wp->curMenuId = 10;
                    break;
            }
            break;

        case 60:
            if (!fn_80193F84())
            {
                hudUnhide();
                pausewinUnpauseGame();
                wp->curMenuId = 0;
            }
            break;
    }
}

// Callers supply menu values and short display widths.
const char * fn_80184F64(s32 value, s32 length)
{
    char buffer[256];
    s32 i;

    if (value < 0)
    {
        strcpy(numberText, "－");
        value = -value;
    }
    else
        strcpy(numberText, "");

    sprintf(buffer, "%d", value);
    if (length < 0)
    {
        for (i = 0; i < strlen(buffer); i++)
            strcat(numberText, lbl_803E9D18[buffer[i] - '0']);
    }
    else
    {
        for (i = 0; i < length; i++)
        {
            if (i < length - strlen(buffer))
                strcat(numberText, "０");
            else
                strcat(numberText, lbl_803E9D18[buffer[i - (length - strlen(buffer))] - '0']);
        }
    }

    // Other languages use normal digits. The minus sign is lost here, as in the original.
    if (gp->language != 0)
    {
        if (length < 0)
            sprintf(numberText, "%d", value);
        else
        {
            sprintf(buffer, "%%0%dd", length);
            sprintf(numberText, buffer, value);
        }
    }
    return numberText;
}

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


void pluswinOpen(s32 selectedButton, bool fromSubmenu)
{
    s32 i;
    s32 shown = 0;
    MarioWork * mp = marioGetPtr();
    memset(pluswinWp, 0, sizeof(PluswinWork));

    for (i = 0; i < sizeof(lbl_803E9D40) / sizeof(*lbl_803E9D40); i++)
    {
        PluswinEntryDef * def = &lbl_803E9D40[i];
        f32 y = def->pos.y;
        // The first three buttons slide into place when a submenu closes.
        if (fromSubmenu && i < PLUSWIN_BTN_KEY_ITEMS)
            y -= 30.0f;

        // Leave out buttons for menus that would be empty.
        if (i == PLUSWIN_BTN_PIXLS && pouchCountPixls() == 0)
        {
            pluswinWp->entryIds[i] = -1;
            continue;
        }
        if (i == PLUSWIN_BTN_CARDS && pouchCountCardsKnown() == 0)
        {
            pluswinWp->entryIds[i] = -1;
            continue;
        }
        if (i == PLUSWIN_BTN_RECIPES && pouchCountRecipesKnown() == 0)
        {
            pluswinWp->entryIds[i] = -1;
            continue;
        }
        if (i == PLUSWIN_BTN_MAPS && pouchCountMapsOwned() == 0)
        {
            pluswinWp->entryIds[i] = -1;
            continue;
        }

        if (i >= PLUSWIN_BTN_KEY_ITEMS && i <= PLUSWIN_BTN_MAPS)
            y = 135.0f - 50.0f * shown++;
        pluswinWp->entryIds[i] = pausewinEntry(def->pos.x, y, def->width, def->height, def->boxOnly,
                                               def->textureId, def->priority, def->initFunc,
                                               def->mainFunc, def->dispFunc, def->lateDispFunc,
                                               def->deleteFunc);
        pausewinAppear(pluswinWp->entryIds[i]);
    }

    if (!pouchCountChars() || !fn_801467C0())
        pausewinGetEntry(pluswinWp->entryIds[PLUSWIN_BTN_CHARS])->flags |= 4;
    if (pluswinWp->entryIds[PLUSWIN_BTN_PIXLS] != -1 && !fn_801466F4())
        pausewinGetEntry(pluswinWp->entryIds[PLUSWIN_BTN_PIXLS])->flags |= 4;
    if (!marioChkInScreen(mp->framebufferPos.x, mp->framebufferPos.y))
        pausewinGetEntry(pluswinWp->entryIds[PLUSWIN_BTN_ITEMS])->flags |= 4;
    if (isPauseMotionRestricted())
    {
        pausewinGetEntry(pluswinWp->entryIds[PLUSWIN_BTN_CHARS])->flags |= 4;
        if (pluswinWp->entryIds[PLUSWIN_BTN_PIXLS] != -1)
            pausewinGetEntry(pluswinWp->entryIds[PLUSWIN_BTN_PIXLS])->flags |= 4;
        pausewinGetEntry(pluswinWp->entryIds[PLUSWIN_BTN_ITEMS])->flags |= 4;
    }

    if (fromSubmenu)
    {
        for (i = 0; i < PLUSWIN_BTN_KEY_ITEMS; i++)
        {
            pausewinGoNeutral(pluswinWp->entryIds[i]);
            pausewinMoveTo(pluswinWp->entryIds[i], lbl_803E9D40[i].pos.x, lbl_803E9D40[i].pos.y);
        }
    }

    pluswinWp->state = PLUSWIN_STATE_MAIN_MENU;
    pluswinWp->selectedButton = selectedButton;
    pluswinWp->cursorMoveDest.x = pluswinWp->cursorPos.x =
        lbl_803E9D40[pluswinWp->selectedButton].pos.x;
    pluswinWp->cursorMoveDest.y = pluswinWp->cursorPos.y =
        lbl_803E9D40[pluswinWp->selectedButton].pos.y;
    pausewinGetEntry(pluswinWp->entryIds[pluswinWp->selectedButton])->flags |= PAUSE_FLAG_HIGHLIGHT;
    pausewinGetEntry(pluswinWp->entryIds[pluswinWp->selectedButton])->flags |= PAUSE_FLAG_OSCILLATE;
    hudHide();

    pluswinWp->prevSelectedButton = pluswinWp->selectedButton;
    pluswinWp->unknown_0x190 = 0;
    pluswinWp->submenuFlags = 0;
    pluswinWp->unknown_0x18c = __memAlloc(HEAP_MAP, 1024);
    pluswinWp->unknown_0x194 = lbl_80333BF0[pluswinWp->selectedButton][0];
    pluswinWp->unknown_0x198 = lbl_80333BF0[pluswinWp->selectedButton][0];

    if (!fromSubmenu)
    {
        fn_8023A9F4(0, 50, 250);
        fn_8023A9F4(1, 50, 250);
        fn_80239084(50, 250);
        spsndSFXOn("SFX_SYS_MENU_OPEN1");
        spsndSetFlag(0x80);
    }

    char name[64];
    sprintf(name, "menu_help_%03d", pluswinWp->selectedButton);
    pausewinSetMessage(pausewinGetEntry(pluswinWp->entryIds[PLUSWIN_BTN_HELP]), 0, name);
    pluswinWp->openingTime = gp->time;
}

void pluswinClose(s32 mode)
{
    if (mode == 0)
    {
        for (s32 i = 0; i < sizeof(pluswinWp->entryIds) / sizeof(pluswinWp->entryIds[0]); i++)
            pausewinDelete(pluswinWp->entryIds[i]);
    }
    else
    {
        _pausewinDelete(pluswinWp->entryIds[PLUSWIN_BTN_CHARS]);
        _pausewinDelete(pluswinWp->entryIds[PLUSWIN_BTN_PIXLS]);
        _pausewinDelete(pluswinWp->entryIds[PLUSWIN_BTN_ITEMS]);
        for (s32 i = PLUSWIN_BTN_KEY_ITEMS;
             i < sizeof(pluswinWp->entryIds) / sizeof(pluswinWp->entryIds[0]); i++)
            pausewinDelete(pluswinWp->entryIds[i]);
    }

    hudUnhide();
    if (mode == 0)
    {
        fn_8023AAE8(0, 250);
        fn_8023AAE8(1, 250);
        fn_80239180(250);
        spsndSFXOn("SFX_SYS_MENU_CLOSE1");
        spsndClearFlag(0x80);
    }
    __memFree(HEAP_MAP, pluswinWp->unknown_0x18c);
}

// Removes the main menu at once, except the background, the help box and one button.
void pluswinCloseFromSubmenu(s32 keep)
{
    for (s32 i = 0; i < sizeof(pluswinWp->entryIds) / sizeof(pluswinWp->entryIds[0]); i++)
    {
        if (i != keep && i != PLUSWIN_BTN_BG && i != PLUSWIN_BTN_HELP)
            _pausewinDelete(pluswinWp->entryIds[i]);
    }
    hudUnhide();
    fn_8023AAE8(0, 250);
    fn_8023AAE8(1, 250);
    fn_80239180(250);
    spsndSFXOn("SFX_SYS_MENU_CLOSE1");
    spsndClearFlag(0x80);
    __memFree(HEAP_MAP, pluswinWp->unknown_0x18c);
}
typedef struct
{
/* 0x0 */ u8 next[4]; // next button to the left, right, up and down
/* 0x4 */ bool (*available)();
} PluswinButtonDef;
SIZE_ASSERT(PluswinButtonDef, 0x8)

extern PluswinButtonDef lbl_803E9F50[8];

void fn_80187A20();
void fn_8018BCF0();
void fn_8018ED7C();
void fn_801907CC();

// Selects the next available button in a direction.
static inline void moveSelection(s32 direction)
{
    do
    {
        pluswinWp->selectedButton = lbl_803E9F50[pluswinWp->selectedButton].next[direction];
    } while (!lbl_803E9F50[pluswinWp->selectedButton].available());
}

static inline bool pluswinCheckCancel()
{
    if (wpadGetButtonsPressed(0) & fn_8018343C())
        return true;
    return pausewinCheckPressBack();
}

// Updates the plus menu. Returns 1 when the character, Pixl and item menu opens, -1 on cancel,
// -2 when a key item is used, -3 when a submenu closes the whole menu, and 0 otherwise.
s32 pluswinMain()
{
    switch (pluswinWp->state)
    {
        case PLUSWIN_STATE_MAIN_MENU:
        {
            s32 previous = pluswinWp->selectedButton;
            if (pausewinCheckPressOk() && charPixlItemWinIsClosed())
            {
                if (pausewinGetEntry(pluswinWp->entryIds[previous])->flags & 4)
                    break;
                switch (previous)
                {
                    case PLUSWIN_BTN_CHARS:
                        charPixlItemWinOpen(0, true);
                        return 1;
                    case PLUSWIN_BTN_PIXLS:
                        charPixlItemWinOpen(1, true);
                        return 1;
                    case PLUSWIN_BTN_ITEMS:
                        charPixlItemWinOpen(2, true);
                        return 1;
                    case PLUSWIN_BTN_KEY_ITEMS:
                        spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                        fn_80187A20();
                        pluswinWp->state = PLUSWIN_STATE_KEY_ITEMS;
                        break;
                    case PLUSWIN_BTN_CHAPTERS:
                        spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                        pluswinChapterWinOpen();
                        pluswinWp->state = PLUSWIN_STATE_CHAPTERS;
                        break;
                    case PLUSWIN_BTN_CARDS:
                        spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                        fn_8018BCF0();
                        pluswinWp->state = PLUSWIN_STATE_CARDS;
                        break;
                    case PLUSWIN_BTN_RECIPES:
                        spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                        fn_8018ED7C();
                        pluswinWp->state = PLUSWIN_STATE_RECIPES;
                        break;
                    case PLUSWIN_BTN_MAPS:
                        spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                        fn_801907CC();
                        pluswinWp->state = PLUSWIN_STATE_MAPS;
                        break;
                }
            }
            else if (pluswinCheckCancel())
            {
                if (OSTicksToMilliseconds(gp->time - pluswinWp->openingTime) > 500)
                {
                    spsndSFXOn("SFX_SYS_MENU_CANCEL1");
                    return -1;
                }
            }
            else if (pausewinCheckMoveLeft())
                moveSelection(0);
            else if (pausewinCheckMoveRight())
                moveSelection(1);
            else if (pausewinCheckMoveUp())
                moveSelection(2);
            else if (pausewinCheckMoveDown())
                moveSelection(3);

            if (previous != pluswinWp->selectedButton)
            {
                spsndSFXOn("SFX_SYS_MENU_CURSOR_MOVE1");
                if (pluswinWp->state == PLUSWIN_STATE_MAIN_MENU)
                {
                    char name[64];
                    sprintf(name, "menu_help_%03d", pluswinWp->selectedButton);
                    pausewinSetMessage(pausewinGetEntry(pluswinWp->entryIds[PLUSWIN_BTN_HELP]), 0,
                                       name);
                }
                pausewinGetEntry(pluswinWp->entryIds[previous])->flags &= ~PAUSE_FLAG_HIGHLIGHT;
                pausewinGetEntry(pluswinWp->entryIds[previous])->flags &= ~PAUSE_FLAG_OSCILLATE;
                pausewinGetEntry(pluswinWp->entryIds[pluswinWp->selectedButton])->flags |=
                    PAUSE_FLAG_HIGHLIGHT;
                pausewinGetEntry(pluswinWp->entryIds[pluswinWp->selectedButton])->flags |=
                    PAUSE_FLAG_OSCILLATE;
                pluswinWp->prevSelectedButton = previous;
                pluswinWp->unknown_0x190 = 0;
                pluswinWp->unknown_0x194 = pluswinWp->unknown_0x19c;
                pluswinWp->unknown_0x198 = pluswinWp->unknown_0x1a0;
            }

            if (pluswinWp->state == PLUSWIN_STATE_MAIN_MENU)
            {
                if (pluswinWp->selectedButton < PLUSWIN_BTN_KEY_ITEMS)
                {
                    pluswinWp->cursorMoveDest.x =
                        lbl_803E9D40[pluswinWp->selectedButton].pos.x - 25.0f;
                    pluswinWp->cursorMoveDest.y =
                        lbl_803E9D40[pluswinWp->selectedButton].pos.y - 30.0f;
                }
                else
                {
                    pluswinWp->cursorMoveDest.x =
                        pausewinGetEntry(pluswinWp->entryIds[pluswinWp->selectedButton])
                            ->originalPos.x - 25.0f;
                    pluswinWp->cursorMoveDest.y =
                        pausewinGetEntry(pluswinWp->entryIds[pluswinWp->selectedButton])
                            ->originalPos.y - 30.0f;
                }
            }
            break;
        }

        case PLUSWIN_STATE_KEY_ITEMS:
            if (!(pausewinGetEntry(pluswinWp->submenuEntryIds[0])->flags & WINDOW_ACTIVE))
            {
                if (pluswinWp->selectedItemId != 0)
                {
                    wp->subMenuOpenButtonIdx = PLUSWIN_BTN_KEY_ITEMS;
                    wp->useItemId = pluswinWp->selectedItemId;
                    return -2;
                }
                if (pluswinWp->submenuIsFullClose)
                {
                    wp->subMenuOpenButtonIdx = PLUSWIN_BTN_KEY_ITEMS;
                    return -3;
                }
                pluswinWp->state = PLUSWIN_STATE_MAIN_MENU;
            }
            break;

        case PLUSWIN_STATE_CHAPTERS:
            // The other submenus wait for their first window, this one for its tenth.
            if (!(pausewinGetEntry(pluswinWp->submenuEntryIds[9])->flags & WINDOW_ACTIVE))
            {
                if (pluswinWp->submenuIsFullClose)
                {
                    wp->subMenuOpenButtonIdx = PLUSWIN_BTN_CHAPTERS;
                    return -3;
                }
                pluswinWp->state = PLUSWIN_STATE_MAIN_MENU;
            }
            break;

        case PLUSWIN_STATE_CARDS:
            if (!(pausewinGetEntry(pluswinWp->submenuEntryIds[0])->flags & WINDOW_ACTIVE))
            {
                if (pluswinWp->submenuIsFullClose)
                {
                    wp->subMenuOpenButtonIdx = PLUSWIN_BTN_CARDS;
                    return -3;
                }
                pluswinWp->state = PLUSWIN_STATE_MAIN_MENU;
            }
            break;

        case PLUSWIN_STATE_RECIPES:
            if (!(pausewinGetEntry(pluswinWp->submenuEntryIds[0])->flags & WINDOW_ACTIVE))
            {
                if (pluswinWp->submenuIsFullClose)
                {
                    wp->subMenuOpenButtonIdx = PLUSWIN_BTN_RECIPES;
                    return -3;
                }
                pluswinWp->state = PLUSWIN_STATE_MAIN_MENU;
            }
            break;

        case PLUSWIN_STATE_MAPS:
            if (!(pausewinGetEntry(pluswinWp->submenuEntryIds[0])->flags & WINDOW_ACTIVE))
            {
                if (pluswinWp->submenuIsFullClose)
                {
                    wp->subMenuOpenButtonIdx = PLUSWIN_BTN_MAPS;
                    return -3;
                }
                pluswinWp->state = PLUSWIN_STATE_MAIN_MENU;
            }
            break;
    }

    pluswinWp->cursorPos.x += (pluswinWp->cursorMoveDest.x - pluswinWp->cursorPos.x) / 4.0f;
    pluswinWp->cursorPos.y += (pluswinWp->cursorMoveDest.y - pluswinWp->cursorPos.y) / 4.0f;
    dispEntry(CAM_ID_2D, 4, 599.0f, pluswinCursorDisp, NULL);
    return 0;
}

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
    entry->msgLineCount = 0;
    entry->msg = NULL;
    entry->msgScrollY = 0.0f;
}

// NOT_DECOMPILED pausewinMsgBoxMain
void pausewinMsgBoxDisp(PausewinEntry * entry)
{
    if (entry->msg == NULL)
        return;

    Mtx34 mtx, scale;
    u32 x, y, width, height;
    GXGetScissor(&x, &y, &width, &height);
    // The scissor conversion truncates to an unsigned word before narrowing to 16 bits.
    fn_80192B84((u16) (u32) (304.0f + entry->pos.x),
                (u16) (u32) (10.0f + (240.0f - entry->pos.y)),
                (u16) (u32) entry->width, (u16) (u32) (entry->height - 20.0f));

    f32 messageWidth = FontGetMessageWidth(entry->msg);
    f32 limit = entry->width - 40.0f - 5.0f;
    if (messageWidth > limit)
        PSMTXScale(scale, limit / messageWidth, 1.0f, 1.0f);
    else
        PSMTXScale(scale, 1.0f, 1.0f, 1.0f);

    f32 distance = entry->curMsgLine * 28 - entry->msgScrollY;
    f32 step;
    if (distance > 0.0f)
        step = distance / 4.0f;
    else
        step = 2.0f * (distance / 4.0f) / 3.0f;
    entry->msgScrollY += step;
    PSMTXTrans(mtx, 20.0f + entry->pos.x, entry->pos.y - 14.0f + entry->msgScrollY, 0.0f);
    PSMTXConcat(mtx, scale, mtx);
    FontDrawStart_alpha((u8) entry->alpha);
    FontDrawMessageMtx(mtx, entry->msg);
    fn_80192B84((u16) x, (u16) y, (u16) width, (u16) height);

    if (entry->msgLineCount > 2)
    {
        GXColor colour = {255, 255, 255, 255};
        colour.a = (u8) entry->alpha;
        PSMTXTrans(mtx, entry->pos.x + entry->width - 20.0f,
                   18.0f + (entry->pos.y - entry->height), 0.0f);
        PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
        PSMTXConcat(mtx, scale, mtx);
        iconDispGxCol(mtx, 0x4010, ICON_BTN_A_PRESSING, colour);
    }
}
// NOT_DECOMPILED fn_80187818
// NOT_DECOMPILED pausewinSetMessage
// NOT_DECOMPILED pausewinSetMessageCard
void fn_801888F8(PausewinEntry * entry);

// Opens the key item window and moves the key item button to the top of the menu.
void fn_80187A20()
{
    PausewinEntry * bg = pausewinGetEntry(pluswinWp->entryIds[PLUSWIN_BTN_BG]);
    pluswinWp->submenuEntryIds[0] = (s8) pausewinEntry(
        5.0f + (bg->pos.x + bg->width / 2.0f - 136.0f), bg->pos.y - 32.0f, 0.0f, 0.0f, false, 53,
        100, NULL, pluswinKeyItemMain, fn_801888F8, NULL, NULL);
    pausewinAppear(pluswinWp->submenuEntryIds[0]);
    pausewinGetEntry(pluswinWp->submenuEntryIds[0])->flags |= PAUSE_FLAG_HIGHLIGHT;

    for (s32 i = 0; i < PLUSWIN_BTN_BG; i++)
    {
        if (i != PLUSWIN_BTN_KEY_ITEMS)
            pausewinDisappear(pluswinWp->entryIds[i]);
    }
    pausewinDisappear(pluswinWp->entryIds[PLUSWIN_BTN_STATS]);

    pausewinMoveTo(pluswinWp->entryIds[PLUSWIN_BTN_KEY_ITEMS], 10.0f + bg->pos.x,
                   bg->pos.y - 10.0f);
    pausewinGetEntry(pluswinWp->entryIds[PLUSWIN_BTN_KEY_ITEMS])->flags &= ~PAUSE_FLAG_OSCILLATE;

    pluswinWp->submenuSelectedButton = 0;
    pluswinWp->unknown_0x16c = 0.0f;
    pluswinWp->unknown_0x170 = 0.0f;
    if (pouchCountKeyItems() > 0)
    {
        PausewinEntry * window = pausewinGetEntry(pluswinWp->submenuEntryIds[0]);
        pluswinWp->cursorMoveDest.x = window->pos.x;
        pluswinWp->cursorMoveDest.y = window->pos.y - 24.0f;
        pausewinSetMessage(pausewinGetEntry(pluswinWp->entryIds[PLUSWIN_BTN_HELP]),
                           pouchGetPtr()->keyItem[pluswinWp->submenuSelectedButton], NULL);
    }
    else
    {
        pluswinWp->cursorMoveDest.x = bg->pos.x;
        pluswinWp->cursorMoveDest.y = bg->pos.y - 24.0f;
    }

    pluswinWp->keyItemEvt = NULL;
    pluswinWp->selectedItemId = 0;
    pluswinWp->submenuFlags = 0;
    pluswinWp->submenuIsFullClose = false;
}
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
static inline void pausewinMoveBack(s32 id)
{
    if (id == -1)
        return;
    PausewinEntry * entry = pausewinGetEntry(id);
    if (!(entry->flags & WINDOW_ACTIVE))
        return;
    entry->moveStart.x = entry->pos.x;
    entry->moveStart.y = entry->pos.y;
    entry->moveDest.x = entry->originalPos.x;
    entry->moveDest.y = entry->originalPos.y;
    entry->state = WINDOW_MOVE;
    entry->stateProgress = 0;
}

// Closes the windows of a submenu and returns to the main menu with its button selected.
static inline void closeSubmenu(s32 windowCount, s32 selectedButton)
{
    s32 i;
    for (i = 0; i < windowCount; i++)
        pausewinDelete(pluswinWp->submenuEntryIds[i]);

    for (i = 0; i < PLUSWIN_BTN_BG; i++)
    {
        if (i != selectedButton)
            pausewinAppear(pluswinWp->entryIds[i]);
    }
    pausewinAppear(pluswinWp->entryIds[PLUSWIN_BTN_STATS]);

    pausewinMoveBack(pluswinWp->entryIds[selectedButton]);
    pausewinGetEntry(pluswinWp->entryIds[selectedButton])->flags |= PAUSE_FLAG_OSCILLATE;
    pluswinWp->cursorMoveDest.x =
        pausewinGetEntry(pluswinWp->entryIds[selectedButton])->originalPos.x - 25.0f;
    pluswinWp->cursorMoveDest.y =
        pausewinGetEntry(pluswinWp->entryIds[selectedButton])->originalPos.y - 30.0f;

    char name[64];
    sprintf(name, "menu_help_%03d", pluswinWp->selectedButton);
    pausewinSetMessage(pausewinGetEntry(pluswinWp->entryIds[PLUSWIN_BTN_HELP]), 0, name);
}

void pluswinCloseChapters()
{
    closeSubmenu(11, PLUSWIN_BTN_CHAPTERS);
}

void fn_8018C22C()
{
    closeSubmenu(2, PLUSWIN_BTN_CARDS);
}

void fn_8018F4AC()
{
    closeSubmenu(98, PLUSWIN_BTN_RECIPES);
}

void fn_80190DBC()
{
    closeSubmenu(50, PLUSWIN_BTN_MAPS);
}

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
// Draws the chapter's Pure Heart beside its button. The heart floats up and down above a shadow.
void pluswinChapterButtonDisp(PausewinEntry * entry)
{
    GXColor colour = {255, 255, 255, 0};
    colour.a = (u8) entry->alpha;
    s32 chapter = entry->userWork[0];
    f32 bob = 2.0f * sinf(gp->frameCounter / 10.0f);

    // The first four chapters are in the left column, the others in the right one.
    Mtx34 mtx, temp;
    if (chapter < 4)
        PSMTXTrans(mtx, entry->pos.x - 28.0f, entry->pos.y - 32.0f + bob, 0.0f);
    else
        PSMTXTrans(mtx, entry->pos.x + entry->width + 28.0f, entry->pos.y - 32.0f + bob, 0.0f);
    iconDispGxCol(mtx, 16, (u16) (ICON_PURE_HEART_RED + chapter), colour);

    // The shadow stays in place and becomes smaller while the heart rises.
    colour = (GXColor) {0, 0, 0, (u8) ((u8) entry->alpha / 2)};
    gxsubInit_Tpl((TPLHeader *) wp->pauseTpl->sp->data);
    PSMTXTrans(temp, 0.0f, -5.0f - bob, 0.0f);
    PSMTXConcat(mtx, temp, mtx);
    f32 size = 1.0f - 0.2f * (2.0f + bob) / 4.0f;
    PSMTXScale(temp, size, 0.2f * size, 1.0f);
    PSMTXConcat(mtx, temp, mtx);
    gxsubDrawTextureMtx(24, mtx, colour);
}
// NOT_DECOMPILED pluswinChapterTitleDisp
extern const char * lbl_803EA438[7];
extern const char * lbl_803EA454[11];
extern const char * lbl_803EA480[7];
extern const char * lbl_803EA49C[3];

bool fn_8018BAF0(s32 animPoseId, s32 groupIdx);
bool fn_8018BB70(s32 animPoseId, s32 groupIdx);
bool fn_8018BBF0(s32 animPoseId, s32 groupIdx);
bool fn_8018BC70(s32 animPoseId, s32 groupIdx);

// Checks whether the group is one of the named groups of the model.
static inline bool isNamedGroup(s32 animPoseId, s32 groupIdx, const char ** names, u32 count)
{
    for (u32 i = 0; i < count; i++, names++)
    {
        if (groupIdx == animPoseGetGroupIdx(animPoseId, *names))
            return true;
    }
    return false;
}

bool fn_8018BAF0(s32 animPoseId, s32 groupIdx)
{
    return isNamedGroup(animPoseId, groupIdx, lbl_803EA438,
                        sizeof(lbl_803EA438) / sizeof(lbl_803EA438[0]));
}

bool fn_8018BB70(s32 animPoseId, s32 groupIdx)
{
    return isNamedGroup(animPoseId, groupIdx, lbl_803EA454,
                        sizeof(lbl_803EA454) / sizeof(lbl_803EA454[0]));
}

bool fn_8018BBF0(s32 animPoseId, s32 groupIdx)
{
    return isNamedGroup(animPoseId, groupIdx, lbl_803EA480,
                        sizeof(lbl_803EA480) / sizeof(lbl_803EA480[0]));
}

bool fn_8018BC70(s32 animPoseId, s32 groupIdx)
{
    return isNamedGroup(animPoseId, groupIdx, lbl_803EA49C,
                        sizeof(lbl_803EA49C) / sizeof(lbl_803EA49C[0]));
}
// NOT_DECOMPILED fn_8018BCF0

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
// NOT_DECOMPILED fn_8018F740
void fn_801901B4(PausewinEntry * entry);

// Draws one recipe of the recipe menu. The first recipe also draws the page arrows.
void fn_801901B4(PausewinEntry * entry)
{
    GXColor colour = {255, 255, 255, 0};
    colour.a = (u8) entry->alpha;
    s32 itemId = entry->userWork[0];

    Mtx34 mtx, temp;
    if (pouchCheckRecipeKnown(itemId))
    {
        PSMTXTrans(mtx, entry->pos.x + entry->width / 2.0f,
                   entry->pos.y - entry->height / 2.0f - 20.0f, 0.0f);
        PSMTXScale(temp, 1.0f, 1.0f, 1.0f);
        PSMTXConcat(mtx, temp, mtx);
        iconDispGxCol(mtx, 16, (u16) itemDataTable[itemId].iconId, colour);
    }
    else
    {
        gxsubInit_Tpl((TPLHeader *) wp->pauseTpl->sp->data);
        PSMTXTrans(mtx, entry->pos.x + entry->width / 2.0f, entry->pos.y - entry->height / 2.0f,
                   0.0f);
        gxsubDrawTextureMtx(19, mtx, colour);
    }

    if (itemId == ITEM_ID_COOK_START)
    {
        s32 page = pluswinWp->submenuSelectedButton / 24;
        u32 x, y, width, height;
        GXGetScissor(&x, &y, &width, &height);
        fn_80192B84(0, 0, 608, 480);

        Mtx34 arrow, rotation;
        if (page > 0 && gp->frameCounter % 32 < 20)
        {
            PSMTXTrans(arrow, 220.0f, 130.0f, 0.0f);
            iconDispGxCol(arrow, 0x4010, ICON_UNK_SMALL_RED_CURSOR, colour);
        }
        if (page < 3 && gp->frameCounter % 32 < 20)
        {
            PSMTXTrans(arrow, 220.0f, -90.0f, 0.0f);
            PSMTXRotRad(DEG_TO_RAD(180.0f), rotation, 'z');
            PSMTXConcat(arrow, rotation, arrow);
            iconDispGxCol(arrow, 0x4010, ICON_UNK_SMALL_RED_CURSOR, colour);
        }
        fn_80192B84((u16) x, (u16) y, (u16) width, (u16) height);
    }
}
// NOT_DECOMPILED fn_80190424
// NOT_DECOMPILED fn_8019064C
// NOT_DECOMPILED fn_801907CC
// NOT_DECOMPILED fn_80191050
void fn_80191D94(PausewinEntry * entry);

void fn_80191D94(PausewinEntry * entry)
{
    GXColor colour = {255, 255, 255, 0};
    colour.a = (u8) entry->alpha;
    s32 itemId = entry->userWork[0];

    Mtx34 mtx;
    if (!pouchCheckHaveItem(itemId))
    {
        gxsubInit_Tpl((TPLHeader *) wp->pauseTpl->sp->data);
        PSMTXTrans(mtx, entry->pos.x + entry->width / 2.0f, entry->pos.y - entry->height / 2.0f,
                   0.0f);
        gxsubDrawTextureMtx(19, mtx, colour);
    }
    else if (!evtGetValue(NULL, GSWF(190 + (itemId - ITEM_ID_MAP_START))))
    {
        PSMTXTrans(mtx, entry->pos.x + entry->width / 2.0f, entry->pos.y - entry->height / 2.0f,
                   0.0f);
        iconDispGxCol(mtx, 0x4010, (u16) itemDataTable[itemId].iconId, colour);
    }
    else
    {
        PSMTXTrans(mtx, entry->pos.x + entry->width / 2.0f, entry->pos.y - entry->height / 2.0f,
                   0.0f);
        iconDispGxCol(mtx, 0x4010, (u16) itemDataTable[itemId].iconId, colour);
        gxsubInit_Tpl((TPLHeader *) wp->pauseTpl->sp->data);
        gxsubDrawTextureMtx(18, mtx, colour);
    }

    if (itemId == ITEM_ID_MAP_START)
    {
        s32 page = pluswinWp->submenuSelectedButton / 24;
        u32 x, y, width, height;
        GXGetScissor(&x, &y, &width, &height);
        fn_80192B84(0, 0, 608, 480);

        Mtx34 arrow, rotation;
        if (page > 0 && gp->frameCounter % 32 < 20)
        {
            PSMTXTrans(arrow, 220.0f, 130.0f, 0.0f);
            iconDispGxCol(arrow, 0x4010, ICON_UNK_SMALL_RED_CURSOR, colour);
        }
        if (page < 1 && gp->frameCounter % 32 < 20)
        {
            PSMTXTrans(arrow, 220.0f, -90.0f, 0.0f);
            PSMTXRotRad(DEG_TO_RAD(180.0f), rotation, 'z');
            PSMTXConcat(arrow, rotation, arrow);
            iconDispGxCol(arrow, 0x4010, ICON_UNK_SMALL_RED_CURSOR, colour);
        }
        fn_80192B84((u16) x, (u16) y, (u16) width, (u16) height);
    }
}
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
typedef struct
{
/* 0x0 */ s32 unknown_0x0; // value from the list for the character and mode
/* 0x4 */ s32 unknown_0x4; // starts at 0, 4, 8, ...
/* 0x8 */ f32 unknown_0x8;
} MinuswinEntry;
SIZE_ASSERT(MinuswinEntry, 0xc)

typedef struct
{
/* 0x00 */ s32 unknown_0x0;
/* 0x04 */ s32 unknown_0x4;
/* 0x08 */ s32 unknown_0x8;
/* 0x0C */ f32 unknown_0xc;
/* 0x10 */ MinuswinEntry entries[8];
/* 0x70 */ s32 entryCount;
} MinuswinWork;
SIZE_ASSERT(MinuswinWork, 0x74)

static MinuswinWork minuswinWork;
static MinuswinWork * minuswinWp = &minuswinWork;

extern s32 * lbl_803EA648[4][4]; // lists by character and mode, each ends with -1

void minuswinOpen()
{
    memset(minuswinWp, 0, sizeof(MinuswinWork));
    minuswinWp->unknown_0x4 = -1;
    minuswinWp->unknown_0x0 = 0;
    minuswinWp->unknown_0x8 = 0;
    minuswinWp->unknown_0xc = 0.0f;

    MarioWork * mp = marioGetPtr();
    s32 mode = 0;
    if (mp->miscFlags & MARIO_MISC_FLAG_SPACE_SWIM)
    {
        mode = 2;
        if (mp->miscFlags & MARIO_MISC_FLAG_SQUIRPS)
            mode = 3;
    }
    else if (fn_8012AA30() || (mp->miscFlags & MARIO_MISC_FLAG_WATER))
        mode = 1;

    s32 * list = lbl_803EA648[mp->character][mode];
    s32 i;
    for (i = 0; list[i] != -1; i++)
    {
        minuswinWp->entries[i].unknown_0x0 = list[i];
        minuswinWp->entries[i].unknown_0x4 = i * 4;
        minuswinWp->entries[i].unknown_0x8 = 0.0f;
    }
    minuswinWp->entryCount = i;
    hudHide();
}
// NOT_DECOMPILED fn_8019301C
// NOT_DECOMPILED fn_80193F84

void fn_801942C8(f32 gameSpeed)
{
    wp->gameSpeedBackup = gameSpeed;
}

}
