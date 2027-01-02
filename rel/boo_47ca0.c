// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

s32 fn_1_47CA0(EvtEntry * script, bool isFirstCall);
s32 fn_1_47E40(EvtEntry * script, bool isFirstCall);
s32 fn_1_47F20(EvtEntry * script, bool isFirstCall);

s32 fn_1_47CA0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 state = evtGetValue(script, args[0]);
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    BooGameType * type = &lbl_1_data_160678[entry->type];
    entry->state = state;
    EvtScriptCode * code;
    switch (state)
    {
        case 1:
            code = type->script1;
            break;
        case 4:
            code = type->script4;
            break;
        case 5:
            code = type->script5;
            break;
        // State 3 is selected by both wait commands and uses the default script.
        case 3:
        default:
            code = type->defaultScript;
            break;
    }
    EvtEntry * child = evtEntry(code, 0, 0x20);
    child->tempS[0] = entry->id;
    entry->scriptId = child->id;
    return EVT_RET_CONTINUE;
}

s32 fn_1_47E40(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    entry->flags |= 0x8000;
    return EVT_RET_CONTINUE;
}

s32 fn_1_47F20(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 out = args[0];
    BooGameEntry * entry = findBooGameEntry(script->tempS[0]);
    evtSetValue(script, out, entry->unknown_0x14);
    return EVT_RET_CONTINUE;
}

}
