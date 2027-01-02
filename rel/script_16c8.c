// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/animdrv.h>
#include <spm/mobjdrv.h>
#include <spm/npcdrv.h>

extern "C" {

s32 fn_1_16C8(EvtEntry * script, bool isFirstCall);
s32 fn_1_1738(EvtEntry * script, bool isFirstCall);

s32 fn_1_16C8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = npcNameToPtr_NoAssert(name);
    if (npc)
    {
        if (npc->m_Anim.m_nPoseId != -1)
            animPoseSetMaterialFlagOn(npc->m_Anim.m_nPoseId, 0x20000000);
        npc->flag8 &= ~0x40000000;
        npc->flagC |= 0x1000000;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_1_1738(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    MobjEntry * object = mobjNameToPtrNoAssert(name);
    if (object)
    {
        if (object->animPoseId != -1)
            animPoseSetMaterialFlagOn(object->animPoseId, 0x20000000);
        object->flag4 |= 0x2000;
    }
    return EVT_RET_CONTINUE;
}

}
