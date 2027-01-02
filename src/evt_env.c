/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/evt_env.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <msl/string.h>

extern "C" {

void fn_80063E08(s32 mode, s32 duration);
s32 fn_80063EEC();
void fn_800645A0();
void fn_80064940(void * draw);
void fn_80064944(s32 alpha);
void fn_80064950();
void fn_800649E0();
s32 fn_800E67CC(EvtEntry * script, bool isFirstCall);
s32 fn_800E68C4(EvtEntry * script, bool isFirstCall);
s32 fn_800E68F4(EvtEntry * script, bool isFirstCall);

s32 evt_env_blur_on(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 mode = evtGetValue(script, args[0]);
    s32 duration = evtGetValue(script, args[1]);
    if (isFirstCall)
        fn_80063E08(mode, duration);
    if (duration == 0)
        return EVT_RET_CONTINUE;
    return fn_80063EEC() ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 evt_env_static_blur_on(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fn_80063E08(0, 500);
    return EVT_RET_CONTINUE;
}

s32 fn_800E67CC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 enable = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    if (enable)
    {
        if (strcmp(name, "mario") == 0)
            animPoseSetDispCallback2(marioGetPtr()->animPoseIds[0], (void *) fn_80064940, NULL);
        else
        {
            NPCEntry * npc = npcNameToPtr(name);
            animPoseSetDispCallback2(npc->m_Anim.m_nPoseId, (void *) fn_80064940, NULL);
        }
        fn_80064950();
    }
    else
    {
        if (strcmp(name, "mario") == 0)
            animPoseSetDispCallback2(marioGetPtr()->animPoseIds[0], NULL, NULL);
        else
        {
            NPCEntry * npc = npcNameToPtr(name);
            animPoseSetDispCallback2(npc->m_Anim.m_nPoseId, NULL, NULL);
        }
        fn_800649E0();
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800E68C4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    fn_80064944(evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}

s32 fn_800E68F4(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fn_800645A0();
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800E6918

// NOT_DECOMPILED fn_800E6C10

}
