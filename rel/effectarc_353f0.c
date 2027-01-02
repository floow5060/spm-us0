// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>

extern "C" {

extern const f32 lbl_1_rodata_431D8[];
EffEntry * fn_8009A6F0(f32 x, f32 y, f32 z);
void fn_8009A978(EffEntry * entry, s32 evtId, const char * name);

s32 fn_1_353F0(EvtEntry * script, bool isFirstCall);

s32 fn_1_353F0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 zero = lbl_1_rodata_431D8[3];
    EffEntry * entry = fn_8009A6F0(zero, zero, zero);
    fn_8009A978(entry, script->id, name);
    effSetName(entry, name);
    return EVT_RET_CONTINUE;
}

}
