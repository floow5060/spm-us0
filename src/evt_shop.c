/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Partial reconstruction from US0. The information shop and some menu routines
    are incomplete. See NOTICE.md for project attribution.
*/

#include <common.h>
#include <spm/effdrv.h>
#include <spm/evt_npc.h>
#include <spm/evt_shop.h>
#include <spm/hud.h>
#include <spm/icondrv.h>
#include <spm/item_data.h>
#include <spm/itemdrv.h>
#include <spm/mario_pouch.h>
#include <spm/memory.h>
#include <spm/msgdrv.h>
#include <spm/npcdrv.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/winmgr.h>
#include <msl/stdio.h>
#include <msl/string.h>

extern "C" {

enum
{
    SHOP_CARD_LIMIT = 15,
    SHOP_MAP_LIMIT = ITEM_ID_MAP_MAX - ITEM_ID_MAP_START,
    SHOP_ITEM_LIMIT = 8
};

static EvtShopWork work;
static char lbl_804CCCD0[128];
// Each list reserves one extra slot for the -1 terminator.
static u16 lbl_804CCD50[66];
static s32 lbl_804CCDD4[33];
static s32 lbl_804CCE58[12];
static s32 lbl_804CCE88[SHOP_CARD_LIMIT + 1];
static s32 lbl_804CCEC8[SHOP_MAP_LIMIT + 1];
static s32 lbl_804CCF8C[33];
static EvtShopWork * wp = &work;

s32 evt_shop_wait_coin_sfx(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    if (isFirstCall)
    {
        wp->coinSoundState = 0;
        wp->coinSoundWait = 0;
        if (pouchGetCoin() >= 999)
        {
            spsndSFXOn("SFX_SYS_SHOP_BUY1");
            hudCoinSoundPlayed = false;
            return EVT_RET_CONTINUE;
        }
    }

    switch (wp->coinSoundState)
    {
        case 0:
            if (spsndSFX_chkName("SFX_SYS_COUNT_COIN1"))
                wp->coinSoundState++;
            break;

        case 1:
            if (!spsndSFX_chkName("SFX_SYS_COUNT_COIN1"))
            {
                if (hudCoinSoundPlayed)
                {
                    spsndSFXOn("SFX_SYS_SHOP_BUY1");
                    hudCoinSoundPlayed = false;
                    return EVT_RET_CONTINUE;
                }
                wp->coinSoundWait++;
                if (wp->coinSoundWait > 15)
                    return EVT_RET_CONTINUE;
            }
            else
            {
                wp->coinSoundWait = 0;
            }
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_8010d2b8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(script, script->pCurData[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtStopID(npc->unkEvtId);
    return EVT_RET_CONTINUE;
}

static inline EvtShopDef * findShop(NPCEntry * npc)
{
    s32 count;
    s32 i;
    EvtShopDef * desc = wp->defs;
    count = wp->count;
    for (i = 0; i < count; i++, desc++)
    {
        if (strcmp(desc->npcName, npc->name) == 0)
            return desc;
    }
    return NULL;
}

s32 evt_shop_get_name_items(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args;
    EvtShopDef * desc;
    NPCEntry * npc;

    args = script->pCurData;
    desc = (EvtShopDef *) evtGetValue(script, args[0]);
    npc = (NPCEntry *) script->ownerNPC;
    if (npc != NULL)
        desc = findShop(npc);
    if (desc == NULL)
    {
        SPM_ASSERT_(136, 0, "desc が 見つかりません\n");
    }
    evtSetValue(script, args[1], (s32) desc->npcName);
    evtSetValue(script, args[2], (s32) desc->items);
    return EVT_RET_CONTINUE;
}

s32 fn_8010C990(EvtEntry * script, bool isFirstCall);
s32 fn_8010CA6C(EvtEntry * script, bool isFirstCall);
s32 fn_8010CB74(EvtEntry * script, bool isFirstCall);
s32 fn_8010CC30(EvtEntry * script, bool isFirstCall);
s32 fn_8010D04C(EvtEntry * script, bool isFirstCall);
s32 fn_8010D13C(EvtEntry * script, bool isFirstCall);
s32 fn_8010D1C0(EvtEntry * script, bool isFirstCall);
s32 fn_8010D5DC(EvtEntry * script, bool isFirstCall);
s32 fn_8010D6CC(EvtEntry * script, bool isFirstCall);

enum
{
    SHOP_STAGE_COUNT = 426,
    SHOP_INFO_LIMIT = 32
};

// Both lookup loops read through STG9_1_20. STG_MAX follows at index 426.
extern const char * lbl_803C6FC8[];
EffEntry * fn_800BD1BC(s32 type, f32 x, f32 y, f32 z);

typedef struct
{
    s32 count;
    const char * messages[SHOP_INFO_LIMIT];
    s32 ids[SHOP_INFO_LIMIT];
    s32 first;
    s32 repeat;
} ShopInfoList;
SIZE_ASSERT(ShopInfoList, 0x10c)

s32 fn_8010C990(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 type = evtGetValue(script, script->pCurData[0]);
    if (itemNameToPtr("yado_item"))
        itemDelete("yado_item");
    s32 id;
    switch (type)
    {
        case 0:
            id = ITEM_ID_USE_SHINABITA_KINOKO;
            break;
        case 1:
            id = ITEM_ID_USE_PICHI_PEACH;
            break;
        case 2:
            id = ITEM_ID_USE_NURU_KINOKO;
            break;
        default:
            id = ITEM_ID_USE_DOKU_KINOKO;
            break;
    }
    ItemEntry * item = itemEntry("yado_item", id, 2, -265.0f, 20.0f, -540.0f, NULL, 0);
    if (item)
        iconFlagOn(item->name, 0x40);
    return EVT_RET_CONTINUE;
}

s32 fn_8010CA6C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    MarioPouchWork * pouch = pouchGetPtr();
    EvtScriptCode * args = script->pCurData;
    const char * endMarker = "enddata";
    s32 index = 0;
    char tag[32];
    while (true)
    {
        sprintf(lbl_804CCCD0, "fortune_teller_%03d", index++);
        const char * message = msgSearch(lbl_804CCCD0);
        if (strstr(message, endMarker))
            break;
        s32 stage;
        for (stage = 0; stage < SHOP_STAGE_COUNT; stage++)
        {
            sprintf(tag, "<!%s>", lbl_803C6FC8[stage]);
            if (strstr(message, tag))
                break;
        }
        if (stage >= evtGetValue(script, GSW(0)))
            break;
    }
    evtSetValue(script, args[0], (s32) lbl_804CCCD0);
    evtSetValue(script, args[1], pouch->level * 5);
    return EVT_RET_CONTINUE;
}

s32 fn_8010CB74(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    if (isFirstCall)
    {
        f32 x = evtGetFloat(script, args[0]);
        f32 y = evtGetFloat(script, args[1]);
        f32 z = evtGetFloat(script, args[2]);
        effSetName(fn_800BD1BC(3, x, y, z), "uranai_magic");
    }
    if (effNameToPtr("uranai_magic"))
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

static inline s32 collectRepeats(EvtEntry * script, ShopInfoList * list, s32 * choices,
                                 s32 seen, s32 repeated)
{
    s32 count = 0;
    for (s32 i = 0; i < list->count; i++)
    {
        if (evtGetValue(script, GSWF(seen + list->ids[i])) &&
            !evtGetValue(script, GSWF(repeated + list->ids[i])))
            choices[count++] = i;
    }
    return count;
}

static inline s32 chooseShopInfo(EvtEntry * script, bool alternate, s32 seen, s32 repeated)
{
    ShopInfoList * list;
    s32 index;
    EvtScriptCode * args = script->pCurData;
    s32 choices[SHOP_INFO_LIMIT];
    char key[128];
    char tag[32];
    index = 0;
    list = (ShopInfoList *) __memAlloc(HEAP_MAP, sizeof(ShopInfoList));
    memset(list, 0, sizeof(ShopInfoList));
    list->count = 0;
    while (true)
    {
        sprintf(key, alternate ? "ura_johoya_code_%02d" : "johoya_code_%02d", index);
        const char * message = msgSearch(key);
        if (strstr(message, "enddata"))
            break;
        s32 stage;
        for (stage = 0; stage < SHOP_STAGE_COUNT; stage++)
        {
            sprintf(tag, "<!%s,", lbl_803C6FC8[stage]);
            if (strstr(message, tag))
                break;
        }
        if (stage >= evtGetValue(script, GSW(0)))
        {
            index++;
            continue;
        }
        list->messages[list->count] = message;
        list->ids[list->count] = index;
        list->count++;
        if (list->count >= SHOP_INFO_LIMIT)
            break;
        index++;
    }

    s32 count = 0;
    s32 i;
    for (i = 0; i < list->count; i++)
    {
        if (!evtGetValue(script, GSWF(seen + list->ids[i])))
            choices[count++] = i;
    }
    if (count)
        list->first = list->ids[choices[0]];
    else
        list->first = -1;

    for (i = 0; i < list->count; i++)
    {
        if (evtGetValue(script, GSWF(seen + list->ids[i])))
            break;
    }
    if (i < list->count)
    {
        count = collectRepeats(script, list, choices, seen, repeated);
        if (count)
        {
            list->repeat = list->ids[choices[rand() % count]];
        }
        else
        {
            for (i = 0; i < list->count; i++)
            {
                if (evtGetValue(script, GSWF(seen + list->ids[i])))
                    evtSetValue(script, GSWF(repeated + list->ids[i]), 0);
            }
            count = collectRepeats(script, list, choices, seen, repeated);
            list->repeat = list->ids[choices[rand() % count]];
        }
    }
    else
    {
        list->repeat = -1;
    }

    // US0 indexes the message array by the original ID, even after filtering.
    evtSetValue(script, args[0], list->first);
    evtSetValue(script, args[1], list->first != -1 ? (s32) list->messages[list->first] : 0);
    evtSetValue(script, args[2], list->repeat);
    evtSetValue(script, args[3], list->repeat != -1 ? (s32) list->messages[list->repeat] : 0);
    __memFree(HEAP_MAP, list);
    return EVT_RET_CONTINUE;
}

static inline s32 readShopInfo(EvtEntry * script, bool alternate)
{
    s32 index;
    EvtScriptCode * args = script->pCurData;
    index = evtGetValue(script, args[0]);
    const char * message = (const char *) evtGetValue(script, args[1]);
    char tag[128];
    char buffer[128];
    s32 value;
    strncpy(buffer, message, 127);
    s32 i;
    char * c;
    for (i = 0, c = buffer; i < 127; c++, i++)
    {
        if (*c == ',')
            *c = ' ';
    }
    buffer[i] = '\0';
    // The original expects a well-formed message with a stage tag and a number.
    sscanf(buffer, "%s %d", tag, &value);
    sprintf(buffer, alternate ? "ura_johoya_title_%02d" : "johoya_title_%02d", index);
    evtSetValue(script, args[2], (s32) msgSearch(buffer));
    evtSetValue(script, args[3], value);
    return EVT_RET_CONTINUE;
}

static inline s32 markShopInfo(EvtEntry * script, s32 seen, s32 repeated)
{
    EvtScriptCode * args = script->pCurData;
    s32 mode = evtGetValue(script, args[0]);
    s32 id = evtGetValue(script, args[1]);
    if (mode == 0)
        evtSetValue(script, GSWF(seen + id), 1);
    else
        evtSetValue(script, GSWF(repeated + id), 1);
    return EVT_RET_CONTINUE;
}

s32 fn_8010CC30(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    return chooseShopInfo(script, false, 25, 58);
}

s32 fn_8010D04C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    return readShopInfo(script, false);
}

s32 fn_8010D13C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    return markShopInfo(script, 25, 58);
}

s32 fn_8010D1C0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    return chooseShopInfo(script, true, 91, 124);
}

s32 fn_8010D5DC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    return readShopInfo(script, true);
}

