// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <msl/string.h>
#include <spm/hitdrv.h>
#include <spm/mario_motion.h>

extern "C" {

s32 fn_1_9FDC(EvtEntry * script, bool isFirstCall);
s32 fn_1_A18C(EvtEntry * script, bool isFirstCall);

s32 fn_1_9FDC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name2d = (const char *) evtGetValue(script, args[0]);
    const char * name3d = (const char *) evtGetValue(script, args[1]);
    MarioWork * mp = marioGetPtr();
    if (mp->motionId == MOT_CHAR_CHANGE || mp->motionId == MOT_FAIRY_CHANGE ||
        mp->motionId == MOT_FLIP)
        return EVT_RET_BLOCK_WEAK;
    if (mp->motionId == MOT_CARRIE_MOUNT || mp->motionId == MOT_CARRIE_DISMOUNT ||
        mp->motionId == MOT_35)
        return EVT_RET_BLOCK_WEAK;
    if (marioKeyOffChk() || marioCtrlOffChk())
        return EVT_RET_BLOCK_WEAK;
    if (mp->motionId == MOT_BOTTOMLESS)
    {
        evtSetValue(script, args[2], 0);
        return EVT_RET_CONTINUE;
    }
    if (mp->miscFlags & 0x4000)
    {
        evtSetValue(script, args[2], 0);
        return EVT_RET_CONTINUE;
    }
    if (mp->miscFlags & 0x800000)
    {
        evtSetValue(script, args[2], 0);
        return EVT_RET_CONTINUE;
    }

    s32 i;
    for (i = 0; i < mp->numHitObjRideArray; i++)
    {
        if (mp->hitObjRideArray[i] &&
            (!strcmp(name2d, hitGetName(mp->hitObjRideArray[i])) ||
             !strcmp(name3d, hitGetName(mp->hitObjRideArray[i]))))
            break;
    }
    if (i < mp->numHitObjRideArray)
    {
        evtSetValue(script, args[2], 1);
        return EVT_RET_CONTINUE;
    }
    evtSetValue(script, args[2], 0);
    return EVT_RET_CONTINUE;
}

s32 fn_1_A18C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name2d = (const char *) evtGetValue(script, args[0]);
    const char * name3d = (const char *) evtGetValue(script, args[1]);
    MarioWork * mp = marioGetPtr();
    if (!fn_80146528())
        return EVT_RET_BLOCK_WEAK;
    if (mp->motionId == MOT_CARRIE_MOUNT || mp->motionId == MOT_CARRIE_DISMOUNT)
        return EVT_RET_BLOCK_WEAK;
    if (mp->miscFlags & 0x4000)
    {
        evtSetValue(script, args[2], 0);
        evtSetValue(script, LW(9), 0);
        return EVT_RET_CONTINUE;
    }
    if (mp->miscFlags & 0x800000)
    {
        evtSetValue(script, args[2], 0);
        evtSetValue(script, LW(9), 0);
        return EVT_RET_CONTINUE;
    }

    s32 i;
    for (i = 0; i < mp->numHitObjRideArray; i++)
    {
        if (mp->hitObjRideArray[i] &&
            (!strcmp(name2d, hitGetName(mp->hitObjRideArray[i])) ||
             !strcmp(name3d, hitGetName(mp->hitObjRideArray[i]))))
            break;
    }
    // LW(9) keeps the ride active for ten more checks after contact ends.
    if (i < mp->numHitObjRideArray)
    {
        evtSetValue(script, args[2], 1);
        evtSetValue(script, LW(9), 10);
        return EVT_RET_CONTINUE;
    }
    if (evtGetValue(script, LW(9)) > 0)
    {
        evtSetValue(script, args[2], 1);
        evtSetValue(script, LW(9), evtGetValue(script, LW(9)) - 1);
        return EVT_RET_CONTINUE;
    }
    evtSetValue(script, args[2], 0);
    evtSetValue(script, LW(9), 0);
    return EVT_RET_CONTINUE;
}

}
