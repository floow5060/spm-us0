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
#include <evt_cmd.h>

extern "C" {

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB16C(NPCEntry * npc);
void fn_8021DFAC(NPCPart * part, Unk updateArg);
void fn_8021E04C(NPCPart * part, Unk updateArg);
void fn_8021D6E8(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_8021D734(NPCEntry * npc);
s32 fn_8021D758(EvtEntry * script, bool isFirstCall);
s32 fn_8021D76C(EvtEntry * script, bool isFirstCall);
s32 fn_8021D7C0(EvtEntry * script, bool isFirstCall);
s32 fn_8021D814(EvtEntry * script, bool isFirstCall);
s32 fn_8021D82C(EvtEntry * script, bool isFirstCall);
s32 fn_8021D8AC(NPCEntry * npc, s32 mode);
void fn_8021D8F8(NPCEntry * npc);
s32 fn_8021E214(EvtEntry * script, bool isFirstCall);

void fn_8021D6E8(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    fn_801CAEE0(npc, part, pos);
    part->flag2c |= 6;
    npc->unitWork[4] = 1;
}

void fn_8021D734(NPCEntry * npc)
{
    fn_801CB16C(npc);
}

s32 fn_8021D758(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unitWork[10] = -1;
    return EVT_RET_CONTINUE;
}

s32 fn_8021D76C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (npc->m_Anim.m_nPoseId != -1)
        func_80043b90(npc->m_Anim.m_nPoseId);
    return EVT_RET_CONTINUE;
}

s32 fn_8021D7C0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (npc->m_Anim.m_nPoseId != -1)
        func_80043ca4(npc->m_Anim.m_nPoseId);
    return EVT_RET_CONTINUE;
}

s32 fn_8021D814(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unknown_0x3e4 |= 1;
    return EVT_RET_CONTINUE;
}

s32 fn_8021D82C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 1);
    MarioWork * mario = marioGetPtr();
    if (2500.0f > PSVECSquareDistance(&npc->position, &mario->position))
        npcDamageMario(npc, part, &part->position, 0, part->attackPower, 4);
    return EVT_RET_CONTINUE;
}

s32 fn_8021D8AC(NPCEntry * npc, s32 mode)
{
    (void) npc;
    switch (mode)
    {
        case 1:
        case 2:
            npcDropFromCatch(0);
            return 1;
        case 0:
            return 0;
    }
    return 1;
}

void fn_8021D8F8(NPCEntry * npc)
{
    if ((u32) npc->unitWork[4] != 0xffffffff)
    {
        spsndSFXOff(npc->unitWork[4]);
        npc->unitWork[4] = -1;
    }
}

s32 fn_8021E214(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetFloat(script, args[1], npc->unknown_0x4bc);
    return EVT_RET_CONTINUE;
}

Unk fn_8021D940(NPCEntry * npc); // Table pointer, element type unknown
Unk fn_8021DA8C(NPCEntry * npc); // Table pointer, element type unknown
Unk fn_8021DBD8(NPCEntry * npc); // Table pointer, element type unknown

static inline void setPartData(NPCEntry * npc, NPCPart * part, Unk data)
{
    npc->unknown_0x6f4 = data;
    part->unknown_0x4c = data;
}

static inline void updatePart(NPCPart * part, Unk updateArg)
{
    fn_801C14D8(part, updateArg);
    NPCEntry * npc = part->owner;
    setPartData(npc, part, fn_8021D940(npc));
    if (npc->flag10 & 1)
        setPartData(npc, part, fn_8021DA8C(npc));
    else if (npc->flag10 & 2)
        setPartData(npc, part, fn_8021DBD8(npc));
    else if (npc->unitWork[14] != 0)
        setPartData(npc, part, fn_8021DA8C(npc));
}

void fn_8021DFAC(NPCPart * part, Unk updateArg)
{
    updatePart(part, updateArg);
}

// fn_8021DFAC, but the height of the hitbox depends on the animation
void fn_8021E04C(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    updatePart(part, updateArg);
    if (npc->m_Anim.currentAnim != 25)
        part->hitboxScale.y = 36.0f;
    else
        part->hitboxScale.y = 28.0f;
}

void fn_8021E118(NPCPart * part, Unk updateArg);
void fn_8021DD24(NPCPart * part, Unk updateArg);

