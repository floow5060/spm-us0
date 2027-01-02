// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/animdrv.h>
#include <spm/evt_npc.h>
#include <spm/mobjdrv.h>
#include <spm/npcdrv.h>

extern "C" {

s32 fn_1_B34(EvtEntry * script, bool isFirstCall);
s32 fn_1_BC8(EvtEntry * script, bool isFirstCall);

s32 fn_1_B34(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 clear = evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc)
    {
        if (clear)
            animPoseSetMaterialFlagOff(npc->m_Anim.m_nPoseId, 0x60000000);
        else
            animPoseSetMaterialFlagOn(npc->m_Anim.m_nPoseId, 0x60000000);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_1_BC8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 clear = evtGetValue(script, args[1]);
    MobjEntry * object = mobjNameToPtrNoAssert(name);
    if (object)
    {
        if (clear)
            animPoseSetMaterialFlagOff(object->animPoseId, 0x60000000);
        else
            animPoseSetMaterialFlagOn(object->animPoseId, 0x60000000);
    }
    return EVT_RET_CONTINUE;
}

}
