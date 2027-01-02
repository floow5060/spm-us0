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

extern const f32 lbl_1_rodata_3A82C[];
extern NPCDefense lbl_803F9EF0[4];
void fn_801CEEE0(NPCPart ** parts, s32 count, s32 dimension, Vec3 min, Vec3 max, s32 arg5, u32 flags);

enum { PART_COUNT = 80, RANGE = 15, MIN_COORD = 16, MAX_COORD = 10 };

s32 fn_1_31928(EvtEntry * script, bool isFirstCall);

s32 fn_1_31928(EvtEntry * script, bool isFirstCall)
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
    if (all == 0)
    {
        min.x = cam->target.x + cam->left;
        min.y = cam->target.y + cam->bottom;
        min.z = cam->target.z - lbl_1_rodata_3A82C[RANGE];
        max.x = cam->target.x + cam->right;
        max.y = cam->target.y + cam->top;
        max.z = lbl_1_rodata_3A82C[RANGE] + cam->target.z;
    }
    else
    {
        min.x = lbl_1_rodata_3A82C[MIN_COORD];
        min.y = lbl_1_rodata_3A82C[MIN_COORD];
        min.z = lbl_1_rodata_3A82C[MIN_COORD];
        max.x = lbl_1_rodata_3A82C[MAX_COORD];
        max.y = lbl_1_rodata_3A82C[MAX_COORD];
        max.z = lbl_1_rodata_3A82C[MAX_COORD];
    }
    min.x -= lbl_1_rodata_3A82C[RANGE];
    max.x += lbl_1_rodata_3A82C[RANGE];

    fn_801CEEE0(parts, PART_COUNT, 0, min, max, 0, 0x1e);
    for (i = 0; i < PART_COUNT; i++)
    {
        if (parts[i] == NULL)
            continue;
        s32 tribe = parts[i]->owner->tribeId2;
        if (tribe == 262 || tribe == 263 || tribe == 264)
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

}
