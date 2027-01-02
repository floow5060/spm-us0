// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>

extern "C" {

s32 fn_1_2F134(EvtEntry * script, bool isFirstCall);

s32 fn_1_2F134(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == MOT_BOTTOMLESS)
    {
        evtSetFloat(script, args[0], mp->respawnPosition.x);
        evtSetFloat(script, args[1], mp->respawnPosition.y);
        evtSetFloat(script, args[2], mp->respawnPosition.z);
    }
    else
    {
        evtSetFloat(script, args[0], mp->position.x);
        evtSetFloat(script, args[1], mp->position.y);
        evtSetFloat(script, args[2], mp->position.z);
    }
    return EVT_RET_CONTINUE;
}

}
