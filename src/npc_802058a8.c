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
#include <spm/icondrv.h>
#include <spm/itemdrv.h>
#include <spm/item_data_ids.h>
#include <evt_cmd.h>

extern "C" {

static NPCTribeAnimDef darkLuigiAnims[21] = {
    { 0, "d_luigi_S_1"}, { 1, "d_luigi_W_1"}, { 2, "d_luigi_R_1"}, { 3, "d_luigi_T_1"},
    { 4, "d_luigi_D_7"}, { 6, "d_luigi_D_7"}, { 7, "d_luigi_D_7"}, {10, "d_luigi_Z_1"},
    {11, "d_luigi_Z_1"}, {14, "d_luigi_E_2"}, {15, "d_luigi_Z_1"}, {12, "d_luigi_K_1"},
    {13, "d_luigi_K_1"}, { 8, "d_luigi_D_7"}, { 9, "d_luigi_K_1"}, {25, "d_luigi_J_1B"},
    {27, "d_luigi_J_1C"}, {26, "d_luigi_T_3A"}, {28, "d_luigi_I_1"}, {29, "d_luigi_S_3"},
    {-1, "d_luigi_S_1"},
};

static NPCTribeAnimDef darkLuigiReverseAnims[21] = {
    { 0, "d_luigi_S_1R"}, { 1, "d_luigi_W_1R"}, { 2, "d_luigi_R_1R"}, { 3, "d_luigi_T_1R"},
    { 4, "d_luigi_D_7R"}, { 6, "d_luigi_D_7R"}, { 7, "d_luigi_D_7R"}, {10, "d_luigi_Z_1R"},
    {11, "d_luigi_Z_1R"}, {14, "d_luigi_E_2R"}, {15, "d_luigi_Z_1R"}, {12, "d_luigi_K_1R"},
    {13, "d_luigi_K_1R"}, { 8, "d_luigi_D_7R"}, { 9, "d_luigi_K_1R"}, {25, "d_luigi_J_1BR"},
    {27, "d_luigi_J_1CR"}, {26, "d_luigi_T_3AR"}, {28, "d_luigi_I_1R"}, {29, "d_luigi_S_3R"},
    {-1, "d_luigi_S_1R"},
};

static NPCTribeAnimDef luigiAnims[24] = {
    { 0, "luigi_S_1"}, { 1, "luigi_W_1"}, { 2, "luigi_R_1"}, { 3, "luigi_T_1"},
    { 4, "luigi_D_7"}, { 6, "luigi_D_7"}, { 7, "luigi_D_7"}, {10, "luigi_Z_1"},
    {11, "luigi_Z_1"}, {14, "luigi_E_2"}, {15, "luigi_Z_1"}, {12, "luigi_K_1"},
    {13, "luigi_K_1"}, { 8, "luigi_D_7"}, { 9, "luigi_K_1"}, {17, "luigi_T_8"},
    {18, "luigi_H_1B"}, {19, "luigi_H_1C"}, {20, "luigi_H_1C"}, {21, "luigi_E_3"},
    {22, "luigi_AC_1"}, {23, "luigi_D_2"}, {24, "luigi_D_4"}, {-1, "luigi_S_1"},
};

static NPCTribeAnimDef luigiReverseAnims[24] = {
    { 0, "luigi_S_1R"}, { 1, "luigi_W_1R"}, { 2, "luigi_R_1R"}, { 3, "luigi_T_1R"},
    { 4, "luigi_D_7R"}, { 6, "luigi_D_7R"}, { 7, "luigi_D_7R"}, {10, "luigi_Z_1R"},
    {11, "luigi_Z_1R"}, {14, "luigi_E_2R"}, {15, "luigi_Z_1R"}, {12, "luigi_K_1R"},
    {13, "luigi_K_1R"}, { 8, "luigi_D_7R"}, { 9, "luigi_K_1R"}, {17, "luigi_T_8R"},
    {18, "luigi_H_1BR"}, {19, "luigi_H_1CR"}, {20, "luigi_H_1CR"}, {21, "luigi_E_3R"},
    {22, "luigi_AC_1"}, {23, "luigi_D_2R"}, {24, "luigi_D_4"}, {-1, "luigi_S_1R"},
};

static NPCTribeAnimDef luigiAltAnims[21] = {
    { 0, "luigi_S_1"}, { 1, "luigi_W_1"}, { 2, "luigi_R_1"}, { 3, "luigi_T_1"},
    { 4, "luigi_D_7"}, { 6, "luigi_D_7"}, { 7, "luigi_D_7"}, {10, "luigi_Z_1"},
    {11, "luigi_Z_1"}, {14, "luigi_E_2"}, {15, "luigi_Z_1"}, {12, "luigi_K_1"},
    {13, "luigi_K_1"}, { 8, "luigi_D_7"}, { 9, "luigi_K_1"}, {17, "luigi_T_8"},
    {18, "luigi_H_1B"}, {19, "luigi_H_1C"}, {20, "luigi_H_1C"}, {21, "luigi_E_3"},
    {-1, "luigi_S_1"},
};

static NPCTribeAnimDef luigiAltReverseAnims[22] = {
    { 0, "luigi_S_1R"}, { 1, "luigi_W_1R"}, { 2, "luigi_R_1R"}, { 3, "luigi_T_1R"},
    { 4, "luigi_D_7R"}, { 6, "luigi_D_7R"}, { 7, "luigi_D_7R"}, {10, "luigi_Z_1R"},
    {11, "luigi_Z_1R"}, {14, "luigi_E_2R"}, {15, "luigi_Z_1R"}, {12, "luigi_K_1R"},
    {13, "luigi_K_1R"}, { 8, "luigi_D_7R"}, { 9, "luigi_K_1R"}, {17, "luigi_T_8R"},
    {18, "luigi_H_1BR"}, {19, "luigi_H_1CR"}, {20, "luigi_H_1CR"}, {23, "luigi_D_2R"},
    {21, "luigi_E_3R"}, {-1, "luigi_S_1R"},
};

extern NPCDefense lbl_80455FC8[5];
extern NPCDefense lbl_80455FDC[];
void fn_80206B48(NPCEntry * npc);

extern const char * lbl_804560F0[7];
bool fn_8014A104();
BOOL fn_801B1728(NPCEntry * npc);
void fn_80205930(NPCEntry * npc, Vec3 * min, Vec3 * max);
void fn_80205984(NPCEntry * npc);
s32 fn_802059E0(void * param, s32 animGroupIdx, Mtx34 model);
s32 fn_80205A60(EvtEntry * script, bool isFirstCall);
BOOL fn_80205AA0(NPCEntry * npc);
void fn_802066C8(s32 cameraId, void * param);
s32 fn_80206DDC(NPCEntry * npc, NPCPart * part, void ** target, void ** targetPart);
s32 fn_80206EC4(EvtEntry * script, bool isFirstCall);

s32 fn_802058A8(EvtEntry * script, bool isFirstCall);
s32 fn_80205AD8(EvtEntry * script, bool isFirstCall);

s32 fn_802058A8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 1);
    npc->m_Anim.scale.y = 1.0f;
    part->m_Anim.scale.y = 1.0f;
    switch (npc->tribeId2)
    {
        case NPC_DARK_LUIGI:
            part->unknown_0x4c = (Unk) lbl_80455FDC;
            part->attackPower = 10;
            break;
        default:
            part->unknown_0x4c = (Unk) lbl_80455FC8;
            part->attackPower = 3;
            break;
    }
    npc->unknown_0x474 = 600.0f;
    return EVT_RET_CONTINUE;
}

