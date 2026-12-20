/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Window allocation and update logic adapted from doldecomp/ttyd (see LICENSE-ttyd.txt).
    Item selection reconstructed separately from US0. winMgrSelectEntry is nonmatching.
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/dispdrv.h>
#include <spm/gxsub.h>
#include <spm/item_data.h>
#include <spm/mario_pouch.h>
#include <spm/memory.h>
#include <spm/msgdrv.h>
#include <spm/pausewin.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/windowdrv.h>
#include <spm/winmgr.h>
#include <spm/wpadmgr.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <evt_cmd.h>
#include <wii/mtx.h>
#include <wii/wpad.h>

extern "C" {

static WinmgrWork work;
static WinmgrWork * wp = &work;

extern WinmgrSelectDesc winmgr_select_desc_tbl[8];
PausewinFunc fn_801874B4;
PausewinFunc fn_80187818;

void fn_8003B150();
void fn_8003B194();
void fn_8003B598();
s32 fn_8003B988(WindowDesc * desc);
void fn_8003BA6C(s32 id, void * param);
void fn_8003BB3C(s32 id, s32 priority);

void fn_8003B150()
{
    wp->entryCount = 32;
    wp->entries = (WinmgrEntry *) __memAlloc(HEAP_MAIN, wp->entryCount * sizeof(WinmgrEntry));
}

void fn_8003B194()
{
    memset(wp->entries, 0, wp->entryCount * sizeof(WinmgrEntry));
}

static inline void drawFrame(WinmgrEntry * entry, Mtx34 mtx, const GXColor * base, s32 tabWidth)
{
    GXColor colour = *base;
    colour.a = (u8) entry->alpha;
    if (tabWidth == 0)
    {
        windowDispGX2_Waku_col(mtx, 0, colour, (f32) entry->pos.x, (f32) entry->pos.y,
                               (f32) entry->scale.x, (f32) entry->scale.y, 20.0f);
    }
    else
    {
        windowDispGX2_Waku_col(mtx, 0, colour,
                               (f32) (entry->pos.x + (entry->scale.x - tabWidth) / 2),
                               (f32) (entry->pos.y + 14), (f32) tabWidth, 28.0f, 8.0f);
    }
}

static inline void drawBorder(WinmgrEntry * entry, s32 tabWidth)
{
    gxsubInit();
    GXColor line = {0, 0, 0, 0};
    line.a = (u8) (255 - (u8) entry->alpha);
    if (tabWidth == 0)
        gxsubDrawLineSquare((f32) entry->pos.x, (f32) entry->pos.y,
                            (f32) entry->scale.x * entry->scalarScale,
                            (f32) entry->scale.y * entry->scalarScale, 16, line);
    else
        gxsubDrawLineSquare((f32) (entry->pos.x + (entry->scale.x - tabWidth) / 2),
                            (f32) (entry->pos.y + 14), (f32) tabWidth * entry->scalarScale,
                            28.0f * entry->scalarScale, 16, line);
}

void winMgrDisp(s32 cameraId, WinmgrEntry * entry)
{
    (void) cameraId;
    Mtx34 mtx;
    PSMTXScale(mtx, entry->scalarScale, entry->scalarScale, entry->scalarScale);
    drawFrame(entry, mtx, &entry->desc->color, 0);
    drawBorder(entry, 0);
    switch (entry->desc->type)
    {
        case 0:
            break;
        // US0 has separate colour records for the two tab styles.
        case 1:
        {
            static const GXColor narrowTab = {43, 164, 255, 0};
            drawFrame(entry, mtx, &narrowTab, 150);
            drawBorder(entry, 150);
            break;
        }
        case 2:
        {
            static const GXColor wideTab = {43, 164, 255, 0};
            drawFrame(entry, mtx, &wideTab, 200);
            drawBorder(entry, 200);
            break;
        }
    }
    if (entry->desc->dispFunc != NULL)
        entry->desc->dispFunc(entry);
}

void fn_8003B598()
{
    WinmgrEntry * entry = wp->entries;
    for (s32 i = 0; i < wp->entryCount; i++, entry++)
    {
        if (entry->flags & 1)
        {
            winMgrSeq(entry);
            if (entry->desc->mainFunc != NULL)
                entry->desc->mainFunc(entry);
            if (entry->flags & 2)
                dispEntry((s32) entry->desc->cameraId, 4, (f32) (entry->priority + 300),
                          (DispCallback *) winMgrDisp, entry);
        }
    }
}

static inline s32 transitionFrames()
{
    return gp->fps * 8 / 60;
}

void winMgrSeq(WinmgrEntry * entry)
{
    entry->flags |= 4;
    // Only descriptor mode zero runs these transitions.
    switch (entry->desc->unknown_0x0)
    {
        case 0:
            break;
        default:
            return;
    }

    switch (entry->seqState)
    {
        case 0:
            entry->flags &= ~4;
            break;

        case 10:
            entry->flags |= 2;
            entry->scalarScale = intplGetValue(11, 0.0f, 1.0f, entry->seqProgress,
                                               transitionFrames());
            entry->alpha = 0;
            entry->seqProgress++;
            if (entry->seqProgress > transitionFrames())
            {
                entry->seqProgress = 0;
                entry->seqState = 11;
            }
            break;

        case 11:
            entry->scalarScale = 1.0f;
            entry->alpha = (u8) intplGetValue(11, 0.0f, 255.0f, entry->seqProgress,
                                              transitionFrames());
            entry->seqProgress++;
            if (entry->seqProgress > transitionFrames())
            {
                entry->seqProgress = 0;
                entry->seqState = 0;
            }
            break;

        case 20:
            entry->scalarScale = 1.0f;
            entry->alpha = (u8) intplGetValue(11, 255.0f, 0.0f, entry->seqProgress,
                                              transitionFrames());
            entry->seqProgress++;
            if (entry->seqProgress > transitionFrames())
            {
                entry->seqProgress = 0;
                entry->seqState = 21;
            }
            break;

        case 21:
            entry->scalarScale = intplGetValue(11, 1.0f, 0.0f, entry->seqProgress,
                                               transitionFrames());
            entry->alpha = 0;
            entry->seqProgress++;
            if (entry->seqProgress > transitionFrames())
            {
                entry->seqState = 0;
                entry->flags &= ~2;
                if (entry->flags & 8)
                    entry->flags &= ~1;
            }
            break;
    }
}

s32 fn_8003B988(WindowDesc * desc)
{
    WinmgrEntry * entry = wp->entries;
    s32 i;
    for (i = 0; i < wp->entryCount; i++, entry++)
    {
        if (!(entry->flags & 1))
            break;
    }
    if (i >= wp->entryCount)
        __assert2(__FILE__, 247, "i < wp->num", "これ以上、登録できません");

    entry->flags = 0;
    entry->flags |= 1;
    entry->seqState = 0;
    entry->seqProgress = 0;
    entry->desc = desc;
    entry->pos = desc->pos;
    entry->scale = desc->scale;
    entry->priority = 0;
    entry->scalarScale = 0.0f;
    entry->alpha = 0;
    entry->param = NULL;
    return i;
}

void fn_8003BA6C(s32 id, void * param)
{
    WinmgrEntry * entry = &wp->entries[id];
    if (entry->flags & 1)
        entry->param = param;
}

void winMgrOpen(s32 id)
{
    WinmgrEntry * entry = &wp->entries[id];
    if (!(entry->flags & 1))
        return;
    entry->seqState = 10;
    entry->seqProgress = 0;
}

void winMgrCloseAutoDelete(s32 id)
{
    WinmgrEntry * entry = &wp->entries[id];
    if (!(entry->flags & 1))
        return;
    entry->seqState = 20;
    entry->seqProgress = 0;
    entry->flags |= 8;
}

BOOL winMgrAction(s32 id)
{
    return (wp->entries[id].flags & 4) != 0;
}

void winMgrSetSize(s32 id, s32 posX, s32 posY, s32 scaleX, s32 scaleY)
{
    WinmgrEntry * entry = &wp->entries[id];
    if (!(entry->flags & 1))
        return;
    entry->pos.x = posX;
    entry->pos.y = posY;
    entry->scale.x = scaleX;
    entry->scale.y = scaleY;
}

void fn_8003BB3C(s32 id, s32 priority)
{
    WinmgrEntry * entry = &wp->entries[id];
    if (entry->flags & 1)
        entry->priority = priority;
}

static inline void allocSelection(WinmgrSelect * select, s32 capacity)
{
    u32 size = capacity * sizeof(WinmgrSelectItem);
    select->items = (WinmgrSelectItem *) __memAlloc(HEAP_MAIN, size);
    memset(select->items, 0, size);
    select->itemCount = 0;
}

static inline void appendItem(WinmgrSelect * select, s32 id)
{
    select->items[select->itemCount].itemId = (u16) id;
    select->items[select->itemCount++].animPoseId = -1;
}

// US0 compares sort keys as unsigned halfwords.
static inline void sortSelection(WinmgrSelect * select)
{
    for (s32 i = 0; i < select->itemCount - 1; i++)
    {
        for (s32 j = i + 1; j < select->itemCount; j++)
        {
            if ((u16) itemDataTable[select->items[i].itemId].sortValue >
                (u16) itemDataTable[select->items[j].itemId].sortValue)
            {
                WinmgrSelectItem temp;
                temp = select->items[i];
                select->items[i] = select->items[j];
                select->items[j] = temp;
            }
        }
    }
}

static inline void setRecipeMessage(PausewinEntry * entry, ItemData * item)
{
    char message[128];
    sprintf(message, "%s_ex2", item->descMsg);
    if (!msgSearchNoFallback(message))
    {
        sprintf(message, "%s_ex", item->descMsg);
        if (!msgSearchNoFallback(message))
            strcpy(message, item->descMsg);
    }
    pausewinSetMessage(entry, 0, message);
}

WinmgrSelect * winMgrSelectEntry(s32 type, s32 extraItem, u32 flags)
{
    pouchGetPtr();
    WinmgrSelect * select = (WinmgrSelect *) __memAlloc(HEAP_MAIN, sizeof(WinmgrSelect));
    memset(select, 0, sizeof(WinmgrSelect));
    select->typeOrItemTable = type;
    select->selectedItemIdx = 0;
    select->scrollIdx = 0;
    select->pos.y = 0.0f;
    select->pos.x = 0.0f;
    select->scrollProgress = 0.0f;
    select->extraItem = extraItem;
    select->flag0 = flags;
    select->flag4 = 0;

    s32 layoutIndex = type;
    if (type < 0)
        layoutIndex = 0;
    WinmgrSelectDesc * layout = &winmgr_select_desc_tbl[layoutIndex];
    WindowDesc * desc = layout->descs;
    select->entryCount = layout->entryCount;
    for (s32 i = 0; i < select->entryCount; i++)
    {
        select->entryIds[i] = fn_8003B988(desc++);
        fn_8003BA6C(select->entryIds[i], select);
    }
    desc = layout->descs;
    select->pos.x = desc->pos.x;
    select->pos.y = desc->pos.y - 54;
    select->pausewinId = pausewinEntry(-262.0f, -120.0f, 524.0f, 80.0f, true, 0, 0,
        fn_801874B4, pausewinMsgBoxMain, pausewinMsgBoxDisp, NULL, fn_80187818);

    switch (select->typeOrItemTable)
    {
        case 0:
            allocSelection(select, POUCH_KEY_ITEM_MAX + 1);
            if (extraItem)
                appendItem(select, extraItem);
            for (s32 i = 0; i < POUCH_KEY_ITEM_MAX; i++)
            {
                u16 id = pouchGetPtr()->keyItem[i];
                if (id)
                    appendItem(select, id);
            }
            break;
        case 1:
        case 2:
        case 3:
            allocSelection(select, POUCH_USE_ITEM_MAX + 1);
            if (extraItem)
                appendItem(select, extraItem);
            for (s32 i = 0; i < POUCH_USE_ITEM_MAX; i++)
            {
                u16 id = pouchGetPtr()->useItem[i];
                if (id)
                    appendItem(select, id);
            }
            break;
        case 4:
            allocSelection(select, POUCH_SHOP_ITEM_MAX + 1);
            if (extraItem)
                appendItem(select, extraItem);
            for (s32 i = 0; i < POUCH_SHOP_ITEM_MAX; i++)
            {
                u16 id = pouchGetPtr()->shopItem[i];
                if (id)
                    appendItem(select, id);
            }
            break;
        case 5:
            allocSelection(select, ITEM_ID_CARD_MAX - ITEM_ID_CARD_START + 1);
            for (s32 i = 0; i < ITEM_ID_CARD_MAX - ITEM_ID_CARD_START; i++)
            {
                if (pouchGetPtr()->shopCards[i])
                    appendItem(select, ITEM_ID_CARD_START + i);
            }
            break;
        case 6:
            allocSelection(select, ITEM_ID_CARD_MAX - ITEM_ID_CARD_START + 1);
            for (s32 i = 0; i < ITEM_ID_CARD_MAX - ITEM_ID_CARD_START; i++)
            {
                if (pouchGetPtr()->catchCards[i])
                    appendItem(select, ITEM_ID_CARD_START + i);
            }
            sortSelection(select);
            break;
        case 7:
            // Page one precedes the six optional disk pages.
            select->currentDsPage = 0;
            select->dsPageIds[0] = ITEM_ID_KEY_DISK_R - 1;
            select->numDsPages = 1;
            if (evtGetValue(NULL, GSWF(573)))
                select->dsPageIds[select->numDsPages++] = ITEM_ID_KEY_DISK_R;
            if (evtGetValue(NULL, GSWF(574)))
                select->dsPageIds[select->numDsPages++] = ITEM_ID_KEY_DISK_W;
            if (evtGetValue(NULL, GSWF(575)))
                select->dsPageIds[select->numDsPages++] = ITEM_ID_KEY_DISK_Y;
            if (evtGetValue(NULL, GSWF(576)))
                select->dsPageIds[select->numDsPages++] = ITEM_ID_KEY_DISK_B;
            if (evtGetValue(NULL, GSWF(577)))
                select->dsPageIds[select->numDsPages++] = ITEM_ID_KEY_DISK_G;
            if (evtGetValue(NULL, GSWF(578)))
                select->dsPageIds[select->numDsPages++] = ITEM_ID_KEY_DISK_PU;
            for (s32 i = select->numDsPages; i < 8; i++)
                select->dsPageIds[i] = 0;
            allocSelection(select, ITEM_ID_USE_MAX - ITEM_ID_USE_START + 1);
            for (s32 i = 0; i < ITEM_ID_USE_MAX - ITEM_ID_USE_START; i++)
            {
                u16 id = (u16) (ITEM_ID_USE_START + i);
                // Usable items store the recipe page in the card tribe slot.
                u16 page = (u16) itemDataTable[id].tribe;
                if (page == 0)
                    continue;
                if ((select->currentDsPage == 0 && page == 1) ||
                    page == select->dsPageIds[select->currentDsPage] - (ITEM_ID_KEY_DISK_R - 2))
                    appendItem(select, id);
            }
            sortSelection(select);
            break;
        default:
            if (type < 0)
            {
                s32 * table = (s32 *) type;
                s32 count = 0;
                // Include the terminator when sizing the custom list.
                while (table[count++] != -1)
                {
                }
                if (flags & 0x400)
                    count /= 2;
                allocSelection(select, count + 1);
                if (extraItem)
                    appendItem(select, extraItem);
                for (s32 i = 0; table[i] != -1;)
                {
                    select->items[select->itemCount].itemId = (u16) table[i++];
                    if (flags & 0x400)
                        select->items[select->itemCount].cost = (u16) table[i++];
                    select->items[select->itemCount++].animPoseId = -1;
                }
            }
            else
            {
                __assert2(__FILE__, 787, "type < 0 || vm_addr", "おかしい");
            }
            break;
    }
    if (select->itemCount < 8)
    {
        winMgrSetSize(select->entryIds[0], desc->pos.x, desc->pos.y, desc->scale.x,
                      (s32) (desc->scale.y - 25.0f * (8 - select->itemCount)));
    }
    PausewinEntry * box = pausewinGetEntry(select->pausewinId);
    s32 id = select->items[select->selectedItemIdx].itemId;
    ItemData * item = &itemDataTable[id];
    if (select->typeOrItemTable == 7)
        setRecipeMessage(box, item);
    else if (id >= ITEM_ID_CARD_START)
        pausewinSetMessage(box, 0, "msg_window_help_card");
    else
        pausewinSetMessage(box, id, NULL);
    pausewinAppear(select->pausewinId);
    return select;
}

s32 winMgrSelect(WinmgrSelect * select)
{
    if (!(select->flag4 & 0x1000))
        return 0;
    if (select->flag4 & 0x2000)
        return -1;
    if (select->extraItem && select->selectedItemIdx == 0 && (select->flag0 & 1))
        return -1;
    return select->items[select->selectedItemIdx].itemId;
}

void winMgrSelectDelete(WinmgrSelect * select)
{
    for (s32 i = 0; i < select->entryCount; i++)
        wp->entries[select->entryIds[i]].flags &= ~1;
    for (s32 i = 0; i < select->itemCount; i++)
    {
        if (select->items[i].animPoseId != -1)
            animPoseRelease(select->items[i].animPoseId);
    }
    __memFree(HEAP_MAIN, select->items);
    __memFree(HEAP_MAIN, select);
}

s32 winMgrSelectGetIndex(WinmgrSelect * select)
{
    return select->selectedItemIdx;
}

void select_main(WinmgrEntry * entry)
{
    WinmgrSelect * select = entry->select;
    u32 repeat = wpadGetButtonsHeldRepeat(0);
    u32 pressed = wpadGetButtonsPressed(0);

    switch (select->state)
    {
        case 0:
            for (s32 i = 0; i < select->entryCount; i++)
                winMgrOpen(select->entryIds[i]);
            select->state++;
            break;
        case 1:
        {
            if (winMgrAction(select->entryIds[0]))
                break;

            s32 previous = select->selectedItemIdx;
            if (repeat & WPAD_BTN_LEFT)
                select->selectedItemIdx++;
            else if (repeat & WPAD_BTN_RIGHT)
                select->selectedItemIdx--;
            else if (select->typeOrItemTable == 6)
            {
                if (repeat & WPAD_BTN_UP)
                {
                    select->selectedItemIdx -= 8;
                    select->scrollIdx -= 8;
                    if (select->scrollIdx < 0)
                        select->scrollIdx = 0;
                    if (select->selectedItemIdx < 0)
                    {
                        select->selectedItemIdx = 0;
                        select->scrollIdx = 0;
                    }
                }
                else if (repeat & WPAD_BTN_DOWN)
                {
                    select->selectedItemIdx += 8;
                    select->scrollIdx += 8;
                    if (select->scrollIdx >= select->itemCount - 8)
                        select->scrollIdx = select->itemCount - 9;
                    if (select->selectedItemIdx > select->itemCount - 1)
                    {
                        select->selectedItemIdx = select->itemCount - 1;
                        select->scrollIdx = select->itemCount - 8;
                        if (select->scrollIdx < 0)
                            select->scrollIdx = 0;
                    }
                }
            }
            else if (select->typeOrItemTable == 7)
            {
                s32 oldPage = select->currentDsPage;
                if (repeat & WPAD_BTN_UP)
                {
                    if (--select->currentDsPage < 0)
                        select->currentDsPage = select->numDsPages - 1;
                }
                else if (repeat & WPAD_BTN_DOWN)
                {
                    if (++select->currentDsPage >= select->numDsPages)
                        select->currentDsPage = 0;
                }
                if (oldPage != select->currentDsPage)
                {
                    select->itemCount = 0;
                    for (s32 i = 0; i < ITEM_ID_USE_MAX - ITEM_ID_USE_START; i++)
                    {
                        u16 id = (u16) (ITEM_ID_USE_START + i);
                        u16 page = (u16) itemDataTable[id].tribe;
                        if (page == 0)
                            continue;
                        if ((select->currentDsPage == 0 && page == 1) ||
                            page == select->dsPageIds[select->currentDsPage] -
                                    (ITEM_ID_KEY_DISK_R - 2))
                        {
                            appendItem(select, id);
                            if (select->itemCount < 8)
                            {
                                winMgrSetSize(select->entryIds[0], entry->desc->pos.x,
                                    entry->desc->pos.y, entry->desc->scale.x,
                                    (s32) (entry->desc->scale.y - 25.0f *
                                    (8 - select->itemCount)));
                            }
                            else
                            {
                                winMgrSetSize(select->entryIds[0], entry->desc->pos.x,
                                    entry->desc->pos.y, entry->desc->scale.x, entry->desc->scale.y);
                            }
                        }
                    }
                    if (select->selectedItemIdx == 0)
                        spsndSFXOn("SFX_SYS_MENU_CURSOR_MOVE2");
                    select->selectedItemIdx = 0;
                    select->scrollIdx = 0;
                    select->scrollProgress = 0.0f;
                    // Calling sortSelection here changes MWCC register allocation.
                    for (s32 i = 0; i < select->itemCount - 1; i++)
                    {
                        for (s32 j = i + 1; j < select->itemCount; j++)
                        {
                            if ((u16) itemDataTable[(u16) select->items[i].itemId].sortValue >
                                (u16) itemDataTable[(u16) select->items[j].itemId].sortValue)
                            {
                                WinmgrSelectItem temp;
                                temp = select->items[i];
                                select->items[i] = select->items[j];
                                select->items[j] = temp;
                            }
                        }
                    }
                    PausewinEntry * box = pausewinGetEntry(select->pausewinId);
                    u16 id = select->items[select->selectedItemIdx].itemId;
                    ItemData * item = &itemDataTable[id];
                    setRecipeMessage(box, item);
                }
            }

            if (pressed & WPAD_BTN_2)
            {
                if (select->typeOrItemTable != 7)
                {
                    select->state++;
                    if (select->itemCount == 0)
                    {
                        select->flag4 |= 0x2000;
                        spsndSFXOn("SFX_SYS_SELECT_NG1");
                    }
                    else
                    {
                        spsndSFXOn("SFX_SYS_MENU_DESIDE1");
                    }
                }
            }
            else if ((pressed & WPAD_BTN_1) && (select->flag0 & 1))
            {
                select->flag4 |= 0x2000;
                select->state++;
            }

            if (select->selectedItemIdx >= select->itemCount)
            {
                if (repeat & WPAD_BTN_LEFT)
                {
                    select->selectedItemIdx = 0;
                    select->scrollIdx = 0;
                }
                else
                {
                    select->selectedItemIdx--;
                }
            }
            if (select->selectedItemIdx < 0)
            {
                if (repeat & WPAD_BTN_RIGHT)
                {
                    select->selectedItemIdx = select->itemCount - 1;
                    if (select->itemCount - 8 > 0)
                        select->scrollIdx = select->itemCount - 8;
                }
                else
                {
                    select->selectedItemIdx++;
                }
            }
            if (previous < select->selectedItemIdx)
            {
                if (select->selectedItemIdx - select->scrollIdx > 5 &&
                    select->scrollIdx < select->itemCount - 8)
                    select->scrollIdx++;
            }
            else if (previous > select->selectedItemIdx)
            {
                if (select->selectedItemIdx - select->scrollIdx < 3 && select->scrollIdx > 0)
                    select->scrollIdx--;
            }
            if (previous != select->selectedItemIdx)
            {
                PausewinEntry * box = pausewinGetEntry(select->pausewinId);
                s32 id = select->items[select->selectedItemIdx].itemId;
                ItemData * item = &itemDataTable[id];
                if (select->typeOrItemTable == 7)
                    setRecipeMessage(box, item);
                else if (id >= ITEM_ID_CARD_START)
                    pausewinSetMessage(box, 0, "msg_window_help_card");
                else
                    pausewinSetMessage(box, id, NULL);
                spsndSFXOn("SFX_SYS_MENU_CURSOR_MOVE2");
            }
            select->scrollProgress += (25.0f * select->scrollIdx - select->scrollProgress) / 6.0f;
            select->pos.x += (entry->pos.x - select->pos.x) / 6.0f;
            select->pos.y += (entry->pos.y - 54 -
                25.0f * (select->selectedItemIdx - select->scrollIdx) - select->pos.y) / 6.0f;
            break;
        }
        case 2:
            if (select->flag4 & 0x2000)
                spsndSFXOn("SFX_SYS_MENU_CLOSE1");
            for (s32 i = 0; i < select->entryCount; i++)
            {
                WinmgrEntry * window = &wp->entries[select->entryIds[i]];
                if (window->flags & 1)
                {
                    window->seqState = 20;
                    window->seqProgress = 0;
                }
            }
            pausewinDelete(select->pausewinId);
            select->state++;
            break;
        case 3:
            if (!winMgrAction(select->entryIds[0]))
            {
                select->flag4 |= 0x1000;
                select->state++;
            }
            break;
        case 4:
            break;
    }
}
// NOT_DECOMPILED fn_8003D194
// NOT_DECOMPILED fn_8003E4C8
// NOT_DECOMPILED fn_8003E83C

}
