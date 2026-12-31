/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/mario_hit.h>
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

BOOL fn_801B11C4(NPCEntry * npc);
extern NPCTribeAnimDef lbl_803EFB98[];

void fn_801D4CEC(NPCPart * part, Unk param_2);

// Hangs parts 3 to 14 as a chain between parts 1 and 15. The shorter the chain is pulled,
// the more it sags.
void fn_801D4CEC(NPCPart * part, Unk param_2)
{
    (void) param_2;
    NPCEntry * npc = part->owner;
    s32 i;
    NPCPart * start = npcGetPartById(npc, 1);
    NPCPart * end = npcGetPartById(npc, 15);
    if (start == NULL || end == NULL)
        return;

    f32 spacing = PSVECDistance(&start->position, &end->position) / 12.0f;
    if (spacing < 8.0f)
        spacing = 8.0f;
    f32 drop = 300.0f / (spacing * spacing);

    NPCPart * body = npcGetPartById(npc, 1);
    NPCPart * first = npcGetPartById(npc, 3);
    first->position.x = body->position.x;
    first->position.y = body->position.y;
    first->position.z = body->position.z;
    if (npc->unitWork[0] == 0)
    {
        first->position.x -= 25.0f;
        first->position.y += 10.0f;
    }
    else
    {
        first->position.x += 25.0f;
        first->position.y += 10.0f;
    }

    Vec3 a;
    Vec3 b;
    // Both passes assume parts 3 to 14 exist and the distance after lowering is nonzero.
    for (i = 3; i < 14; i++)
    {
        NPCPart * previous = npcGetPartById(npc, i);
        NPCPart * link = npcGetPartById(npc, i + 1);
        a.x = previous->position.x;
        a.y = previous->position.y;
        a.z = previous->position.z;
        b.x = link->position.x;
        b.y = link->position.y;
        b.z = link->position.z;
        b.y -= drop;
        f32 t = 1.0f - spacing / PSVECDistance(&a, &b);
        b.x += t * (a.x - b.x);
        b.y += t * (a.y - b.y);
        b.z += t * (a.z - b.z);
        if (b.y < 0.0f)
            b.y = 0.0f;
        link->position.x = b.x;
        link->position.y = b.y;
        link->position.z = b.z;
    }
    for (i = 15; i > 4; i--)
    {
        NPCPart * previous = npcGetPartById(npc, i);
        NPCPart * link = npcGetPartById(npc, i - 1);
        a.x = previous->position.x;
        a.y = previous->position.y;
        a.z = previous->position.z;
        b.x = link->position.x;
        b.y = link->position.y;
        b.z = link->position.z;
        b.y -= drop;
        f32 t = 1.0f - spacing / PSVECDistance(&a, &b);
        b.x += t * (a.x - b.x);
        b.y += t * (a.y - b.y);
        b.z += t * (a.z - b.z);
        if (b.y < 0.0f)
            b.y = 0.0f;
        link->position.x = b.x;
        link->position.y = b.y;
        link->position.z = b.z;
    }

    if (!camCheck3d(CAM_ID_3D))
    {
        for (i = 3; i < 14; i++)
            npcGetPartById(npc, i)->position.z = -145.0f;
    }
}

void fn_801D5050(NPCPart * part, Unk updateArg);

// Sets the hitbox and the offset of the two parts, depending on whether the NPC is being carried
void fn_801D5050(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    s32 index = 0;
    if (part->id != 1)
        index = 1;
    s32 direction = npc->unitWork[0] > 0 ? npc->axisMovementUnit : -npc->axisMovementUnit;
    if (npc->moveMode == NPC_MOVE_GRABBED && !(npc->flag46C & 4))
    {
        if (index == 0)
        {
            part->hitboxScale = (Vec3) {18.0f, 40.0f, 20.0f};
            part->positionDelta = (Vec3) {0.0f, -20.0f, 0.0f};
        }
        else
        {
            part->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
            part->positionDelta = (Vec3) {(f32) (-20 * direction), -45.0f, 0.0f};
        }
    }
    else
    {
        if (index == 0)
        {
            part->hitboxScale = (Vec3) {40.0f, 18.0f, 20.0f};
            part->positionDelta = (Vec3) {0.0f, 0.0f, 0.0f};
        }
        else
        {
            part->hitboxScale = (Vec3) {45.0f, 45.0f, 45.0f};
            part->positionDelta = (Vec3) {(f32) (40 * direction), 20.0f, 0.0f};
        }
    }
    fn_801C14D8(part, updateArg);
}

// NOT_DECOMPILED fn_801D52B4

s32 fn_801D52EC(EvtEntry * script, bool isFirstCall);

s32 fn_801D52EC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->m_Anim.tribeAnims == lbl_803EFB98)
        npc->unitWork[0] = 1;
    else
        npc->unitWork[0] = 0;
    return EVT_RET_CONTINUE;
}

