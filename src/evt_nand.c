/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/evt_nand.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/nandmgr.h>
#include <spm/spmario.h>

extern "C" {

s32 fn_8023ED38(EvtEntry * script, bool isFirstCall);
s32 fn_8023EDA4(EvtEntry * script, bool isFirstCall);
s32 fn_8023EE10(EvtEntry * script, bool isFirstCall);
s32 fn_8023EE7C(EvtEntry * script, bool isFirstCall);
s32 fn_8023EF14(EvtEntry * script, bool isFirstCall);
s32 fn_8023EF80(EvtEntry * script, bool isFirstCall);
s32 fn_8023F018(EvtEntry * script, bool isFirstCall);
s32 fn_8023F03C(EvtEntry * script, bool isFirstCall);
s32 fn_8023F068(EvtEntry * script, bool isFirstCall);
s32 fn_8023F098(EvtEntry * script, bool isFirstCall);

// Asynchronous commands return the result code through an event variable.

s32 fn_8023ED38(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    if (isFirstCall)
        nandWriteBanner();
    if (nandIsExec())
        return EVT_RET_BLOCK_WEAK;
    evtSetValue(script, args[0], nandGetCode());
    return EVT_RET_CONTINUE;
}

s32 fn_8023EDA4(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    if (isFirstCall)
        nandCheck();
    if (nandIsExec())
        return EVT_RET_BLOCK_WEAK;
    evtSetValue(script, args[0], nandGetCode());
    return EVT_RET_CONTINUE;
}

s32 fn_8023EE10(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    if (isFirstCall)
        nandWriteAllSaves();
    if (nandIsExec())
        return EVT_RET_BLOCK_WEAK;
    evtSetValue(script, args[0], nandGetCode());
    return EVT_RET_CONTINUE;
}

// Save file -1 is the current one.
s32 fn_8023EE7C(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 saveId = evtGetValue(script, args[0]);
    if (isFirstCall)
    {
        if (saveId == -1)
            nandWriteSave(gp->saveFileId);
        else
            nandWriteSave(saveId);
    }
    if (nandIsExec())
        return EVT_RET_BLOCK_WEAK;
    evtSetValue(script, args[1], nandGetCode());
    return EVT_RET_CONTINUE;
}

s32 fn_8023EF14(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    if (isFirstCall)
        nandWriteBannerLoadAllSaves();
    if (nandIsExec())
        return EVT_RET_BLOCK_WEAK;
    evtSetValue(script, args[0], nandGetCode());
    return EVT_RET_CONTINUE;
}

s32 fn_8023EF80(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 saveId = evtGetValue(script, args[0]);
    if (isFirstCall)
    {
        if (saveId == -1)
            nandDeleteSave(gp->saveFileId);
        else
            nandDeleteSave(saveId);
    }
    if (nandIsExec())
        return EVT_RET_BLOCK_WEAK;
    evtSetValue(script, args[1], nandGetCode());
    return EVT_RET_CONTINUE;
}

s32 fn_8023F018(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    returnToWiiMenu();
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_8023F03C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    nandUpdateSave(gp->saveFileId);
    return EVT_RET_CONTINUE;
}

s32 fn_8023F068(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    nandClearSave(evtGetValue(script, args[0]));
    return EVT_RET_CONTINUE;
}

s32 fn_8023F098(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 sourceId = evtGetValue(script, args[0]);
    s32 destId = evtGetValue(script, args[1]);
    nandCopySave(sourceId, destId);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_8023F0F4

}
