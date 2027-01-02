// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <rel/shell_game.h>
#include <spm/evt_npc.h>
#include <spm/npcdrv.h>
#include <spm/system.h>

static inline s32 chooseCount()
{
    s32 weights[5] = {40, 0, 0, 0, 0};
    if (lbl_1_bss_E90->round >= 3)
    {
        weights[1] = lbl_1_bss_E90->round + 10;
        if (weights[1] > 50)
            weights[1] = 50;
    }
    if (lbl_1_bss_E90->round >= 11)
    {
        weights[2] = lbl_1_bss_E90->round;
        if (weights[2] > 60)
            weights[2] = 60;
    }
    if (lbl_1_bss_E90->round >= 21)
    {
        weights[3] = lbl_1_bss_E90->round - 10;
        if (weights[3] > 70)
            weights[3] = 70;
    }
    if (lbl_1_bss_E90->round >= 31)
        weights[4] = lbl_1_bss_E90->round - 20;

    s32 total = 0;
    for (s32 i = 0; i < 5; i++)
        total += weights[i];
    s32 roll = irand(total - 1);
    s32 choice;
    for (choice = 0; choice < 5; choice++)
    {
        roll -= weights[choice];
        if (roll < 0)
            break;
    }
    if (choice >= 5)
        choice = 0;
    return choice + 1;
}

extern "C" {

s32 fn_1_5A56C(EvtEntry * script, bool isFirstCall);

s32 fn_1_5A56C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    NPCPart * part = npcGetPartById(npc, 1);
    npc->m_Anim.flags &= ~0x80;
    part->m_Anim.flags |= 0x80;

    s32 count = 1;
    if (lbl_1_bss_E90->round > 2)
    {
        if (lbl_1_bss_E90->round >= 100)
            count = 10;
        else if (lbl_1_bss_E90->round == 99)
            count = 7;
        else if (lbl_1_bss_E90->round == 98)
            count = 5;
        else
            count = chooseCount();
    }
    lbl_1_bss_E90->unknown_0xb4 = count;
    return EVT_RET_CONTINUE;
}

}
