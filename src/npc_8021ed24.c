/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/stdio.h>
#include <spm/camdrv.h>
#include <msl/math.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <evt_cmd.h>

extern "C" {

// NOT_DECOMPILED fn_8021ED24

s32 fn_8021EDDC(EvtEntry * script, bool isFirstCall);
void fn_8021EF64(NPCEntry * npc, s32 id);

// Splits off the part that was hit and all parts above it as NPCs of their own.
// unitWork[0] is the number of parts left.
s32 fn_8021EDDC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->hp = 1;
    switch (npc->unitWork[0])
    {
        case 3:
            switch (npc->hitPartId)
            {
                case 3:
                    fn_8021EF64(npc, 3);
                    npc->unitWork[0] = 2;
                    break;
                case 2:
                    fn_8021EF64(npc, 3);
                    fn_8021EF64(npc, 2);
                    npc->unitWork[0] = 1;
                    break;
                case 1:
                    fn_8021EF64(npc, 3);
                    fn_8021EF64(npc, 2);
                    fn_8021EF64(npc, 1);
                    npc->unitWork[0] = 0;
                    npc->flag8 |= 0x80000000;
                    break;
            }
            break;
        case 2:
            switch (npc->hitPartId)
            {
                case 2:
                    fn_8021EF64(npc, 2);
                    npc->unitWork[0] = 1;
                    break;
                case 1:
                    fn_8021EF64(npc, 2);
                    fn_8021EF64(npc, 1);
                    npc->unitWork[0] = 0;
                    npc->flag8 |= 0x80000000;
                    break;
            }
            break;
        case 1:
            switch (npc->hitPartId)
            {
                case 1:
                    fn_8021EF64(npc, 1);
                    npc->unitWork[0] = 0;
                    npc->flag8 |= 0x80000000;
                    break;
            }
            break;
    }
    return EVT_RET_CONTINUE;
}

// Replaces a part of the NPC with a new NPC at the same position
void fn_8021EF64(NPCEntry * npc, s32 id)
{
    NPCPart * part = npcGetPartById(npc, id);
    NPCEnemyTemplate enemyTemplate = npcEnemyTemplates[8];
    enemyTemplate.pos.x = part->position.x;
    enemyTemplate.pos.y = part->position.y;
    enemyTemplate.pos.z = part->position.z;
    char name[32];
    sprintf(name, "npc_%08x", (u32) npcGetNextTemplateNpcId());
    enemyTemplate.instanceName = name;
    NPCEntry * child = npcEntryFromTemplate(&enemyTemplate);
    child->axisMovementUnit = npc->axisMovementUnit;
    child->flippedTo3d = npc->flippedTo3d;
    child->flipAngle = npc->flipAngle;
    EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0);
    entry->ownerNPC = child;
    child->unkEvtId = entry->id;
    child->moveMode = NPC_MOVE_WALK;
    child->unknown_0x38c = 0;
    child->flag46C |= 1;
    npcSetAnim(child, 4, 0);
    fn_801C1330(npc, id);
}

void fn_8021F15C(NPCPart * part, Unk param_2);
void fn_8021F188(NPCEntry * npc);

void fn_8021F15C(NPCPart * part, Unk param_2)
{
    (void) param_2;
    NPCPart * previous = part->prevPart;
    part->position.x = previous->position.x;
    part->position.y = previous->position.y;
    part->position.z = previous->position.z;
    part->position.y += previous->hitboxScale.y;
}

void fn_8021F188(NPCEntry * npc)
{
    if (npc->unitWork[4] == 0 && npc->unitWork[3] != 0)
    {
        evtDeleteID(npc->unitWork[3]);
        npc->unitWork[3] = 0;
    }
}

}
