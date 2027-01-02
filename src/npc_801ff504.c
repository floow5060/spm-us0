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
#include <spm/mario_pouch.h>
#include <spm/item_data_ids.h>
#include <spm/wpadmgr.h>
#include <spm/npcdrv.h>
#include <evt_cmd.h>

extern "C" {

typedef void (NpcPartCallback)(NPCEntry * npc, NPCPart * part);

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CBCA4(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801D05DC(NPCEntry * npc, Unk param_2, s32 type, Vec3 * pos, s32 param_5);
void fn_800AA334(EffEntry * entry, s32 mode);
void fn_801FF504(NPCEntry * npc);
void fn_801FF598(NPCEntry * npc);
void fn_801FF5E0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801FF5EC(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801FF5F8(NPCEntry * npc, NPCPart * part, Vec3 * pos);
s32 fn_801FF604(EvtEntry * script, bool isFirstCall);
void fn_801FF698(NPCEntry * npc, s32 param_2, s32 param_3);
void fn_801FF73C(NPCEntry * npc, Unk param_2, s32 type, Vec3 * pos, s32 param_5);

void fn_801FF504(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    Vec3 pos;
    fn_801B3F84(part, &pos);
    npcDamageMario(npc, part, &pos, 0, part->attackPower, 0);
    NpcPartCallback * callback = (NpcPartCallback *) fn_801C258C(npc, 12);
    if (callback != NULL)
        callback(npc, part);
    npc->flag8 |= 0x80000000;
}

void fn_801FF598(NPCEntry * npc)
{
    if (npc->unitWork[3] != 0)
    {
        fn_800AA334((EffEntry *) npc->unitWork[3], 0);
        npc->unitWork[3] = 0;
    }
}

void fn_801FF5E0(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->gravity = 1.0f;
    fn_801CAEE0(npc, part, pos);
}

void fn_801FF5EC(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->gravity = 1.0f;
    fn_801CB814(npc, part, pos);
}

void fn_801FF5F8(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->gravity = 1.0f;
    fn_801CBCA4(npc, part, pos);
}

s32 fn_801FF604(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtGetFloat(script, args[0]); // the original doesn't use the result
    evtSetValue(script, args[1], 1);
    return EVT_RET_CONTINUE;
}

void fn_801FF698(NPCEntry * npc, s32 param_2, s32 param_3)
{
    marioGetPtr(); // the original doesn't use the result
    if (param_2 == 2 || param_2 == 6)
    {
        if (param_3 == 9 || param_3 == 10 || param_3 == 11 || param_3 == 17)
        {
            npc->flagC |= 0x10;
            npc->unitWork[0] = 3;
            npc->unitWork[1] = 1500;
        }
        else
        {
            npc->unitWork[0] = 2;
            npc->unitWork[1] = 1500;
        }
    }
}

// Plays the sound of a hit
void fn_801FF73C(NPCEntry * npc, Unk param_2, s32 type, Vec3 * pos, s32 param_5)
{
    if (type == 5)
    {
        if (pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A))
            spsndSFXOn_3D("SFX_P_PIKYO_ENEMY_HUMU1", pos);
        else
            npcSfxOn(npc, "SFX_E_SMASH1_NYAN1", pos);
    }
    else
    {
        fn_801D05DC(npc, param_2, type, pos, param_5);
    }
}

s32 fn_801FF654(EvtEntry * script, bool isFirstCall);

s32 fn_801FF654(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    f32 radius = evtGetFloat(script, script->pCurData[0]);
    fn_801C88F0((NPCEntry *) script->ownerNPC, radius, 2);
    return EVT_RET_CONTINUE;
}

}
