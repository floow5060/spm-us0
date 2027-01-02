// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>
#include <spm/evt_npc.h>
#include <spm/windowdrv.h>

extern "C" {

void fn_800B6B44();

s32 fn_1_51DC(EvtEntry * script, bool isFirstCall);
s32 fn_1_5268(EvtEntry * script, bool isFirstCall);
s32 fn_1_528C(EvtEntry * script, bool isFirstCall);

s32 fn_1_51DC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->unknown_0x3c8 = value;
    return EVT_RET_CONTINUE;
}

s32 fn_1_5268(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    (void) script;
    fn_800B6B44();
    return EVT_RET_CONTINUE;
}

s32 fn_1_528C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 alpha = evtGetValue(script, args[0]);
    WindowEntry * window = windowGetPointer(script->printWindowId);
    window->alpha = (s16) alpha;
    return EVT_RET_CONTINUE;
}

}
