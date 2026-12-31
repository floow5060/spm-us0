/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/evt_npc.h>
#include <spm/mario_pouch.h>
#include <spm/item_data_ids.h>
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

double fn_80261BB0(double x, double z);
BOOL fn_801B165C(NPCEntry * npc);
BOOL fn_801B1728(NPCEntry * npc);
void fn_801D05DC(NPCEntry * npc, Unk param_2, s32 type, Vec3 * pos, s32 param_5);
void fn_80221490(NPCEntry * npc);
void fn_802214C8(NPCEntry * npc, Unk param_2, s32 type, Vec3 * pos, s32 param_5);
s32 fn_8022157C(EvtEntry * script, bool isFirstCall);
void fn_80221634(NPCEntry * npc);
s32 fn_8022166C(EvtEntry * script, bool isFirstCall);
BOOL fn_8022174C(NPCEntry * npc);
BOOL fn_80221864(NPCEntry * npc);

// Stops the sound in unitWork[2]
void fn_80221490(NPCEntry * npc)
{
    spsndSFXOff(npc->unitWork[2]);
    npc->unitWork[2] = -1;
}

// Plays the hit sound for type 5, all other types use the normal function
void fn_802214C8(NPCEntry * npc, Unk param_2, s32 type, Vec3 * pos, s32 param_5)
{
    switch (type)
    {
        case 5:
            if (pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A))
                spsndSFXOn_3D("SFX_P_PIKYO_ENEMY_HUMU1", pos);
            else if (param_5 == 2)
                npcSfxOn(npc, "SFX_E_SMASH_KOURA1", pos);
            else
                npcSfxOn(npc, "SFX_E_SMASH1_NYAN1", pos);
            break;
        default:
            fn_801D05DC(npc, param_2, type, pos, param_5);
            break;
    }
}

// Sets flags_398 0x10000 for all other active Patrolmeows, Airmeows and Surprisemeows
s32 fn_8022157C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCWork * work = npcGetWorkPtr();
    for (u32 i = 0; i < (u32) work->num; i++)
    {
        NPCEntry * npc = &work->entries[i];
        if (!(npc->flag8 & 1) || npc->moveMode != NPC_MOVE_WALK || npc->unknown_0x38c == 1)
            continue;
        if ((npc->flag8 & 0x80000000) || npc == (NPCEntry *) script->ownerNPC)
            continue;
        if (npc->tribeId == NPC_PATROLMEOW || npc->tribeId == NPC_AIRMEOW ||
            npc->tribeId == NPC_SURPRISEMEOW)
            npc->flags_398 |= 0x10000;
    }
    return EVT_RET_CONTINUE;
}

// Stops the sound in unitWork[3]
void fn_80221634(NPCEntry * npc)
{
    spsndSFXOff(npc->unitWork[3]);
    npc->unitWork[3] = -1;
}

// Returns the horizontal part of a length in the direction (x, y, z)
s32 fn_8022166C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 length = evtGetFloat(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    f32 pitch = (f32) fn_80261BB0(y, sqrtf(x * x + z * z));
    evtSetValue(script, args[4], (s32) (length * cosf(pitch)));
    return EVT_RET_CONTINUE;
}

static inline BOOL isActiveMeowbomb(NPCEntry * npc)
{
    if (npc == NULL)
        return false;
    if (!(npc->flag8 & 1))
        return false;
    if (npc->flag8 & 0x80000000)
        return false;
    return npc->tribeId == NPC_MEOWBOMB_FRANCIS;
}

// Counts the active Meowbombs in unitWork[4] to [13] and clears all other slots
static inline s32 countMeowbombs(NPCEntry * npc)
{
    s32 count = 0;
    for (s32 i = 0; i < 10; i++)
    {
        if (isActiveMeowbomb((NPCEntry *) npc->unitWork[i + 4]))
            count++;
        else
            npc->unitWork[i + 4] = 0;
    }
    return count;
}

// fn_801B165C, but only with fewer than 10 active Meowbombs and unitWork[3] below 20
BOOL fn_8022174C(NPCEntry * npc)
{
    if (countMeowbombs(npc) >= 10)
        return false;
    if (npc->unitWork[3] >= 20)
        return false;
    return fn_801B165C(npc);
}

// fn_801B1728, but also true with 10 active Meowbombs or unitWork[3] at 20 or more
BOOL fn_80221864(NPCEntry * npc)
{
    if (countMeowbombs(npc) >= 10)
        return true;
    if (npc->unitWork[3] >= 20)
        return true;
    return fn_801B1728(npc);
}

