/*
    This file is partially decompiled and is not linked into the final DOL.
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

void fn_8021D738(NPCEntry * npc);

void fn_8021D738(NPCEntry * npc)
{
    npc->moveMode = (NPCMoveMode) 12;
    npc->unitWorkF[2] *= -1.0f;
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

NPCTribeAnimDef lbl_80474B60[] = {
    { 0, "NKT_S_1"}, { 1, "NKT_W_1"}, { 2, "NKT_R_1"}, { 3, "NKT_T_1"},
    { 4, "NKT_D_1"}, { 7, "NKT_D_1"}, { 6, "NKT_D_1"}, {10, "NKT_Z_1"},
    {11, "NKT_Z_1"}, {14, "NKT_N_1"}, {15, "NKT_Z_1"}, {12, "NKT_K_1"},
    {13, "NKT_Z_1"}, { 8, "NKT_D_1"}, { 9, "NKT_K_1"}, {-1, "NKT_Z_1"},
};

NPCTribeAnimDef lbl_80474BE0[] = {
    { 0, "NKT_A_1"}, { 1, "NKT_A_1"}, { 2, "NKT_A_1"}, { 3, "NKT_A_1"},
    { 4, "NKT_A_1"}, { 7, "NKT_A_1"}, { 6, "NKT_A_1"}, {10, "NKT_A_1"},
    {11, "NKT_A_1"}, {14, "NKT_A_1"}, {15, "NKT_A_1"}, {12, "NKT_A_1"},
    {13, "NKT_A_1"}, { 8, "NKT_A_1"}, { 9, "NKT_A_1"}, {-1, "NKT_Z_1"},
};

NPCTribeAnimDef lbl_80474C60[] = {
    { 0, "NKT_S_1"}, { 1, "NKT_W_1"}, { 2, "NKT_R_1"}, { 3, "NKT_T_1"},
    { 4, "NKT_D_1"}, { 7, "NKT_D_1"}, { 6, "NKT_D_1"}, {10, "NKT_Z_1"},
    {11, "NKT_Z_1"}, {14, "NKT_N_1"}, {15, "NKT_Z_1"}, {12, "NKT_K_1"},
    {13, "NKT_Z_1"}, { 8, "NKT_D_1"}, { 9, "NKT_K_1"}, {25, "NKT_A_1"},
    {-1, "NKT_Z_1"},
};

NPCTribeAnimDef lbl_80474CE8[] = {
    { 0, "NKT_A_1"}, { 1, "NKT_A_1"}, { 2, "NKT_A_1"}, { 3, "NKT_A_1"},
    { 4, "NKT_A_1"}, { 7, "NKT_A_1"}, { 6, "NKT_A_1"}, {10, "NKT_A_1"},
    {11, "NKT_A_1"}, {14, "NKT_A_1"}, {15, "NKT_A_1"}, {12, "NKT_A_1"},
    {13, "NKT_A_1"}, { 8, "NKT_A_1"}, { 9, "NKT_A_1"}, {25, "NKT_A_1"},
    {-1, "NKT_Z_1"},
};

NPCTribeAnimDef lbl_80474D70[] = {
    { 0, "S_1"}, { 1, "W_1"}, { 2, "R_1"}, { 4, "D_1"},
    { 7, "D_1"}, { 6, "D_1"}, {10, "Z_1"}, {11, "Z_1"},
    {14, "N_1"}, {15, "Z_1"}, {12, "K_1"}, {13, "Z_1"},
    { 8, "D_1"}, { 9, "K_1"}, {25, "A_2"}, {-1, "Z_1"},
};

NPCTribeAnimDef lbl_80474DF0[] = {
    { 0, "A_1"}, { 1, "A_1"}, { 2, "A_1"}, { 4, "A_1"},
    { 7, "A_1"}, { 6, "A_1"}, {10, "A_1"}, {11, "A_1"},
    {14, "A_1"}, {15, "A_1"}, {12, "A_1"}, {13, "A_1"},
    { 8, "A_1"}, { 9, "A_1"}, {25, "A_1"}, {-1, "Z_1"},
};

NPCTribeAnimDef lbl_80474E70[] = {
    { 0, "PTP_S_1"}, { 1, "PTP_W_1"}, { 2, "PTP_R_1"}, { 4, "PTP_D_1"},
    { 7, "PTP_D_1"}, { 6, "PTP_D_1"}, {10, "PTP_Z_1"}, {11, "PTP_Z_1"},
    {14, "PTP_N_1"}, {15, "PTP_Z_1"}, {12, "PTP_K_1"}, {13, "PTP_Z_1"},
    { 8, "PTP_D_1"}, { 9, "PTP_K_1"}, {-1, "PTP_Z_1"},
};

NPCTribeAnimDef lbl_80474EE8[] = {
    { 0, "PTP_S_1"}, { 1, "PTP_W_1"}, { 2, "PTP_R_1"}, { 4, "PTP_D_1"},
    { 7, "PTP_D_1"}, { 6, "PTP_D_1"}, {10, "PTP_Z_1"}, {11, "PTP_Z_1"},
    {14, "PTP_N_1"}, {15, "PTP_Z_1"}, {12, "PTP_K_1"}, {13, "PTP_Z_1"},
    { 8, "PTP_D_1"}, { 9, "PTP_K_1"}, {25, "PTP_A_1"}, {-1, "PTP_Z_1"},
};

NPCTribeAnimDef lbl_80474F68[] = {
    { 0, "NKT_S_1"}, { 1, "NKT_W_1"}, { 2, "NKT_R_1"}, { 4, "NKT_D_1"},
    { 7, "NKT_D_1"}, { 6, "NKT_D_1"}, { 8, "NKT_K_1"}, { 9, "NKT_K_1"},
    {-1, "NKT_Z_1"},
};

// Tables selected by tribe and state. Some lists include a final zero record after type 41.
NPCDefense lbl_80474FB0[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {45, 60, 0},
    {47, 60, 0}, {48, 60, 0}, {41, 100, 0}, { 0,  0, 0},
};

NPCDefense lbl_80474FE8[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_80475018[] = {
    { 1,  0, 0}, { 2, 99, 1}, { 3,  0, 0}, { 4,  0, 0}, { 6,  0, 0},
    {10,  0, 0}, {17,  0, 0}, {29,  0, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_80475048[] = {
    { 1,  3, 0}, { 2, 99, 1}, { 3,  3, 0}, { 4,  3, 0}, { 6,  3, 0},
    {10,  3, 0}, {17,  3, 0}, {29,  3, 0}, { 0,  0, 0}, {45, 60, 0},
    {47, 60, 0}, {48, 40, 0}, {41, 100, 0}, { 0,  0, 0},
};

NPCDefense lbl_80475080[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_804750B0[] = {
    { 1,  0, 0}, { 2, 99, 1}, { 3,  0, 0}, { 4,  0, 0}, { 6,  0, 0},
    {10,  0, 0}, {17,  0, 0}, {29,  0, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_804750E0[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {45, 60, 0},
    {47, 60, 0}, {48, 60, 0}, {41, 100, 0}, { 0,  0, 0},
};

NPCDefense lbl_80475118[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_80475148[] = {
    { 1,  0, 0}, { 2, 99, 1}, { 3,  0, 0}, { 4,  0, 0}, { 6,  0, 0},
    {10,  0, 0}, {17,  0, 0}, {29,  0, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_80475178[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {45, 60, 0},
    {47, 60, 0}, {48, 60, 0}, {41, 100, 0}, { 0,  0, 0},
};

NPCDefense lbl_804751B0[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_804751E0[] = {
    { 1,  0, 0}, { 2, 99, 1}, { 3,  0, 0}, { 4,  0, 0}, { 6,  0, 0},
    {10,  0, 0}, {17,  0, 0}, {29,  0, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_80475210[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {45, 60, 0},
    {47, 60, 0}, {48, 60, 0}, {41, 100, 0}, { 0,  0, 0},
};

NPCDefense lbl_80475248[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_80475278[] = {
    { 1,  0, 0}, { 2, 99, 1}, { 3,  0, 0}, { 4,  0, 0}, { 6,  0, 0},
    {10,  0, 0}, {17,  0, 0}, {29,  0, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_804752A8[] = {
    { 2, 99, 1}, { 0,  0, 0}, {45, 50, 0}, {48, 50, 0}, {41, 100, 0},
};

NPCDefense lbl_804752BC[] = {
    { 2, 99, 1}, { 0,  0, 0}, {43,  0, 1}, {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_804752D0[] = {
    { 2, 99, 1}, { 0,  0, 0}, {43,  0, 1}, {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_804752E4[] = {
    { 1,  4, 0}, { 2, 99, 1}, { 3,  4, 0}, { 4,  4, 0}, { 6,  4, 0},
    {10,  4, 0}, {17,  4, 0}, {29,  4, 0}, { 0,  0, 0}, {45, 50, 0},
    {47, 60, 0}, {48, 60, 0}, {41, 100, 0},
};

NPCDefense lbl_80475318[] = {
    { 1,  4, 0}, { 2, 99, 1}, { 3,  4, 0}, { 4,  4, 0}, { 6,  4, 0},
    {10,  4, 0}, {17,  4, 0}, {29,  4, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_80475348[] = {
    { 1,  0, 0}, { 2, 99, 1}, { 3,  0, 0}, { 4,  0, 0}, { 6,  0, 0},
    {10,  0, 0}, {17,  0, 0}, {29,  0, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_80475378[] = {
    { 1,  8, 0}, { 2, 99, 1}, { 3,  8, 0}, { 4,  8, 0}, { 6,  8, 0},
    {10,  8, 0}, {17,  8, 0}, {29,  8, 0}, { 0,  0, 0}, {45, 50, 0},
    {47, 60, 0}, {48, 40, 0}, {41, 100, 0}, { 0,  0, 0},
};

NPCDefense lbl_804753B0[] = {
    { 1,  8, 0}, { 2, 99, 1}, { 3,  8, 0}, { 4,  8, 0}, { 6,  8, 0},
    {10,  8, 0}, {17,  8, 0}, {29,  8, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_804753E0[] = {
    { 1,  0, 0}, { 2, 99, 1}, { 3,  0, 0}, { 4,  0, 0}, { 6,  0, 0},
    {10,  0, 0}, {17,  0, 0}, {29,  0, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_80475410[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {45, 60, 0},
    {47, 60, 0}, {48, 60, 0}, {41, 100, 0}, { 0,  0, 0},
};

NPCDefense lbl_80475448[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_80475478[] = {
    { 1,  0, 0}, { 2, 99, 1}, { 3,  0, 0}, { 4,  0, 0}, { 6,  0, 0},
    {10,  0, 0}, {17,  0, 0}, {29,  0, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_804754A8[] = {
    { 2, 99, 1}, { 0,  0, 0}, {45, 50, 0}, {47,  0, 1}, {48, 50, 0},
    {41, 100, 0},
};

NPCDefense lbl_804754C0[] = {
    { 2, 99, 1}, { 0,  0, 0}, {43,  0, 1}, {45,  0, 1}, {47,  0, 1},
    {41, 100, 0},
};

NPCDefense lbl_804754D8[] = {
    { 2, 99, 1}, { 0,  0, 0}, {43,  0, 1}, {45,  0, 1}, {47,  0, 1},
    {41, 100, 0},
};

NPCDefense lbl_804754F0[] = {
    { 2, 99, 1}, { 0,  0, 0}, {45, 50, 0}, {47,  0, 1}, {48, 50, 0},
    {41, 100, 0},
};

NPCDefense lbl_80475508[] = {
    { 2, 99, 1}, { 0,  0, 0}, {43,  0, 1}, {45,  0, 1}, {47,  0, 1},
    {41, 100, 0},
};

NPCDefense lbl_80475520[] = {
    { 2, 99, 1}, { 0,  0, 0}, {43,  0, 1}, {45,  0, 1}, {47,  0, 1},
    {41, 100, 0},
};

NPCDefense lbl_80475538[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {45, 60, 0},
    {47, 60, 0}, {48, 60, 0}, {41, 100, 0},
};

NPCDefense lbl_8047556C[] = {
    { 1,  3, 0}, { 2, 99, 1}, { 3,  3, 0}, { 4,  3, 0}, { 6,  3, 0},
    {10,  3, 0}, {17,  3, 0}, {29,  3, 0}, { 0,  0, 0}, {45, 60, 0},
    {47, 60, 0}, {48, 40, 0}, {41, 100, 0},
};

NPCDefense lbl_804755A0[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {45, 60, 0},
    {47, 60, 0}, {48, 60, 0}, {41, 100, 0},
};

NPCDefense lbl_804755D4[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {45, 60, 0},
    {47, 60, 0}, {48, 60, 0}, {41, 100, 0},
};

NPCDefense lbl_80475608[] = {
    { 2, 99, 1}, { 0,  0, 0}, {45, 50, 0}, {47, 50, 0}, {48, 50, 0},
    {41, 100, 0},
};

NPCDefense lbl_80475620[] = {
    { 1,  1, 0}, { 2, 99, 1}, { 3,  1, 0}, { 4,  1, 0}, { 6,  1, 0},
    {10,  1, 0}, {17,  1, 0}, {29,  1, 0}, { 0,  0, 0}, {45, 60, 0},
    {47, 60, 0}, {48, 60, 0}, {41, 100, 0}, { 0,  0, 0},
};

NPCDefense lbl_80475658[] = {
    { 2, 99, 1}, { 0,  0, 0}, {45, 50, 0}, {47,  0, 1}, {48, 50, 0},
    {41, 100, 0},
};

NPCDefense * fn_8021D940(NPCEntry * npc);
NPCDefense * fn_8021DA8C(NPCEntry * npc);
NPCDefense * fn_8021DBD8(NPCEntry * npc);

NPCDefense * fn_8021D940(NPCEntry * npc)
{
    switch (npc->tribeId)
    {
        case NPC_KOOPA_TROOPA:
            return lbl_80474FB0;
        case NPC_DARK_KOOPA:
            return lbl_80475048;
        case NPC_KOOPA_TROOPA_STG3:
            return lbl_804750E0;
        case NPC_KOOPA_TROOPA_NO_BOUNCE:
            return lbl_80475178;
        case NPC_RED_KOOPA:
            return lbl_80475210;
        case NPC_SHADY_KOOPA:
            return lbl_804752A8;
        case NPC_KOOPATROL:
            return lbl_804752E4;
        case NPC_DARK_KOOPATROL:
            return lbl_80475378;
        case NPC_FLIP_RED_KOOPA:
            return lbl_80475410;
        case NPC_FLIP_SHADY_KOOPA:
            return lbl_804754A8;
        case NPC_DARK_SHADY_KOOPA:
            return lbl_804754F0;
        case NPC_PARATROOPA:
            return lbl_80475538;
        case NPC_DARK_PARATROOPA:
            return lbl_8047556C;
        case NPC_PARATROOPA_STG3:
            return lbl_804755A0;
        case NPC_RED_PARATROOPA:
            return lbl_804755D4;
        case NPC_SHADY_PARATROOPA:
            return lbl_80475608;
        case NPC_FLIP_RED_PARATROOPA:
            return lbl_80475620;
        case NPC_FLIP_SHADY_PARATROOPA:
            return lbl_80475658;
        default:
            return NULL;
    }
}

NPCDefense * fn_8021DA8C(NPCEntry * npc)
{
    switch (npc->tribeId)
    {
        case NPC_KOOPA_TROOPA:
            return lbl_80474FE8;
        case NPC_DARK_KOOPA:
            return lbl_80475080;
        case NPC_KOOPA_TROOPA_STG3:
            return lbl_80475118;
        case NPC_KOOPA_TROOPA_NO_BOUNCE:
            return lbl_804751B0;
        case NPC_RED_KOOPA:
            return lbl_80475248;
        case NPC_SHADY_KOOPA:
            return lbl_804752BC;
        case NPC_KOOPATROL:
            return lbl_80475318;
        case NPC_DARK_KOOPATROL:
            return lbl_804753B0;
        case NPC_FLIP_RED_KOOPA:
            return lbl_80475448;
        case NPC_FLIP_SHADY_KOOPA:
            return lbl_804754C0;
        case NPC_DARK_SHADY_KOOPA:
            return lbl_80475508;
        case NPC_PARATROOPA:
            return lbl_80475538;
        case NPC_DARK_PARATROOPA:
            return lbl_8047556C;
        case NPC_PARATROOPA_STG3:
            return lbl_804755A0;
        case NPC_RED_PARATROOPA:
            return lbl_804755D4;
        case NPC_SHADY_PARATROOPA:
            return lbl_80475608;
        case NPC_FLIP_RED_PARATROOPA:
            return lbl_80475620;
        case NPC_FLIP_SHADY_PARATROOPA:
            return lbl_80475658;
        default:
            return NULL;
    }
}

NPCDefense * fn_8021DBD8(NPCEntry * npc)
{
    switch (npc->tribeId)
    {
        case NPC_KOOPA_TROOPA:
            return lbl_80475018;
        case NPC_DARK_KOOPA:
            return lbl_804750B0;
        case NPC_KOOPA_TROOPA_STG3:
            return lbl_80475148;
        case NPC_KOOPA_TROOPA_NO_BOUNCE:
            return lbl_804751E0;
        case NPC_RED_KOOPA:
            return lbl_80475278;
        case NPC_SHADY_KOOPA:
            return lbl_804752D0;
        case NPC_KOOPATROL:
            return lbl_80475348;
        case NPC_DARK_KOOPATROL:
            return lbl_804753E0;
        case NPC_FLIP_RED_KOOPA:
            return lbl_80475478;
        case NPC_FLIP_SHADY_KOOPA:
            return lbl_804754D8;
        case NPC_DARK_SHADY_KOOPA:
            return lbl_80475520;
        case NPC_PARATROOPA:
            return lbl_80475538;
        case NPC_DARK_PARATROOPA:
            return lbl_8047556C;
        case NPC_PARATROOPA_STG3:
            return lbl_804755A0;
        case NPC_RED_PARATROOPA:
            return lbl_804755D4;
        case NPC_SHADY_PARATROOPA:
            return lbl_80475608;
        case NPC_FLIP_RED_PARATROOPA:
            return lbl_80475620;
        case NPC_FLIP_SHADY_PARATROOPA:
            return lbl_80475658;
        default:
            return NULL;
    }
}

static inline void setDefense(NPCEntry * npc, NPCPart * part, NPCDefense * data)
{
    npc->unknown_0x6f4 = (Unk) data;
    part->unknown_0x4c = (Unk) data;
}

static inline void updatePart(NPCPart * part, Unk updateArg)
{
    fn_801C14D8(part, updateArg);
    NPCEntry * npc = part->owner;
    setDefense(npc, part, fn_8021D940(npc));
    if (npc->flag10 & 1)
        setDefense(npc, part, fn_8021DA8C(npc));
    else if (npc->flag10 & 2)
        setDefense(npc, part, fn_8021DBD8(npc));
    else if (npc->unitWork[14] != 0)
        setDefense(npc, part, fn_8021DA8C(npc));
}

void fn_8021DD24(NPCPart * part, Unk updateArg);

void fn_8021DD24(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    marioGetPtr(); // the original doesn't use the result
    updatePart(part, updateArg);
    // US0 writes zero on both sides of a flag10 test. Its purpose is unclear.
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

s32 fn_8021E270(EvtEntry * script, bool isFirstCall);
void fn_8021E30C(NPCEntry * npc);
void fn_8021E3A0(NPCEntry * npc, s32 param_2);
void fn_8021E43C(NPCEntry * npc, s32 param_2);

// Each state has a second animation list for NPCs with either low bit of flag10 set.
static inline void selectStateAnims(NPCEntry * npc)
{
    if (npc->unitWork[7] != 0)
    {
        npc->m_Anim.tribeAnims = lbl_80474D70;
        if (npc->flag10 & 3)
            npc->m_Anim.tribeAnims = lbl_80474DF0;
    }
    else if (npc->unitWork[13] != 0)
    {
        npc->m_Anim.tribeAnims = lbl_80474C60;
        if (npc->flag10 & 3)
            npc->m_Anim.tribeAnims = lbl_80474CE8;
    }
    else
    {
        npc->m_Anim.tribeAnims = lbl_80474B60;
        if (npc->flag10 & 3)
            npc->m_Anim.tribeAnims = lbl_80474BE0;
    }
}

s32 fn_8021E270(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    selectStateAnims((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

s32 fn_8021E2F8(EvtEntry * script, bool isFirstCall);

s32 fn_8021E2F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unknown_0x32c = 0;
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
