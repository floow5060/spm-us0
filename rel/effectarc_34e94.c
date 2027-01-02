// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>

extern "C" {

extern const f32 lbl_1_rodata_431D8[];
EffEntry * fn_800950D8(s32 type, f32 x, f32 y, f32 z);
void fn_80095674(EffEntry * entry, bool stop, bool hide, bool hideTimers, bool clearColour);

s32 fn_1_34E94(EvtEntry * script, bool isFirstCall);
s32 fn_1_34EF0(EvtEntry * script, bool isFirstCall);

s32 fn_1_34E94(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 zero = lbl_1_rodata_431D8[3];
    EffEntry * entry = fn_800950D8(16, zero, zero, zero);
    effSetName(entry, name);
    return EVT_RET_CONTINUE;
}

s32 fn_1_34EF0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 type = evtGetValue(script, args[1]);
    f32 zero = lbl_1_rodata_431D8[3];
    EffEntry * entry = fn_800950D8(type, zero, zero, zero);
    fn_80095674(entry, false, false, true, false);
    effSetName(entry, name);
    return EVT_RET_CONTINUE;
}

}
