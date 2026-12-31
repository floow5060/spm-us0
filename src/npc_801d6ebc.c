/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/mario_pouch.h>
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
#include <evt_cmd.h>

extern "C" {

s32 npcHandleHitXp(MarioWork * mp, NPCEntry * npc, s32 baseXp, s32 combo);
EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);

f32 fn_801C2834(NPCEntry * npc);
void fn_801D6EBC(NPCEntry * npc);
void fn_801D6ED4(NPCEntry * npc);
s32 fn_801D745C(EvtEntry * script, bool isFirstCall);
s32 fn_801D74F4(EvtEntry * script, bool isFirstCall);
void fn_801D7868(NPCEntry * npc);
s32 fn_801D7898(EvtEntry * script, bool isFirstCall);

void fn_801D6EBC(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
    npc->unitWork[4] = 1;
}

void fn_801D6ED4(NPCEntry * npc)
{
    if (npc->misterI.evtId != 0)
    {
        evtDeleteID(npc->misterI.evtId);
        npc->misterI.evtId = 0;
    }
}

s32 fn_801D745C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    s32 xp = npcHandleHitXp(mario, npc, (s16) npcGetKillXp(npc), 0);
    if (xp != 0)
        pouchAddXp(xp);
    fn_800C7B40(0, npc->position.x, 0.5f * fn_801C2834(npc) + npc->position.y,
                npc->position.z - 2.0f, 2.0f);
    fn_801A9F04(npc);
    return EVT_RET_CONTINUE;
}

s32 fn_801D74F4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    return npc->unitWork[5] != 0 ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

void fn_801D7868(NPCEntry * npc)
{
    npc->moveMode = (NPCMoveMode) 12;
    npc->moveSpeed *= -1.0f;
    npc->duration45c = 4.5f;
    npc->elapsed44c = 0.0f;
}

s32 fn_801D7898(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->moveSpeed = npc->tribeId == NPC_MISTER_I_PROJ ? 100.0f : 200.0f;
    npc->duration45c = 4.5f;
    npc->elapsed44c = 0.0f;
    return EVT_RET_CONTINUE;
}


// NOT_DECOMPILED fn_801D6F30

// NOT_DECOMPILED fn_801D7894

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB16C(NPCEntry * npc);
s32 fn_801D6F18(NPCEntry * npc, s32 mode);
void fn_801D784C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801D7864(NPCEntry * npc);

s32 fn_801D6F18(NPCEntry * npc, s32 mode)
{
    if (mode == 0)
        npc->misterI.angles[0] = 135.0f;
    return 1;
}

void fn_801D784C(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->moveSpeed = 0.0f;
    npc->duration45c = 0.3f;
    npc->elapsed44c = 0.0f;
    fn_801CAEE0(npc, part, pos);
}

void fn_801D7864(NPCEntry * npc)
{
    fn_801CB16C(npc);
}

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
    child->unknown_0x42c = 0;
    child->unknown_0x428 = 0;
}
s32 fn_801D75F0(EvtEntry * script, bool isFirstCall);
s32 fn_801D78D0(EvtEntry * script, bool isFirstCall);

// NOT_DECOMPILED fn_801D7510

s32 fn_801D75F0(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 * setup = &data;
    marioGetPtr(); // the original does not use the result
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y += 28.0f;
        pos.x += 24.0f * (f32) sin(DEG_TO_RAD(npc->misterI.angles[2])) *
                 (f32) sin(DEG_TO_RAD(npc->misterI.angles[3]));
        f32 cosY = (f32) cos(DEG_TO_RAD(npc->misterI.angles[3]));
        f32 horizontal = 24.0f * (f32) sin(DEG_TO_RAD(npc->misterI.angles[2]));
        pos.z += horizontal * -cosY;
        pos.y += 24.0f * -(f32) cos(DEG_TO_RAD(npc->misterI.angles[2]));
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 4;
        s32 templateId;
        if (npc->tribeId == NPC_MISTER_I)
            templateId = 281;
        else if (npc->tribeId == NPC_RED_I)
            templateId = 282;
        else
            templateId = 377;
        child = npcEntryFromSetupEnemy(0, &pos, templateId, setup);
        child->projectile.angleX = npc->misterI.angles[2];
        child->projectile.angleY = npc->misterI.angles[3];
        child->m_Anim.unknown_0xcc = 1;
        child->m_Anim.rotation.x = 0.0f;
        child->m_Anim.rotation.y = 90.0f + -child->projectile.angleY;
        child->m_Anim.rotation.z = 90.0f + child->projectile.angleX;
        child->m_Anim.flags |= 0x40;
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

s32 fn_801D78D0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->unknown_0x40c != NULL || npc->unknown_0x408 != NULL || npc->unknown_0x410 != 0)
        return EVT_RET_CONTINUE;
    if (npc->elapsed44c >= npc->duration45c)
        return EVT_RET_CONTINUE;
    npc->moveDelta.x = (f32) sin(DEG_TO_RAD(npc->projectile.angleX)) *
                       (f32) sin(DEG_TO_RAD(npc->projectile.angleY));
    f32 cosY = (f32) cos(DEG_TO_RAD(npc->projectile.angleY));
    f32 sinX = (f32) sin(DEG_TO_RAD(npc->projectile.angleX));
    npc->moveDelta.z = sinX * -cosY;
    npc->moveDelta.y = -(f32) cos(DEG_TO_RAD(npc->projectile.angleX));
    PSVECScale(&npc->moveDelta, &npc->moveDelta, npc->moveSpeed * npc->deltaSeconds);
    return EVT_RET_BLOCK_WEAK;
}

}
