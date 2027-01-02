// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/memory.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/dispdrv.h>
#include <spm/camdrv.h>
#include <wii/os/OSTime.h>

extern "C" {

typedef struct
{
    s32 flags;
    Vec3 position;
    f32 scale;
    f32 width;
    f32 height;
} FlameEntry;
SIZE_ASSERT(FlameEntry, 0x1C)

extern FlameEntry * lbl_1_bss_0;
extern const f32 lbl_1_rodata_3478[];
extern const char lbl_1_rodata_30F8[];

enum { MARIO_N = 830, PEACH = 838, KOOPA = 844, FLAME_EXTEND = 850 };
enum { SIZE = 0, ONE = 2, ZERO = 3, START_X = 22 };

void fn_1_1F74(s32 cameraId, void * param);
void fn_1_221C(s32 cameraId, void * param);

s32 fn_1_2610(EvtEntry * script, bool isFirstCall);
s32 fn_1_2654(EvtEntry * script, bool isFirstCall);
s32 fn_1_2838(EvtEntry * script, bool isFirstCall);
s32 fn_1_288C(EvtEntry * script, bool isFirstCall);

s32 fn_1_2610(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    if (lbl_1_bss_0 != NULL)
        __memFree(HEAP_MAP, lbl_1_bss_0);
    lbl_1_bss_0 = NULL;
    return EVT_RET_CONTINUE;
}

s32 fn_1_2654(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    MarioWork * mario = marioGetPtr();
    if (lbl_1_bss_0 == NULL)
        return EVT_RET_CONTINUE;

    FlameEntry * entry = &lbl_1_bss_0[index];
    switch (index)
    {
        case 0:
            if (mario->character == PLAYER_MARIO)
                entry->position = mario->position;
            else
                entry->position = npcNameToPtr(lbl_1_rodata_30F8 + MARIO_N)->position;
            entry->width = lbl_1_rodata_3478[SIZE];
            entry->height = lbl_1_rodata_3478[SIZE];
            break;
        case 1:
            if (mario->character == PLAYER_PEACH)
                entry->position = mario->position;
            else
                entry->position = npcNameToPtr(lbl_1_rodata_30F8 + PEACH)->position;
            entry->width = lbl_1_rodata_3478[SIZE];
            entry->height = lbl_1_rodata_3478[SIZE];
            break;
        case 2:
            if (mario->character == PLAYER_BOWSER)
                entry->position = mario->position;
            else
                entry->position = npcNameToPtr(lbl_1_rodata_30F8 + KOOPA)->position;
            entry->width = lbl_1_rodata_3478[SIZE];
            entry->height = lbl_1_rodata_3478[SIZE];
            break;
    }
    entry->position.x = lbl_1_rodata_3478[START_X];
    entry->scale = lbl_1_rodata_3478[ZERO];
    entry->flags = 1;
    spsndSFXOn_3D(lbl_1_rodata_30F8 + FLAME_EXTEND, &entry->position);
    return EVT_RET_CONTINUE;
}

s32 fn_1_2838(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 index = evtGetValue(script, script->pCurData[0]);
    if (lbl_1_bss_0 == NULL)
        return EVT_RET_CONTINUE;
    return (lbl_1_bss_0[index].flags & 2) ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

s32 fn_1_288C(EvtEntry * script, bool isFirstCall)
{
    s32 index = evtGetValue(script, script->pCurData[0]);
    if (lbl_1_bss_0 == NULL)
        return EVT_RET_CONTINUE;
    FlameEntry * entry = &lbl_1_bss_0[index];
    if (isFirstCall)
        script->tempS[0] = 0;
    switch (script->tempS[0])
    {
        case 0:
            script->startTime = script->lifetime;
            script->tempS[0]++;
            break;
        case 1:
        {
            // US0 subtracts the low clock words and scales the signed interval in 64 bits.
            s32 ticks = (s32) ((u32) script->lifetime - (u32) script->startTime);
            s32 elapsed = (s32) OSTicksToMilliseconds((u64) ticks);
            if (elapsed < 1000)
                entry->scale = intplGetValue(INTPL_MODE_COS_IN_OUT, lbl_1_rodata_3478[ZERO], lbl_1_rodata_3478[ONE],
                                             elapsed, 1000);
            else
            {
                entry->scale = lbl_1_rodata_3478[ONE];
                entry->flags |= 2;
                script->tempS[0]++;
            }
            break;
        }
        case 2:
            // Continue drawing at full size.
            break;
    }

    dispEntry(CAM_ID_3D, 4, dispCalcZ(&entry->position), fn_1_1F74, entry);
    if (entry->flags & 2)
        dispEntry(CAM_ID_3D, 10, dispCalcZ(&entry->position), fn_1_221C, entry);
    return EVT_RET_BLOCK_WEAK;
}

}