s32 fn_8010D6CC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    return markShopInfo(script, 91, 124);
}

typedef struct
{
    s32 points;
    s32 itemId;
} ShopReward;
SIZE_ASSERT(ShopReward, 8)

static ShopReward rewards[] = {
    {10, ITEM_ID_USE_INGREDIENTS_OF_SWEET},
    {20, ITEM_ID_USE_HACHIMITU},
    {30, ITEM_ID_USE_BIG_EGG},
    {50, ITEM_ID_USE_ROW_PASTA},
    {70, ITEM_ID_USE_POWERFUL_MEET},
    {100, ITEM_ID_CARD_BOSS_NOKONOKO},
    {150, ITEM_ID_USE_NURU_KINOKO},
    {200, ITEM_ID_USE_GOLD_LEAF},
    {250, ITEM_ID_USE_ULTRA_DRINK},
    {300, ITEM_ID_CARD_KOBURON},
    {-1, -1},
};

s32 evt_shop_get_point_reward(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    ShopReward * reward = rewards;
    MarioPouchWork * pouch = pouchGetPtr();
    s32 i;
    s32 points = pouch->shopPoints;
    u32 collected = pouch->shopPointRewardsCollected;
    for (i = 0; reward->points != -1; i++, reward++)
    {
        if (reward->points <= points && !(collected & (1U << i)))
        {
            evtSetValue(script, args[0], reward->itemId);
            evtSetValue(script, args[1], (s32) msgSearch(itemDataTable[reward->itemId].nameMsg));
            return EVT_RET_CONTINUE;
        }
    }
    evtSetValue(script, args[0], 0);
    return EVT_RET_CONTINUE;
}

