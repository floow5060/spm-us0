// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/camdrv.h>

extern "C" {

s32 fn_1_17158(EvtEntry * script, bool isFirstCall);

s32 fn_1_17158(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    CamEntry * camera = camGetPtr(CAM_ID_2D);
    evtSetValue(script, args[0], (camera->flag & CAMFLAG_16_9) != 0);
    return EVT_RET_CONTINUE;
}

}
