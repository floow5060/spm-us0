/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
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

s32 fn_801D578C(void * param, s32 animGroupIdx, Mtx34 model);

// The five layers fade in 30 frames apart. The last three fades wrap around the loop.
s32 fn_801D578C(void * param, s32 animGroupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    NPCPart * part = npcGetPartById(npc, 2);
    s32 frame = (s32) (150.0f * animPoseGetLoopTimes(part->m_Anim.m_nPoseId)) % 150;
    s32 alpha;
    if (animGroupIdx == animPoseGetGroupIdx(part->m_Anim.m_nPoseId, "baria1"))
    {
        if (frame <= 15)
            alpha = (s32) intplGetValue(0, 0.0f, 255.0f, frame, 15);
        else if (frame <= 19)
            alpha = 255;
        else if (frame <= 100)
            alpha = (s32) intplGetValue(0, 255.0f, 0.0f, frame - 20, 80);
        else
            alpha = 0;
    }
    else if (animGroupIdx == animPoseGetGroupIdx(part->m_Anim.m_nPoseId, "baria2"))
    {
        if (frame <= 29)
            alpha = 0;
        else if (frame <= 45)
            alpha = (s32) intplGetValue(0, 0.0f, 255.0f, frame - 30, 15);
        else if (frame <= 49)
            alpha = 255;
        else if (frame <= 130)
            alpha = (s32) intplGetValue(0, 255.0f, 0.0f, frame - 50, 80);
        else
            alpha = 0;
    }
    else if (animGroupIdx == animPoseGetGroupIdx(part->m_Anim.m_nPoseId, "baria3"))
    {
        if (frame <= 10)
            alpha = (s32) intplGetValue(0, 30.0f, 0.0f, frame, 10);
        else if (frame <= 59)
            alpha = 0;
        else if (frame <= 75)
            alpha = (s32) intplGetValue(0, 0.0f, 255.0f, frame - 60, 15);
        else if (frame <= 79)
            alpha = 255;
        else if (frame <= 150)
            alpha = (s32) intplGetValue(0, 255.0f, 30.0f, frame - 80, 70);
        else
            alpha = 30;
    }
    else if (animGroupIdx == animPoseGetGroupIdx(part->m_Anim.m_nPoseId, "baria4"))
    {
        if (frame <= 40)
            alpha = (s32) intplGetValue(0, 127.0f, 0.0f, frame, 40);
        else if (frame <= 89)
            alpha = 0;
        else if (frame <= 105)
            alpha = (s32) intplGetValue(0, 0.0f, 255.0f, frame - 90, 15);
        else if (frame <= 109)
            alpha = 255;
        else if (frame <= 150)
            alpha = (s32) intplGetValue(0, 255.0f, 127.0f, frame - 110, 40);
        else
            alpha = 127;
    }
    else if (animGroupIdx == animPoseGetGroupIdx(part->m_Anim.m_nPoseId, "baria5"))
    {
        if (frame <= 70)
            alpha = (s32) intplGetValue(0, 221.0f, 0.0f, frame, 70);
        else if (frame <= 119)
            alpha = 0;
        else if (frame <= 135)
            alpha = (s32) intplGetValue(0, 0.0f, 255.0f, frame - 120, 15);
        else if (frame <= 139)
            alpha = 255;
        else if (frame <= 150)
            alpha = (s32) intplGetValue(0, 255.0f, 221.0f, frame - 140, 10);
        else
            alpha = 221;
    }
    else
        alpha = 255;

    const GXColor & color = part->m_Anim.color;
    GXColor tint = {color.r, color.g, color.b, (u8) alpha};
    animPoseSetMaterialEvtColor(part->m_Anim.m_nPoseId, tint);
    animPoseSetMaterialFlagOn(part->m_Anim.m_nPoseId, 0x2000);
    return 0;
}

s32 fn_801D5CC8(EvtEntry * script, bool isFirstCall);

static inline void setBarrierPart(NPCEntry * npc, s32 id, bool active)
{
    NPCPart * part = npcGetPartById(npc, id);
    if (active)
    {
        part->flag2c |= 0x800000;
        part->flag2c &= ~6;
    }
    else
    {
        part->flag2c &= ~0x800000;
        part->flag2c |= 6;
    }
}

static inline void setBarrierParts(NPCEntry * npc, bool active)
{
    setBarrierPart(npc, 3, active);
    setBarrierPart(npc, 4, active);
    setBarrierPart(npc, 5, active);
    setBarrierPart(npc, 6, active);
}

