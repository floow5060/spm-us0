// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mapdrv.h>
#include <spm/eff/eff_spm_hit.h>

extern "C" {

extern const char lbl_1_rodata_246B4[]; // "fire_iwa"

s32 fn_1_1856C(EvtEntry * script, bool isFirstCall);

s32 fn_1_1856C(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    MarioWork * mario = marioGetPtr();
    if (isFirstCall)
    {
        script->tempS[0] = 0;
        script->tempS[1] = (s32) mario->hitObjs2[1];
        script->tempS[2] = 0;
    }
    if (++script->tempS[0] > 90)
    {
        evtSetValue(script, args[0], 1);
        return EVT_RET_CONTINUE;
    }
    if (script->tempS[1] != (s32) mario->hitObjs2[1])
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
    if (script->tempS[0] % 6 == 0 && script->tempS[2] < 6)
    {
        Vec3 pos;
        mapObjGetPos(lbl_1_rodata_246B4, &pos);
        effSpmHitEntry(pos.x, pos.y, pos.z, 1, 0);
    }
    return EVT_RET_BLOCK_WEAK;
}

}
