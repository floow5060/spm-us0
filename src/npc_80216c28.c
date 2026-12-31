/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/mario.h>
#include <spm/npc_802160d0.h>

extern "C" {

void fn_80216D38(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_80216D3C(NPCEntry * npc);
s32 fn_80216D40(NPCEntry * npc, s32 param_2);


void fn_80148BD8(Vec3 * pos);
s32 fn_8016AFD0();
void fn_80216C28(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_80216CAC(NPCEntry * npc, NPCPart * part);

void fn_80216C28(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    (void) npc;
    MarioWork * mario = marioGetPtr();
    npcTakeDamage(NULL, part, 28, 0, 0, 0);
    if (mario->character == PLAYER_PEACH)
    {
        fn_80148BD8(pos);
        mario->unknown_0x1344++;
    }
}

// NOT_DECOMPILED fn_80216CA8

void fn_80216CAC(NPCEntry * npc, NPCPart * part)
{
    if (fn_8016AFD0())
        npcTakeDamage(NULL, part, 29, marioCalcDamageToEnemy(18, npc->tribeId2), 0, 0);
    else
        npcTakeDamage(NULL, part, 29, 0, 0, 0);
}

// NOT_DECOMPILED fn_80216D34

void fn_80216D38(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    (void) npc;
    (void) part;
    (void) pos;
}

void fn_80216D3C(NPCEntry * npc)
{
    (void) npc;
}

s32 fn_80216D40(NPCEntry * npc, s32 param_2)
{
    if (param_2 == 0)
    {
        NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
        if (work != NULL && work->records[0].unknown_0x0 == 0)
            return 0;
    }
    return 1;
}

}