void fn_80205930(NPCEntry * npc, Vec3 * min, Vec3 * max)
{
    (void) npc;
    min->x -= 5.0f;
    max->x += 5.0f;
    min->y -= 5.0f;
    max->y += 10.0f;
    min->z -= 5.0f;
    max->z += 5.0f;
}

void fn_80205984(NPCEntry * npc)
{
    if (npc->unitWork[13] != 0)
    {
        effSoftDelete((EffEntry *) npc->unitWork[13]);
        npc->unitWork[13] = 0;
    }
    if (npc->unitWork[14] != 0)
    {
        effSoftDelete((EffEntry *) npc->unitWork[14]);
        npc->unitWork[14] = 0;
    }
}

s32 fn_802059E0(void * param, s32 animGroupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    for (u32 i = 0; i < sizeof(lbl_804560F0) / sizeof(lbl_804560F0[0]); i++)
    {
        if (animGroupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_804560F0[i]))
            return 1;
    }
    return 0;
}

s32 fn_80205A60(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = evtNpcNameToPtr(script, "me");
    animPoseSetDispCallback(npc->m_Anim.m_nPoseId, fn_802059E0, npc);
    return EVT_RET_CONTINUE;
}

BOOL fn_80205AA0(NPCEntry * npc)
{
    if (npc->unknown_0x40c == NULL)
        return false;
    if (npc->unitWork[5] >= 8 && npc->unitWork[5] <= 12)
        return false;
    return fn_801B1728(npc);
}

s32 fn_80205AD8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unitWorkF[3] = 0.0f;
    npc->unitWorkF[4] = 0.0f;
    return EVT_RET_CONTINUE;
}

void fn_802066C8(s32 cameraId, void * param)
{
    (void) cameraId;
    NPCEntry * npc = (NPCEntry *) param;
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    pos.y += 50.0f;
    iconDispGx(1.0f, &pos, 0, 124);
}

s32 fn_8020671C(NPCEntry * npc, f32 angle, f32 distance);

