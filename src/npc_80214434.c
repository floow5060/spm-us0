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
#include <spm/hitdrv.h>
#include <spm/npcdrv.h>
#include <spm/evt_npc.h>
#include <spm/spmario.h>
#include <evt_cmd.h>

extern "C" {

NPCTribeAnimDef lbl_8046CCD0[14] = {
    { 0, "MET_S_1"}, { 1, "MET_W_1"}, { 2, "MET_R_1"}, { 4, "MET_D_1"}, { 7, "MET_D_1"},
    { 6, "MET_D_1"}, {10, "MET_Z_1"}, {11, "MET_Z_1"}, {14, "MET_N_1"}, {15, "MET_Z_1"},
    {12, "MET_Z_1"}, { 8, "MET_D_1"}, { 9, "MET_K_1"}, {-1, "MET_Z_1"},
};

NPCTribeAnimDef lbl_8046CD40[14] = {
    { 0, "MET_A_1"}, { 1, "MET_A_1"}, { 2, "MET_A_1"}, { 4, "MET_A_1"}, { 7, "MET_A_1"},
    { 6, "MET_A_1"}, {10, "MET_A_1"}, {11, "MET_A_1"}, {14, "MET_A_1"}, {15, "MET_A_1"},
    {12, "MET_A_1"}, { 8, "MET_A_1"}, { 9, "MET_A_1"}, {-1, "MET_Z_1"},
};

NPCTribeAnimDef lbl_8046CDB0[14] = {
    { 0, "TMT_S_1"}, { 1, "TMT_W_1"}, { 2, "TMT_R_1"}, { 4, "TMT_D_1"}, { 7, "TMT_D_1"},
    { 6, "TMT_D_1"}, {10, "TMT_Z_1"}, {11, "TMT_Z_1"}, {14, "TMT_N_1"}, {15, "TMT_Z_1"},
    {12, "TMT_Z_1"}, { 8, "TMT_D_1"}, { 9, "TMT_K_1"}, {-1, "TMT_Z_1"},
};

NPCTribeAnimDef lbl_8046CE20[14] = {
    { 0, "TMT_A_1"}, { 1, "TMT_A_1"}, { 2, "TMT_A_1"}, { 4, "TMT_A_1"}, { 7, "TMT_A_1"},
    { 6, "TMT_A_1"}, {10, "TMT_A_1"}, {11, "TMT_A_1"}, {14, "TMT_A_1"}, {15, "TMT_A_1"},
    {12, "TMT_A_1"}, { 8, "TMT_A_1"}, { 9, "TMT_A_1"}, {-1, "TMT_Z_1"},
};

NPCTribeAnimDef lbl_8046CE90[14] = {
    { 0, "SMT_S_1"}, { 1, "SMT_W_1"}, { 2, "SMT_R_1"}, { 4, "SMT_D_1"}, { 7, "SMT_D_1"},
    { 6, "SMT_D_1"}, {10, "SMT_Z_1"}, {11, "SMT_Z_1"}, {14, "SMT_N_1"}, {15, "SMT_Z_1"},
    {12, "SMT_Z_1"}, { 8, "SMT_D_1"}, { 9, "SMT_K_1"}, {-1, "SMT_Z_1"},
};

NPCTribeAnimDef lbl_8046CF00[14] = {
    { 0, "STM_S_1"}, { 1, "STM_W_1"}, { 2, "STM_R_1"}, { 4, "STM_D_1"}, { 7, "STM_D_1"},
    { 6, "STM_D_1"}, {10, "STM_Z_1"}, {11, "STM_Z_1"}, {14, "STM_N_1"}, {15, "STM_Z_1"},
    {12, "STM_Z_1"}, { 8, "STM_D_1"}, { 9, "STM_K_1"}, {-1, "STM_Z_1"},
};

NPCTribeAnimDef lbl_8046CF70[14] = {
    { 0, "PMT_S_1"}, { 1, "PMT_W_1"}, { 2, "PMT_R_1"}, { 4, "PMT_D_1"}, { 7, "PMT_D_1"},
    { 6, "PMT_D_1"}, {10, "PMT_Z_1"}, {11, "PMT_Z_1"}, {14, "PMT_N_1"}, {15, "PMT_Z_1"},
    {12, "PMT_Z_1"}, { 8, "PMT_D_1"}, { 9, "PMT_K_1"}, {-1, "PMT_Z_1"},
};

NPCTribeAnimDef lbl_8046CFE0[14] = {
    { 0, "PTM_S_1"}, { 1, "PTM_W_1"}, { 2, "PTM_R_1"}, { 4, "PTM_D_1"}, { 7, "PTM_D_1"},
    { 6, "PTM_D_1"}, {10, "PTM_Z_1"}, {11, "PTM_Z_1"}, {14, "PTM_N_1"}, {15, "PTM_Z_1"},
    {12, "PTM_Z_1"}, { 8, "PTM_D_1"}, { 9, "PTM_K_1"}, {-1, "PTM_Z_1"},
};

NPCTribeAnimDef lbl_8046D050[12] = {
    { 0, "S_1"}, { 1, "W_1"}, { 2, "R_1"}, { 4, "D_1"}, { 7, "D_1"},
    { 6, "D_1"}, { 8, "D_1"}, { 9, "K_1"}, {14, "N_1"}, {15, "Z_1"},
    {12, "K_1"}, {-1, "Z_1"},
};

NPCTribeAnimDef lbl_8046D0B0[12] = {
    { 0, "S_2"}, { 1, "W_2"}, { 2, "R_2"}, { 4, "D_1"}, { 7, "D_1"},
    { 6, "D_1"}, { 8, "D_1"}, { 9, "K_2"}, {14, "N_2"}, {15, "Z_2"},
    {12, "K_2"}, {-1, "Z_2"},
};

NPCTribeAnimDef lbl_8046D110[12] = {
    { 0, "S_3"}, { 1, "W_3"}, { 2, "R_3"}, { 4, "D_2"}, { 7, "D_2"},
    { 6, "D_2"}, { 8, "D_2"}, { 9, "K_3"}, {14, "N_3"}, {15, "Z_3"},
    {12, "K_3"}, {-1, "Z_3"},
};

NPCTribeAnimDef lbl_8046D170[12] = {
    { 0, "D_3"}, { 1, "D_3"}, { 2, "D_3"}, { 4, "D_3"}, { 7, "D_3"},
    { 6, "D_3"}, { 8, "D_3"}, { 9, "D_3"}, {14, "D_3"}, {15, "D_3"},
    {12, "D_3"}, {-1, "D_3"},
};

NPCTribeAnimDef lbl_8046D1D0[5] = {
    { 0, "P_1"}, { 1, "P_1"}, { 2, "P_1"}, { 4, "P_1"}, {-1, "P_1"},
};

NPCTribeAnimDef lbl_8046D1F8[5] = {
    { 0, "P_2"}, { 1, "P_2"}, { 2, "P_2"}, { 4, "P_2"}, {-1, "P_2"},
};

NPCTribeAnimDef lbl_8046D220[5] = {
    { 0, "P_3"}, { 1, "P_3"}, { 2, "P_3"}, { 4, "P_3"}, {-1, "P_3"},
};

NPCTribeAnimDef lbl_8046D248[5] = {
    { 0, "P_4"}, { 1, "P_4"}, { 2, "P_4"}, { 4, "P_4"}, {-1, "P_4"},
};

NPCTribeAnimDef lbl_8046D270[5] = {
    { 0, "P_5"}, { 1, "P_5"}, { 2, "P_5"}, { 4, "P_5"}, {-1, "P_5"},
};

NPCTribeAnimDef lbl_8046D298[5] = {
    { 0, "P_6"}, { 1, "P_6"}, { 2, "P_6"}, { 4, "P_6"}, {-1, "P_6"},
};

NPCTribeAnimDef lbl_8046D2C0[5] = {
    { 0, "P_7"}, { 1, "P_7"}, { 2, "P_7"}, { 4, "P_7"}, {-1, "P_7"},
};

NPCDefense lbl_8046D2E8[] = {
    { 1,  3, 0}, { 2, 99, 1}, { 3,  3, 0}, { 4,  3, 0}, { 6,  3, 0},
    {10, 99, 1}, {11, 99, 1}, {17,  3, 0}, {29,  3, 0}, { 0,  0, 0},
    {45, 60, 0}, {47, 60, 0}, {48, 40, 0}, {41, 100, 0},
};

NPCDefense lbl_8046D320[] = {
    { 1,  3, 0}, { 2, 99, 1}, { 3,  3, 0}, { 4,  3, 0}, { 6,  3, 0},
    {10, 99, 1}, {11, 99, 1}, {17,  3, 0}, {29,  3, 0}, { 0,  0, 0},
    {43,  0, 1}, {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_8046D354[] = {
    { 1,  0, 0}, { 2, 99, 1}, { 3,  0, 0}, { 4,  0, 0}, { 6,  0, 0},
    {10, 99, 1}, {11, 99, 1}, {17,  0, 0}, {29,  0, 0}, { 0,  0, 0},
    {43,  0, 1}, {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_8046D388[] = {
    { 1,  3, 0}, { 2, 99, 1}, { 3,  3, 0}, { 4,  3, 0}, { 6,  3, 0},
    {10, 99, 1}, {11, 99, 1}, {17,  3, 0}, {29,  3, 0}, { 0,  0, 0},
    {45, 60, 0}, {47, 60, 0}, {48, 40, 0}, {41, 100, 0},
};

NPCDefense lbl_8046D3C0[] = {
    { 1,  3, 0}, { 2, 99, 1}, { 3,  3, 0}, { 4,  3, 0}, { 6,  3, 0},
    {10, 99, 1}, {11, 99, 1}, {17,  3, 0}, {29,  3, 0}, { 0,  0, 0},
    {43,  0, 1}, {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_8046D3F4[] = {
    { 1,  0, 0}, { 2, 99, 1}, { 3,  0, 0}, { 4,  0, 0}, { 6,  0, 0},
    {10, 99, 1}, {11, 99, 1}, {17,  0, 0}, {29,  0, 0}, { 0,  0, 0},
    {43,  0, 1}, {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_8046D428[] = {
    { 1,  6, 0}, { 2, 99, 1}, { 3,  6, 0}, { 4,  6, 0}, { 6,  6, 0},
    {10, 99, 1}, {11, 99, 1}, {17,  6, 0}, {29,  6, 0}, { 0,  0, 0},
    {45, 60, 0}, {47, 60, 0}, {48, 40, 0}, {41, 100, 0},
};

NPCDefense lbl_8046D460[] = {
    { 1,  6, 0}, { 2, 99, 1}, { 3,  6, 0}, { 4,  6, 0}, { 6,  6, 0},
    {10, 99, 1}, {11, 99, 1}, {17,  6, 0}, {29,  6, 0}, { 0,  0, 0},
    {43,  0, 1}, {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_8046D494[] = {
    { 1,  0, 0}, { 2, 99, 1}, { 3,  0, 0}, { 4,  0, 0}, { 6,  0, 0},
    {10, 99, 1}, {11, 99, 1}, {17,  0, 0}, {29,  0, 0}, { 0,  0, 0},
    {43,  0, 1}, {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_8046D4C8[] = {
    { 1, 99, 1}, { 2, 99, 1}, {10, 99, 1}, {11, 99, 1}, { 0,  0, 0},
    {47,  0, 1}, {48, 50, 0}, {41, 100, 0},
};

NPCDefense lbl_8046D4E8[] = {
    { 1, 99, 1}, { 2, 99, 1}, {10, 99, 1}, {11, 99, 1}, { 0,  0, 0},
    {43,  0, 1}, {45,  0, 1}, {47,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_8046D50C[] = {
    { 1, 99, 1}, { 2, 99, 1}, {10, 99, 1}, {11, 99, 1}, { 0,  0, 0},
    {43,  0, 1}, {45,  0, 1}, {47,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_8046D530[] = {
    { 1, 99, 1}, { 2, 99, 1}, {10, 99, 1}, {11, 99, 1}, { 0,  0, 0},
    {47,  0, 1}, {48, 50, 0}, {41, 100, 0},
};

NPCDefense lbl_8046D550[] = {
    { 1, 99, 1}, { 2, 99, 1}, {10, 99, 1}, {11, 99, 1}, { 0,  0, 0},
    {43,  0, 1}, {45,  0, 1}, {47,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_8046D574[] = {
    { 1, 99, 1}, { 2, 99, 1}, {10, 99, 1}, {11, 99, 1}, { 0,  0, 0},
    {43,  0, 1}, {45,  0, 1}, {47,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_8046D598[] = {
    { 1,  3, 0}, { 2, 99, 1}, { 3,  3, 0}, { 4,  3, 0}, { 6,  3, 0},
    {10, 99, 1}, {11, 99, 1}, {17,  3, 0}, {29,  3, 0}, { 0,  0, 0},
    {45, 60, 0}, {47, 60, 0}, {48, 40, 0}, {41, 100, 0},
};

NPCDefense lbl_8046D5D0[] = {
    { 1,  3, 0}, { 2, 99, 1}, { 3,  3, 0}, { 4,  3, 0}, { 6,  3, 0},
    {10, 99, 1}, {11, 99, 1}, {17,  3, 0}, {29,  3, 0}, { 0,  0, 0},
    {45, 60, 0}, {47, 60, 0}, {48, 40, 0}, {41, 100, 0},
};

NPCDefense lbl_8046D608[] = {
    { 1,  3, 0}, { 2, 99, 1}, { 3,  3, 0}, { 4,  3, 0}, { 6,  3, 0},
    {10, 99, 1}, {11, 99, 1}, {17,  3, 0}, {29,  3, 0}, { 0,  0, 0},
    {45, 60, 0}, {47, 60, 0}, {48, 40, 0}, {41, 100, 0},
};

NPCDefense lbl_8046D640[] = {
    { 1,  3, 0}, { 2, 99, 1}, { 3,  3, 0}, { 4,  3, 0}, { 6,  3, 0},
    {10, 99, 1}, {11, 99, 1}, {17,  3, 0}, {29,  3, 0}, { 0,  0, 0},
    {45, 60, 0}, {47, 60, 0}, {48, 40, 0}, {41, 100, 0},
};

s32 fn_801E2E58(NPCEntry * npc);
void fn_80214434(NPCEntry * npc);
void fn_8021450C(NPCPart * part, Unk updateArg);
void fn_80214784(NPCPart * part, Unk updateArg);
s32 fn_80214B4C(EvtEntry * script, bool isFirstCall);
s32 fn_80214F00(EvtEntry * script, bool isFirstCall);
s32 fn_80214F64(EvtEntry * script, bool isFirstCall);
s32 fn_80214F78(EvtEntry * script, bool isFirstCall);
s32 fn_80214FC8(EvtEntry * script, bool isFirstCall);

// Each pair has a separate animation list for the low two flag bits.
static inline void selectAnims(NPCEntry * npc)
{
    if (npc->unitWork[8] == 0)
    {
        if (npc->unitWork[9] != 0)
        {
            npc->m_Anim.tribeAnims = lbl_8046CDB0;
            if (npc->flag10 & 3)
                npc->m_Anim.tribeAnims = lbl_8046CE20;
        }
        else
        {
            npc->m_Anim.tribeAnims = lbl_8046CCD0;
            if (npc->flag10 & 3)
                npc->m_Anim.tribeAnims = lbl_8046CD40;
        }
    }
}

// Sets the range of the attack and script checks
static inline void setRange(NPCEntry * npc)
{
    if (!npc->flippedTo3d)
    {
        npc->unknown_0x550.x = 100.0f;
        npc->unknown_0x55c.x = 100.0f;
        npc->unknown_0x550.y = 300.0f;
        npc->unknown_0x55c.y = 300.0f;
        npc->unknown_0x550.z = 20.0f;
        npc->unknown_0x55c.z = 20.0f;
    }
    else
    {
        npc->unknown_0x550.x = 100.0f;
        npc->unknown_0x55c.x = 100.0f;
        npc->unknown_0x550.y = 300.0f;
        npc->unknown_0x55c.y = 300.0f;
        npc->unknown_0x550.z = 80.0f;
        npc->unknown_0x55c.z = 80.0f;
    }
}

void fn_80214434(NPCEntry * npc)
{
    if (!(npc->flag8 & 0x40))
        selectAnims(npc);
    npc->flag8 &= ~0x800;
    npc->m_Anim.unknown_0x4c.x = 0.0f;
    setRange(npc);
}

static inline NPCDefense * selectDefense(s32 tribeId, s32 mode)
{
    switch (tribeId)
    {
        case NPC_BUZZY_BEETLE:
            if (mode == 1)
                return lbl_8046D320;
            if (mode == 2)
                return lbl_8046D354;
            return lbl_8046D2E8;
        case NPC_SPIKE_TOP:
            if (mode == 1)
                return lbl_8046D3C0;
            if (mode == 2)
                return lbl_8046D3F4;
            return lbl_8046D388;
        case NPC_DARK_SPIKE_TOP:
            if (mode == 1)
                return lbl_8046D460;
            if (mode == 2)
                return lbl_8046D494;
            return lbl_8046D428;
        case NPC_FLIP_BUZZY_BEETLE:
            if (mode == 1)
                return lbl_8046D4E8;
            if (mode == 2)
                return lbl_8046D50C;
            return lbl_8046D4C8;
        case NPC_FLIP_SPIKE_TOP:
            if (mode == 1)
                return lbl_8046D550;
            if (mode == 2)
                return lbl_8046D574;
            return lbl_8046D530;
        case NPC_CEILING_BUZZY_BEETLE:
            return lbl_8046D598;
        case NPC_CEILING_SPIKE_TOP:
            return lbl_8046D5D0;
        case NPC_PARABUZZY:
            return lbl_8046D608;
        case NPC_SPIKY_PARABUZZY:
            return lbl_8046D640;
        default:
            return NULL;
    }
}

static inline void setDefense(NPCEntry * npc, NPCPart * part, s32 mode)
{
    part->unknown_0x4c = npc->unknown_0x6f4 = (Unk) selectDefense(npc->tribeId, mode);
}

void fn_8021450C(NPCPart * part, Unk updateArg)
{
    fn_801C14D8(part, updateArg);
    NPCEntry * npc = part->owner;
    setDefense(npc, part, 0);
    u32 flags = npc->flag10;
    if (flags & 1)
        setDefense(npc, part, 1);
    else if (flags & 2)
        setDefense(npc, part, 2);

    npc = part->owner;
    marioGetPtr(); // The return value is unused, as in fn_80214784.
    npc->unknown_0x4a4 = 0.0f;
}

void fn_80214784(NPCPart * part, Unk updateArg)
{
    fn_801C14D8(part, updateArg);
    NPCEntry * npc = part->owner;
    marioGetPtr(); // the original doesn't use the result
    npc->unknown_0x4a4 = 0.0f;
}

// Model used by seven Stone Buzzy parts.
extern const char lbl_8033F178[] = "e_stonemet";

s32 fn_802147C0(EvtEntry * script, bool isFirstCall);
bool fn_80214BB4(NPCEntry * npc, HitCheckQuery * out, Vec3 * origin);
BOOL fn_801BBC0C(HitCheckQuery * query, HitObj * hit);

s32 fn_802147C0(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 x = evtGetFloat(script, args[0]);
    f32 z = evtGetFloat(script, args[1]);
    f32 speed = evtGetFloat(script, args[2]);
    s32 result = args[3];
    if (isFirstCall)
    {
        npc->elapsedTicks = 0;
        npc->moveElapsed = 0.0f;
        npc->moveDuration = 0.0f;
        npc->unitWork[12] = (s32) speed;
        npc->moveAngle = angleABf(npc->position.x, npc->position.z, x, z);
        script->tempF[0] = distABf(npc->position.x, npc->position.z, x, z);
        script->tempF[1] = 0.0f;
        script->tempF[2] = 0.0f;
    }

    HitCheckQuery hit;
    if (!fn_80214BB4(npc, &hit, NULL))
    {
        npc->unitWork[12] = 0;
        evtSetValue(script, result, 1);
        Vec3 pos;
        if (!npc->flippedTo3d)
        {
            pos.x = npc->position.x;
            pos.y = npc->position.y;
            pos.z = npc->position.z;
            pos.x -= 0.3f * (npc->axisMovementUnit * fn_801C2824(npc));
            if (!fn_80214BB4(npc, &hit, &pos))
            {
                evtSetValue(script, result, 5);
                return EVT_RET_CONTINUE;
            }
        }
        else
        {
            pos.x = npc->position.x;
            pos.y = npc->position.y;
            pos.z = npc->position.z;
            pos.z -= 0.3f * (npc->axisMovementUnit * fn_801C2824(npc));
            if (!fn_80214BB4(npc, &hit, &pos))
            {
                evtSetValue(script, result, 5);
                return EVT_RET_CONTINUE;
            }
        }
        return EVT_RET_CONTINUE;
    }
    if (npc->unknown_0x408 != NULL)
    {
        npc->unitWork[12] = 0;
        evtSetValue(script, result, 2);
        return EVT_RET_CONTINUE;
    }
    if (npc->flag46C & 8)
    {
        npc->flag46C &= ~8;
        npc->unitWork[12] = 0;
        evtSetValue(script, result, 3);
        return EVT_RET_CONTINUE;
    }
    if (script->tempF[0] <= distABf(0.0f, 0.0f, script->tempF[1], script->tempF[2]))
    {
        evtSetValue(script, result, 0);
        return EVT_RET_CONTINUE;
    }
    npc->moveDelta.x = npc->deltaSeconds * (npc->unitWork[12] * sinf(DEG_TO_RAD(npc->moveAngle)));
    npc->moveDelta.y = 0.0f;
    f32 cosAngle = cosf(DEG_TO_RAD(npc->moveAngle));
    npc->moveDelta.z = npc->deltaSeconds * (npc->unitWork[12] * -cosAngle);
    // The distance test uses only the last step, not the accumulated displacement.
    script->tempF[1] = npc->moveDelta.x;
    script->tempF[2] = npc->moveDelta.z;
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_80214B4C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    selectAnims((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

bool fn_80214BB4(NPCEntry * npc, HitCheckQuery * out, Vec3 * origin)
{
    Vec3 pos;
    if (origin != NULL)
        pos = *origin;
    else
        pos = npc->position;
    HitCheckQuery query;
    f32 distance = 6.0f;
    query.targetDistance = distance;
    query.userWork = npc;
    f32 direction = npc->axisMovementUnit;
    BOOL found = false;
    query.targetPos = pos;
    query.targetPos.y -= 1.0f;
    query.targetDir = (Vec3) {0.0f, 1.0f, 0.0f};
    HitObj * hit = hitCheckVecFilter(&query, fn_801BBC0C);
    if (hit != NULL && distance > fabs(query.targetDistance))
    {
        found = true;
        *out = query;
    }
    // With an explicit origin the caller only tests for contact.
    if (origin != NULL)
        return hit != NULL;

    query.targetPos = pos;
    if (!npc->flippedTo3d)
        query.targetPos.x += npc->tribeScaleX / 2.0f * direction;
    else
        query.targetPos.z += npc->tribeScaleX / 2.0f * direction;
    query.targetPos.y -= 1.0f;
    query.targetDir = (Vec3) {0.0f, 1.0f, 0.0f};
    hit = hitCheckVecFilter(&query, fn_801BBC0C);
    if (hit != NULL && distance > fabs(query.targetDistance))
    {
        found = true;
        *out = query;
    }
    return found != 0;
}

// Arguments to the beetle event scripts.
extern const char lbl_80574760[] = "me";
extern const char lbl_8033F1A8[] = "SET DEAD!!";
extern const char lbl_8033F1B4[] = "SFX_E_JUMP_KOURA1";
extern const char lbl_8033F1C8[] = "target";

s32 fn_80214F00(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    setRange((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

s32 fn_80214F64(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unknown_0x32c = 0;
    return EVT_RET_CONTINUE;
}

s32 fn_80214F78(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, args[0], fn_801E2E58(npc));
    return EVT_RET_CONTINUE;
}

s32 fn_80214FC8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    fn_801C90E4((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

s32 fn_802151E8(EvtEntry * script, bool isFirstCall);

s32 fn_80214FF0(EvtEntry * script, bool isFirstCall);

// Check the downward path at both the player and NPC positions.
s32 fn_80214FF0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (mario->position.y > npc->position.y)
    {
        npc->flag8 |= 0x800;
        return EVT_RET_BLOCK_WEAK;
    }

    HitCheckQuery query;
    query.targetPos.x = npc->position.x;
    query.targetPos.y = npc->position.y;
    query.targetPos.z = npc->position.z;
    query.targetPos.y -= npc->tribeScaleY;
    query.userWork = npc;
    query.targetDistance = 15.0f;
    query.targetDir = (Vec3) {0.0f, -1.0f, 0.0f};
    for (s32 i = 0; i < 17; i++)
    {
        if (query.targetPos.y < 30.0f + mario->position.y)
            break;
        if (query.targetPos.y < 0.0f)
        {
            npc->flag8 |= 0x800;
            return EVT_RET_BLOCK_WEAK;
        }
        if (!npc->flippedTo3d)
            query.targetPos.x = npc->position.x;
        else
            query.targetPos.z = npc->position.z;
        if (hitCheckVecFilter(&query, fn_801BBC0C) != NULL)
        {
            npc->flag8 |= 0x800;
            return EVT_RET_BLOCK_WEAK;
        }
        if (!npc->flippedTo3d)
            query.targetPos.x = mario->position.x;
        else
            query.targetPos.z = mario->position.z;
        if (hitCheckVecFilter(&query, fn_801BBC0C) != NULL)
        {
            npc->flag8 |= 0x800;
            return EVT_RET_BLOCK_WEAK;
        }
        query.targetPos.y -= 15.0f;
    }
    npc->flag8 &= ~0x800;
    return EVT_RET_BLOCK_WEAK;
}
s32 fn_802151E8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    f32 angle = evtGetFloat(script, args[0]);
    if (!npc->flippedTo3d)
        npc->m_Anim.rotation.z = reviseAngle(angle);
    else
        npc->m_Anim.rotation.x = reviseAngle(angle);
    return EVT_RET_CONTINUE;
}

}
