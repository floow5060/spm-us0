#include <common.h>
#include <spm/evt_seq.h>
#include <spm/seqdrv.h>
#include <msl/string.h>

extern "C" {

s32 fn_8010C6AC(EvtEntry * script, bool isFirstCall);

s32 evt_seq_set_seq(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 seq = evtGetValue(script, args[0]);
    const char * param0 = (const char *) evtGetValue(script, args[1]);
    const char * param1 = (const char *) evtGetValue(script, args[2]);
    seqSetSeq(seq, param0, param1);
    return EVT_RET_BLOCK_WEAK;
}

s32 evt_seq_wait(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 seq = evtGetValue(script, script->pCurData[0]);
    s32 current = seqGetSeq();
    return current != seq ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 fn_8010C6AC(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * map = (const char *) evtGetValue(script, args[0]);
    const char * door = (const char *) evtGetValue(script, args[1]);
    if (isFirstCall)
    {
        if (strcmp(map, "GAMEOVER") == 0)
            seqSetSeq(SEQ_GAMEOVER, NULL, NULL);
        else
            seqSetSeq(SEQ_MAPCHANGE, map, door);
    }
    return EVT_RET_BLOCK_WEAK;
}

}
