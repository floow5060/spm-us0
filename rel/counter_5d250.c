// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mario_motion.h>

extern "C" {

s32 fn_1_5D250(EvtEntry * script, bool isFirstCall);

s32 fn_1_5D250(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    MarioWork * mario = marioGetPtr();
    mario->position.x = x;
    mario->position.y = y;
    mario->position.z = z;
    mario->wallMotionAngle = 180.0f;
    marioChgMot(MOT_13);
    return EVT_RET_CONTINUE;
}

}