s32 npcHandleHitXp(MarioWork * mp, NPCEntry * npc, s32 baseXp, s32 combo);
s32 fn_8022197C(EvtEntry * script, bool isFirstCall);
s32 fn_80221A5C(EvtEntry * script, bool isFirstCall);
s32 fn_80221ABC(EvtEntry * script, bool isFirstCall);
void fn_80221CD4(NPCEntry * npc);
s32 fn_80221D0C(EvtEntry * script, bool isFirstCall);
s32 fn_80221D50(EvtEntry * script, bool isFirstCall);
s32 fn_80221E50(EvtEntry * script, bool isFirstCall);

// Returns the distance to the player or to an NPC. Without the 3D camera only x counts.
s32 fn_8022197C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    const char * name = (const char *) evtGetValue(script, args[0]);
    Vec3 * target;
    if (strcmp(name, "target") == 0 || strcmp(name, "mario") == 0)
        target = &marioGetPtr()->position;
    else
        target = &evtNpcNameToPtr(script, name)->position;
    f32 distance;
    if (!camCheck3d(CAM_ID_3D))
    {
        distance = npc->position.x - target->x;
        if (distance < 0.0f)
            distance = -distance;
    }
    else
    {
        distance = distABf(npc->position.x, npc->position.z, target->x, target->z);
    }
    evtSetFloat(script, args[1], distance);
    return EVT_RET_CONTINUE;
}

// Gives the player the experience points for the NPC
s32 fn_80221A5C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s16 killXp = (s16) npcGetKillXp((NPCEntry *) script->ownerNPC);
    s32 xp = npcHandleHitXp(marioGetPtr(), (NPCEntry *) script->ownerNPC, killXp, 0);
    if (xp != 0)
        pouchAddXp(xp);
    return EVT_RET_CONTINUE;
}

// Returns the number of active Meowbombs
s32 fn_80221ABC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], countMeowbombs(npc));
    return EVT_RET_CONTINUE;
}

void fn_801BF204(NPCEntry * npc, s32 partId, s32 damageType, s32 * defense, u32 * flags);
s32 fn_80221BD8(NPCEntry * attacker, NPCPart * part, s32 param_3, s32 damageType,
                s32 power, u32 flags);

// Type 20 callback from npcTakeDamage
s32 fn_80221BD8(NPCEntry * attacker, NPCPart * part, s32 param_3, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) param_3;
    NPCEntry * npc = part->owner;
    s32 defense;
    u32 defenseFlags;
    fn_801BF204(npc, part->id, damageType, &defense, &defenseFlags);
    if (npc->attacker19 != NULL && damageType == 17)
        return 4;
    if (npc->moveMode == NPC_MOVE_GRABBED)
        return 4;
    if (flags & 0x3e0)
        return 4;
    if (defenseFlags & 1)
    {
        npc->attackedDamageType = 0;
        return npc->moveMode == NPC_MOVE_WALK;
    }
    if (power - defense <= 0 && (damageType == 2 || damageType == 4))
    {
        npc->attackedDamageType = 0;
        return 1;
    }
    return 4;
}

// Stops the sound in unitWork[2]
void fn_80221CD4(NPCEntry * npc)
{
    spsndSFXOff(npc->unitWork[2]);
    npc->unitWork[2] = -1;
}

// Returns the name of the NPC in attacker19, or 0
s32 fn_80221D0C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * other = ((NPCEntry *) script->ownerNPC)->attacker19;
    const char * name = NULL;
    if (other != NULL)
        name = other->name;
    evtSetValue(script, script->pCurData[0], (s32) name);
    return EVT_RET_CONTINUE;
}

// Holds the NPC in attacker19 at part 3 and turns it to the side
s32 fn_80221D50(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    Vec3 offset = {25.0f, 5.0f, 20.0f};
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * other = npc->attacker19;
    if (other != NULL)
    {
        NPCPart * part = npcGetPartById(npc, 3);
        offset.x *= npc->axisMovementUnit;
        PSVECAdd(&part->position, &offset, &other->position);
        other->m_Anim.pivotPoint.y = other->tribeScaleY / 2.0f;
        other->m_Anim.rotation.z = reviseAngle(105.0f * npc->axisMovementUnit);
    }
    else
    {
        npc->attacker19 = NULL;
    }
    return EVT_RET_CONTINUE;
}

// Lets go of the NPC in attacker19 and resets its rotation
s32 fn_80221E50(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCEntry * other = npc->attacker19;
    npc->attacker19 = NULL;
    if (other != NULL)
    {
        other->attacker18 = NULL;
        other->m_Anim.pivotPoint.y = 0.0f;
        other->m_Anim.rotation.z = 0.0f;
        other->flags_398 |= 1;
    }
    return EVT_RET_CONTINUE;
}

}
