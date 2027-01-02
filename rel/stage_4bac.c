// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>

extern "C" {

s32 fn_1_4BAC(EvtEntry * script, bool isFirstCall);

s32 fn_1_4BAC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    BOOL zCheck = !(mp->position.z > -1150.0f);
    evtSetValue(script, args[0], zCheck);
    return EVT_RET_CONTINUE;
}

}
