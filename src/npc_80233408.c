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

void fn_802340B8(NPCEntry * npc);
s32 fn_802340E0(EvtEntry * script, bool isFirstCall);

s32 fn_80233408(EvtEntry * script, bool isFirstCall);

s32 fn_80233408(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->moveResult = 0;
    npc->elapsedTicks = 0;
    npc->unknown_0x418 = 0;
    npc->moveDuration = 0.0f;
    npc->moveSpeed = 54.0f;
    return EVT_RET_CONTINUE;
}

extern const Vec3 lbl_80340C48;

void fn_80233C9C(NPCEntry * npc);

void fn_80233C9C(NPCEntry * npc)
{
    npc->m_Anim.scale.x = lbl_80340C48.x;
    npc->m_Anim.scale.y = lbl_80340C48.y;
    npc->m_Anim.scale.z = lbl_80340C48.z;
    NPCPart * part = npcGetPartById(npc, 1);
    part->m_Anim.scale.x = lbl_80340C48.x;
    part->m_Anim.scale.y = lbl_80340C48.y;
    part->m_Anim.scale.z = lbl_80340C48.z;
}

NPCTribeAnimDef lbl_804A0B58[] = {
    { 0, "TGZ_S_1"}, { 1, "TGZ_W_1"}, { 2, "TGZ_R_1"}, { 4, "TGZ_D_1"},
    { 7, "TGZ_D_1"}, { 6, "TGZ_D_1"}, {10, "TGZ_Z_1"}, {11, "TGZ_Z_1"},
    {14, "TGZ_N_1"}, {15, "TGZ_Z_1"}, {12, "TGZ_K_1"}, { 8, "TGZ_D_1"},
    { 9, "TGZ_K_1"}, {14, "TGZ_N_1"}, {25, "TGZ_P_1"}, {-1, "TGZ_Z_1"},
};

NPCTribeAnimDef lbl_804A0BD8[] = {
    { 0, "TGZ_A_1"}, { 1, "TGZ_A_1"}, { 2, "TGZ_A_1"}, { 4, "TGZ_A_1"},
    { 7, "TGZ_A_1"}, { 6, "TGZ_A_1"}, {10, "TGZ_A_1"}, {11, "TGZ_A_1"},
    {14, "TGZ_A_1"}, {15, "TGZ_A_1"}, {12, "TGZ_A_1"}, { 8, "TGZ_A_1"},
    { 9, "TGZ_A_1"}, {14, "TGZ_A_1"}, {25, "TGZ_A_1"}, {-1, "TGZ_Z_1"},
};

NPCTribeAnimDef lbl_804A0C58[] = {
    { 0, "TGZ_S_2"}, { 1, "TGZ_W_1"}, { 2, "TGZ_R_1"}, { 4, "TGZ_D_3"},
    { 7, "TGZ_D_3"}, { 6, "TGZ_D_3"}, {10, "TGZ_Z_2"}, {11, "TGZ_Z_2"},
    {12, "TGZ_K_2"}, { 8, "TGZ_K_2"}, { 9, "TGZ_K_2"}, {14, "TGZ_N_2"},
    {15, "TGZ_Z_2"}, {25, "TGZ_P_1"}, {26, "TGZ_P_1"}, {-1, "TGZ_Z_2"},
};

NPCTribeAnimDef lbl_804A0CD8[] = {
    { 0, "TMT_S_1"}, { 1, "TMT_W_1"}, { 2, "TMT_R_1"}, { 4, "TMT_D_1"},
    { 5, NULL}, { 7, "TMT_D_1"}, { 6, "TMT_D_1"}, { 8, "TMT_K_1"},
    { 9, "TMT_K_1"}, {-1, "TMT_Z_1"},
};

NPCTribeAnimDef lbl_804A0D28[] = {
    { 0, "kuribo_S_1"}, {-1, "kuribo_Z_1"},
};

NPCTribeAnimDef lbl_804A0D38[] = {
    { 0, "TGZ_P_1"}, { 1, "TGZ_P_1"}, { 2, "TGZ_P_1"}, { 4, "TGZ_P_1"},
    { 7, "TGZ_P_1"}, { 6, "TGZ_P_1"}, { 8, "TGZ_P_1"}, { 9, "TGZ_P_1"},
    {14, "TGZ_P_1"}, {15, "TGZ_P_1"}, {12, "TGZ_P_1"}, {-1, "TGZ_Z_1"},
};

NPCDefense lbl_804A0D98[] = {
    { 1,  3, 0}, { 2,  3, 0}, { 3,  3, 0}, { 4,  3, 0}, { 6,  3, 0},
    {10,  3, 0}, {17,  3, 0}, {29,  3, 0}, { 0,  0, 0}, {45, 60, 0},
    {47, 60, 0}, {48, 50, 0}, {41, 100, 0}, { 0,  0, 0},
};

