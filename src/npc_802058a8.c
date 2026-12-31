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

extern const char * lbl_804560F0[7];
BOOL fn_801B1728(NPCEntry * npc);
void fn_80205930(NPCEntry * npc, Vec3 * min, Vec3 * max);
void fn_80205984(NPCEntry * npc);
s32 fn_802059E0(void * param, s32 animGroupIdx, Mtx34 model);
s32 fn_80205A60(EvtEntry * script, bool isFirstCall);
BOOL fn_80205AA0(NPCEntry * npc);
void fn_802066C8(s32 cameraId, void * param);
s32 fn_80206DDC(NPCEntry * npc, NPCPart * part, void ** target, void ** targetPart);
s32 fn_80206EC4(EvtEntry * script, bool isFirstCall);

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

// NOT_DECOMPILED fn_802058A8
// NOT_DECOMPILED fn_80205AD8
// NOT_DECOMPILED luigi_superjump_atk
// NOT_DECOMPILED fn_8020671C
// NOT_DECOMPILED fn_80206968
// NOT_DECOMPILED fn_80206A90
// NOT_DECOMPILED fn_80206B48

}