void fn_8021E118(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    updatePart(part, updateArg);
    part->m_Anim.flags |= 0x80;
    if (npc->m_Anim.currentAnim != 25)
    {
        part->hitboxScale.y = 36.0f;
        part->flag2c |= 0x10000006;
    }
    else
    {
        part->hitboxScale.y = 28.0f;
        part->flag2c &= ~0x10000006;
    }
}

void fn_8021DD24(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    marioGetPtr(); // the original doesn't use the result
    updatePart(part, updateArg);
    npc->unknown_0x4a4 = 0.0f;
    if (npc->unitWork[13] != 0)
    {
        if (npc->unitWork[14] == 0)
        {
            npc->m_Anim.rotation.y = 0.0f;
            part->hitboxScale.y = 22.0f;
        }
        else
        {
            part->hitboxScale.y = 16.0f;
        }
    }
}

extern NPCTribeAnimDef lbl_80474B60[32];
extern NPCTribeAnimDef lbl_80474C60[34];
extern NPCTribeAnimDef lbl_80474D70[32];

s32 fn_8021E270(EvtEntry * script, bool isFirstCall);
void fn_8021E30C(NPCEntry * npc);
void fn_8021E3A0(NPCEntry * npc, s32 param_2);
void fn_8021E43C(NPCEntry * npc, s32 param_2);

// Selects the table by unitWork[7] and unitWork[13], and its second half if one of the lowest two
// bits of flag10 is set
static inline void selectStateAnims(NPCEntry * npc)
{
    if (npc->unitWork[7] != 0)
    {
        npc->m_Anim.tribeAnims = lbl_80474D70;
        if (npc->flag10 & 3)
            npc->m_Anim.tribeAnims = &lbl_80474D70[16];
    }
    else if (npc->unitWork[13] != 0)
    {
        npc->m_Anim.tribeAnims = lbl_80474C60;
        if (npc->flag10 & 3)
            npc->m_Anim.tribeAnims = &lbl_80474C60[17];
    }
    else
    {
        npc->m_Anim.tribeAnims = lbl_80474B60;
        if (npc->flag10 & 3)
            npc->m_Anim.tribeAnims = &lbl_80474B60[16];
    }
}

s32 fn_8021E270(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    selectStateAnims((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

void fn_8021E30C(NPCEntry * npc)
{
    npc->m_Anim.unknown_0x4c.x = 0.0f;
    if (!(npc->flag8 & 0x40))
        selectStateAnims(npc);
}

// fn_8021E30C, but 4 keeps unknown_0x4c.x
void fn_8021E3A0(NPCEntry * npc, s32 param_2)
{
    if (param_2 != 4)
        npc->m_Anim.unknown_0x4c.x = 0.0f;
    if (!(npc->flag8 & 0x40))
        selectStateAnims(npc);
}

// Selects the animations and, except for -2, ends the sound in unitWork[12]
void fn_8021E43C(NPCEntry * npc, s32 param_2)
{
    npc->flag8 &= ~0x800;
    selectStateAnims(npc);
    if (param_2 != -2 && (u32) npc->unitWork[12] != 0xffffffff)
    {
        spsndSFXOff(npc->unitWork[12]);
        npc->unitWork[12] = -1;
    }
}

// NOT_DECOMPILED fn_8021D754
// NOT_DECOMPILED fn_8021D940
// NOT_DECOMPILED fn_8021DA8C
// NOT_DECOMPILED fn_8021DBD8

// NOT_DECOMPILED fn_8021E2F8

void fn_8021D738(NPCEntry * npc);

void fn_8021D738(NPCEntry * npc)
{
    npc->moveMode = (NPCMoveMode) 12;
    npc->unitWorkF[2] *= -1.0f;
}

void fn_8021DE34(NPCPart * part, Unk updateArg);

void fn_8021DE34(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    updatePart(part, updateArg);
    if (npc->tribeId == 13)
        part->flag2c |= 6;
    else if (npc->unitWork[13] == 0)
    {
        part->m_Anim.flags |= 0x80;
        if (npc->flag10 & 3)
            part->flag2c |= 0x10000006;
        else
            part->flag2c &= ~0x10000006;
    }
    else
    {
        part->m_Anim.flags |= 0x80;
        if (npc->flag10 & 3)
            part->flag2c |= 0x10000006;
        else if (npc->unitWork[14] == 1)
            part->flag2c |= 0x10000006;
        else
            part->flag2c &= ~0x10000006;
    }
}

}
