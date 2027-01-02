// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>

extern "C" {

EffEntry * fn_800950D8(s32 type, f32 x, f32 y, f32 z);
void fn_80095590(EffEntry * entry, f32 value);
void fn_80095654(EffEntry * entry, bool enable);
void fn_80095674(EffEntry * entry, bool stop, bool hide, bool hideTimers, bool clearColour);

s32 fn_1_38868(EvtEntry * script, bool isFirstCall);

s32 fn_1_38868(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 type = evtGetValue(script, args[1]);
    EffEntry * heart = fn_800950D8(type, 0.0f, 0.0f, 0.0f);
    fn_80095674(heart, true, true, true, true);
    fn_80095590(heart, 0.0f);
    fn_80095654(heart, true);
    effSetName(heart, name);
    return EVT_RET_CONTINUE;
}

}
