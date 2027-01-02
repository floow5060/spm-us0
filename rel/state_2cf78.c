// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/turn_battle.h>
#include <spm/item_data.h>
#include <spm/msgdrv.h>

extern "C" {

s32 fn_80028658();

s32 fn_1_2CF78(EvtEntry * script, bool isFirstCall);
s32 fn_1_2CFB8(EvtEntry * script, bool isFirstCall);
s32 fn_1_2CFF0(EvtEntry * script, bool isFirstCall);

s32 fn_1_2CF78(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 amount = evtGetValue(script, args[0]);
    lbl_1_bss_920->unknown_0x94 += amount;
    return EVT_RET_CONTINUE;
}

s32 fn_1_2CFB8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], lbl_1_bss_920->unknown_0x94);
    return EVT_RET_CONTINUE;
}

s32 fn_1_2CFF0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 itemId = fn_80028658();
    const char * name = msgSearch(itemDataTable[itemId].nameMsg);
    evtSetValue(script, args[0], (s32) name);
    evtSetValue(script, args[1], itemId);
    return EVT_RET_CONTINUE;
}

}
