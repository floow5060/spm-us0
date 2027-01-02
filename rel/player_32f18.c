// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>

extern "C" {

s32 fn_1_32F18(EvtEntry * script, bool isFirstCall);

s32 fn_1_32F18(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 minY = evtGetFloat(script, args[1]);
    f32 maxY = evtGetFloat(script, args[2]);
    s32 direction = evtGetValue(script, args[3]);
    MarioWork * mp = marioGetPtr();
    if (isFirstCall)
        script->tempF[0] = mp->position.x;
    if (direction > 0)
    {
        if (mp->position.y > minY && mp->position.y < maxY &&
            mp->position.x > x && script->tempF[0] < x)
            return EVT_RET_CONTINUE;
    }
    else
    {
        if (mp->position.y > minY && mp->position.y < maxY &&
            mp->position.x < x && script->tempF[0] > x)
            return EVT_RET_CONTINUE;
    }
    script->tempF[0] = mp->position.x;
    return EVT_RET_BLOCK_WEAK;
}

}
