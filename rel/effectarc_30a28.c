// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>
#include <spm/camdrv.h>
#include <spm/system.h>
#include <wii/os/OSTime.h>

extern "C" {

extern const char lbl_1_rodata_3A65C[]; // "heart"
void fn_8009551C(EffEntry * entry, u32 alpha);
void fn_8009556C(EffEntry * entry, s32 cameraId);
extern const f32 lbl_1_rodata_3A6A8[];
void fn_800954EC(EffEntry * entry, f32 * x, f32 * y, f32 * z);
void fn_800954D8(EffEntry * entry, f32 x, f32 y, f32 z);

s32 fn_1_30A28(EvtEntry * script, bool isFirstCall);
s32 fn_1_30A8C(EvtEntry * script, bool isFirstCall);

s32 fn_1_30A28(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 alpha = evtGetValue(script, args[0]);
    EffEntry * entry = effNameToPtr(lbl_1_rodata_3A65C);
    fn_8009551C(entry, (u8) alpha);
    fn_8009556C(entry, CAM_ID_7);
    return EVT_RET_CONTINUE;
}

s32 fn_1_30A8C(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 targetX = evtGetFloat(script, args[0]);
    f32 targetY = evtGetFloat(script, args[1]);
    f32 targetZ = evtGetFloat(script, args[2]);
    f32 height = evtGetFloat(script, args[3]);
    s32 duration = evtGetValue(script, args[4]);
    EffEntry * entry = effNameToPtr(lbl_1_rodata_3A65C);
    f32 x, y, z;
    if (isFirstCall)
    {
        fn_800954EC(entry, &x, &y, &z);
        script->tempF[3] = x;
        script->tempF[4] = y;
        script->tempF[5] = z;
        script->startTime = script->lifetime;
        // The quadratic coefficient is -4 times the height.
        script->tempF[1] = lbl_1_rodata_3A6A8[0] * height;
        script->tempF[2] = targetY - script->tempF[4] - script->tempF[1];
    }

    s32 elapsed = (s32) OSTicksToMilliseconds((u32) script->lifetime - (u32) script->startTime);
    if (elapsed < duration)
    {
        f32 t = (f32) elapsed / duration;
        x = intplGetValue(INTPL_MODE_LINEAR, script->tempF[3], targetX, elapsed, duration);
        z = intplGetValue(INTPL_MODE_LINEAR, script->tempF[5], targetZ, elapsed, duration);
        y = t * (script->tempF[1] * t + script->tempF[2]) + script->tempF[4];
        fn_800954D8(entry, x, y, z);
        return EVT_RET_BLOCK_WEAK;
    }
    fn_800954D8(entry, targetX, targetY, targetZ);
    return EVT_RET_CONTINUE;
}

}
