// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>

extern "C" {

extern const f32 lbl_1_rodata_244C0[];

s32 fn_1_17A78(EvtEntry * script, bool isFirstCall);
s32 fn_1_17B2C(EvtEntry * script, bool isFirstCall);
s32 fn_1_17BB4(EvtEntry * script, bool isFirstCall);

s32 fn_1_17A78(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 clearFlag = evtGetValue(script, args[0]);
    NPCWork * work = npcGetWorkPtr();
    s32 i;
    NPCEntry * npc = work->entries;
    if (clearFlag)
    {
        for (i = 0; i < work->num; i++, npc++)
        {
            if (npc->unknown_0x35c & 1)
                npc->flagC &= ~0x10000000;
        }
    }
    else
    {
        for (i = 0; i < work->num; i++, npc++)
        {
            if (npc->unknown_0x35c & 1)
                npc->flagC |= 0x10000000;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_1_17B2C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCWork * work = npcGetWorkPtr();
    NPCEntry * npc = work->entries;
    const char * name = NULL;
    for (s32 i = 0; i < work->num; i++, npc++)
    {
        if ((npc->unknown_0x35c & 1) && npc->tribeId == 117)
        {
            name = npc->name;
            break;
        }
    }
    evtSetValue(script, args[0], (s32) name);
    return EVT_RET_CONTINUE;
}

s32 fn_1_17BB4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = npcNameToPtr_NoAssert(name);
    if (npc != NULL)
    {
        for (s32 row = 0; row < 3; row++)
        {
            for (s32 col = 0; col < 4; col++)
                npc->m_Anim.transform[row][col] = lbl_1_rodata_244C0[0];
        }
    }
    return EVT_RET_CONTINUE;
}

}