s32 fn_801D5CC8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    MarioWork * mp = marioGetPtr();
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->flippedTo3d == 0 && npc->unitWork[6] == 0)
    {
        if (distABf(npc->position.x, npc->position.y, mp->position.x, mp->position.y) > 200.0f)
            npc->unitWork[5] = 0;
        else
            npc->unitWork[5] = 1;
        if (npc->unitWorkF[3] == 1.25f)
            setBarrierParts(npc, true);
        else
            setBarrierParts(npc, false);
    }
    else if (npc->flippedTo3d == 1 && npc->unitWork[6] == 0)
    {
        if (distABf(npc->position.z, npc->position.y, mp->position.z, mp->position.y) > 200.0f)
            npc->unitWork[5] = 0;
        else if (distABf(npc->position.x, 0.0f, mp->position.x, 0.0f) > 140.0f)
            npc->unitWork[5] = 0;
        else
            npc->unitWork[5] = 1;
        if (npc->unitWorkF[3] == 1.25f)
            setBarrierParts(npc, true);
        else
            setBarrierParts(npc, false);
    }
    else
    {
        npc->unitWork[4] = 0;
        if (npc->unitWork[6] == 0)
            npc->unitWork[4] = 1;
        else
            npc->unitWorkF[3] = 0.0f;
        setBarrierParts(npc, false);
    }

    if (npc->unitWork[4])
    {
        if (npc->unitWorkF[3] == 0.0f)
            spsndSFXOn_3D("SFX_E_BARRIERMAN_BARRIER1", &npc->position);
        npc->unitWorkF[3] += 0.1f;
        if (1.25f <= npc->unitWorkF[3])
            npc->unitWorkF[3] = 1.25f;
    }
    else
    {
        if (npc->unitWorkF[3] == 1.25f)
            spsndSFXOn_3D("SFX_E_BARRIERMAN_CANCEL1", &npc->position);
        npc->unitWorkF[3] -= 0.1f;
        if (0.0f >= npc->unitWorkF[3])
            npc->unitWorkF[3] = 0.0f;
    }
    NPCPart * barrier = npcGetPartById(npc, 2);
    barrier->m_Anim.scale.x = npc->unitWorkF[3];
    barrier->m_Anim.scale.y = npc->unitWorkF[3];

    BOOL inner, outer;
    if (!npc->flippedTo3d)
    {
        inner = false;
        if (80.0f > fabsf(mp->position.x - npc->position.x) &&
            80.0f > fabsf(mp->position.y - npc->position.y))
            inner = true;
        outer = false;
        if (120.0f > fabsf(mp->position.x - npc->position.x) &&
            120.0f > fabsf(mp->position.y - npc->position.y))
            outer = true;
    }
    else
    {
        inner = false;
        outer = false;
        if (50.0f > fabsf(mp->position.x - npc->position.x))
        {
            if (80.0f > fabsf(mp->position.z - npc->position.z) &&
                80.0f > fabsf(mp->position.y - npc->position.y))
                inner = true;
            if (120.0f > fabsf(mp->position.z - npc->position.z) &&
                120.0f > fabsf(mp->position.y - npc->position.y))
                outer = true;
        }
    }

    s32 zone;
    if (inner && outer)
        zone = 2;
    else if (outer)
        zone = 1;
    else
        zone = 0;
    switch (zone)
    {
        case 0:
            npc->unitWork[7] = zone;
            break;
        case 1:
            if (npc->unitWork[7] == 2)
                setBarrierParts(npc, false);
            break;
        case 2:
            setBarrierParts(npc, false);
            npc->unitWork[7] = zone;
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB16C(NPCEntry * npc);
void fn_801D636C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801D6378(NPCEntry * npc);
void fn_801D637C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801D6388(NPCEntry * npc);

void fn_801D636C(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    npc->unitWork[1] = 1;
    fn_801CAEE0(npc, part, pos);
}

void fn_801D6378(NPCEntry * npc)
{
    fn_801CB16C(npc);
}

void fn_801D637C(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    (void) part;
    (void) pos;
    npc->unitWork[1] = 10;
}

// Registered alongside fn_801D637C. The callback returns immediately.
void fn_801D6388(NPCEntry * npc)
{
    (void) npc;
}

s32 fn_801D5BEC(EvtEntry * script, bool isFirstCall);

s32 fn_801D5BEC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->unitWorkF[3] = 0.0f;
    NPCPart * part = npcGetPartById(npc, 2);
    animPoseSetDispCallback(part->m_Anim.m_nPoseId, fn_801D578C, npc);
    part->flag2c |= 6;
    part->m_Anim.scale.x = npc->unitWorkF[3];
    part->m_Anim.scale.y = npc->unitWorkF[3];
    npcGetPartById(npc, 3)->flag2c |= 0x800000;
    npcGetPartById(npc, 4)->flag2c |= 0x800000;
    npcGetPartById(npc, 5)->flag2c |= 0x800000;
    npcGetPartById(npc, 6)->flag2c |= 0x800000;
    return EVT_RET_CONTINUE;
}

}
