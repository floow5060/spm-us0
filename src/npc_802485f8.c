/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/effdrv.h>
#include <msl/string.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <evt_cmd.h>

extern "C" {

void fn_801C8FA4(NPCEntry * npc);
void fn_80252CA8(EffEntry * entry, s32 mode);
void fn_802487A0(NPCEntry * npc);
void fn_80249000(NPCEntry * npc);
void fn_80249048(NPCEntry * npc, NPCPart * part);
BOOL fn_801B11C4(NPCEntry * npc);
BOOL fn_801B1728(NPCEntry * npc);
BOOL fn_802485F8(NPCEntry * npc);
BOOL fn_8024865C(NPCEntry * npc);
s32 fn_802486C0(EvtEntry * script, bool isFirstCall);
s32 fn_802487A4(EvtEntry * script, bool isFirstCall);
s32 fn_80248854(EvtEntry * script, bool isFirstCall);
s32 fn_802489D8(EvtEntry * script, bool isFirstCall);

// fn_801B11C4, but never during the motions 32 and 33
BOOL fn_802485F8(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    if (mario == NULL)
        return false;
    if (mario->motionId == MOT_32 || mario->motionId == MOT_33)
        return false;
    return fn_801B11C4(npc);
}

// fn_801B1728, but always during the motions 32 and 33
BOOL fn_8024865C(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    if (mario == NULL)
        return false;
    if (mario->motionId == MOT_32 || mario->motionId == MOT_33)
        return true;
    return fn_801B1728(npc);
}

s32 fn_802486C0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode out = args[0];
    EvtScriptCode outValue = args[1];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, out, 0);
    evtSetValue(script, outValue, 0);
    if (npc->flippedTo3d != 1)
        return EVT_RET_CONTINUE;
    // The original has the arguments in this order, so map names like "dan_01" are never found
    if (strstr("dan_", gp->mapName) != NULL)
        return EVT_RET_CONTINUE;
    if (npc->position.y < 100.0f)
        return EVT_RET_CONTINUE;
    evtSetValue(script, out, 1);
    evtSetFloat(script, outValue, 25.0f);
    return EVT_RET_CONTINUE;
}

void fn_802487A0(NPCEntry * npc)
{
    fn_801C8FA4(npc);
}

// Turns the NPC towards Mario
s32 fn_802487A4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (npc->flippedTo3d == 0)
    {
        npc->axisMovementUnit = npc->position.x < mario->position.x ? 1 : -1;
        npc->moveAngle = npc->axisMovementUnit > 0 ? 90.0f : 270.0f;
    }
    else
    {
        npc->axisMovementUnit = npc->position.z < mario->position.z ? 1 : -1;
        npc->moveAngle = npc->axisMovementUnit > 0 ? 180.0f : 0.0f;
    }
    return EVT_RET_CONTINUE;
}

// Limits an angle to at most the given width above or below the horizontal
s32 fn_80248854(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 high = 180.0f;
    f32 low = 0.0f;
    f32 angle = evtGetFloat(script, args[0]);
    f32 width = evtGetFloat(script, args[1]);
    EvtScriptCode out = args[2];
    f32 bound = 90.0f - width;
    if (npc->flippedTo3d == 1)
    {
        low = 90.0f;
        high = 270.0f;
        bound += 90.0f;
    }
    bound = reviseAngle(bound);
    if (angle < bound && angle >= low)
    {
        evtSetFloat(script, out, bound);
        return EVT_RET_CONTINUE;
    }
    bound = reviseAngle(bound + 2.0f * width);
    if (angle > bound && angle < high)
    {
        evtSetFloat(script, out, bound);
        return EVT_RET_CONTINUE;
    }
    // Check the opposite direction after rotating the bound by 180 degrees.
    bound = reviseAngle(bound + 180.0f);
    if (angle > bound && angle < low)
    {
        evtSetFloat(script, out, bound);
        return EVT_RET_CONTINUE;
    }
    bound = reviseAngle(bound - 2.0f * width);
    if (angle < bound && angle >= high)
        evtSetFloat(script, out, bound);
    return EVT_RET_CONTINUE;
}

// Returns the angle from the NPC to the middle of Mario in the x-y plane
s32 fn_802489D8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    MarioWork * mario = marioGetPtr();
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 angle = (s32) angleABf(npc->position.x, npc->position.y, mario->position.x,
                              mario->position.y + mario->hitboxHeight * 0.5f);
    evtSetValue(script, script->pCurData[0], angle);
    return EVT_RET_CONTINUE;
}

f32 fn_801C2834(NPCEntry * npc);
EffEntry * fn_80252AE4(s32 type, f32 x, f32 y, f32 z);
void fn_80252C9C(EffEntry * entry, s32 evtId, const char * name);
s32 fn_80248A48(EvtEntry * script, bool isFirstCall);
s32 fn_80248C64(EvtEntry * script, bool isFirstCall);

