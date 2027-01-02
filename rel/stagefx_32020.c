// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>
#include <spm/evt_npc.h>

extern "C" {

s32 fn_1_32020(EvtEntry * script, bool isFirstCall);

s32 fn_1_32020(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = evtNpcNameToPtr(script, "me");
    evtSetFloat(script, args[0], npc->moveSpeed);
    return EVT_RET_CONTINUE;
}

}
