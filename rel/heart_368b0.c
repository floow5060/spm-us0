// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>
#include <spm/system.h>
#include <wii/os/OSTime.h>

extern "C" {

// "eff" is the shared instance name in the ls4_12.c string pool.
extern const char lbl_1_rodata_43EB8[];
extern const f32 lbl_1_rodata_43F78[];
enum { EFFECT_NAME = 12 };

EffEntry * fn_800950D8(s32 type, f32 x, f32 y, f32 z);
void fn_800954D8(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_800954EC(EffEntry * entry, f32 * x, f32 * y, f32 * z);
void fn_800956D8(EffEntry * entry, s32 mode);
EffEntry * fn_8024D674(f32 x, f32 y, f32 z);

s32 fn_1_368B0(EvtEntry * script, bool isFirstCall);
s32 fn_1_368F8(EvtEntry * script, bool isFirstCall);
s32 fn_1_36994(EvtEntry * script, bool isFirstCall);
s32 fn_1_36A1C(EvtEntry * script, bool isFirstCall);
s32 fn_1_36C54(EvtEntry * script, bool isFirstCall);
s32 fn_1_36CA4(EvtEntry * script, bool isFirstCall);

s32 fn_1_368B0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    (void) script;
    EffEntry * entry = fn_800950D8(16, 0.0f, 0.0f, 0.0f);
    effSetName(entry, lbl_1_rodata_43EB8 + EFFECT_NAME);
    return EVT_RET_CONTINUE;
}

s32 fn_1_368F8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    EffEntry * entry = effNameToPtr(lbl_1_rodata_43EB8 + EFFECT_NAME);
    fn_800954D8(entry, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 fn_1_36994(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EffEntry * entry = effNameToPtr(lbl_1_rodata_43EB8 + EFFECT_NAME);
    f32 x, y, z;
    fn_800954EC(entry, &x, &y, &z);
    evtSetFloat(script, args[0], x);
    evtSetFloat(script, args[1], y);
    evtSetFloat(script, args[2], z);
    return EVT_RET_CONTINUE;
}

s32 fn_1_36A1C(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 targetX = evtGetFloat(script, args[0]);
    f32 targetY = evtGetFloat(script, args[1]);
    f32 targetZ = evtGetFloat(script, args[2]);
    f32 height = evtGetFloat(script, args[3]);
    s32 duration = evtGetValue(script, args[4]);
    EffEntry * entry = effNameToPtr(lbl_1_rodata_43EB8 + EFFECT_NAME);
    f32 x, y, z;
    if (isFirstCall)
    {
        fn_800954EC(entry, &x, &y, &z);
        script->tempF[3] = x;
        script->tempF[4] = y;
        script->tempF[5] = z;
        script->startTime = script->lifetime;
        // The quadratic coefficient is -4 times the height.
        script->tempF[1] = lbl_1_rodata_43F78[17] * height;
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

s32 fn_1_36C54(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 mode = evtGetValue(script, args[0]);
    EffEntry * entry = effNameToPtr(lbl_1_rodata_43EB8 + EFFECT_NAME);
    fn_800956D8(entry, mode);
    return EVT_RET_CONTINUE;
}

s32 fn_1_36CA4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    (void) script;
    EffEntry * entry = effNameToPtr(lbl_1_rodata_43EB8 + EFFECT_NAME);
    f32 x, y, z;
    fn_800954EC(entry, &x, &y, &z);
    // The effect uses a +50 offset on the Z axis.
    fn_8024D674(x, y, lbl_1_rodata_43F78[18] + z);
    return EVT_RET_CONTINUE;
}

}
