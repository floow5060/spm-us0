// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/item_data.h>
#include <spm/msgdrv.h>

extern "C" {

s32 fn_1_3D8C(EvtEntry * script, bool isFirstCall);

s32 fn_1_3D8C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 itemId = evtGetValue(script, args[0]);
    const char * name = msgSearch(itemDataTable[itemId].nameMsg);
    evtSetValue(script, args[1], (s32) name);
    return EVT_RET_CONTINUE;
}

}
