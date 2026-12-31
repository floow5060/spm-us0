/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/effdrv.h>
#include <wii/mtx.h>
#include <spm/system.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <evt_cmd.h>

extern "C" {


EffEntry * fn_800B8828(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800B8A94(EffEntry * entry, f32 angle);
EffEntry * fn_800B9554(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800B9704(EffEntry * entry, f32 angle);
s32 fn_8022080C(EvtEntry * script, bool isFirstCall);

// Starts the poison breath (mode 0) or the ice breath at an offset along the NPC's movement axis
s32 fn_8022080C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 mode = evtGetValue(script, args[0]);
    // The original reads these four arguments, but doesn't use them
    evtGetValue(script, args[1]);
    evtGetValue(script, args[2]);
    evtGetValue(script, args[3]);
    evtGetValue(script, args[4]);
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    pos.y += 16.0f;
    f32 angle;
    if (!npc->flippedTo3d)
    {
        pos.x += -25 * npc->axisMovementUnit;
        angle = npc->axisMovementUnit == 1 ? 180.0f : 0.0f;
    }
    else
    {
        pos.z += -25 * npc->axisMovementUnit;
        angle = npc->axisMovementUnit == 1 ? 90.0f : 270.0f;
    }
    EffEntry * effect;
    if (mode == 0)
    {
        effect = fn_800B9554(0, pos.x, pos.y, pos.z, 1.5f);
        fn_800B9704(effect, angle);
    }
    else
    {
        effect = fn_800B8828(0, pos.x, pos.y, pos.z, 1.5f);
        fn_800B8A94(effect, angle);
    }
    npc->unitWork[0] = (s32) effect;
    return EVT_RET_CONTINUE;
}

void fn_802209B4(NPCEntry * npc);
void fn_80220A1C(NPCEntry * npc);
void fn_80220A24(NPCEntry * npc);
s32 fn_80220AA8(EvtEntry * script, bool isFirstCall);
s32 fn_80220C58(EvtEntry * script, bool isFirstCall);
s32 fn_80220D40(EvtEntry * script, bool isFirstCall);

// Sets the distances for the attack and misc script checks, short in the depth of the NPC's view
static inline void setCheckBounds(NPCEntry * npc)
{
    if (!npc->flippedTo3d)
    {
        npc->unknown_0x550.x = 240.0f;
        npc->unknown_0x55c.x = 240.0f;
        npc->unknown_0x550.y = 120.0f;
        npc->unknown_0x55c.y = 120.0f;
        npc->unknown_0x550.z = 40.0f;
        npc->unknown_0x55c.z = 40.0f;
    }
    else
    {
        npc->unknown_0x550.x = 40.0f;
        npc->unknown_0x55c.x = 40.0f;
        npc->unknown_0x550.y = 120.0f;
        npc->unknown_0x55c.y = 120.0f;
        npc->unknown_0x550.z = 240.0f;
        npc->unknown_0x55c.z = 240.0f;
    }
}

void fn_802209B4(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
    setCheckBounds(npc);
}

// Ends the effect in unitWork[2]
void fn_80220A1C(NPCEntry * npc)
{
    effSoftDelete((EffEntry *) npc->unitWork[2]);
}

// Attacks Mario with part 1, except during motion 32
void fn_80220A24(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    MarioWork * mario = marioGetPtr();
    npc->unitWork[1] = 1;
    s32 motion = mario->trigFlags & 1 ? mario->prevMotionId : mario->motionId;
    if (motion != MOT_32)
        npcDamageMario(npc, part, &part->position, 0x4000, part->attackPower, 4);
}

// Turns the NPC to Mario
s32 fn_80220AA8(EvtEntry * script, bool isFirstCall)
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

s32 fn_8012AA1C();
f32 fn_801C2834(NPCEntry * npc);
EffEntry * fn_800AFBD4(s32 type);
void fn_800AFCDC(EffEntry * entry, s32 evtId, const char * name);
EffEntry * fn_800B0060(s16 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800B01B8(EffEntry * entry, s32 evtId, const char * name);
s32 fn_80220B38(EvtEntry * script, bool isFirstCall);
s32 fn_80220DA4(EvtEntry * script, bool isFirstCall);
s32 fn_80220DF8(EvtEntry * script, bool isFirstCall);

// Creates a music note above the NPC, moved to one of four sides
s32 fn_80220B38(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 mode = evtGetValue(script, args[0]);
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    switch (mode)
    {
        case 0:
            pos.x -= 5.0f;
            pos.z -= 4.0f;
            break;
        case 1:
            pos.x += 5.0f;
            pos.z -= 4.0f;
            break;
        case 2:
            pos.z -= 5.0f;
            pos.x += 4.0f;
            break;
        case 3:
            pos.z += 5.0f;
            pos.x += 4.0f;
            break;
    }
    pos.y += 10.0f + fn_801C2834(npc);
    fn_800B01B8(fn_800B0060(0, pos.x, pos.y, pos.z, 1.0f), -1, npc->name);
    return EVT_RET_CONTINUE;
}

// Returns a point away from Mario, 200 units along X in 2D or 100 units along Z in 3D
s32 fn_80220C58(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    f32 x;
    f32 z;
    if (!npc->flippedTo3d)
    {
        x = mario->position.x > npc->position.x ? npc->position.x - 200.0f :
                                                  200.0f + npc->position.x;
        z = npc->position.z;
    }
    else
    {
        z = mario->position.z > npc->position.z ? npc->position.z - 100.0f :
                                                  100.0f + npc->position.z;
        x = npc->position.x;
    }
    evtSetValue(script, args[0], (s32) x);
    evtSetValue(script, args[1], (s32) z);
    return EVT_RET_CONTINUE;
}

s32 fn_80220D40(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    setCheckBounds((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

// Creates a sparkle effect on the NPC if unitWork[0] is set
s32 fn_80220DA4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->unitWork[0] == 0)
        return EVT_RET_CONTINUE;
    fn_800AFCDC(fn_800AFBD4(0), -1, npc->name);
    return EVT_RET_CONTINUE;
}

// Sets unitWork[1] once Mario is within 60 units in the same dimension. Never ends by itself.
s32 fn_80220DF8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (npc->unitWork[0] == 0)
        return EVT_RET_BLOCK_WEAK;
    if (!npc->flippedTo3d)
    {
        if (marioCheck3d() == 1)
            return EVT_RET_BLOCK_WEAK;
    }
    else
    {
        if (!marioCheck3d())
            return EVT_RET_BLOCK_WEAK;
    }
    Vec3 npcPos;
    npcPos.x = npc->position.x;
    npcPos.y = npc->position.y;
    npcPos.z = npc->position.z;
    Vec3 marioPos;
    marioPos.x = mario->position.x;
    marioPos.y = mario->position.y;
    marioPos.z = mario->position.z;
    if (!npc->flippedTo3d)
        marioPos.z = npcPos.z;
    if (60.0f < PSVECDistance(&npcPos, &marioPos))
        return EVT_RET_BLOCK_WEAK;
    if (!(npc->flagC & 0x2000) && fn_8012AA1C())
        return EVT_RET_BLOCK_WEAK;
    npc->unitWork[1] = 1;
    npc->flags_398 |= 1;
    npc->flag8 &= ~0x800;
    return EVT_RET_BLOCK_WEAK;
}

}
