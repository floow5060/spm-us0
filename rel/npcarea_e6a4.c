// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/memory.h>
#include <spm/camdrv.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <msl/string.h>

extern "C" {

extern const f32 lbl_1_rodata_17548[];
extern NPCDefense lbl_803F9EF0[4];
void fn_801CEEE0(NPCPart ** parts, s32 count, s32 dimension, Vec3 min, Vec3 max, s32 arg5, u32 flags);

enum { PART_COUNT = 80, RANGE = 0, MIN_COORD, MAX_COORD, MARGIN };

static inline void getQueryBounds(CamEntry * cam, s32 all, Vec3 & min, Vec3 & max)
{
    if (all == 0)
    {
        min.x = cam->target.x + cam->left;
        min.y = cam->target.y + cam->bottom;
        min.z = cam->target.z - lbl_1_rodata_17548[RANGE];
        max.x = cam->target.x + cam->right;
        max.y = cam->target.y + cam->top;
        max.z = lbl_1_rodata_17548[RANGE] + cam->target.z;
    }
    else
    {
        min.x = lbl_1_rodata_17548[MIN_COORD];
        min.y = lbl_1_rodata_17548[MIN_COORD];
        min.z = lbl_1_rodata_17548[MIN_COORD];
        max.x = lbl_1_rodata_17548[MAX_COORD];
        max.y = lbl_1_rodata_17548[MAX_COORD];
        max.z = lbl_1_rodata_17548[MAX_COORD];
    }
    min.x -= lbl_1_rodata_17548[MARGIN];
    max.x += lbl_1_rodata_17548[MARGIN];
    min.y -= lbl_1_rodata_17548[MARGIN];
    max.y += lbl_1_rodata_17548[MARGIN];
}

s32 fn_1_E6A4(EvtEntry * script, bool isFirstCall);
s32 fn_1_E920(EvtEntry * script, bool isFirstCall);

s32 fn_1_E6A4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 all = evtGetValue(script, args[0]);
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    // US0 also calls the player accessor without using its return value.
    marioGetPtr();
    NPCPart ** parts = (NPCPart **) __memAlloc(HEAP_MAP, PART_COUNT * sizeof(NPCPart *));
    memset(parts, 0, PART_COUNT * sizeof(NPCPart *));

    Vec3 min, max;
    s32 i;
    getQueryBounds(cam, all, min, max);

    fn_801CEEE0(parts, PART_COUNT, 0, min, max, 0, 0x1e);
    for (i = 0; i < PART_COUNT; i++)
    {
        if (parts[i] == NULL)
            continue;
        parts[i]->owner->flag8 |= 0x80;
        parts[i]->unknown_0x4c = (Unk) lbl_803F9EF0;
        parts[i]->owner->dropItemId = 0;
        fn_801C6E0C(false, parts[i]->owner, 17, 99, 0, 0);
    }

    fn_801CEEE0(parts, PART_COUNT, 1, min, max, 0, 0x1e);
    for (i = 0; i < PART_COUNT; i++)
    {
        if (parts[i] != NULL)
            fn_801A9F04(parts[i]->owner);
    }
    __memFree(HEAP_MAP, parts);
    return EVT_RET_CONTINUE;
}

s32 fn_1_E920(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 all = evtGetValue(script, args[0]);
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    // US0 also calls the player accessor without using its return value.
    marioGetPtr();
    NPCPart ** parts = (NPCPart **) __memAlloc(HEAP_MAP, PART_COUNT * sizeof(NPCPart *));
    memset(parts, 0, PART_COUNT * sizeof(NPCPart *));

    Vec3 min, max;
    s32 i;
    getQueryBounds(cam, all, min, max);

    fn_801CEEE0(parts, PART_COUNT, 0, min, max, 0, 0x1e);
    for (i = 0; i < PART_COUNT; i++)
    {
        if (parts[i] == NULL)
            continue;
        NPCEntry * npc = parts[i]->owner;
        NPCPart * part = npc->parts;
        if ((npc->flag8 & 0x44000) || (parts[i]->hitFlags & 0x100))
            continue;

        evtDeleteID(npc->unkEvtId);
        npc->unkEvtId = 0;
        npc->flags_398 &= ~1;
        fn_801C8FB0(npc, &npc->m_Anim);
        npcSetAnim(npc, 4, false);
        for (; part != NULL; part = part->nextPart)
            func_801c018c(part, 4, false);
    }
    __memFree(HEAP_MAP, parts);
    return EVT_RET_CONTINUE;
}

}
