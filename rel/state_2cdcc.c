// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/turn_battle.h>
#include <spm/item_data.h>

extern "C" {

s32 fn_1_2CDCC(EvtEntry * script, bool isFirstCall);
s32 fn_1_2CEB0(EvtEntry * script, bool isFirstCall);

s32 fn_1_2CDCC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    if (lbl_1_bss_920->playerFlags & 0x8000)
    {
        evtSetValue(script, args[1], 0);
        return EVT_RET_CONTINUE;
    }
    if (!(lbl_1_bss_920->playerFlags & (1 << index)))
    {
        evtSetValue(script, args[1], 0);
        return EVT_RET_CONTINUE;
    }
    lbl_1_bss_920->statusTurns[index]--;
    if (lbl_1_bss_920->statusTurns[index] > 0)
    {
        evtSetValue(script, args[1], 1);
        return EVT_RET_CONTINUE;
    }
    evtSetValue(script, args[1], 2);
    return EVT_RET_CONTINUE;
}

s32 fn_1_2CEB0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 itemId = evtGetValue(script, args[0]);
    s32 bonus = evtGetValue(script, args[1]);
    if (itemId == ITEM_ID_COOK_TRIAL_PAN)
    {
        evtSetValue(script, args[2], (u16) itemDataTable[itemId].hpGain);
        evtSetValue(script, args[3], itemDataTable[itemId].xpGain + bonus * 100);
    }
    else
    {
        evtSetValue(script, args[2], (u16) itemDataTable[itemId].hpGain);
        evtSetValue(script, args[3], itemDataTable[itemId].xpGain);
    }
    return EVT_RET_CONTINUE;
}

}
