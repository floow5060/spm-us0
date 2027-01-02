// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario_pouch.h>
#include <spm/item_data_ids.h>

extern "C" {

extern s32 lbl_1_bss_2B8[4];

s32 fn_1_1769C(EvtEntry * script, bool isFirstCall);

s32 fn_1_1769C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 tablets[] = {ITEM_ID_KEY_STG5_SEKIBAN1, ITEM_ID_KEY_STG5_SEKIBAN2,
                     ITEM_ID_KEY_STG5_SEKIBAN3, ITEM_ID_NULL};
    s32 * item;
    s32 * out = lbl_1_bss_2B8;
    EvtScriptCode * args = script->pCurData;
    s32 count = 0;
    for (item = tablets; *item != ITEM_ID_NULL; item++)
    {
        if (pouchCheckHaveItem(*item))
        {
            *out++ = *item;
            count++;
        }
    }
    lbl_1_bss_2B8[count] = -1;
    evtSetValue(script, args[0], count);
    return EVT_RET_CONTINUE;
}

}
