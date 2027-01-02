// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/camdrv.h>
#include <spm/seqdrv.h>

extern "C" {

s32 fn_1_349F8(EvtEntry * script, bool isFirstCall);

s32 fn_1_349F8(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    CamEntry * cam = camGetPtr(marioGetPtr()->camId);
    if (seqGetSeq() != SEQ_GAME)
        return EVT_RET_CONTINUE;
    if (cam->projectionType != GX_ORTHOGRAPHIC)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

}
