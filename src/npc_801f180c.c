/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>

extern "C" {


void fn_80148BD8(Vec3 * pos);
s32 fn_8016AFD0();
void fn_801F180C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801F1890(NPCEntry * npc, NPCPart * part);

void fn_801F180C(NPCEntry * npc, NPCPart * part, Vec3 * pos)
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

// NOT_DECOMPILED fn_801F188C

void fn_801F1890(NPCEntry * npc, NPCPart * part)
{
    if (fn_8016AFD0())
        npcTakeDamage(NULL, part, 29, marioCalcDamageToEnemy(18, npc->tribeId2), 0, 0);
    else
        npcTakeDamage(NULL, part, 29, 0, 0, 0);
}

// NOT_DECOMPILED fn_801F1918
// NOT_DECOMPILED fn_801F191C
// NOT_DECOMPILED fn_801F1920
// NOT_DECOMPILED fn_801F1924

}