s32 fn_801D5320(EvtEntry * script, bool isFirstCall);
s32 fn_801D53BC(EvtEntry * script, bool isFirstCall);
BOOL fn_801D549C(NPCEntry * npc);
s32 fn_801D555C(EvtEntry * script, bool isFirstCall);

// Returns whether Mario stands on something and can be controlled, except while flipping
s32 fn_801D5320(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mario = marioGetPtr();
    if (mario->hitObjRide != NULL && marioCtrlOnChk() && marioChkKey() &&
        mario->motionId != MOT_FLIP)
        evtSetValue(script, args[0], 1);
    else
        evtSetValue(script, args[0], 0);
    return EVT_RET_CONTINUE;
}

// Adjust Mario's scale toward the requested size on each call.
s32 fn_801D53BC(EvtEntry * script, bool isFirstCall)
{
    MarioWork * mario = marioGetPtr();
    EvtScriptCode * args = script->pCurData;
    f32 size = evtGetFloat(script, args[0]);
    if (isFirstCall)
    {
        script->tempF[0] = size / fn_80130D24();
        script->tempF[1] = size / fn_80130E40();
        if (script->tempF[0] > 1.0f)
            script->tempF[0] = 1.0f;
        if (script->tempF[1] > 1.0f)
            script->tempF[1] = 1.0f;
    }
    mario->scale.x += (script->tempF[0] - mario->scale.x) / 4.0f;
    mario->scale.y += (script->tempF[1] - mario->scale.y) / 4.0f;
    return EVT_RET_BLOCK_WEAK;
}

// fn_801B11C4, but only if Mario is on the same side of the NPC as its part 2
BOOL fn_801D549C(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    if (mario == NULL)
        return false;
    NPCPart * part = npcGetPartById(npc, 2);
    f32 partAngle = angleABf(npc->position.x, npc->position.z, part->position.x,
                             part->position.z);
    f32 marioAngle = angleABf(npc->position.x, npc->position.z, mario->position.x,
                              mario->position.z);
    if (fabsf(compAngle(partAngle, marioAngle)) >= 90.0f)
        return false;
    return fn_801B11C4(npc);
}

// Makes Mario drop the caught NPC if bit 0 of its flag8 is set
s32 fn_801D555C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MarioWork * mario = marioGetPtr();
    if (mario->caught.npc != NULL && mario->catchType == 1 && (mario->caught.npc->flag8 & 1))
        npcDropFromCatch(mario->unknown_0x18);
    return EVT_RET_CONTINUE;
}

void fn_801D55AC(NPCEntry * npc, Vec3 * min, Vec3 * max);
void fn_801D5604(NPCEntry * npc);
void fn_801D5648(NPCEntry * npc);
void fn_801D5658(NPCEntry * npc);
void fn_801D5668(NPCEntry * npc);
void fn_801D56AC(NPCPart * part, Unk updateArg);
void fn_801D56E4(NPCPart * part, Unk updateArg);
void fn_801D571C(NPCPart * part, Unk updateArg);
void fn_801D5754(NPCPart * part, Unk updateArg);

// Moves the bounding box up while the NPC is being carried
void fn_801D55AC(NPCEntry * npc, Vec3 * min, Vec3 * max)
{
    if (npc->moveMode == NPC_MOVE_GRABBED && !(npc->flag46C & 4))
    {
        min->y += 30.0f;
        max->y += 10.0f;
        if (max->y <= min->y)
            max->y += 2.0f;
    }
}

// Ends the script whose id is in unitWork[0]
void fn_801D5604(NPCEntry * npc)
{
    if (npc->unitWork[0] != 0)
    {
        evtDeleteID(npc->unitWork[0]);
        npc->unitWork[0] = 0;
    }
}

void fn_801D5648(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
}

void fn_801D5658(NPCEntry * npc)
{
    npc->m_Anim.flags &= ~0x80;
}

// Ends the script whose id is in unitWork[0]
void fn_801D5668(NPCEntry * npc)
{
    if (npc->unitWork[0] != 0)
    {
        evtDeleteID(npc->unitWork[0]);
        npc->unitWork[0] = 0;
    }
}

void fn_801D56AC(NPCPart * part, Unk updateArg)
{
    fn_801C14D8(part, updateArg);
    part->m_Anim.flags |= 0x80;
}

void fn_801D56E4(NPCPart * part, Unk updateArg)
{
    fn_801C14D8(part, updateArg);
    part->m_Anim.flags |= 0x80;
}

void fn_801D571C(NPCPart * part, Unk updateArg)
{
    fn_801C14D8(part, updateArg);
    part->m_Anim.flags |= 0x80;
}

void fn_801D5754(NPCPart * part, Unk updateArg)
{
    fn_801C14D8(part, updateArg);
    part->m_Anim.flags |= 0x80;
}

}
