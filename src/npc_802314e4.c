/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/memory.h>
#include <spm/effdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <msl/math.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/evt_npc.h>
#include <spm/spmario.h>
#include <spm/item_data_ids.h>
#include <evt_cmd.h>

extern "C" {

s32 fn_802320E0(EvtEntry * script, bool isFirstCall);
s32 fn_802321CC(EvtEntry * script, bool isFirstCall);

void fn_802316A4(NPCPart * part, Unk updateArg);
s32 fn_80231800(EvtEntry * script, bool isFirstCall);
s32 fn_802318F8(EvtEntry * script, bool isFirstCall);
s32 fn_80231F94(EvtEntry * script, bool isFirstCall);

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB16C(NPCEntry * npc);
void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB9C4(NPCEntry * npc);
void fn_802313B8(NPCEntry * npc);
void fn_802314E4(NPCEntry * npc);
void fn_80231540(NPCEntry * npc);
void fn_802315A0(NPCEntry * npc);
void fn_80231638(NPCEntry * npc);
void fn_80231648(NPCEntry * npc);
s32 fn_80231774(EvtEntry * script, bool isFirstCall);
s32 fn_8023179C(EvtEntry * script, bool isFirstCall);
s32 fn_80231A34(EvtEntry * script, bool isFirstCall);
s32 fn_80231AA0(EvtEntry * script, bool isFirstCall);
void fn_80231F5C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_80231F74(NPCEntry * npc);
void fn_80231F78(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_80231F90(NPCEntry * npc);

// Swap the X and Z ranges in 3D.
static inline void setCheckRange(NPCEntry * npc)
{
    if (!npc->flippedTo3d)
    {
        npc->unknown_0x550.x = 90.0f;
        npc->unknown_0x55c.x = 90.0f;
        npc->unknown_0x550.y = 80.0f;
        npc->unknown_0x55c.y = 80.0f;
        npc->unknown_0x550.z = 20.0f;
        npc->unknown_0x55c.z = 20.0f;
    }
    else
    {
        npc->unknown_0x550.x = 20.0f;
        npc->unknown_0x55c.x = 20.0f;
        npc->unknown_0x550.y = 80.0f;
        npc->unknown_0x55c.y = 80.0f;
        npc->unknown_0x550.z = 90.0f;
        npc->unknown_0x55c.z = 90.0f;
    }
}

// Update the two linked NPCs when this one is removed.
void fn_802314E4(NPCEntry * npc)
{
    NPCEntry * other = npcIdToPtr(npc->unitWork[12]);
    if (other != NULL)
        other->unitWork[11]--;
    other = npcIdToPtr(npc->unitWork[13]);
    if (other != NULL)
        other->unitWork[3] = 1;
}

// Ends the effect in unitWork[0] and the sound in unitWork[1]
void fn_80231540(NPCEntry * npc)
{
    if (npc->unitWork[0] != 0)
    {
        effSoftDelete((EffEntry *) npc->unitWork[0]);
        npc->unitWork[0] = 0;
    }
    if ((u32) npc->unitWork[1] != 0xffffffff)
    {
        spsndSFXOff(npc->unitWork[1]);
        npc->unitWork[1] = -1;
    }
}

void fn_802315A0(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
    setCheckRange(npc);
    NPCEntry * other = npcIdToPtr(npc->unitWork[13]);
    if (other != NULL)
        other->unitWork[3] = 1;
}

void fn_80231638(NPCEntry * npc)
{
    npc->m_Anim.flags &= ~0x80;
}

void fn_80231648(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    marioGetPtr(); // the original doesn't use the result
    npcDamageMario(npc, part, &part->position, 0x2000, part->attackPower, 0);
}

s32 fn_80231774(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    fn_802313B8((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

s32 fn_8023179C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    setCheckRange((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

// Runs until the script is ended. It clears 0x800 once the time is up and the NPC in unitWork[13]
// is gone.
s32 fn_80231A34(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    marioGetPtr(); // the original doesn't use the result
    npc->flag8 |= 0x800;
    if (npc->timerDuration[0] <= npc->timerElapsed[0] && npcIdToPtr(npc->unitWork[13]) == NULL)
        npc->flag8 &= ~0x800;
    return EVT_RET_BLOCK_WEAK;
}

// Returns the NPC in unitWork[13], or NULL until the time is up
s32 fn_80231AA0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    marioGetPtr(); // the original doesn't use the result
    NPCEntry * other = NULL;
    if (npc->timerDuration[0] <= npc->timerElapsed[0])
        other = npcIdToPtr(npc->unitWork[13]);
    evtSetValue(script, args[0], (s32) other);
    return EVT_RET_CONTINUE;
}

void fn_80231F5C(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->unitWork[7] = 1;
    npc->flags_398 |= 1;
    fn_801CAEE0(npc, part, pos);
}

void fn_80231F74(NPCEntry * npc)
{
    fn_801CB16C(npc);
}

void fn_80231F78(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->unitWork[7] = 1;
    npc->flags_398 |= 1;
    fn_801CB814(npc, part, pos);
}

void fn_80231F90(NPCEntry * npc)
{
    fn_801CB9C4(npc);
}


static inline void updatePart(NPCPart * part, bool active)
{
    if (active)
    {
        part->flag2c &= ~6;
        part->m_Anim.flags &= ~0x80;
    }
    else
    {
        part->flag2c |= 6;
        part->m_Anim.flags |= 0x80;
    }
}

void fn_802316A4(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    fn_801C14D8(part, updateArg);
    if (part->id == 2)
        updatePart(part, npc->unitWork[10] == 1);
    else if (part->id == 3)
        updatePart(part, npc->unitWork[10] == 2);
}

s32 fn_80231800(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    marioGetPtr();
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    Vec3 screen;
    PSMTXMultVec(cam->viewMtx, &npc->position, &screen);
    PSMTX44MultVec(cam->projMtx, &screen, &screen);
    screen.x *= cam->viewport[2] / 2.0f;
    screen.y *= cam->viewport[3] / 2.0f;
    screen.x += 304.0f - cam->viewport[2] / 2.0f;
    screen.y += 240.0f - cam->viewport[3] / 2.0f;
    f32 maxX = 364.0f;
    f32 maxY = 300.0f;
    if (screen.x > maxX || screen.x < -maxX)
        return EVT_RET_CONTINUE;
    if (screen.y > maxY || screen.y < -maxY)
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_802318F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCWork * work = npcGetWorkPtr();
    s32 wait = evtGetValue(script, args[0]);
    s32 count = 0;
    NPCEntry * npc = work->entries;
    for (s32 i = 0; i < work->num; i++, npc++)
    {
        if (npc->flag8 & 1)
        {
            if (npc->tribeId == 234)
                count++;
            if (npc->tribeId == 235)
                count++;
            if (npc->tribeId == 232 && npc->unitWork[10] != 0)
                count++;
            if (npc->tribeId == 233 && npc->unitWork[10] != 0)
                count++;
        }
    }

    if (wait)
    {
        if (evtGetValue(script, args[1]) == 0)
        {
            if (count >= 2)
                return EVT_RET_BLOCK_WEAK;
        }
        else if (count < 2)
            return EVT_RET_BLOCK_WEAK;
    }
    else if (count >= 2)
        evtSetValue(script, args[1], 0);
    else
        evtSetValue(script, args[1], 1);
    return EVT_RET_CONTINUE;
}

s32 fn_80231F94(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 degrees = evtGetValue(script, args[0]);
    f32 distance = npc->unitWork[0];
    f32 angle = (f32) degrees;
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    pos.x += distance * sinf(DEG_TO_RAD(angle));
    pos.z += distance * -cosf(DEG_TO_RAD(angle));
    evtSetValue(script, args[1], (s32) pos.x);
    evtSetValue(script, args[2], (s32) pos.y);
    evtSetValue(script, args[3], (s32) pos.z);
    return EVT_RET_CONTINUE;
}

s32 fn_80232974(EvtEntry * script, bool isFirstCall);
void fn_80232BC4(NPCEntry * npc);
void fn_80232C24(NPCEntry * npc);
void fn_80232EC4(NPCEntry * npc);
void fn_80232F64(NPCEntry * npc);

// Makes the NPC face the player
s32 fn_80232974(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (!npc->flippedTo3d)
    {
        if (npc->position.x <= mario->position.x)
            npc->axisMovementUnit = 1;
        else
            npc->axisMovementUnit = -1;
    }
    else
    {
        if (npc->position.z <= mario->position.z)
            npc->axisMovementUnit = 1;
        else
            npc->axisMovementUnit = -1;
    }
    return EVT_RET_CONTINUE;
}

// Turns off parts 2 and 1
static inline void hideParts(NPCEntry * npc)
{
    npc->unitWork[4] = 1;
    npcGetPartById(npc, 2)->flag2c |= 6;
    npcGetPartById(npc, 1)->flag2c |= 6;
}

void fn_80232BC4(NPCEntry * npc)
{
    hideParts(npc);
}

void fn_80232C24(NPCEntry * npc)
{
    hideParts(npc);
}

// Releases the three NPCs in unitWork[1] to unitWork[3]. Each one gets the IDs of all three and
// the index of this NPC in the setup file.
void fn_80232EC4(NPCEntry * npc)
{
    for (s32 i = 1; i <= 3; i++)
    {
        NPCEntry * other = npcIdToPtr(npc->unitWork[i]);
        // All three IDs must refer to live NPCs when the group is released.
        other->unitWork[3] = npc->unitWork[1];
        other->unitWork[4] = npc->unitWork[2];
        other->unitWork[5] = npc->unitWork[3];
        other->unitWork[6] = npc->setupFileIndex;
        other->unknown_0x6ac = fn_80232F64;
        NPCPart * part = npcGetPartById(other, 1);
        part->flag2c &= ~6;
    }
}

// Set the setup flag once no other member of the group is active.
void fn_80232F64(NPCEntry * npc)
{
    for (s32 i = 3; i <= 5; i++)
    {
        NPCEntry * other = npcIdToPtr(npc->unitWork[i]);
        if (other != NULL && !(other->flag8 & 0x80000000) && other->id != npc->id)
            return;
    }
    s32 index = npc->unitWork[6];
    if (index >= 1)
        npcGetWorkPtr()->setup.flags[index / 32] |= 1u << (index % 32);
}

// Returns half the vertical distance to the saved position, 70 percent of unitWork[3], and whether
// half the distance is below 3
s32 fn_802320E0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 height;
    memcpy(&height, &npc->unitWork[2], sizeof(height));
    f32 half = (f32) fabs(npc->position.y - height) * 0.5f;
    f32 scaled = npc->unitWork[3] * 0.7f;
    s32 isNear = 0;
    if (half < 3.0f)
        isNear = 1;
    evtSetValue(script, args[0], (s32) half);
    evtSetValue(script, args[1], (s32) scaled);
    evtSetValue(script, args[2], isNear);
    return EVT_RET_CONTINUE;
}

// Saves the height of the NPC and starts a timer
s32 fn_802321CC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unitWork[1] = 1;
    memcpy(&npc->unitWork[2], &npc->position.y, sizeof(f32));
    npc->unitWork[3] = 0;
    npc->timerDuration[0] = 1000.0f;
    npc->timerElapsed[0] = 0.0f;
    return EVT_RET_CONTINUE;
}

s32 fn_80232A04(EvtEntry * script, bool isFirstCall);
s32 fn_80233028(EvtEntry * script, bool isFirstCall);

// Fills the part of the setup data that both functions share
static inline void initChildSetup(MiscSetupDataV6 * setup, NPCEntry * parent)
{
    memset(setup, 0, sizeof(*setup));
    setup->unknown_0x04 = 4000;
    setup->unknown_0x08 = 4000;
    setup->unknown_0x50 = (u32) parent->axisMovementUnit;
    setup->unknown_0x54 = (u32) parent->flippedTo3d;
}

static inline void startChildScript(NPCEntry * child)
{
    EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
    entry->ownerNPC = child;
    child->unkEvtId = entry->id;
    child->elapsedTicks = 0;
}

// Creates an NPC 50 units in front of its owner. Both remember the ID of the other.
s32 fn_80232A04(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    marioGetPtr(); // the original does not use the result
    if (isFirstCall)
    {
        NPCEntry * npc = (NPCEntry *) script->ownerNPC;
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        if (!npc->flippedTo3d)
        {
            if (npc->axisMovementUnit == -1)
                pos.x -= 50.0;
            else
                pos.x += 50.0;
        }
        else
        {
            if (npc->axisMovementUnit == -1)
                pos.z -= 50.0;
            else
                pos.z += 50.0;
        }
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 4;
        child = npcEntryFromSetupEnemy(0, &pos, 228, setup);
        child->unitWork[6] = npc->id;
        npc->unitWork[13] = child->id;
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
    }
    child = (NPCEntry *) script->tempS[0];
    if (script->tempS[1] != 0)
    {
        if (evtCheckID(script->tempS[1]))
            return EVT_RET_BLOCK_WEAK;
        script->tempS[1] = 0;
    }
    if (script->tempS[1] == 0)
    {
        startChildScript(child);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

// Spawn a child at the parent position and return its ID.
// NPC 1 carries the key if the owner has one.
s32 fn_80233028(EvtEntry * script, bool isFirstCall)
{
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    NPCEntry * child;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    EvtScriptCode idOut = args[1];
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        s32 templateId;
        if (npc->tribeId == 134)
            templateId = 145;
        else if (npc->tribeId == 136)
            templateId = 290;
        else if (npc->tribeId == 138)
            templateId = 292;
        else
            templateId = 372;
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        script->tempS[0] = (s32) child;
        child->flippedTo3d = npc->flippedTo3d;
        child->unitWork[1] = irand(179);
        if (index % 2 != 0)
            child->unitWork[1] = irand(179) + 180;
        if (index == 1 && (npc->unitWork[4] == ITEM_ID_KEY_DAN_KEY ||
                           npc->unitWork[4] == ITEM_ID_KEY_URA_DAN_KEY))
            child->dropItemId = npc->unitWork[4];
        script->tempS[1] = child->onSpawnEvtId;
    }
    child = (NPCEntry *) script->tempS[0];
    if (script->tempS[1] != 0)
    {
        if (evtCheckID(script->tempS[1]))
            return EVT_RET_BLOCK_WEAK;
        script->tempS[1] = 0;
    }
    if (script->tempS[1] == 0)
    {
        startChildScript(child);
        evtSetValue(script, idOut, child->id);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}


s32 fn_80231D98(EvtEntry * script, bool isFirstCall);

// Creates an NPC in front of its owner and starts a timer in the owner
s32 fn_80231D98(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    MiscSetupDataV6 * setup = &data;
    marioGetPtr(); // the original does not use the result
    if (isFirstCall)
    {
        NPCEntry * npc = (NPCEntry *) script->ownerNPC;
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y += 20.0f;
        if (!npc->flippedTo3d)
            pos.x += 20.0f * npc->axisMovementUnit;
        else
            pos.z += 20.0f * npc->axisMovementUnit;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 4;
        child = npcEntryFromSetupEnemy(0, &pos, 227, setup);
        child->unitWork[0] = npc->unitWork[14];
        npc->unitWork[13] = child->id;
        npc->timerDuration[0] = 3.0f;
        npc->timerElapsed[0] = 0.0f;
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
    }
    child = (NPCEntry *) script->tempS[0];
    if (script->tempS[1] != 0)
    {
        if (evtCheckID(script->tempS[1]))
            return EVT_RET_BLOCK_WEAK;
        script->tempS[1] = 0;
    }
    if (script->tempS[1] == 0)
    {
        startChildScript(child);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_80231B18(EvtEntry * script, bool isFirstCall);

s32 fn_80231B18(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    Vec3 target, origin;
    f32 spacing = 80.0f;
    target.x = mario->position.x;
    target.y = mario->position.y;
    target.z = mario->position.z;
    origin.x = npc->position.x;
    origin.y = npc->position.y;
    origin.z = npc->position.z;
    if (!npc->flippedTo3d)
        target.z = origin.z;
    f32 distance = distABf(origin.x, origin.z, target.x, target.z);
    if (npc->unitWork[0] != 2)
        distance = 0.0f;
    f32 x = npc->position.x;
    f32 y = npc->position.y;
    f32 z = npc->position.z;
    BOOL stay = false;
    if (distance < spacing)
        stay = true;
    if (!npc->flippedTo3d)
    {
        if (npc->position.x >= mario->position.x)
        {
            npc->axisMovementUnit = -1;
            x = mario->position.x + spacing;
        }
        else
        {
            npc->axisMovementUnit = 1;
            x = mario->position.x - spacing;
        }
    }
    else if (npc->position.z >= mario->position.z)
    {
        npc->axisMovementUnit = -1;
        z = mario->position.z + spacing;
        if (npc->position.z < z)
            stay = true;
    }
    else
    {
        npc->axisMovementUnit = 1;
        z = mario->position.z - spacing;
        if (npc->position.z > z)
            stay = true;
    }
    if (stay)
    {
        x = npc->position.x;
        z = npc->position.z;
    }
    f32 angle = !npc->flippedTo3d
                    ? angleABf(x, 0.0f, target.x, 0.0f)
                    : angleABf(x, z + npc->axisMovementUnit * 20, target.x, target.z);
    npc->unitWork[14] = (s32) angle;
    evtSetValue(script, args[0], (s32) x);
    evtSetValue(script, args[1], (s32) y);
    evtSetValue(script, args[2], (s32) z);
    evtSetValue(script, args[3], stay);
    return EVT_RET_CONTINUE;
}

void fn_801E2E80(NPCEntry * npc);

s32 fn_80232200(EvtEntry * script, bool isFirstCall);

// The horizontal and vertical steps use the same elapsed time in milliseconds.
s32 fn_80232200(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 x = (f32) evtGetValue(script, args[0]);
    f32 y = (f32) evtGetValue(script, args[1]);
    f32 z = (f32) evtGetValue(script, args[2]);
    s32 duration = evtGetValue(script, args[3]);
    f32 height = (f32) evtGetValue(script, args[4]);
    if (isFirstCall)
    {
        npc->timerElapsed[0] = 0.0f;
        npc->timerDuration[0] = 100.0f;
        npc->timerElapsed[1] = 0.0f;
        npc->timerDuration[1] = 100.0f;
        npc->jumpStart.x = npc->position.x;
        npc->jumpStart.y = npc->position.y;
        npc->jumpStart.z = npc->position.z;
        npc->moveTarget.x = npc->position.x;
        npc->moveTarget.y = npc->position.y;
        npc->moveTarget.z = npc->position.z;
        script->tempF[0] = -4.0f * height;
        script->tempF[1] = y - npc->jumpStart.y - script->tempF[0];
        npc->unitWorkF[2] = npc->position.y;
        npc->unitWork[3] = 0;
        npc->unitWorkF[6] = npc->position.x;
        npc->unitWorkF[7] = npc->position.y;
        npc->unitWorkF[8] = npc->position.z;
        npc->unknown_0x6d4 = fn_801E2E80;
    }
    else if (npc->unknown_0x40c != NULL)
    {
        return EVT_RET_CONTINUE;
    }
    else if (npc->unknown_0x410 != 0)
    {
        npc->timerElapsed[0] = 0.001f * duration - npc->timerElapsed[0];
        s32 time = (s32) (1000.0f * npc->timerElapsed[0]);
        f32 t = (f32) time / duration;
        npc->unitWorkF[6] = npc->jumpStart.x + time * (x - npc->jumpStart.x) / duration;
        npc->unitWorkF[8] = npc->jumpStart.z + time * (z - npc->jumpStart.z) / duration;
        npc->unitWorkF[7] = npc->jumpStart.y + t * (script->tempF[0] * t + script->tempF[1]);
    }
    else if (npc->unknown_0x408 != NULL)
    {
        npc->unitWork[1] *= -1;
    }
    if (npc->unitWorkF[2] < npc->position.y)
        npc->unitWorkF[2] = npc->position.y;

    s32 time = (s32) (1000.0f * npc->timerElapsed[0]);
    npc->unitWork[3] = (s32) (1000.0f * npc->timerElapsed[1]);
    f32 t = (f32) time / duration;
    f32 nextX = npc->jumpStart.x + time * (x - npc->jumpStart.x) / duration;
    f32 nextZ = npc->jumpStart.z + time * (z - npc->jumpStart.z) / duration;
    f32 nextY = npc->jumpStart.y + t * (script->tempF[0] * t + script->tempF[1]);
    npc->moveDelta.x = nextX - npc->unitWorkF[6];
    npc->moveDelta.y = nextY - npc->unitWorkF[7];
    npc->moveDelta.z = nextZ - npc->unitWorkF[8];
    npc->moveDelta.x *= npc->unitWork[1];
    npc->unitWorkF[6] = nextX;
    npc->unitWorkF[7] = nextY;
    npc->unitWorkF[8] = nextZ;
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_802325E8
// NOT_DECOMPILED fn_8023276C
// NOT_DECOMPILED fn_80232C20
// NOT_DECOMPILED fn_80232C80
// NOT_DECOMPILED fn_80232C84

}
