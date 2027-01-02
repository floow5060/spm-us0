// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/npcdrv.h>
#include <spm/mario.h>
#include <spm/effdrv.h>
#include <spm/spmario_snd.h>
#include <wii/os/OSTime.h>

extern "C" {

extern const char lbl_1_rodata_1C860[];
extern const f32 lbl_1_rodata_1C958[];

enum
{
    GUIDE = 4, GUIDE_EFFECT = 10, MARI = 20, HEART = 25, HEART_SOUND = 31,
    ZERO = 0, ONE = 1, CURVATURE = 2, DURATION = 3
};

EffEntry * fn_800950D8(s32 type, f32 x, f32 y, f32 z);
void fn_80095578(EffEntry * entry);
void fn_800954D8(EffEntry * entry, f32 x, f32 y, f32 z);

s32 fn_1_119A0(EvtEntry * script, bool isFirstCall);

s32 fn_1_119A0(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * guide = npcNameToPtr(lbl_1_rodata_1C860 + GUIDE);
    MarioWork * mario = marioGetPtr();
    NPCEntry * mari = npcNameToPtr(lbl_1_rodata_1C860 + MARI);
    f32 targetX, targetY, targetZ;
    if (mario->character == PLAYER_MARIO)
    {
        targetX = mario->position.x;
        targetY = guide->position.y;
        targetZ = mario->position.z;
    }
    else
    {
        targetX = mari->position.x;
        targetY = guide->position.y;
        targetZ = mari->position.z;
    }

    if (isFirstCall)
    {
        EffEntry * heart = fn_800950D8(11, guide->position.x, guide->position.y, guide->position.z);
        script->tempS[0] = (s32) heart;
        fn_80095578(heart);
        effSetName(heart, lbl_1_rodata_1C860 + HEART);
        spsndSFXOn_3D(lbl_1_rodata_1C860 + HEART_SOUND, &guide->position);
        script->startTime = script->lifetime;
        script->tempF[1] = lbl_1_rodata_1C958[CURVATURE];
        script->tempF[2] = targetY - guide->position.y - script->tempF[1];
        script->tempS[3] = 60;
    }
    if (script->tempS[3] > 0)
    {
        script->tempS[3]--;
        return EVT_RET_BLOCK_WEAK;
    }
    if (script->tempS[3] == 0)
    {
        script->startTime = script->lifetime;
        script->tempS[3]--;
    }

    s32 elapsed = (s32) OSTicksToMilliseconds((u32) script->lifetime - (u32) script->startTime);
    EffEntry * heart = (EffEntry *) script->tempS[0];
    if (elapsed < 1000)
    {
        f32 t = elapsed / lbl_1_rodata_1C958[DURATION];
        f32 x, y, z;
        x = guide->position.x * (lbl_1_rodata_1C958[ONE] - t) + targetX * t;
        z = guide->position.z * (lbl_1_rodata_1C958[ONE] - t) + targetZ * t;
        y = t * (script->tempF[1] * t + script->tempF[2]) + guide->position.y;
        fn_800954D8(heart, x, y, z);
        Vec3 pos = {x, y, z};
        s32 sound = spsndSFX_getIdPlayingName(lbl_1_rodata_1C860 + HEART_SOUND);
        spsndSetSfxPlayerPos((u32) sound, &pos);
        return EVT_RET_BLOCK_WEAK;
    }

    fn_800954D8(heart, targetX, targetY, targetZ);
    Vec3 pos = {targetX, targetY, targetZ};
    s32 sound = spsndSFX_getIdPlayingName(lbl_1_rodata_1C860 + HEART_SOUND);
    spsndSetSfxPlayerPos((u32) sound, &pos);
    return EVT_RET_CONTINUE;
}

}
