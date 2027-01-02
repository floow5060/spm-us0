// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>
#include <spm/effdrv.h>

extern "C" {

extern const char lbl_1_rodata_30F8[]; // "heart_app_kira" at offset 668
extern const f32 lbl_1_rodata_3478[]; // Effect extents 25, 25 and 10
EffEntry * fn_800AFBD4(s32 type);
void fn_800AFCE8(EffEntry * entry, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);

s32 fn_1_1498(EvtEntry * script, bool isFirstCall);

s32 fn_1_1498(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    Vec3 pos;
    mapObjGetPos(name, &pos);
    EffEntry * entry = fn_800AFBD4(5);
    fn_800AFCE8(entry, pos.x, pos.y, pos.z, lbl_1_rodata_3478[12], lbl_1_rodata_3478[12],
                lbl_1_rodata_3478[13]);
    effSetName(entry, lbl_1_rodata_30F8 + 668);
    return EVT_RET_CONTINUE;
}

}
