// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/item_data_ids.h>
#include <spm/mario_pouch.h>

extern "C" {

extern s32 lbl_1_bss_930[8];

s32 fn_1_2E1B8(EvtEntry * script, bool isFirstCall);

s32 fn_1_2E1B8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 count = 0;
    if (pouchCheckHaveItem(ITEM_ID_USE_STG7_BLUE_FRUITS))
        lbl_1_bss_930[count++] = ITEM_ID_USE_STG7_BLUE_FRUITS;
    if (pouchCheckHaveItem(ITEM_ID_USE_STG7_ORANGE_FRUITS))
        lbl_1_bss_930[count++] = ITEM_ID_USE_STG7_ORANGE_FRUITS;
    if (pouchCheckHaveItem(ITEM_ID_USE_STG7_RED_FRUITS))
        lbl_1_bss_930[count++] = ITEM_ID_USE_STG7_RED_FRUITS;
    if (pouchCheckHaveItem(ITEM_ID_USE_STG7_PINK_FRUITS))
        lbl_1_bss_930[count++] = ITEM_ID_USE_STG7_PINK_FRUITS;
    if (pouchCheckHaveItem(ITEM_ID_USE_STG7_BLACK_FRUITS))
        lbl_1_bss_930[count++] = ITEM_ID_USE_STG7_BLACK_FRUITS;
    lbl_1_bss_930[count] = -1;
    evtSetValue(script, args[0], count);
    return EVT_RET_CONTINUE;
}

}
