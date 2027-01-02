// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>
#include <spm/evt_npc.h>

extern "C" {

s32 fn_1_3C74(EvtEntry * script, bool isFirstCall);

s32 fn_1_3C74(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->unknown_0x3c8 = value;
    return EVT_RET_CONTINUE;
}

}