// Spawns the projectile of a Cherbil in front of it and starts its script
s32 fn_80248A48(EvtEntry * script, bool isFirstCall)
{
    marioGetPtr(); // the original doesn't use the result
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.x += (f32) npc->axisMovementUnit * (0.5f * (fn_801C2824(npc) - 10.0f));
        pos.y += 0.5f * fn_801C2834(npc);
        pos.z += 2.0f;

        MiscSetupDataV6 setup;
        memset(&setup, 0, sizeof(setup));
        setup.unknown_0x04 = 4000;
        setup.unknown_0x08 = 4000;
        setup.unknown_0x50 = (Unk) npc->axisMovementUnit;
        setup.unknown_0x54 = (Unk) npc->flippedTo3d;
        setup.unknown_0x58 = 4;

        // Index into npcEnemyTemplates
        s32 templateId;
        switch (npc->tribeId)
        {
            case NPC_DARK_CHERBIL:
                // One of three at random
                switch (irand(2))
                {
                    case 0:
                        templateId = 416;
                        break;
                    case 1:
                        templateId = 417;
                        break;
                    default:
                        templateId = 418;
                        break;
                }
                break;
            case NPC_ICE_CHERBIL:
                templateId = 414;
                break;
            case NPC_POISON_CHERBIL:
                templateId = 412;
                break;
            default:
                templateId = 410;
                break;
        }
        NPCEntry * child = npcEntryFromSetupEnemy(0, &pos, templateId, &setup);
        if (npc->flippedTo3d == 0)
            child->flag8 |= 0x10000;
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
    }

    // The projectile's own script starts after its spawn script
    NPCEntry * child = (NPCEntry *) script->tempS[0];
    if (script->tempS[1] != 0)
    {
        if (evtCheckID(script->tempS[1]))
            return EVT_RET_BLOCK_WEAK;
        script->tempS[1] = 0;
    }
    if (script->tempS[1] == 0)
    {
        EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
        entry->ownerNPC = child;
        child->unkEvtId = entry->id;
        child->elapsedTicks = 0;
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

// Creates the effect of a Cherbil's projectile and attaches it to the NPC
s32 fn_80248C64(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 type;
    switch (npc->tribeId)
    {
        case NPC_ICE_CHERBIL_PROJ:
        case NPC_DARK_CHERBIL_ICE_PROJ:
            type = 1;
            break;
        case NPC_POISON_CHERBIL_PROJ:
        case NPC_DARK_CHERBIL_POISON_PROJ:
            type = 2;
            break;
        case NPC_DARK_CHERBIL_SLEEP_PROJ:
        default:
            type = 0;
            break;
    }
    EffEntry * effect = fn_80252AE4(type, x, y, z);
    npc->unitWork[0] = (s32) effect;
    fn_80252C9C(effect, -1, npc->name);
    return EVT_RET_CONTINUE;
}

s32 fn_80248D4C(EvtEntry * script, bool isFirstCall);

s32 fn_80248D4C(EvtEntry * script, bool isFirstCall)
{
    s32 mode = evtGetValue(script, script->pCurData[0]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 & elapsed = npc->unitWorkF[5];
    if (isFirstCall)
    {
        Vec3 pos = npc->position;
        Vec3 target = marioGetPtr()->position;
        if (npc->unitWork[6] == 0)
        {
            if (mode == 0)
            {
                Vec3 dir;
                // US0 aims above Mario, then projects the direction onto the ground plane.
                target.y += 20.0f;
                PSVECSubtract(&target, &pos, &dir);
                dir.y = 0.0f;
                if (!npc->flippedTo3d)
                    dir.z = 0.0f;
                if (PSVecMag(&dir) > 0.0f)
                    PSVECNormalize(&dir, &dir);
                else if (!npc->flippedTo3d)
                    dir = (Vec3) {(f32) npc->axisMovementUnit, 0.0f, 0.0f};
                else
                    dir = (Vec3) {0.0f, 0.0f, (f32) npc->axisMovementUnit};
                elapsed = 0.0f;
                npc->unitWorkF[1] = dir.x;
                npc->unitWorkF[2] = dir.y;
                npc->unitWorkF[3] = dir.z;
                npc->unitWorkF[4] = 105.0f;
            }
            else
            {
                npc->unitWorkF[4] = 105.0f;
                elapsed = 0.0f;
                npc->unitWorkF[1] = -1.0f * npc->unitWorkF[1];
                npc->unitWorkF[2] = -1.0f * npc->unitWorkF[2];
                npc->unitWorkF[3] = -1.0f * npc->unitWorkF[3];
            }
        }
        npc->unitWork[6] = 1;
    }
    if (npc->unknown_0x40c || npc->unknown_0x408 || npc->unknown_0x410)
        return EVT_RET_CONTINUE;
    elapsed += npc->deltaSeconds;
    npc->moveDelta.x += npc->unitWorkF[1] * (npc->unitWorkF[4] * npc->deltaSeconds);
    npc->moveDelta.y += npc->unitWorkF[2] * (npc->unitWorkF[4] * npc->deltaSeconds);
    npc->moveDelta.z += npc->unitWorkF[3] * (npc->unitWorkF[4] * npc->deltaSeconds);
    if (elapsed > 5.0f)
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

void fn_80249000(NPCEntry * npc)
{
    if (npc->unitWork[0] != 0)
    {
        fn_80252CA8((EffEntry *) npc->unitWork[0], 1);
        npc->unitWork[0] = 0;
    }
}

void fn_80249048(NPCEntry * npc, NPCPart * part)
{
    switch (npc->tribeId)
    {
        case NPC_ICE_CHERBIL_PROJ:
        case NPC_DARK_CHERBIL_ICE_PROJ:
            npcDamageMario(npc, part, &part->position, 0x2000, part->attackPower, 4);
            break;
        case NPC_POISON_CHERBIL_PROJ:
        case NPC_DARK_CHERBIL_POISON_PROJ:
            npcDamageMario(npc, part, &part->position, 0x10000, part->attackPower, 4);
            break;
        default:
            npcDamageMario(npc, part, &part->position, 0x4000, part->attackPower, 4);
            break;
    }
    if (npc->unitWork[0] != 0)
    {
        fn_80252CA8((EffEntry *) npc->unitWork[0], 0);
        npc->unitWork[0] = 0;
    }
    fn_801A9F04(npc);
}

}
