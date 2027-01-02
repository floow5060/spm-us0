// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <wii/mtx.h>

extern "C" {

s32 fn_1_22054(EvtEntry * script, bool isFirstCall);

s32 fn_1_22054(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 row = evtGetValue(script, args[0]);
    s32 column = evtGetValue(script, args[1]);
    Vec3 (*points)[10] = (Vec3 (*)[10]) evtGetValue(script, GW(10));
    evtSetFloat(script, args[2], points[row][column].x);
    evtSetFloat(script, args[3], points[row][column].y);
    evtSetFloat(script, args[4], points[row][column].z);
    return EVT_RET_CONTINUE;
}

}
