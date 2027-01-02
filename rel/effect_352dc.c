// US0 REL text fragment. The original source file boundary is unknown.
// These commands require the named effect to be active.
#include <common.h>
#include <evt_cmd.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

void fn_800956D8(EffEntry * entry, s32 mode);
void fn_80095590(EffEntry * entry, f32 value);
void fn_80095674(EffEntry * entry, bool stop, bool hide, bool hideTimers, bool clearColour);

s32 fn_1_352DC(EvtEntry * script, bool isFirstCall);
s32 fn_1_35340(EvtEntry * script, bool isFirstCall);
s32 fn_1_353AC(EvtEntry * script, bool isFirstCall);

s32 fn_1_352DC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 mode = evtGetValue(script, args[1]);
    fn_800956D8(effNameToPtr(name), mode);
    return EVT_RET_CONTINUE;
}

s32 fn_1_35340(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 scale = evtGetFloat(script, args[1]);
    fn_80095590(effNameToPtr(name), scale);
    return EVT_RET_CONTINUE;
}

s32 fn_1_353AC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    fn_80095674(effNameToPtr(name), true, false, false, false);
    return EVT_RET_CONTINUE;
}

}
