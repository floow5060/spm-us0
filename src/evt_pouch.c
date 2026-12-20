#include <common.h>
#include <spm/evt_pouch.h>
#include <spm/mario_pouch.h>

extern "C" {

s32 evt_pouch_set_hp(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchSetHp(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_get_hp(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchGetHp());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_add_hp(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchAddHp(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_get_max_hp(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchGetMaxHp());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_set_max_hp(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchSetMaxHp(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_get_xp(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchGetXp());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_add_xp(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchAddXp(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_set_attack(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchSetAttack(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_get_attack(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchGetAttack());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_add_attack(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchAddAttack(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_set_coins(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchSetCoin(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_get_coins(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchGetCoin());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_add_coins(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchAddCoin(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_add_item(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchAddItem(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_check_have_item(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[1], pouchCheckHaveItem(evtGetValue(script, args[0])));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_remove_item(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchRemoveItem(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_remove_item_idx(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 itemId = evtGetValue(script, args[0]);
    s32 index = evtGetValue(script, args[1]);
    pouchRemoveItemIdx(itemId, index);
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_add_shop_item(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchAddShopItem(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_remove_shop_item(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchRemoveShopItem(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_remove_shop_item_idx(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 itemId = evtGetValue(script, args[0]);
    s32 index = evtGetValue(script, args[1]);
    pouchRemoveShopItemIdx(itemId, index);
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_set_pixl_selected(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchSetPixlSelected(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_count_use_items(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchCountUseItems());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_count_free_shop_items(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchCountShopItems());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_count_shop_items(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], POUCH_SHOP_ITEM_MAX - pouchCountShopItems());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_check_free_use_item(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchCheckFreeUseItem());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_change_char_selectable(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 selectable = evtGetValue(script, args[0]);
    s32 itemId = evtGetValue(script, args[1]);
    if (selectable)
        pouchMakeCharSelectable(itemId);
    else
        pouchMakeCharNotSelectable(itemId);
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_change_pixl_selectable(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 selectable = evtGetValue(script, args[0]);
    s32 itemId = evtGetValue(script, args[1]);
    if (selectable)
        pouchMakePixlSelectable(itemId);
    else
        pouchMakePixlNotSelectable(itemId);
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_get_level(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchGetLevel());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_set_level(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchSetLevel(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_get_next_level_xp(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchGetNextLevelXp());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_get_arcade_tokens(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchGetArcadeTokens());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_set_arcade_tokens(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    pouchSetArcadeTokens(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_get_total_coins_collected(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchGetTotalCoinsCollected());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_get_max_jump_combo(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchGetMaxJumpCombo());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_get_max_stylish_combo(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchGetMaxStylishCombo());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_get_enemies_defeated(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], pouchGetEnemiesDefeated());
    return EVT_RET_CONTINUE;
}

s32 evt_pouch_increment_enemies_defeated(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    pouchSetEnemiesDefeated(pouchGetEnemiesDefeated() + 1);
    return EVT_RET_CONTINUE;
}
}
