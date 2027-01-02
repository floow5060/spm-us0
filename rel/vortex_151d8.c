// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/fairy.h>
#include <spm/effdrv.h>

extern "C" {

extern const f32 lbl_1_rodata_1D548[];
EffEntry * fn_800A59BC(s32 type, f32 x, f32 y, f32 z, f32 scale);

s32 fn_1_151D8(EvtEntry * script, bool isFirstCall);

s32 fn_1_151D8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    FairyEntry * fairy = fairyGetExtra();
    // The shared stage constants at indices 8 and 14 are 10.0f and 1.0f.
    EffEntry * effect = fn_800A59BC(0, fairy->position.x,
                                    lbl_1_rodata_1D548[8] + fairy->position.y,
                                    fairy->position.z, lbl_1_rodata_1D548[14]);
    effSetName(effect, name);
    return EVT_RET_CONTINUE;
}

}
