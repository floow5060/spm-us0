/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/gxsub.h>
#include <spm/charpixlitemwin.h>
#include <spm/evt_door.h>
#include <spm/fontmgr.h>
#include <spm/icondrv.h>
#include <spm/item_data.h>
#include <spm/item_event_data.h>
#include <spm/mario.h>
#include <spm/mario_motion.h>
#include <spm/mario_pouch.h>
#include <spm/memory.h>
#include <spm/msgdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/wpadmgr.h>
#include <evt_cmd.h>
#include <msl/string.h>

extern "C" {

void fn_80192B84(u16 x, u16 y, u16 width, u16 height);

extern const f32 lbl_803343C8[20];
FileEntry * fn_801832D8();

struct MenuItem
{
    bool selectable;
    s32 itemId;
    PouchCharOrPixlInfo * info;
};
SIZE_ASSERT(MenuItem, 0xc)

struct MenuTab
{
    MenuItem * items;
    s32 count;
    s32 selected;
    s32 scroll;
    f32 scrollProgress;
    Vec2 pos;
    PausewinEntry * entry;
};
SIZE_ASSERT(MenuTab, 0x20)

struct MenuWork
{
    u16 flags;
    u8 unknown_0x2[2];
    s32 ids[8];
    u8 unknown_0x24[0x44 - 0x24];
    MenuTab chars;
    MenuTab pixls;
    MenuTab items;
    s32 openCount;
};
SIZE_ASSERT(MenuWork, 0xa8)

static MenuWork work;
static MenuWork * wp = &work;

s32 fn_8018343C();
s32 fn_80195034(bool immediate);
void fn_80195344(PausewinEntry * entry);
void fn_80195E5C(PausewinEntry * entry);
void fn_801968B8(PausewinEntry * entry);
void fn_80197460(PausewinEntry * entry);
void fn_80197464(PausewinEntry * entry);
void fn_8019747C(PausewinEntry * entry);
void fn_80197480(PausewinEntry * entry);
void fn_80197490(PausewinEntry * entry);
void fn_80197494(PausewinEntry * entry);
void fn_801976C0(PausewinEntry * entry);
void fn_801874B4(PausewinEntry * entry);
void fn_80187818(PausewinEntry * entry);
void fn_801976C4(PausewinEntry * entry, MenuTab * tab);
void fn_80195BAC(PausewinEntry * entry);
void fn_80196714(PausewinEntry * entry);
void fn_80197408(PausewinEntry * entry);
void fn_80197484(PausewinEntry * entry);
void fn_80197A44(PausewinEntry * entry, MenuTab * tab);

void charPixlItemWinInit()
{
    memset(wp, 0, sizeof(MenuWork));
}

void charPixlItemWinReInit()
{
    memset(wp, 0, sizeof(MenuWork));
}

static inline void updateMessage(MenuTab * tab)
{
    PausewinEntry * box;
    s32 boxId;
    s32 id = tab->items[tab->selected].itemId;
    box = pausewinGetEntry(wp->ids[6]);
    boxId = box->id;
    if (id == 0)
    {
        if (pausewinCheckVisible(boxId))
            pausewinDisappear(boxId);
    }
    else if (!pausewinCheckVisible(boxId))
    {
        pausewinAppear(boxId);
    }

    if (id == ITEM_ID_CHAR_MARIO && evtGetValue(NULL, GSW(0)) < 16)
        pausewinSetMessage(box, 0, "msg_pc_mario_0");
    else
        pausewinSetMessage(box, id, NULL);
}

static inline void updateExtraMessage(s32 id)
{
    PausewinEntry * extra = pausewinGetEntry(wp->ids[7]);
    const char * name = getItemUseMsg(id);
    if (name != NULL)
    {
        extra->msg = msgSearch(name);
        u16 lines;
        FontGetMessageWidthLine(extra->msg, &lines);
        extra->height = 25 * (lines + 2) + 20;
        if (!pausewinCheckVisible(wp->ids[7]))
            pausewinGoNeutral(wp->ids[7]);
    }
    else
    {
        extra->msg = NULL;
        if (pausewinCheckVisible(wp->ids[7]))
            pausewinHide(wp->ids[7]);
    }
}

static inline void selectTab(MenuTab * tab, s32 index)
{
    tab->scrollProgress = 25.0f * tab->scroll;
    tab->pos.x = tab->entry->pos.x;
    tab->pos.y = tab->entry->pos.y - 10.0f - 20.0f - 24.0f - 25.0f * (tab->selected - tab->scroll);
    updateMessage(tab);
    updateExtraMessage(tab->items[tab->selected].itemId);

    if (index == 0)
        pausewinGetEntry(wp->ids[0])->flags &= ~0x40;
    else
        pausewinGetEntry(wp->ids[0])->flags |= 0x40;
    if (index == 1)
        pausewinGetEntry(wp->ids[1])->flags &= ~0x40;
    else
        pausewinGetEntry(wp->ids[1])->flags |= 0x40;
    if (index == 2)
        pausewinGetEntry(wp->ids[2])->flags &= ~0x40;
    else
        pausewinGetEntry(wp->ids[2])->flags |= 0x40;
}

static inline void showOtherTab(s32 from, s32 to)
{
    pausewinDisappear(wp->ids[from + 3]);
    pausewinAppear(wp->ids[to + 3]);
    spsndSFXOn("SFX_SYS_MENU_CURSOR_MOVE1");
}

static inline void createTabs(f32 width, f32 y)
{
    wp->ids[0] = pausewinEntry(5.0f + (-width / 2.0f - 180.0f), y, 0.0f, 0.0f, false, 0, 10,
                               NULL, NULL, NULL, NULL, NULL);
    if (pouchCountPixls() > 0)
        wp->ids[1] = pausewinEntry(-width / 2.0f + 5.0f, y, 0.0f, 0.0f, false, 1, 10,
                                   NULL, NULL, NULL, NULL, NULL);
    else
        wp->ids[1] = -1;
    wp->ids[2] = pausewinEntry(5.0f + (-width / 2.0f + 180.0f), y, 0.0f, 0.0f, false, 2, 10,
                               NULL, NULL, NULL, NULL, NULL);
}

static inline f32 tabHeight(s32 count)
{
    f32 height = 25.0f * count + 50.0f;
    if (height > 250.0f || height < 0.0f)
        height = 250.0f;
    return height;
}

void charPixlItemWinOpen(s32 index, bool move)
{
    memset(wp, 0, sizeof(MenuWork));
    f32 width = 148.0f;
    if (!move)
    {
        createTabs(width, 160.0f);
        pausewinAppear(wp->ids[0]);
        pausewinAppear(wp->ids[1]);
        pausewinAppear(wp->ids[2]);
    }
    else
    {
        createTabs(width, 190.0f);
        pausewinGoNeutral(wp->ids[0]);
        pausewinGoNeutral(wp->ids[1]);
        pausewinGoNeutral(wp->ids[2]);
        pausewinMoveTo(wp->ids[0], 5.0f + (-width / 2.0f - 180.0f), 160.0f);
        pausewinMoveTo(wp->ids[1], -width / 2.0f + 5.0f, 160.0f);
        pausewinMoveTo(wp->ids[2], 5.0f + (-width / 2.0f + 180.0f), 160.0f);
    }
    spsndSFXOn("SFX_SYS_MENU_OPEN2");

    wp->ids[3] = pausewinEntry((-width / 2.0f - 180.0f) + width / 2.0f - 90.0f, 140.0f,
        180.0f, tabHeight(pouchCountChars()), true, 0, 5,
        initCharTab, fn_80195344, fn_80195BAC, dispCharTab, deleteCharTab);
    wp->ids[4] = pausewinEntry(-width / 2.0f + width / 2.0f - 90.0f, 140.0f,
        180.0f, tabHeight(pouchCountPixls()), true, 0, 5,
        initPixlTab, fn_80195E5C, fn_80196714, dispPixlTab, deletePixlTab);
    wp->ids[5] = pausewinEntry((-width / 2.0f + 180.0f) + width / 2.0f - 90.0f, 140.0f,
        180.0f, tabHeight(pouchCountUseItems()), true, 0, 5,
        initItemTab, fn_801968B8, fn_80197408, dispItemTab, deleteItemTab);
    s32 active = index + 3;
    pausewinAppear(wp->ids[active]);
    wp->ids[6] = pausewinEntry(-262.0f, -120.0f, 524.0f, 80.0f, true, 0, 0,
        fn_80197460, fn_80197464, fn_8019747C, NULL, fn_80197480);
    wp->ids[7] = pausewinEntry(-270.0f, 110.0f, 340.0f, 60.0f, true, 0, 0,
        fn_80197484, fn_80197490, fn_80197494, NULL, fn_801976C0);
    pausewinGetEntry(wp->ids[7])->flags |= 8;
    switch (index)
    {
        case 0:
            selectTab(&wp->chars, 0);
            break;
        case 1:
            selectTab(&wp->pixls, 1);
            break;
        case 2:
            selectTab(&wp->items, 2);
            break;
    }
    if (pausewinGetEntry(wp->ids[6])->msg != NULL)
        pausewinAppear(wp->ids[6]);
    if (!pouchCountChars() || !fn_801467C0())
        pausewinGetEntry(wp->ids[0])->flags |= 4;
    if (!pouchCountPixls() || !fn_801466F4())
        pausewinGetEntry(wp->ids[1])->flags |= 4;
}

static inline s32 findVisibleTab()
{
    s32 i;
    for (i = 0; i < 3; i++)
    {
        if (pausewinCheckVisible(wp->ids[3 + i]))
            break;
    }
    return i;
}

s32 fn_80195034(bool immediate)
{
    bool playSound = false;
    if (wp->flags & 0x8800)
        playSound = true;
    s32 i = findVisibleTab();

    wp->openCount = 3;
    if (immediate)
    {
        for (s32 j = 0; j < 3; j++)
            _pausewinDelete(wp->ids[j]);
        for (s32 j = 3; j < 8; j++)
            pausewinDelete(wp->ids[j]);
    }
    else
    {
        for (s32 j = 0; j < 8; j++)
            pausewinDelete(wp->ids[j]);
    }
    if (playSound)
        spsndSFXOn("SFX_SYS_MENU_CLOSE1");
    return i;
}

bool charPixlItemWinIsClosed()
{
    return wp->openCount == 0;
}

s32 charPixlItemWinGetNextWindow()
{
    if (wp->flags & 0x8000)
        return -1;
    if (wp->flags & 0x800)
        return -2;
    if (wp->flags & 0x1000)
        return 1;
    if (wp->flags & 0x2000)
        return 2;
    if (wp->flags & 0x4000)
        return 3;
    return 0;
}

// NOT_DECOMPILED fn_801951D4

void initCharTab(PausewinEntry * entry)
{
    MenuTab * tab = &wp->chars;
    memset(tab, 0, sizeof(MenuTab));
    tab->items = (MenuItem *) __memAlloc(HEAP_MAP, (POUCH_CHAR_ITEM_MAX + 1) * sizeof(MenuItem));
    memset(tab->items, 0, (POUCH_CHAR_ITEM_MAX + 1) * sizeof(MenuItem));
    tab->count = 0;
    for (s32 i = 0; i < POUCH_CHAR_ITEM_MAX; i++)
    {
        PouchCharOrPixlInfo * info = pouchGetCharInfo(i);
        s32 id = info->itemType;
        if (id == 0)
            continue;
        if (id - ITEM_ID_CHAR_START == marioGetPtr()->character)
            tab->selected = tab->count;
        tab->items[tab->count].selectable = info->selectable;
        tab->items[tab->count].itemId = id;
        tab->items[tab->count].info = NULL;
        tab->count++;
    }
    tab->scroll = 0;
    tab->scrollProgress = 0.0f;
    tab->pos.x = tab->pos.y = 0.0f;
    tab->entry = entry;
}

void fn_80195344(PausewinEntry * entry)
{
    MenuTab * tab = &wp->chars;
    if (wp->flags & 0xf800)
        return;

    if (pausewinCheckMoveLeft())
    {
        showOtherTab(0, 2);
        selectTab(&wp->items, 2);
    }
    else if (pausewinCheckMoveRight())
    {
        if (pouchCountPixls() && fn_801466F4())
        {
            showOtherTab(0, 1);
            selectTab(&wp->pixls, 1);
        }
        else
        {
            showOtherTab(0, 2);
            selectTab(&wp->items, 2);
        }
    }
    else if (pausewinCheckPressOk())
    {
        if (!tab->items[tab->selected].selectable)
        {
            spsndSFXOn("SFX_SYS_SELECT_NG1");
            return;
        }
        spsndSFXOn("SFX_SYS_MENU_DESIDE1");
        wp->flags |= 0x1000;
    }
    else if (pausewinCheckPressBack())
    {
        wp->flags |= 0x8000;
    }
    else if (wpadGetButtonsPressed(0) & fn_8018343C())
    {
        if (!(gp->flags & 0x1000))
            wp->flags |= 0x800;
    }
    else
    {
        fn_801976C4(entry, &wp->chars);
    }
}

void fn_80195BAC(PausewinEntry * entry)
{
    fn_80197A44(entry, &wp->chars);
}

void dispCharTab(PausewinEntry * entry)
{
    dispTab(entry, &wp->chars, 0);
}

void deleteCharTab(PausewinEntry * entry)
{
    (void) entry;
    __memFree(HEAP_MAP, wp->chars.items);
    wp->openCount--;
}

void initPixlTab(PausewinEntry * entry)
{
    MenuTab * tab = &wp->pixls;
    memset(tab, 0, sizeof(MenuTab));
    tab->items = (MenuItem *) __memAlloc(HEAP_MAP, (POUCH_FAIRY_ITEM_MAX + 1) * sizeof(MenuItem));
    memset(tab->items, 0, (POUCH_FAIRY_ITEM_MAX + 1) * sizeof(MenuItem));
    tab->count = 0;
    for (s32 i = 0; i < POUCH_FAIRY_ITEM_MAX; i++)
    {
        PouchCharOrPixlInfo * info = pouchGetPixlInfo(i);
        s32 id = info->itemType;
        if (id == 0)
            continue;
        if (info->selected)
            tab->selected = tab->count;
        tab->items[tab->count].selectable = info->selectable;
        tab->items[tab->count].itemId = id;
        tab->items[tab->count].info = info;
        tab->count++;
    }

    s32 selectedId = tab->items[tab->selected].itemId;
    for (s32 i = 0; i < tab->count - 1; i++)
    {
        for (s32 j = i + 1; j < tab->count; j++)
        {
            if ((u16) itemDataTable[tab->items[i].itemId].sortValue >
                (u16) itemDataTable[tab->items[j].itemId].sortValue)
            {
                MenuItem tmp = tab->items[i];
                tab->items[i] = tab->items[j];
                tab->items[j] = tmp;
            }
        }
    }

    s32 i;
    for (i = 0; i < tab->count; i++)
    {
        if (tab->items[i].itemId == selectedId)
            break;
    }
    tab->selected = i;
    tab->scroll = i > 5 ? i - 5 : 0;
    if (tab->count - 8 > 0)
    {
        if (tab->scroll > tab->count - 8)
            tab->scroll = tab->count - 8;
    }
    else
    {
        tab->scroll = 0;
    }
    tab->scrollProgress = 0.0f;
    tab->pos.x = tab->pos.y = 0.0f;
    tab->entry = entry;
}

void fn_80195E5C(PausewinEntry * entry)
{
    if (wp->flags & 0xf800)
        return;

    if (pausewinCheckMoveLeft())
    {
        if (pouchCountChars() && fn_801467C0())
        {
            showOtherTab(1, 0);
            selectTab(&wp->chars, 0);
        }
        else
        {
            showOtherTab(1, 2);
            selectTab(&wp->items, 2);
        }
    }
    else if (pausewinCheckMoveRight())
    {
        showOtherTab(1, 2);
        selectTab(&wp->items, 2);
    }
    else if (pausewinCheckPressOk())
    {
        MenuTab * tab = &wp->pixls;
        PouchCharOrPixlInfo * info = tab->items[tab->selected].info;
        if (!tab->items[tab->selected].selectable)
        {
            spsndSFXOn("SFX_SYS_SELECT_NG1");
            return;
        }
        if (info != NULL)
        {
            for (s32 i = 0; i < tab->count; i++)
                tab->items[i].info->selected = false;
            info->selected = true;
        }
        spsndSFXOn("SFX_SYS_MENU_DESIDE1");
        wp->flags |= 0x2000;
    }
    else if (pausewinCheckPressBack())
    {
        wp->flags |= 0x8000;
    }
    else if (wpadGetButtonsPressed(0) & fn_8018343C())
    {
        if (!(gp->flags & 0x1000))
            wp->flags |= 0x800;
    }
    else
    {
        fn_801976C4(entry, &wp->pixls);
    }
}

void fn_80196714(PausewinEntry * entry)
{
    fn_80197A44(entry, &wp->pixls);
}

void dispPixlTab(PausewinEntry * entry)
{
    dispTab(entry, &wp->pixls, 1);
}

void deletePixlTab(PausewinEntry * entry)
{
    (void) entry;
    __memFree(HEAP_MAP, wp->pixls.items);
    wp->openCount--;
}

void initItemTab(PausewinEntry * entry)
{
    MenuTab * tab = &wp->items;
    MarioWork * mp = marioGetPtr();
    memset(tab, 0, sizeof(MenuTab));
    tab->items = (MenuItem *) __memAlloc(HEAP_MAP, (POUCH_USE_ITEM_MAX + 1) * sizeof(MenuItem));
    memset(tab->items, 0, (POUCH_USE_ITEM_MAX + 1) * sizeof(MenuItem));
    tab->count = 0;
    for (s32 i = 0; i < POUCH_USE_ITEM_MAX; i++)
    {
        s32 id = pouchGetPtr()->useItem[i];
        if (id == 0)
            continue;
        tab->items[tab->count].selectable = true;
        if (mp->flags & MARIO_FLAG_BG_MODE)
            tab->items[tab->count].selectable = false;
        switch (id)
        {
            case ITEM_ID_USE_KOURA_DE_PON:
            case ITEM_ID_USE_KINKAI_100:
            case ITEM_ID_USE_KINKAI_300:
            case ITEM_ID_USE_NANIGA_OKORUKANA:
                if (fn_800E1220() & 0x400)
                    tab->items[tab->count].selectable = false;
                break;
        }
        tab->items[tab->count].itemId = id;
        tab->count++;
    }
    tab->selected = 0;
    tab->scroll = 0;
    tab->scrollProgress = 0.0f;
    tab->pos.x = tab->pos.y = 0.0f;
    tab->entry = entry;
}

void fn_801968B8(PausewinEntry * entry)
{
    MenuTab * tab = &wp->items;
    if (wp->flags & 0xf800)
        return;

    if (pausewinCheckMoveLeft())
    {
        if (pouchCountPixls() && fn_801466F4())
        {
            showOtherTab(2, 1);
            selectTab(&wp->pixls, 1);
        }
        else if (pouchCountChars() && fn_801467C0())
        {
            showOtherTab(2, 0);
            selectTab(&wp->chars, 0);
        }
    }
    else if (pausewinCheckMoveRight())
    {
        if (pouchCountChars() && fn_801467C0())
        {
            showOtherTab(2, 0);
            selectTab(&wp->chars, 0);
        }
        else if (pouchCountPixls() && fn_801466F4())
        {
            showOtherTab(2, 1);
            selectTab(&wp->pixls, 1);
        }
    }
    else if (pausewinCheckPressOk())
    {
        if (marioGetPtr()->flags & MARIO_FLAG_BG_MODE)
        {
            spsndSFXOn("SFX_SYS_SELECT_NG1");
            return;
        }
        if (tab->count == 0)
        {
            spsndSFXOn("SFX_SYS_SELECT_NG1");
            return;
        }
        if (!tab->items[tab->selected].selectable)
        {
            spsndSFXOn("SFX_SYS_SELECT_NG1");
            return;
        }
        spsndSFXOn("SFX_SYS_MENU_DESIDE1");
        wp->flags |= 0x4000;
    }
    else if (pausewinCheckPressBack())
    {
        wp->flags |= 0x8000;
    }
    else if (wpadGetButtonsPressed(0) & fn_8018343C())
    {
        if (!(gp->flags & 0x1000))
            wp->flags |= 0x800;
    }
    else
    {
        fn_801976C4(entry, &wp->items);
    }
}

void fn_80197408(PausewinEntry * entry)
{
    fn_80197A44(entry, &wp->items);
}

void dispItemTab(PausewinEntry * entry)
{
    dispTab(entry, &wp->items, 2);
}

void deleteItemTab(PausewinEntry * entry)
{
    (void) entry;
    __memFree(HEAP_MAP, wp->items.items);
    wp->openCount--;
}

void fn_80197460(PausewinEntry * entry)
{
    fn_801874B4(entry);
}

void fn_80197464(PausewinEntry * entry)
{
    if (wp->flags & 0xf800)
        return;
    pausewinMsgBoxMain(entry);
}

void fn_8019747C(PausewinEntry * entry)
{
    pausewinMsgBoxDisp(entry);
}

void fn_80197480(PausewinEntry * entry)
{
    fn_80187818(entry);
}

void fn_80197484(PausewinEntry * entry)
{
    entry->msg = NULL;
}

void fn_80197490(PausewinEntry * entry)
{
    (void) entry;
}

void fn_80197494(PausewinEntry * entry)
{
    if (entry->msg == NULL)
        return;

    Mtx34 trans, scale;
    const char * title = msgSearch("msg_AC_title");
    f32 width = 0.8f * FontGetMessageWidth(title);
    f32 available = entry->width - 30.0f;
    if (width > available)
    {
        PSMTXScale(scale, available / width, 0.8f, 1.0f);
        width = available;
    }
    else
    {
        PSMTXScale(scale, 0.8f, 0.8f, 1.0f);
    }
    PSMTXTrans(trans, entry->pos.x + (entry->width - width) / 2.0f, entry->pos.y - 10.0f, 0.0f);
    PSMTXConcat(trans, scale, trans);
    FontDrawStart_alpha((u8) (entry->alpha / 2));
    GXColor red = {255, 0, 0, 255};
    FontDrawColor(red);
    FontDrawMessageMtx(trans, title);

    width = FontGetMessageWidth(entry->msg);
    available = entry->width - 30.0f;
    if (width > available)
    {
        PSMTXScale(scale, available / width, 1.0f, 1.0f);
        width = available;
    }
    else
    {
        PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
    }
    PSMTXTrans(trans, entry->pos.x + (entry->width - width) / 2.0f, entry->pos.y - 10.0f - 24.0f, 0.0f);
    PSMTXConcat(trans, scale, trans);
    FontDrawStart_alpha((u8) (entry->alpha / 2));
    FontDrawMessageMtx(trans, entry->msg);
}

void fn_801976C0(PausewinEntry * entry)
{
    (void) entry;
}

void fn_801976C4(PausewinEntry * entry, MenuTab * tab)
{
    if (tab->count == 0)
        return;

    s32 previous = tab->selected;
    if (pausewinCheckMoveDown())
        tab->selected++;
    else if (pausewinCheckMoveUp())
        tab->selected--;

    if (tab->selected >= tab->count)
    {
        if (pausewinCheckMoveDown())
        {
            tab->selected = 0;
            tab->scroll = 0;
        }
        else
        {
            tab->selected--;
        }
    }
    if (tab->selected < 0)
    {
        if (pausewinCheckMoveUp())
        {
            tab->selected = tab->count - 1;
            if (tab->count - 8 > 0)
                tab->scroll = tab->count - 8;
        }
        else
        {
            tab->selected++;
        }
    }

    if (previous < tab->selected)
    {
        if (tab->selected > 5 && tab->scroll < tab->count - 8)
            tab->scroll++;
    }
    else if (previous > tab->selected)
    {
        if (tab->selected - tab->scroll < 3 && tab->scroll > 0)
            tab->scroll--;
    }

    if (previous != tab->selected)
    {
        spsndSFXOn("SFX_SYS_MENU_CURSOR_MOVE2");
        updateMessage(tab);
        s32 extraId = tab->items[tab->selected].itemId;
        updateExtraMessage(extraId);
    }

    tab->scrollProgress += (25.0f * tab->scroll - tab->scrollProgress) / 6.0f;
    tab->pos.x += (entry->pos.x - tab->pos.x) / 6.0f;
    f32 y = entry->pos.y - 10.0f - 20.0f - 24.0f - 25.0f * (tab->selected - tab->scroll);
    tab->pos.y += (y - tab->pos.y) / 6.0f;
}

void fn_80197A44(PausewinEntry * entry, MenuTab * tab)
{
    Mtx34 trans, scale;
    u32 x, y, width, height;
    GXColor textColour = {0, 0, 0, 255};
    GXColor iconColour = {255, 255, 255, 255};
    textColour.a = (u8) entry->alpha;
    iconColour.a = (u8) entry->alpha;
    GXSetFog(GX_FOG_NONE, (GXColor) {255, 255, 255, 255}, 0.0f, 0.0f, 0.0f, 0.0f);
    GXGetScissor(&x, &y, &width, &height);
    if (tab != &wp->chars)
        fn_80192B84((u16) (u32) (304.0f + entry->pos.x),
                    (u16) (u32) (12.0f + (22.0f + (240.0f - entry->pos.y))),
                    (u16) (u32) entry->width,
                    (u16) (u32) (entry->height - 22.0f - 8.0f - 20.0f));

    for (s32 i = 0; i < tab->count; i++)
    {
        ItemData * data = &itemDataTable[tab->items[i].itemId];
        const char * msg = msgSearch(data->nameMsg);
        f32 itemY = tab->scrollProgress + (entry->pos.y - 12.0f - 20.0f - 12.0f - 25.0f * i) - 14.0f;
        marioGetPtr(); // US0 calls this here and discards the result.
        f32 offsetX = 0.0f;
        f32 offsetY = 0.0f;
        if (tab == &wp->chars)
            offsetX = 16.0f;
        if (tab->items[i].itemId == ITEM_ID_CHAR_LUIGI)
            offsetY = -3.0f;
        if (entry->pos.y < itemY - 32.0f || entry->pos.y - entry->height > 32.0f + itemY)
            continue;

        if (!tab->items[i].selectable)
        {
            textColour = (GXColor) {160, 160, 160, (u8) entry->alpha};
            iconColour = (GXColor) {160, 160, 160, (u8) entry->alpha};
        }
        else
        {
            textColour = (GXColor) {0, 0, 0, (u8) entry->alpha};
            iconColour = (GXColor) {255, 255, 255, (u8) entry->alpha};
        }

        PSMTXTrans(trans, 25.0f + entry->pos.x + offsetX,
                   offsetY + (tab->scrollProgress +
                              (entry->pos.y - 12.0f - 20.0f - 12.0f - 25.0f * i) - 14.0f),
                   0.0f);
        if (tab != &wp->chars)
        {
            PSMTXScale(scale, 0.6f, 0.6f, 1.0f);
            PSMTXConcat(trans, scale, trans);
        }
        else
        {
            PSMTXScale(scale, 0.8f, 0.8f, 1.0f);
            PSMTXConcat(trans, scale, trans);
        }
        iconDispGxCol(trans, 16, (u16) data->iconId, iconColour);

        PSMTXTrans(trans, 45.0f + entry->pos.x + offsetX,
                   offsetY + (tab->scrollProgress + (entry->pos.y - 12.0f - 20.0f - 25.0f * i)),
                   0.0f);
        f32 msgWidth = FontGetMessageWidth(msg);
        f32 limit = entry->width - 45.0f - 10.0f;
        if (msgWidth > limit)
            PSMTXScale(scale, limit / msgWidth, 1.0f, 1.0f);
        else
            PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
        PSMTXConcat(trans, scale, trans);
        FontDrawStart();
        FontDrawColor(textColour);
        FontDrawMessageMtx(trans, msg);
    }

    fn_80192B84((u16) x, (u16) y, (u16) width, (u16) height);

    Vec3 pos = {0.0f, 0.0f, 1.0f};
    pos.x = tab->pos.x;
    pos.y = tab->pos.y;
    iconDispGx(1.0f, &pos, 20, 179);
}

void dispTab(PausewinEntry * entry, MenuTab * tab, s32 index)
{
    GXColor colour = {255, 255, 255, 255};
    colour.a = (u8) entry->alpha;
    Mtx34 trans, scale, rotation, bounce, side;
    PSMTXTrans(bounce, 0.0f, lbl_803343C8[gp->frameCounter % 20], 0.0f);
    PSMTXTrans(side, 0.0f, -5.0f, 0.0f);

    if (tab->count > 8)
    {
        if (tab->scroll != 0)
        {
            PSMTXTrans(trans, entry->pos.x + entry->width / 2.0f, entry->pos.y - 20.0f, 0.0f);
            PSMTXRotRad(DEG_TO_RAD(180.0f), rotation, 'z');
            PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
            PSMTXConcat(trans, rotation, trans);
            PSMTXConcat(trans, bounce, trans);
            PSMTXConcat(trans, scale, trans);
            gxsubInit_Tpl((TPLHeader *) fn_801832D8()->sp->data);
            gxsubDrawTextureMtx(25, trans, colour);
        }
        if (tab->scroll != tab->count - 8)
        {
            PSMTXTrans(trans, entry->pos.x + entry->width / 2.0f, entry->pos.y - entry->height,
                       0.0f);
            PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
            PSMTXConcat(trans, bounce, trans);
            PSMTXConcat(trans, scale, trans);
            gxsubInit_Tpl((TPLHeader *) fn_801832D8()->sp->data);
            gxsubDrawTextureMtx(25, trans, colour);
        }
    }

    PausewinEntry * window = pausewinGetEntry(wp->ids[index]);
    colour.a /= 2;

    PSMTXTrans(trans, 10.0f + (window->pos.x + window->width) - 5.0f,
               window->pos.y - window->height / 2.0f, 0.0f);
    PSMTXRotRad(DEG_TO_RAD(90.0f), rotation, 'z');
    PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
    PSMTXConcat(trans, rotation, trans);
    PSMTXConcat(trans, bounce, trans);
    PSMTXConcat(trans, side, trans);
    PSMTXConcat(trans, scale, trans);
    gxsubInit_Tpl((TPLHeader *) fn_801832D8()->sp->data);
    gxsubDrawTextureMtx(25, trans, colour);

    PSMTXTrans(trans, window->pos.x - 10.0f - 5.0f, window->pos.y - window->height / 2.0f, 0.0f);
    PSMTXRotRad(DEG_TO_RAD(270.0f), rotation, 'z');
    PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
    PSMTXConcat(trans, rotation, trans);
    PSMTXConcat(trans, bounce, trans);
    PSMTXConcat(trans, side, trans);
    PSMTXConcat(trans, scale, trans);
    gxsubInit_Tpl((TPLHeader *) fn_801832D8()->sp->data);
    gxsubDrawTextureMtx(25, trans, colour);
}

}
