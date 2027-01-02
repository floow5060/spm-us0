// US0 REL text fragment. The original source file boundary is unknown.
// These commands require the named effect to be active.
#include <common.h>
#include <evt_cmd.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>

extern "C" {

void fn_80095590(EffEntry * entry, f32 value);

s32 fn_1_CBEC(EvtEntry * script, bool isFirstCall);

s32 fn_1_CBEC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 scale = evtGetFloat(script, args[1]);
    fn_80095590(effNameToPtr(name), scale);
    return EVT_RET_CONTINUE;
}

}
