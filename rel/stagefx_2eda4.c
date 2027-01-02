// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>

extern "C" {

// Origin and scale in the stage constant pool.
static const f32 lbl_1_rodata_38FB8[] = {0.0f, 1.0f};
EffEntry * fn_800A14F4(f32 x, f32 y, f32 z, f32 scale, s32 variant, s32 limit, s32 interval,
                       s32 arg7);
void fn_800A1684(EffEntry * entry, s32 evtId, const char * name);

s32 fn_1_2EDA4(EvtEntry * script, bool isFirstCall);

s32 fn_1_2EDA4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * effectName = (const char *) evtGetValue(script, args[0]);
    const char * npcName = (const char *) evtGetValue(script, args[1]);
    f32 origin = lbl_1_rodata_38FB8[0];
    f32 scale = lbl_1_rodata_38FB8[1];
    EffEntry * effect = fn_800A14F4(origin, origin, origin, scale, 2, 1, 0, 0);
    fn_800A1684(effect, -1, npcName);
    effSetName(effect, effectName);
    return EVT_RET_CONTINUE;
}

}
