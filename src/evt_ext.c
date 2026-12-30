#include <common.h>
#include <evt_cmd.h>
#include <spm/extdrv.h>

extern "C" {

s32 fn_800E7118(EvtEntry * script, bool isFirstCall);
s32 fn_800E71A8(EvtEntry * script, bool isFirstCall);

s32 fn_800E7118(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 count = evtGetValue(script, args[0]);
    ExtPoseDef * defs = (ExtPoseDef *) evtGetValue(script, args[1]);
    ExtCallback * init = (ExtCallback *) evtGetValue(script, args[2]);
    ExtCallback * update = (ExtCallback *) evtGetValue(script, args[3]);
    ExtCallback * display = (ExtCallback *) evtGetValue(script, args[4]);
    fn_80064A58(count, defs, init, update, display);
    return EVT_RET_CONTINUE;
}

s32 fn_800E71A8(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fn_80065200();
    return EVT_RET_CONTINUE;
}

}
