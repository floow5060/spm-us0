// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/spmario.h>
#include <spm/mapdrv.h>
#include <msl/string.h>

extern "C" {

extern const char lbl_1_rodata_9994[];
extern const f32 lbl_1_rodata_9A3C[];

enum { MAC_07 = 35, HEART_01 = 42, MAC_12 = 51, HEART = 58 };
enum { HEART_Y = 2, MAC_07_Z, MAC_12_Z };

s32 fn_1_6328(EvtEntry * script, bool isFirstCall);

s32 fn_1_6328(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * map = gp->mapName;
    EvtScriptCode * args = script->pCurData;
    Vec3 pos;
    if (strcmp(map, lbl_1_rodata_9994 + MAC_07) == 0)
    {
        mapObjGetPos(lbl_1_rodata_9994 + HEART_01, &pos);
        pos.y = lbl_1_rodata_9A3C[HEART_Y];
        pos.z = lbl_1_rodata_9A3C[MAC_07_Z];
    }
    else if (strcmp(map, lbl_1_rodata_9994 + MAC_12) == 0)
    {
        mapObjGetPos(lbl_1_rodata_9994 + HEART_01, &pos);
        pos.y = lbl_1_rodata_9A3C[HEART_Y];
        pos.z = lbl_1_rodata_9A3C[MAC_12_Z];
    }
    else
        mapObjGetPos(lbl_1_rodata_9994 + HEART, &pos);

    evtSetFloat(script, args[0], pos.x);
    evtSetFloat(script, args[1], pos.y);
    evtSetFloat(script, args[2], pos.z);
    return EVT_RET_CONTINUE;
}

}
