// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>

extern "C" {

s32 fn_1_10244(EvtEntry * script, bool isFirstCall);

s32 fn_1_10244(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    MarioWork * mp = marioGetPtr();
    if (isFirstCall)
    {
        script->tempS[0] = 0;
        script->tempS[1] = (s32) mp->hitObjs2[1];
        script->tempS[2] = 0;
    }
    if (++script->tempS[0] > 60)
    {
        evtSetValue(script, args[0], 1);
        return EVT_RET_CONTINUE;
    }
    if (script->tempS[1] != (s32) mp->hitObjs2[1])
    {
        if (++script->tempS[2] > 30)
        {
            evtSetValue(script, args[0], 0);
            return EVT_RET_CONTINUE;
        }
    }
    else
    {
        script->tempS[2] = 0;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
