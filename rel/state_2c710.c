// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/turn_battle.h>
#include <spm/mario_pouch.h>

extern "C" {

s32 fn_1_2C710(EvtEntry * script, bool isFirstCall);
s32 fn_1_2C814(EvtEntry * script, bool isFirstCall);
s32 fn_1_2C8A0(EvtEntry * script, bool isFirstCall);
s32 fn_1_2C938(EvtEntry * script, bool isFirstCall);
s32 fn_1_2C998(EvtEntry * script, bool isFirstCall);
s32 fn_1_2C9F8(EvtEntry * script, bool isFirstCall);
s32 fn_1_2CA30(EvtEntry * script, bool isFirstCall);
s32 fn_1_2CADC(EvtEntry * script, bool isFirstCall);

s32 fn_1_2C710(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    s32 damage = evtGetValue(script, args[1]);
    s32 status = evtGetValue(script, args[2]);
    if (status & 7)
    {
        lbl_1_bss_920->enemies[index].flags = status;
        lbl_1_bss_920->enemies[index].statusTurns = 3;
    }
    lbl_1_bss_920->enemies[index].hp -= damage;
    if (lbl_1_bss_920->enemies[index].hp <= 0)
    {
        lbl_1_bss_920->enemies[index].hp = 0;
        lbl_1_bss_920->enemies[index].flags |= 0x8000;
    }
    evtSetValue(script, args[3], lbl_1_bss_920->enemies[index].flags);
    return EVT_RET_CONTINUE;
}

s32 fn_1_2C814(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    s32 attack = lbl_1_bss_920->enemies[index].attackStrength;
    if (lbl_1_bss_920->playerFlags & 0x40)
    {
        if (attack > 0)
            attack /= 2;
        if (attack == 0)
            attack = 1;
    }
    evtSetValue(script, args[1], attack);
    return EVT_RET_CONTINUE;
}

s32 fn_1_2C8A0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 damage = evtGetValue(script, args[0]);
    // The second argument is evaluated but the player receives no status here.
    evtGetValue(script, args[1]);
    MarioPouchWork * pouch = pouchGetPtr();
    pouch->hp -= damage;
    if (pouch->hp <= 0)
    {
        pouch->hp = 0;
        lbl_1_bss_920->playerFlags |= 0x8000;
    }
    evtSetValue(script, args[2], 0);
    return EVT_RET_CONTINUE;
}

s32 fn_1_2C938(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    evtSetValue(script, args[1], lbl_1_bss_920->enemies[index].killXp);
    return EVT_RET_CONTINUE;
}

s32 fn_1_2C998(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    evtSetValue(script, args[1], lbl_1_bss_920->enemies[index].flags);
    return EVT_RET_CONTINUE;
}

s32 fn_1_2C9F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], lbl_1_bss_920->playerFlags);
    return EVT_RET_CONTINUE;
}

s32 fn_1_2CA30(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 set = evtGetValue(script, args[0]);
    s32 index = evtGetValue(script, args[1]);
    s32 flags = evtGetValue(script, args[2]);
    if (set)
        lbl_1_bss_920->enemies[index].flags |= flags;
    else
        lbl_1_bss_920->enemies[index].flags &= ~flags;
    return EVT_RET_CONTINUE;
}

s32 fn_1_2CADC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 set = evtGetValue(script, args[0]);
    s32 flags = evtGetValue(script, args[1]);
    if (set)
    {
        lbl_1_bss_920->playerFlags |= flags;
        if (!(flags & 0x8000))
        {
            for (s32 i = 0; i < 15; i++)
            {
                if (flags & (1 << i))
                {
                    if (i == 0 || i == 1 || i == 2)
                        lbl_1_bss_920->statusTurns[i] = 1;
                    else if (i == 5)
                        lbl_1_bss_920->statusTurns[i] = 20;
                    else
                        lbl_1_bss_920->statusTurns[i] = 3;
                }
            }
        }
    }
    else
    {
        lbl_1_bss_920->playerFlags &= ~flags;
    }
    return EVT_RET_CONTINUE;
}

}
