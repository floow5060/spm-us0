/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/evt_npc.h>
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

BOOL fn_80225918();
s32 fn_80225958(EvtEntry * script, bool isFirstCall);
s32 fn_80225A04(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags);

void fn_80225A78(NPCEntry * npc);
void fn_80225AC4(NPCEntry * npc);

BOOL fn_80225918()
{
    return evtGetValue(NULL, GSW(0)) < 221;
}

s32 fn_80225958(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], (npc->flag46C & 0x20) != 0);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_80225990

s32 fn_80225A04(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) originalDamageType;
    NPCEntry * npc = part->owner;
    if (power > 0)
        return 4;
    switch (damageType)
    {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 28:
        case 29:
        case 30:
        case 31:
        case 36:
            if (!(flags & 0x800800) && npc->moveMode == NPC_MOVE_WALK)
                return 1;
            break;
    }
    return 4;
}

void fn_80225A78(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 2);
    part->m_Anim.unknown_0x58 = (Vec3) {0.0f, 0.0f, 0.0f};
}

void fn_80225AC4(NPCEntry * npc)
{
    npc->m_Anim.unknown_0x58 = (Vec3) {0.0f, 0.0f, 0.0f};
    fn_801C91C4(&npc->m_Anim);
}

}
