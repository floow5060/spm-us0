// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/effdrv.h>
#include <spm/mario_pouch.h>

extern "C" {

EffEntry * fn_800D19C4(s32 type, s32 xp, s32 multiplier, f32 x, f32 y, f32 z);

s32 fn_1_15764(EvtEntry * script, bool isFirstCall);

s32 fn_1_15764(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    s32 xp = evtGetValue(script, args[3]);
    MarioWork * mp = marioGetPtr();
    s32 multiplier = 1;
    if (mp->statusFlags & 0xc00)
        multiplier = 3;
    pouchAddXp(xp * multiplier);
    fn_800D19C4(1, xp, multiplier, x, y, z);
    return EVT_RET_CONTINUE;
}

}