s32 evt_shop_set_point_reward_collected(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    ShopReward * reward = rewards;
    MarioPouchWork * pouch = pouchGetPtr();
    s32 i;
    s32 points = pouch->shopPoints;
    u32 collected = pouch->shopPointRewardsCollected;
    for (i = 0; reward->points != -1; i++, reward++)
    {
        if (reward->points <= points && !(collected & (1U << i)))
        {
            pouch->shopPointRewardsCollected |= 1U << i;
            return EVT_RET_CONTINUE;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_shop_get_shop_points(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioPouchWork * pouch = pouchGetPtr();
    evtSetValue(script, args[0], pouch->shopPoints);
    return EVT_RET_CONTINUE;
}

s32 evt_shop_add_shop_point(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioPouchWork * pouch = pouchGetPtr();
    pouch->shopPoints++;
    if (pouch->shopPoints > 300)
        pouch->shopPoints = 300;
    return EVT_RET_CONTINUE;
}

s32 evt_shop_clear_shop_points(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioPouchWork * pouch = pouchGetPtr();
    pouch->shopPoints = 0;
    pouch->shopPointRewardsCollected = 0;
    return EVT_RET_CONTINUE;
}

s32 evt_shop_howzit_select_item(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 mode = evtGetValue(script, args[0]);
    pouchGetPtr();
    if (isFirstCall)
    {
        switch (mode)
        {
            case 0:
                script->tempS[0] = (s32) winMgrSelectEntry((s32) lbl_804CCDD4, 0, 3);
                break;
            case 1:
                script->tempS[0] = (s32) winMgrSelectEntry(2, 0, 1);
                break;
            case 2:
                script->tempS[0] = (s32) winMgrSelectEntry(3, 0, 1);
                break;
            case 3:
                script->tempS[0] = (s32) winMgrSelectEntry(4, 0, 1);
                break;
        }
        spsndSFXOn("SFX_SYS_MENU_OPEN1");
    }
    s32 id = winMgrSelect((WinmgrSelect *) script->tempS[0]);
    if (id == 0)
        return EVT_RET_BLOCK_WEAK;
    s32 index = winMgrSelectGetIndex((WinmgrSelect *) script->tempS[0]);
    winMgrSelectDelete((WinmgrSelect *) script->tempS[0]);
    if (id == -1)
    {
        evtSetValue(script, args[1], -1);
        evtSetValue(script, args[2], -1);
        evtSetValue(script, args[3], -1);
        evtSetValue(script, args[4], -1);
        evtSetValue(script, args[5], -1);
    }
    else
    {
        evtSetValue(script, args[1], index);
        evtSetValue(script, args[2], id);
        evtSetValue(script, args[3], (s32) msgSearch(itemDataTable[id].nameMsg));
        evtSetValue(script, args[4], itemDataTable[id].buyPrice);
        evtSetValue(script, args[5], itemDataTable[id].sellPrice);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_8010DB64(EvtEntry * script, bool isFirstCall);
s32 fn_8010DCBC(EvtEntry * script, bool isFirstCall);

s32 fn_8010DB64(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 * table = (s32 *) evtGetValue(script, script->pCurData[0]);
    u16 * prices = lbl_804CCD50;
    s32 n = 0;
    s32 count = 0;
    while (*table != -1)
    {
        s32 id = *table++;
        lbl_804CCDD4[count++] = id;
        *prices++ = itemDataTable[id].buyPrice;
        if (*table != -1)
            itemDataTable[id].buyPrice = (u16) *table;
        n++;
        table++;
        if (n >= 33)
            __assert2(__FILE__, 1515, "n<33", "アイテムリストが多すぎ\n");
    }
    lbl_804CCDD4[count] = -1;
    table++;
    while (*table != -1)
    {
        s32 id = *table++;
        *prices++ = itemDataTable[id].sellPrice;
        if (*table != -1)
            itemDataTable[id].sellPrice = (u16) *table;
        n++;
        table++;
        if (n >= 33)
            __assert2(__FILE__, 1528, "n<33", "アイテムリストが多すぎ\n");
    }
    return EVT_RET_CONTINUE;
}

s32 fn_8010DCBC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 * table = (s32 *) evtGetValue(script, script->pCurData[0]);
    u16 * prices = lbl_804CCD50;
    s32 n = 0;
    // The restore path advances only for overrides, unlike the save path.
    while (*table != -1)
    {
        s32 id = *table++;
        if (*table != -1)
            itemDataTable[id].buyPrice = *prices++;
        n++;
        table++;
        if (n >= 32)
            __assert2(__FILE__, 1550, "n<32", "アイテムリストが多すぎ\n");
    }
    table++;
    while (*table != -1)
    {
        s32 id = *table++;
        if (*table != -1)
            itemDataTable[id].sellPrice = *prices++;
        n++;
        table++;
        if (n >= 32)
            __assert2(__FILE__, 1561, "n<32", "アイテムリストが多すぎ\n");
    }
    return EVT_RET_CONTINUE;
}

s32 evt_shop_add_charm(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 type = evtGetValue(script, script->pCurData[0]);
    MarioPouchWork * pouch = pouchGetPtr();
    switch (type)
    {
        case 0:
            pouch->charmsRemaining = 5;
            break;
        case 1:
            pouch->charmsRemaining = 10;
            break;
        case 2:
            pouch->charmsRemaining = 15;
            break;
    }
    pouch->killsBeforeNextCharm = irand(50) + 20;
    return EVT_RET_CONTINUE;
}

s32 fn_8010F914(EvtEntry * script, bool isFirstCall);
s32 fn_8010F974(EvtEntry * script, bool isFirstCall);
s32 fn_80110630(EvtEntry * script, bool isFirstCall);

s32 fn_8010DE78(EvtEntry * script, bool isFirstCall);
s32 fn_8010DFCC(EvtEntry * script, bool isFirstCall);
s32 fn_8010E034(EvtEntry * script, bool isFirstCall);
s32 fn_8010E0D8(EvtEntry * script, bool isFirstCall);
s32 fn_8010E11C(EvtEntry * script, bool isFirstCall);
s32 fn_8010E32C(EvtEntry * script, bool isFirstCall);
s32 fn_8010E548(EvtEntry * script, bool isFirstCall);
s32 fn_8010EB74(EvtEntry * script, bool isFirstCall);
s32 fn_8010FEB0(EvtEntry * script, bool isFirstCall);
s32 fn_8011050C(EvtEntry * script, bool isFirstCall);
s32 fn_80110E14(EvtEntry * script, bool isFirstCall);

EffEntry * fn_800BE188(s32 type, f32 x, f32 y, f32 z);

static inline void playShopSound(const char * name, f32 x, f32 y, f32 z)
{
    Vec3 pos = {x, y, z};
    spsndSFXOn_3D(name, &pos);
}

s32 fn_8010DE78(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    if (isFirstCall)
    {
        s32 type = evtGetValue(script, args[0]);
        f32 x = evtGetFloat(script, args[1]);
        f32 y = evtGetFloat(script, args[2]);
        f32 z = evtGetFloat(script, args[3]);
        effSetName(fn_800BD1BC(type, x, y, z), "majinai_magic");
        switch (type)
        {
            case 0:
                playShopSound("SFX_EVT_MAJINAI_SHINE1", x, y, z);
                break;
            case 1:
                playShopSound("SFX_EVT_MAJINAI_SHINE2", x, y, z);
                break;
            case 2:
                playShopSound("SFX_EVT_MAJINAI_SHINE3", x, y, z);
                break;
        }
    }
    return effNameToPtr("majinai_magic") ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 fn_8010DFCC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    evtSetValue(script, args[1], (s32) msgSearch(itemDataTable[id].nameMsg));
    return EVT_RET_CONTINUE;
}

s32 fn_8010E034(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    if (id < ITEM_ID_COOK_START)
    {
        evtSetValue(script, args[1], 0);
        return EVT_RET_CONTINUE;
    }
    if (pouchCheckRecipeKnown(id) == true)
        evtSetValue(script, args[1], 0);
    else
        evtSetValue(script, args[1], 1);
    pouchRegisterRecipeKnown(id);
    return EVT_RET_CONTINUE;
}

static inline void setShopIconFlag(const char * name)
{
    ItemEntry * item = itemNameToPtr(name);
    if (item)
        iconFlagOn(item->name, 0x40);
}

s32 fn_8010E0D8(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    setShopIconFlag("cook_item");
    return EVT_RET_CONTINUE;
}

s32 fn_8010E11C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type;
    switch (evtGetValue(script, args[0]))
    {
        case ITEM_ID_COOK_KINOKO_STEAK:
        case ITEM_ID_COOK_FOREVER:
        case ITEM_ID_COOK_BARBECUE:
        case ITEM_ID_COOK_DOROCY_DINNER:
        case ITEM_ID_COOK_DOROCY_SPECIAL:
        case ITEM_ID_COOK_DOROCY_DELUX:
        case ITEM_ID_COOK_SUGER_HOUSE:
        case ITEM_ID_COOK_KOBUYAKI:
        case ITEM_ID_COOK_JESSY_MORNING:
        case ITEM_ID_COOK_JESSY_LUNCH:
        case ITEM_ID_COOK_MIRACLE_COOK:
            type = 1;
            break;
        case ITEM_ID_COOK_DANGEROUS_COOKING:
        case ITEM_ID_COOK_TRIAL_PAN:
        case ITEM_ID_COOK_FAIL_COOKING1:
        case ITEM_ID_COOK_FAIL_COOKING2:
        case ITEM_ID_COOK_DOUBTFUL_DINNER:
        case ITEM_ID_COOK_GERORIN_FOOD:
        case ITEM_ID_COOK_NORMAL_CHOKO:
            type = 2;
            break;
        default:
            type = 0;
            break;
    }
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    fn_800BE188(type, x, y, z);
    switch (type)
    {
        case 0:
            playShopSound("SFX_EVT_COOKING_HEART_SMALL1", x, y, z);
            break;
        case 1:
            playShopSound("SFX_EVT_COOKING_HEART_BIG1", x, y, z);
            playShopSound("SFX_EVT_COOKING_LIGHT1", x, y, z);
            break;
        case 2:
            playShopSound("SFX_EVT_COOKING_FAILED1", x, y, z);
            break;
    }
    evtSetValue(script, args[4], type);
    return EVT_RET_CONTINUE;
}

s32 fn_8010E32C(EvtEntry * script, bool isFirstCall)
{
    s32 i;
    EvtScriptCode * args = script->pCurData;
    MarioPouchWork * pouch = pouchGetPtr();
    s32 skip = evtGetValue(script, args[0]);
    if (isFirstCall)
    {
        s32 count = 0;
        for (i = 0; i < POUCH_USE_ITEM_MAX; i++)
        {
            if (count == skip)
            {
                skip = -1;
                continue;
            }
            // US0 checks the exclusion again before appending.
            if (pouch->useItem[i] && count != skip)
                lbl_804CCE58[count++] = pouch->useItem[i];
        }
        lbl_804CCE58[count] = -1;
        script->tempS[0] = (s32) winMgrSelectEntry((s32) lbl_804CCE58, 0, 1);
        spsndSFXOn("SFX_SYS_MENU_OPEN1");
    }
    s32 id = winMgrSelect((WinmgrSelect *) script->tempS[0]);
    if (id == 0)
        return EVT_RET_BLOCK_WEAK;
    s32 index = winMgrSelectGetIndex((WinmgrSelect *) script->tempS[0]);
    winMgrSelectDelete((WinmgrSelect *) script->tempS[0]);
    if (id == -1)
    {
        evtSetValue(script, args[1], -1);
        evtSetValue(script, args[2], -1);
    }
    else
    {
        evtSetValue(script, args[1], id);
        evtSetValue(script, args[2], index);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_8010E548(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    ItemData * item = &itemDataTable[id];
    if (pouchGetPtr()->catchCards[id - ITEM_ID_CARD_START] >= 99)
    {
        evtSetValue(script, args[1], 1);
        evtSetValue(script, args[2], (s32) msgSearch(item->nameMsg));
        evtSetValue(script, args[3], (u16) item->iconId - 135);
        evtSetValue(script, args[4], itemDataTable[id].sellPrice);
        return EVT_RET_CONTINUE;
    }
    evtSetValue(script, args[1], 0);
    evtSetValue(script, args[2], (s32) msgSearch(item->nameMsg));
    evtSetValue(script, args[3], (u16) item->iconId - 135);
    evtSetValue(script, args[4], 0);
    return EVT_RET_CONTINUE;
}

// US0 uses the same progression thresholds for bags and Flopside stock.
static inline void cardBonusSeq(s32 progress, s32 & seq)
{
    // US0 assigns 42 twice and repeats the threshold for 73, making 73 unreachable.
    if (progress < 11)
        seq = 0;
    else if (progress < 18)
        seq = 11;
    else if (progress < 29)
        seq = 12;
    else if (progress < 38)
        seq = 13;
    else if (progress < 66)
        seq = 14;
    else if (progress < 77)
        seq = 21;
    else if (progress < 83)
        seq = 22;
    else if (progress < 89)
        seq = 23;
    else if (progress < 101)
        seq = 24;
    else if (progress < 106)
        seq = 31;
    else if (progress < 112)
        seq = 32;
    else if (progress < 118)
        seq = 33;
    else if (progress < 129)
        seq = 34;
    else if (progress < 139)
        seq = 41;
    else if (progress < 150)
        seq = 42;
    else if (progress < 161)
        seq = 42;
    else if (progress < 179)
        seq = 44;
    else if (progress < 187)
        seq = 51;
    else if (progress < 195)
        seq = 52;
    else if (progress < 203)
        seq = 53;
    else if (progress < 225)
        seq = 54;
    else if (progress < 272)
        seq = 61;
    else if (progress < 290)
        seq = 62;
    else if (progress < 291)
        seq = 63;
    else if (progress < 292)
        seq = 64;
    else if (progress < 307)
        seq = 71;
    else if (progress < 328)
        seq = 72;
    else if (progress < 328)
        seq = 73;
    else if (progress < 359)
        seq = 74;
    else if (progress < 371)
        seq = 81;
    else if (progress < 387)
        seq = 82;
    else if (progress < 405)
        seq = 83;
    else if (progress < 421)
        seq = 84;
    else
        seq = 90;
}

static inline u8 cardChance(s32 id, bool bag)
{
    if (bag)
        return itemDataTable[id].cardBagChance;
    return itemDataTable[id].cardShopChance;
}

static inline void addCardWeight(s32 & total, MarioPouchWork * pouch, s32 id, s32 seq,
                                 bool bag)
{
    if (pouch->catchCards[id - ITEM_ID_CARD_START] == 0)
    {
        if (itemDataTable[id].cardShopBonusSeq <= seq)
            total += cardChance(id, bag) * 30;
        else
            total += cardChance(id, bag) * 3;
    }
    else
    {
        if (itemDataTable[id].cardShopBonusSeq <= seq)
            total += cardChance(id, bag) * 10;
        else
            total += cardChance(id, bag);
    }
}

s32 evt_shop_get_card_bag(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    MarioPouchWork * pouch = pouchGetPtr();
    s32 i, count, total, seq;
    u16 candidates[ITEM_ID_CARD_MAX - ITEM_ID_CARD_START];

    if (isFirstCall)
    {
        for (s32 slot = 0; slot < 8; slot++)
            lbl_804CCE88[slot] = ITEM_ID_SPECIAL_CARD_FUKURO;
        lbl_804CCE88[8] = -1;
        script->tempS[0] = (s32) winMgrSelectEntry((s32) lbl_804CCE88, 0, 9);
        spsndSFXOn("SFX_SYS_MENU_OPEN1");
    }
    s32 id = winMgrSelect((WinmgrSelect *) script->tempS[0]);
    if (id == 0)
        return EVT_RET_BLOCK_WEAK;
    winMgrSelectDelete((WinmgrSelect *) script->tempS[0]);
    if (id == -1)
    {
        evtSetValue(script, args[0], -1);
        evtSetValue(script, args[1], -1);
        evtSetValue(script, args[2], -1);
        evtSetValue(script, args[3], -1);
    }
    else
    {
        evtSetValue(script, args[0], id);
        evtSetValue(script, args[1], (s32) msgSearch(itemDataTable[id].nameMsg));
        evtSetValue(script, args[2], itemDataTable[id].buyPrice);
        cardBonusSeq(evtGetValue(script, GSW(0)), seq);
        total = 0;
        count = 0;
        for (i = 0; i < ITEM_ID_CARD_MAX - ITEM_ID_CARD_START; i++)
        {
            if (!itemDataTable[ITEM_ID_CARD_START + i].cardBagChance)
                continue;
            if (itemDataTable[ITEM_ID_CARD_START + i].cardShopBlockDuplicate &&
                pouchCheckCardKnown(ITEM_ID_CARD_START + i))
                continue;
            if (itemDataTable[ITEM_ID_CARD_START + i].cardShopMinGsw0 > evtGetValue(script, GSW(0)))
                continue;
            // The original rechecks the weight after the eligibility calls.
            if (!itemDataTable[ITEM_ID_CARD_START + i].cardBagChance)
                continue;
            addCardWeight(total, pouch, ITEM_ID_CARD_START + i, seq, true);
            candidates[count++] = (u16) (ITEM_ID_CARD_START + i);
        }

        s32 card;
        if (count == 0)
        {
            card = ITEM_ID_CARD_START;
        }
        else
        {
            s32 pick = irand(total - 1);
            s32 weight = 0;
            for (i = 0; i < count; i++)
            {
                id = candidates[i];
                addCardWeight(weight, pouch, id, seq, true);
                if (pick < weight)
                    break;
            }
            card = candidates[i];
        }
        evtSetValue(script, args[3], card);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_8010EB74(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 mode = evtGetValue(script, args[0]);
    pouchGetPtr();
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    findShop(npc);
    if (isFirstCall)
    {
        switch (mode)
        {
            case 0:
                script->tempS[0] = (s32) winMgrSelectEntry((s32) lbl_804CCE88, 0, 9);
                break;
            case 1:
                script->tempS[0] = (s32) winMgrSelectEntry(6, 0, 9);
                break;
        }
        spsndSFXOn("SFX_SYS_MENU_OPEN1");
    }
    s32 id = winMgrSelect((WinmgrSelect *) script->tempS[0]);
    if (id == 0)
        return EVT_RET_BLOCK_WEAK;
    winMgrSelectDelete((WinmgrSelect *) script->tempS[0]);
    if (id == -1)
    {
        evtSetValue(script, args[1], -1);
        evtSetValue(script, args[2], -1);
        evtSetValue(script, args[3], -1);
        evtSetValue(script, args[4], -1);
    }
    else
    {
        ItemData * item = &itemDataTable[id];
        evtSetValue(script, args[1], id);
        evtSetValue(script, args[2], (s32) msgSearch(item->nameMsg));
        evtSetValue(script, args[3], (u16) item->iconId - 135);
        switch (mode)
        {
            case 0:
                evtSetValue(script, args[4], item->buyPrice);
                break;
            case 1:
                evtSetValue(script, args[4], item->sellPrice);
                break;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_shop_init_card_item_flags(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    setShopIconFlag("card_item");
    return EVT_RET_CONTINUE;
}

s32 fn_8010FEB0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    setShopIconFlag("map_item");
    return EVT_RET_CONTINUE;
}

static inline void openShopSelection(EvtEntry * script, s32 * table, u32 flags)
{
    script->tempS[0] = (s32) winMgrSelectEntry((s32) table, 0, flags);
    spsndSFXOn("SFX_SYS_MENU_OPEN1");
}

static inline s32 finishShopSelection(EvtEntry * script, EvtScriptCode * args, s32 id)
{
    if (id == 0)
        return EVT_RET_BLOCK_WEAK;
    winMgrSelectDelete((WinmgrSelect *) script->tempS[0]);
    if (id == -1)
    {
        evtSetValue(script, args[0], -1);
        evtSetValue(script, args[1], -1);
        evtSetValue(script, args[2], -1);
    }
    else
    {
        evtSetValue(script, args[0], id);
        evtSetValue(script, args[1], (s32) msgSearch(itemDataTable[id].nameMsg));
        evtSetValue(script, args[2], itemDataTable[id].buyPrice);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_shop_get_map_info(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    if (isFirstCall)
        openShopSelection(script, lbl_804CCEC8, 5);
    s32 id = winMgrSelect((WinmgrSelect *) script->tempS[0]);
    return finishShopSelection(script, args, id);
}

s32 fn_8011050C(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    if (isFirstCall)
        openShopSelection(script, lbl_804CCF8C, 0x101);
    s32 id = winMgrSelect((WinmgrSelect *) script->tempS[0]);
    return finishShopSelection(script, args, id);
}

s32 fn_80110E14(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    if (isFirstCall)
        openShopSelection(script, lbl_804CCF8C, 0x101);
    s32 id = winMgrSelect((WinmgrSelect *) script->tempS[0]);
    return finishShopSelection(script, args, id);
}

s32 evt_shop_count_cards(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 mode = evtGetValue(script, args[0]);
    MarioPouchWork * pouch = pouchGetPtr();
    s32 count = 0;
    switch (mode)
    {
        case 0:
            for (s32 i = 0; i < SHOP_CARD_LIMIT; i++)
            {
                if (lbl_804CCE88[i] == -1)
                    break;
                count++;
            }
            break;

        case 1:
            for (s32 i = 0; i < ITEM_ID_CARD_MAX - ITEM_ID_CARD_START; i++)
            {
                if (pouch->catchCards[i] != 0)
                    count++;
            }
            break;
    }
    evtSetValue(script, args[1], count);
    return EVT_RET_CONTINUE;
}

// US0 register allocation in the inventory and save paths remains unresolved.
s32 evt_shop_remove_card(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 mode = evtGetValue(script, args[0]);
    s32 id = evtGetValue(script, args[1]);
    MarioPouchWork * pouch = pouchGetPtr();
    s32 i;
    switch (mode)
    {
        case 0:
            pouch->shopCards[id - ITEM_ID_CARD_START]--;
            for (i = 0; i < SHOP_CARD_LIMIT; i++)
            {
                if (lbl_804CCE88[i] == -1 || lbl_804CCE88[i] == id)
                    break;
            }
            if (lbl_804CCE88[i] != -1)
            {
                for (; i < SHOP_CARD_LIMIT; i++)
                    lbl_804CCE88[i] = lbl_804CCE88[i + 1];
            }
            // Fall through to save the current selection.
        case -1:
            for (i = 0; i < SHOP_CARD_LIMIT; i++)
            {
                evtSetValue(script, GSW(25 + i * 2), lbl_804CCE88[i] >> 8);
                evtSetValue(script, GSW(25 + i * 2 + 1), lbl_804CCE88[i] & 0xff);
            }
            break;

        case 1:
            pouch->catchCards[id - ITEM_ID_CARD_START]--;
            if (++pouch->shopCards[id - ITEM_ID_CARD_START] > 99)
                pouch->shopCards[id - ITEM_ID_CARD_START] = 99;
            break;
    }
    return EVT_RET_CONTINUE;
}

// Nonmatching. The stock count uses a different register during the shuffle.
s32 evt_shop_init_flopside_cards(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    MarioPouchWork * pouch;
    s32 i, count, total, limit, seq;
    EvtScriptCode * args;
    u16 candidates[ITEM_ID_CARD_MAX - ITEM_ID_CARD_START];

    pouch = pouchGetPtr();
    args = script->pCurData;

    if (!evtGetValue(script, GSWF(19)))
    {
        for (i = 0; i < ITEM_ID_CARD_MAX - ITEM_ID_CARD_START; i++)
        {
            if (pouch->shopCards[i] &&
                (!itemDataTable[ITEM_ID_CARD_START + i].cardShopBlockDuplicate ||
                 !pouchCheckCardKnown(ITEM_ID_CARD_START + i)))
                pouch->shopCards[i] = 0;
        }

        limit = irand(5) + 10;
        s32 progress = evtGetValue(script, GSW(0));
        cardBonusSeq(progress, seq);
        total = 0;
        count = 0;
        for (i = 0; i < ITEM_ID_CARD_MAX - ITEM_ID_CARD_START; i++)
        {
            if (!itemDataTable[ITEM_ID_CARD_START + i].cardShopChance)
                continue;
            if (itemDataTable[ITEM_ID_CARD_START + i].cardShopBlockDuplicate &&
                pouchCheckCardKnown(ITEM_ID_CARD_START + i))
                continue;
            if (itemDataTable[ITEM_ID_CARD_START + i].cardShopMinGsw0 > progress)
                continue;
            // The original rechecks the weight after the eligibility calls.
            if (!itemDataTable[ITEM_ID_CARD_START + i].cardShopChance)
                continue;
            addCardWeight(total, pouch, ITEM_ID_CARD_START + i, seq, false);
            candidates[count++] = (u16) (ITEM_ID_CARD_START + i);
        }
        if (count == 0)
        {
            lbl_804CCE88[0] = -1;
            evtSetValue(script, args[0], 0);
            return EVT_RET_CONTINUE;
        }

        for (s32 draw = 0; draw < 100; draw++)
        {
            s32 pick = irand(total - 1);
            s32 weight = 0;
            s32 j;
            for (j = 0; j < count; j++)
            {
                addCardWeight(weight, pouch, candidates[j], seq, false);
                if (pick < weight)
                    break;
            }
            s32 index = candidates[j] - ITEM_ID_CARD_START;
            if (!pouch->shopCards[index])
                pouch->shopCards[index]++;
        }

        // Shuffle stocked card indices, then sort the displayed subset by item sort key.
        s32 stocked = 0;
        u16 * next = candidates;
        for (s32 slot = 0; slot < ITEM_ID_CARD_MAX - ITEM_ID_CARD_START; slot++)
        {
            if (pouch->shopCards[slot])
            {
                *next++ = (u16) slot;
                stocked++;
            }
        }
        for (i = 0; i < 1000; i++)
        {
            s32 a = irand(stocked - 1);
            s32 b = irand(stocked - 1);
            u16 temp = candidates[a];
            candidates[a] = candidates[b];
            candidates[b] = temp;
        }
        s32 displayed;
        for (displayed = 0; displayed < stocked; displayed++)
        {
            if (displayed >= limit)
                break;
            lbl_804CCE88[displayed] = candidates[displayed] + ITEM_ID_CARD_START;
        }
        lbl_804CCE88[displayed] = -1;
        for (s32 row = 0; row < displayed - 1; row++)
        {
            for (s32 j = row + 1; j < displayed; j++)
            {
                if ((u16) itemDataTable[lbl_804CCE88[row]].sortValue >
                    (u16) itemDataTable[lbl_804CCE88[j]].sortValue)
                {
                    s32 temp = lbl_804CCE88[row];
                    lbl_804CCE88[row] = lbl_804CCE88[j];
                    lbl_804CCE88[j] = temp;
                }
            }
        }
        evtSetValue(script, args[0], 1);
        evtSetValue(script, GSWF(19), 1);
    }
    else
    {
        for (i = 0; i < SHOP_CARD_LIMIT; i++)
        {
            s32 low = evtGetValue(script, GSW(26 + i * 2));
            s32 high = evtGetValue(script, GSW(25 + i * 2));
            lbl_804CCE88[i] = (high << 8) | low;
            if (lbl_804CCE88[i] == 0xffff)
                break;
        }
        lbl_804CCE88[i] = -1;
        evtSetValue(script, args[0], 0);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_8010F914(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    evtSetValue(script, args[1], itemDataTable[id].buyPrice);
    return EVT_RET_CONTINUE;
}

s32 fn_8010F974(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 id = evtGetValue(script, script->pCurData[0]);
    s32 i;
    for (i = 0; i < SHOP_MAP_LIMIT; i++)
    {
        if (lbl_804CCEC8[i] == -1 || lbl_804CCEC8[i] == id)
            break;
    }
    if (lbl_804CCEC8[i] != -1)
    {
        for (; i < SHOP_MAP_LIMIT; i++)
            lbl_804CCEC8[i] = lbl_804CCEC8[i + 1];
    }
    return EVT_RET_CONTINUE;
}

s32 evt_shop_build_map_table(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 progress = evtGetValue(script, GSW(0));
    s32 * maps;
    s32 limit;
    if (progress < 11)
        limit = 6;
    else if (progress < 66)
        limit = 8;
    else if (progress < 101)
        limit = 9;
    else if (progress < 129)
        limit = 10;
    else if (progress < 179)
        limit = 8;
    else if (progress < 225)
        limit = 9;
    else if (progress < 292)
        limit = 12;
    else if (progress < 359)
        limit = 8;
    else if (progress < 421)
        limit = 11;
    else
        limit = 12;

    if (!evtGetValue(script, GSWF(14)))
        evtSetValue(script, GSW(2), 6);
    if (evtGetValue(script, GSWF(455)))
        limit = evtGetValue(script, GSW(2));
    else
    {
        if (limit < evtGetValue(script, GSW(2)))
            limit = evtGetValue(script, GSW(2));
        evtSetValue(script, GSWF(455), 1);
    }

    maps = lbl_804CCEC8;
    s32 count = 0;
    s32 i = 0;
    while (count < limit)
    {
        if (i >= SHOP_MAP_LIMIT)
            break;
        if (pouchCheckHaveItem(ITEM_ID_MAP_START + i))
        {
            i++;
            continue;
        }
        if (itemDataTable[ITEM_ID_MAP_START + i].cardShopMinGsw0 > evtGetValue(script, GSW(0)))
        {
            i++;
            continue;
        }
        *maps++ = ITEM_ID_MAP_START + i++;
        count++;
    }
    lbl_804CCEC8[count] = -1;
    if (evtGetValue(script, GSW(2)) < count)
        evtSetValue(script, *args++, 1);
    else
        evtSetValue(script, *args++, 0);
    evtSetValue(script, GSW(2), count);
    evtSetValue(script, args[0], count);
    return EVT_RET_CONTINUE;
}

s32 evt_shop_check_all_maps_owned(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    if (pouchCountMapsOwned() == SHOP_MAP_LIMIT)
        evtSetValue(script, args[0], 1);
    else
        evtSetValue(script, args[0], 0);
    return EVT_RET_CONTINUE;
}

typedef struct
{
    s32 itemId;
    s32 unknown_0x4;
    s32 threshold;
} ShopItemRecord;
SIZE_ASSERT(ShopItemRecord, 0xc)

s32 fn_80110630(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    ShopItemRecord * item = (ShopItemRecord *) evtGetValue(script, args[1]);
    ShopItemRecord * items = item;
    s32 i;
    for (i = 0; i < SHOP_ITEM_LIMIT; i++)
    {
        if (lbl_804CCF8C[i] == -1 || lbl_804CCF8C[i] == id)
            break;
    }
    if (lbl_804CCF8C[i] != -1)
    {
        for (; i < SHOP_ITEM_LIMIT; i++)
            lbl_804CCF8C[i] = lbl_804CCF8C[i + 1];
    }
    for (i = 0; i < SHOP_ITEM_LIMIT; i++)
    {
        evtSetValue(script, GSW(4 + i * 2), lbl_804CCF8C[i] >> 8);
        evtSetValue(script, GSW(4 + i * 2 + 1), lbl_804CCF8C[i] & 0xff);
    }

    for (i = 0; item->itemId != -1; item++, i++)
    {
        if (item->itemId == id && !evtGetValue(script, GSWF(157 + i)))
        {
            evtSetValue(script, GSWF(157 + i), 1);
            break;
        }
    }
    for (i = 0; items->itemId != -1; items++, i++)
    {
        if (!evtGetValue(script, GSWF(157 + i)))
            break;
    }
    if (items->itemId == -1)
        evtSetValue(script, args[2], 1);
    else
        evtSetValue(script, args[2], 0);
    return EVT_RET_CONTINUE;
}

s32 evt_shop_remove_item(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    evtGetValue(script, args[1]);
    s32 i;
    for (i = 0; i < SHOP_ITEM_LIMIT; i++)
    {
        if (lbl_804CCF8C[i] == -1 || lbl_804CCF8C[i] == id)
            break;
    }
    if (lbl_804CCF8C[i] != -1)
    {
        for (; i < SHOP_ITEM_LIMIT; i++)
            lbl_804CCF8C[i] = lbl_804CCF8C[i + 1];
    }
    evtSetValue(script, args[2], 0);
    return EVT_RET_CONTINUE;
}

s32 fn_80110080(EvtEntry * script, bool isFirstCall);
s32 fn_801101B4(EvtEntry * script, bool isFirstCall);
s32 fn_801108F0(EvtEntry * script, bool isFirstCall);
s32 fn_80110A74(EvtEntry * script, bool isFirstCall);
s32 fn_80110B18(EvtEntry * script, bool isFirstCall);
s32 fn_80111100(EvtEntry * script, bool isFirstCall);

s32 fn_80110080(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    // Records of item ID, price and progress threshold, as in ShopItemRecord.
    s32 * table = (s32 *) evtGetValue(script, script->pCurData[0]);
    u16 * prices = lbl_804CCD50;
    s32 i, j;
    for (i = 0; i < SHOP_ITEM_LIMIT; i++)
    {
        evtSetValue(script, GSW(4 + i * 2), lbl_804CCF8C[i] >> 8);
        evtSetValue(script, GSW(4 + i * 2 + 1), lbl_804CCF8C[i] & 0xff);
    }

    i = 0;
    while (*table != -1)
    {
        s32 id = *table++;
        for (j = 0; j < i; j++)
        {
            if (lbl_804CCDD4[j] == id)
                break;
        }
        // Only the first copy of a repeated item holds the original price.
        if (j >= i)
            itemDataTable[id].buyPrice = *prices;
        prices++;
        i++;
        table += 2;
        if (i >= 33)
            __assert2(__FILE__, 5693, "n<33", "アイテムリストが多すぎ\n");
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801101B4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    ShopItemRecord * item = (ShopItemRecord *) evtGetValue(script, args[0]);
    s32 * ids;
    s32 i, j;
    if (!evtGetValue(script, GSWF(16)))
    {
        ids = lbl_804CCF8C;
        s32 count;
        bool deferred = false;
        count = 0;
        i = 0;
        while (item->itemId != -1)
        {
            if (i >= 32)
                __assert2(__FILE__, 5717, "i < 32", "露天商のアイテムが３２個超えています\n");
            if (evtGetValue(script, GSWF(157 + i)))
            {
                i++;
                item++;
                continue;
            }
            s32 threshold = item->threshold;
            if (threshold >= evtGetValue(script, GSW(0)))
            {
                deferred = true;
                i++;
                item++;
                continue;
            }
            *ids++ = item->itemId;
            item++;
            count++;
            i++;
        }

        // Shuffle the eligible items, then sort the displayed subset by item sort key.
        if (count > 1)
        {
            for (i = 0; i < 100; i++)
            {
                s32 a = irand(count - 1);
                s32 b = irand(count - 1);
                s32 temp = lbl_804CCF8C[a];
                lbl_804CCF8C[a] = lbl_804CCF8C[b];
                lbl_804CCF8C[b] = temp;
            }
        }
        if (count >= SHOP_ITEM_LIMIT)
        {
            lbl_804CCF8C[SHOP_ITEM_LIMIT] = -1;
            count = SHOP_ITEM_LIMIT;
        }
        else
        {
            lbl_804CCF8C[count] = -1;
        }
        for (i = 0; i < count - 1; i++)
        {
            for (j = i + 1; j < count; j++)
            {
                if ((u16) itemDataTable[lbl_804CCF8C[i]].sortValue >
                    (u16) itemDataTable[lbl_804CCF8C[j]].sortValue)
                {
                    s32 temp = lbl_804CCF8C[i];
                    lbl_804CCF8C[i] = lbl_804CCF8C[j];
                    lbl_804CCF8C[j] = temp;
                }
            }
        }
        evtSetValue(script, args[1], count);
        if (count == 0 && !deferred)
            evtSetValue(script, args[2], 1);
        else
            evtSetValue(script, args[2], 0);
        evtSetValue(script, GSWF(16), 1);
    }
    else
    {
        for (i = 0; i < SHOP_ITEM_LIMIT; i++)
        {
            s32 low = evtGetValue(script, GSW(5 + i * 2));
            s32 high = evtGetValue(script, GSW(4 + i * 2));
            lbl_804CCF8C[i] = (high << 8) | low;
            if (lbl_804CCF8C[i] == 0xffff)
                break;
        }
        lbl_804CCF8C[i] = -1;
        evtSetValue(script, args[1], i);

        for (j = 0; item->itemId != -1; item++, j++)
        {
            if (!evtGetValue(script, GSWF(157 + j)))
                break;
        }
        if (item->itemId == -1)
            evtSetValue(script, args[2], 1);
        else
            evtSetValue(script, args[2], 0);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801108F0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    setShopIconFlag("roten_item");
    return EVT_RET_CONTINUE;
}

s32 fn_80110A74(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    // Records of item ID, price and progress threshold, as in ShopItemRecord.
    s32 * table = (s32 *) evtGetValue(script, script->pCurData[0]);
    u16 * prices = lbl_804CCD50;
    s32 n = 0;
    while (*table != -1)
    {
        s32 id = *table++;
        itemDataTable[id].buyPrice = *prices++;
        n++;
        table += 2;
        if (n >= 33)
            __assert2(__FILE__, 6117, "n<33", "アイテムリストが多すぎ\n");
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80110B18(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    ShopItemRecord * item = (ShopItemRecord *) evtGetValue(script, args[0]);
    s32 * ids;
    s32 i, j;
    s32 progress = evtGetValue(script, GSW(1));
    if (progress >= 100)
        progress -= 100;
    if (!evtGetValue(script, GSWF(23)))
    {
        ids = lbl_804CCF8C;
        s32 count;
        bool deferred = false;
        count = 0;
        i = 0;
        while (item->itemId != -1)
        {
            if (i >= 32)
                __assert2(__FILE__, 6144, "i < 32", "行商人のアイテムが３２個超えています\n");
            if (item->threshold >= progress)
            {
                deferred = true;
                i++;
                item++;
                continue;
            }
            *ids++ = item->itemId;
            item++;
            count++;
            i++;
        }

        // Shuffle the eligible items, then sort the displayed subset by item sort key.
        if (count > 1)
        {
            for (i = 0; i < 100; i++)
            {
                s32 a = irand(count - 1);
                s32 b = irand(count - 1);
                s32 temp = lbl_804CCF8C[a];
                lbl_804CCF8C[a] = lbl_804CCF8C[b];
                lbl_804CCF8C[b] = temp;
            }
        }
        if (count >= SHOP_ITEM_LIMIT)
        {
            lbl_804CCF8C[SHOP_ITEM_LIMIT] = -1;
            count = SHOP_ITEM_LIMIT;
        }
        else
        {
            lbl_804CCF8C[count] = -1;
        }
        evtSetValue(script, args[1], count);
        for (i = 0; i < count - 1; i++)
        {
            for (j = i + 1; j < count; j++)
            {
                if ((u16) itemDataTable[lbl_804CCF8C[i]].sortValue >
                    (u16) itemDataTable[lbl_804CCF8C[j]].sortValue)
                {
                    s32 temp = lbl_804CCF8C[i];
                    lbl_804CCF8C[i] = lbl_804CCF8C[j];
                    lbl_804CCF8C[j] = temp;
                }
            }
        }
        if (count == 0 && !deferred)
            evtSetValue(script, args[2], 1);
        else
            evtSetValue(script, args[2], 0);
        evtSetValue(script, GSWF(23), 1);
    }
    else
    {
        for (i = 0; i < SHOP_ITEM_LIMIT; i++)
        {
            if (lbl_804CCF8C[i] == -1)
                break;
        }
        evtSetValue(script, args[1], i);
        evtSetValue(script, args[2], 0);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80111100(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    setShopIconFlag("roten_item");
    return EVT_RET_CONTINUE;
}

}
