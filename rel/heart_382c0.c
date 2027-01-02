// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>
#include <spm/evt_npc.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/os/OSTime.h>

extern "C" {

extern const char lbl_1_rodata_43EB8[];
extern const f32 lbl_1_rodata_43F78[];
enum { JUMP_SOUND = 164 }; // SFX_P_LUIGI_JUMP1 in the ls4_12.c string pool

s32 fn_1_382C0(EvtEntry * script, bool isFirstCall);

s32 fn_1_382C0(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    f32 height = evtGetFloat(script, args[4]);
    s32 duration = evtGetValue(script, args[5]);
    if (isFirstCall)
    {
        npc->jumpStart.x = npc->position.x;
        npc->jumpStart.y = npc->position.y;
        npc->jumpStart.z = npc->position.z;
        script->startTime = script->lifetime;
        // The quadratic coefficient is -4 times the height.
        script->tempF[1] = lbl_1_rodata_43F78[17] * height;
        script->tempF[2] = y - npc->jumpStart.y - script->tempF[1];
        spsndSFXOn_3D(lbl_1_rodata_43EB8 + JUMP_SOUND, &npc->position);
    }

    s32 elapsed = (s32) OSTicksToMilliseconds((u32) script->lifetime - (u32) script->startTime);
    if (elapsed < duration)
    {
        f32 t = (f32) elapsed / duration;
        npc->position.x = intplGetValue(INTPL_MODE_LINEAR, npc->jumpStart.x, x, elapsed, duration);
        npc->position.z = intplGetValue(INTPL_MODE_LINEAR, npc->jumpStart.z, z, elapsed, duration);
        npc->position.y = t * (script->tempF[1] * t + script->tempF[2]) + npc->jumpStart.y;
        return EVT_RET_BLOCK_WEAK;
    }
    npc->position = (Vec3) {x, y, z};
    return EVT_RET_CONTINUE;
}

}