s32 fn_8020671C(NPCEntry * npc, f32 angle, f32 distance)
{
    MarioWork * mario = marioGetPtr();
    npc->unitWorkF[7] -= npc->deltaSeconds;
    if (npc->unitWorkF[7] <= 0.0f || npc->unknown_0x408 != NULL)
        return irand(2) + 1;
    if (fn_8014A104() && mario->hitObjRide != NULL &&
        (fabsf(compAngle(mario->directionWorld, reviseAngle(180.0f + angle))) < 60.0f ||
         mario->xzSpeed < 10.0f) &&
        fabsf(compAngle(npc->unitWorkF[4], reviseAngle(angle))) < 60.0f)
    {
        if (distance <= 100.0f)
            return irand(1) + 2;
        else if (distance <= 180.0f)
            return 3;
        else if (distance <= 210.0f)
            return 4;
        return 0;
    }
    npc->unitWorkF[6] -= npc->deltaSeconds;
    if (npc->unitWorkF[6] > 0.0f)
        return 0;
    if (mario->hitObjRide != NULL && mario->position.y <= 100.0f + npc->position.y &&
        (fabsf(compAngle(mario->directionWorld, reviseAngle(180.0f + angle))) < 60.0f ||
         mario->xzSpeed < 10.0f) &&
        fabsf(compAngle(npc->unitWorkF[4], reviseAngle(angle))) < 60.0f)
    {
        if (distance <= 100.0f)
            return irand(1) + 2;
        else if (distance <= 200.0f)
            return 3;
    }
    return 0;
}

static inline void moveHorizontal(NPCEntry * npc)
{
    npc->moveDelta.x += npc->deltaSeconds *
        (npc->unitWorkF[3] * (f32) sin(DEG_TO_RAD(npc->unitWorkF[4])));
    npc->moveDelta.z += npc->deltaSeconds *
        (npc->unitWorkF[3] * -(f32) cos(DEG_TO_RAD(npc->unitWorkF[4])));
}

s32 fn_80206968(EvtEntry * script, bool isFirstCall);

s32 fn_80206968(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->deltaSeconds <= 0.0f)
        return EVT_RET_CONTINUE;
    switch (npc->unitWork[5])
    {
        case 0:
        case 1:
            moveHorizontal(npc);
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            moveHorizontal(npc);
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80206DDC(NPCEntry * npc, NPCPart * part, void ** target, void ** targetPart)
{
    *target = npc;
    *targetPart = part;
    if (npc->unitWork[5] != 13 && npc->unitWork[5] != 14)
        return 2;
    if (npc->fleep.stunTime > 0.0f)
        return 2;
    if (npc->m_Anim.currentAnim == 12 || npc->m_Anim.currentAnim == 13)
        return 2;
    Vec3 pos;
    fn_801B3F84(part, &pos);
    *target = itemEntry(NULL, ITEM_ID_USE_KINOKO_DRINK, 10, pos.x, pos.y, pos.z, NULL, 0);
    *targetPart = NULL;
    npc->unitWork[10]--;
    npc->unitWork[5] = 15;
    return 3;
}

s32 fn_80206EC4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->m_Anim.rotation.y = intplGetValue(INTPL_MODE_CUBIC_OUT, 1080.0f, 0.0f,
                                           evtGetValue(script, args[0]), 1000);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED luigi_superjump_atk
// NOT_DECOMPILED fn_80206A90

static inline void setAnims(NPCEntry * npc, NPCTribeAnimDef * anims)
{
    if (npc->m_Anim.tribeAnims != anims)
    {
        npc->m_Anim.tribeAnims = anims;
        npcSetAnim(npc, npc->m_Anim.currentAnim, true);
    }
}

void fn_80206B48(NPCEntry * npc)
{
    s32 unit = npc->axisMovementUnit;
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    f32 baseAngle;
    if (!(npc->m_Anim.flags & 0x1000000))
    {
        if (npc->m_Anim.flags & 0x20)
            baseAngle = npc->m_Anim.unknown_0xc0;
        else
            baseAngle = unit > 0 ? 180.0f : 0.0f;
    }
    else
    {
        baseAngle = 0.0f;
    }
    baseAngle += npc->fleep.angle;
    baseAngle += npc->flipAngle;
    baseAngle -= npc->unknown_0x3c8;
    baseAngle += npc->spinMoveAngle;
    f32 angle = baseAngle + npc->m_Anim.rotation.y;
    BOOL reverse = false;
    if (npc->m_Anim.flags & 0x100)
    {
        if (camCheck3d(CAM_ID_3D))
            angle += -angleABf(cam->pos.x, cam->pos.z, npc->position.x, npc->position.z);
        else
            angle += -camGetPtr(CAM_ID_3D)->targetAngle;
    }
    angle += angleABf(cam->pos.x, cam->pos.z, npc->position.x, npc->position.z);
    angle = compAngle(0.0f, reviseAngle(angle));
    // The front-facing range includes both endpoints.
    if (!(fabsf(angle) <= 90.0f) && !(npc->m_Anim.flags & 0x40))
        reverse = true;
    switch (npc->tribeId)
    {
        case 455:
        case 459:
            if (reverse)
                setAnims(npc, luigiReverseAnims);
            else
                setAnims(npc, luigiAnims);
            break;
        case 456:
            if (reverse)
                setAnims(npc, luigiAltReverseAnims);
            else
                setAnims(npc, luigiAltAnims);
            break;
        default:
            if (reverse)
                setAnims(npc, darkLuigiReverseAnims);
            else
                setAnims(npc, darkLuigiAnims);
            break;
    }
}

}