NPCDefense lbl_804A0DD0[] = {
    { 1,  3, 0}, { 2,  3, 0}, { 3,  3, 0}, { 4,  3, 0}, { 6,  3, 0},
    {10,  3, 0}, {17,  3, 0}, {29,  3, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_804A0E00[] = {
    { 1,  0, 0}, { 2,  0, 0}, { 3,  0, 0}, { 4,  0, 0}, { 6,  0, 0},
    {10,  0, 0}, {17,  0, 0}, {29,  0, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_804A0E30[] = {
    { 2,  3, 0}, { 3,  3, 0}, { 0,  0, 0}, {47, 50, 0}, {48, 50, 0},
    {41, 100, 0},
};

NPCDefense lbl_804A0E48[] = {
    { 1,  3, 0}, { 2,  3, 0}, { 3,  3, 0}, { 4,  3, 0}, { 6,  3, 0},
    {10,  3, 0}, {17,  3, 0}, {29,  3, 0}, { 0,  0, 0}, {45, 60, 0},
    {47, 60, 0}, {48, 60, 0}, {41, 100, 0}, { 0,  0, 0},
};

NPCDefense lbl_804A0E80[] = {
    { 1,  0, 0}, { 2,  0, 0}, { 3,  0, 0}, { 4,  0, 0}, { 6,  0, 0},
    {10,  0, 0}, {17,  0, 0}, {29,  0, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_804A0EB0[] = {
    { 1,  6, 0}, { 2,  6, 0}, { 3,  6, 0}, { 4,  6, 0}, { 6,  6, 0},
    {10,  6, 0}, {17,  6, 0}, {29,  6, 0}, { 0,  0, 0}, {45, 60, 0},
    {47, 60, 0}, {48, 40, 0}, {41, 100, 0}, { 0,  0, 0},
};

NPCDefense lbl_804A0EE8[] = {
    { 1,  6, 0}, { 2,  6, 0}, { 3,  6, 0}, { 4,  6, 0}, { 6,  6, 0},
    {10,  6, 0}, {17,  6, 0}, {29,  6, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

NPCDefense lbl_804A0F18[] = {
    { 1,  0, 0}, { 2,  0, 0}, { 3,  0, 0}, { 4,  0, 0}, { 6,  0, 0},
    {10,  0, 0}, {17,  0, 0}, {29,  0, 0}, { 0,  0, 0}, {43,  0, 1},
    {45,  0, 1}, {41, 100, 0},
};

void fn_802340B8(NPCEntry * npc)
{
    npc->m_Anim.tribeAnims = lbl_804A0B58;
    if (npc->flag10 & 3)
        npc->m_Anim.tribeAnims = lbl_804A0BD8;
}

s32 fn_802340E0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    fn_802340B8((NPCEntry *) script->ownerNPC);
    return EVT_RET_CONTINUE;
}

s32 fn_8023343C(EvtEntry * script, bool isFirstCall);

static inline void hideBoo(NPCEntry * npc)
{
    static const char hideSound[] = "SFX_E_TELESA_HIDE1";
    if (npcSetAnim(npc, 25, 0))
    {
        fn_801C144C(npc, 1);
        spsndSFXOn_3D(hideSound, &npc->position);
    }
    npc->unitWork[1] = 64;
}

s32 fn_8023343C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    NPCPart * part = npcGetPartById(npc, 1);
    if (npc->deltaTicks == 0)
        return EVT_RET_CONTINUE;

    Vec3 target;
    target.x = mario->position.x;
    target.y = mario->position.y;
    target.z = mario->position.z;
    target.y += 10.0f;
    f32 horizontal;
    f32 xy = angleABf(npc->position.x, npc->position.y, target.x, target.y);
    f32 xz = angleABf(npc->position.x, npc->position.z, target.x, target.z);

    // Use the edge of the hitbox along the current movement axis.
    f32 x1, y1, x2, y2;
    if (npc->flippedTo3d == 1)
    {
        x1 = npc->position.z;
        y1 = npc->position.y;
        x2 = target.z;
        y2 = target.y;
    }
    else
    {
        x1 = npc->position.x;
        y1 = npc->position.y;
        x2 = target.x;
        y2 = target.y;
    }
    if (npc->axisMovementUnit == 1)
        x1 -= part->hitboxScale.x;
    else
        x1 += part->hitboxScale.x;
    f32 angle = angleABf(x1, y1, x2, y2);
    f32 facing = mario->dispDirectionCurrent;
    if (fabsf(compAngle(camGetPtr(CAM_ID_3D)->targetAngle, 180.0f)) <= 45.0f ||
        fabsf(compAngle(camGetPtr(CAM_ID_3D)->targetAngle, 270.0f)) <= 45.0f)
        facing = reviseAngle(180.0f + facing);
    if ((facing < 90.0f || facing >= 270.0f) && npc->axisMovementUnit >= 0 && angle < 180.0f)
    {
        hideBoo(npc);
        return EVT_RET_CONTINUE;
    }
    if (facing >= 90.0f && facing < 270.0f && npc->axisMovementUnit < 0 && angle >= 180.0f)
    {
        hideBoo(npc);
        return EVT_RET_CONTINUE;
    }
    if (npcSetAnim(npc, 1, 0))
        fn_801C144C(npc, 1);
    npc->unitWork[1] = 255;

    xy = DEG_TO_RAD(xy);
    xz = DEG_TO_RAD(xz);
    angle = DEG_TO_RAD(angle);
    f32 step = npc->moveSpeed * npc->deltaSeconds;
    if (npc->flippedTo3d == 1)
    {
        npc->moveDelta.y += step * -cosf(angle);
        horizontal = fabsf(step * sinf(angle));
        npc->moveDelta.x += horizontal * sinf(xz);
        npc->moveDelta.z += horizontal * -cosf(xz);
        if (mario->position.z < npc->position.z)
            npc->axisMovementUnit = -1;
        else
            npc->axisMovementUnit = 1;
    }
    else
    {
        npc->moveDelta.y += step * -cosf(xy);
        npc->moveDelta.x += step * sinf(xy);
        if (mario->position.x < npc->position.x)
            npc->axisMovementUnit = -1;
        else
            npc->axisMovementUnit = 1;
    }
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_8023381C

s32 fn_80233AB0(EvtEntry * script, bool isFirstCall);

s32 fn_80233AB0(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->deltaTicks == 0)
        return EVT_RET_BLOCK_WEAK;
    if (isFirstCall)
    {
        npc->moveResult = 0;
        npc->elapsedTicks = 0;
        npc->moveElapsed = 0.0f;
        npc->unknown_0x418 = 0;
        npc->moveDuration = 1.2f;
        npc->moveSpeed = 54.0f;
        npc->unitWork[3] = (s32) (360.0f * (rand() / 32768.0f));
        npc->moveAngle = (s32) (360.0f * (rand() / 32768.0f));
    }
    if (npc->moveElapsed > npc->moveDuration)
        return EVT_RET_CONTINUE;

    // US0 passes both random angles directly to the trigonometric functions.
    f32 angle = npc->unitWork[3];
    f32 heading = npc->moveAngle;
    f32 horizontal;
    f32 step = npc->moveSpeed * npc->deltaSeconds;
    npc->moveDelta.y += step * -cosf(angle);
    horizontal = fabsf(step * sinf(angle));
    npc->moveDelta.x += horizontal * sinf(heading);
    npc->moveDelta.z += horizontal * -cosf(heading);
    return EVT_RET_BLOCK_WEAK;
}

extern NPCDefense lbl_803F9EF0[4];

void fn_80233D08(NPCPart * part, Unk updateArg);
void fn_80233ED0(NPCPart * part, Unk updateArg);

static inline NPCDefense * selectDefense(s32 tribeId, s32 mode)
{
    switch (tribeId)
    {
        case NPC_SPINY:
            if (mode == 1)
                return lbl_804A0DD0;
            if (mode == 2)
                return lbl_804A0E00;
            return lbl_804A0D98;
        case NPC_FLIP_SPINY:
            if (mode == 2)
                return lbl_804A0E80;
            return lbl_804A0E48;
        case NPC_DARK_SPINY:
            if (mode == 1)
                return lbl_804A0EE8;
            if (mode == 2)
                return lbl_804A0F18;
            return lbl_804A0EB0;
        case NPC_SPINY_CEILING:
            return lbl_804A0E30;
        default:
            // US0 reports a different source line for each defense mode.
            __assert2("npc_togezo.c", mode == 0 ? 159 : (mode == 1 ? 172 : 185), "0",
                      "トゲゾーの防御力が設定できません。");
            return lbl_803F9EF0;
    }
}

static inline void setDefense(NPCEntry * npc, NPCPart * part, s32 mode)
{
    part->unknown_0x4c = npc->unknown_0x6f4 = (Unk) selectDefense(npc->tribeId, mode);
}

static inline void updateDefense(NPCEntry * npc, NPCPart * part)
{
    setDefense(npc, part, 0);
    if (npc->flag10 & 1)
        setDefense(npc, part, 1);
    else if (npc->flag10 & 2)
        setDefense(npc, part, 2);
}

void fn_80233D08(NPCPart * part, Unk updateArg)
{
    fn_801C14D8(part, updateArg);
    updateDefense(part->owner, part);
}

void fn_80233ED0(NPCPart * part, Unk updateArg)
{
    (void) updateArg;
    NPCEntry * npc = part->owner;
    part->position = npc->position;
    part->position.y -= part->hitboxScale.y;
    updateDefense(npc, part);
}

}
