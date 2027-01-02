// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>
#include <spm/system.h>

extern "C" {

// Radius 60, center y = 135, interpolation step 0.01 and angular step 1.
extern const f32 lbl_1_rodata_445E0[];
void fn_800954EC(EffEntry * entry, f32 * x, f32 * y, f32 * z);
void fn_800954D8(EffEntry * entry, f32 x, f32 y, f32 z);

s32 fn_1_38A9C(EvtEntry * script, bool isFirstCall);
s32 fn_1_38BD8(EvtEntry * script, bool isFirstCall);

s32 fn_1_38A9C(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 startAngle = evtGetFloat(script, args[1]);
    f32 & angle = script->tempF[0];
    f32 & progress = script->tempF[1];
    f32 & startX = script->tempF[2];
    f32 & startY = script->tempF[3];
    f32 & startZ = script->tempF[4];
    EffEntry * entry = effNameToPtr(name);
    if (isFirstCall)
    {
        angle = startAngle;
        progress = lbl_1_rodata_445E0[0];
        fn_800954EC(entry, &startX, &startY, &startZ);
    }

    f32 sine, cosine;
    sincosf(angle, &sine, &cosine);
    f32 targetX = lbl_1_rodata_445E0[1] * sine;
    f32 targetY = lbl_1_rodata_445E0[1] * cosine + lbl_1_rodata_445E0[2];
    f32 x, y, z;
    if (progress < lbl_1_rodata_445E0[3])
    {
        x = progress * (targetX - startX) + startX;
        y = progress * (targetY - startY) + startY;
        z = startZ;
        progress += lbl_1_rodata_445E0[4];
    }
    else
    {
        x = targetX;
        y = targetY;
        z = startZ;
    }
    fn_800954D8(entry, x, y, z);
    angle = reviseAngle(angle - lbl_1_rodata_445E0[3]);
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_1_38BD8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 t = evtGetFloat(script, args[2]);
    if (t >= lbl_1_rodata_445E0[3])
    {
        x = lbl_1_rodata_445E0[0];
        y = lbl_1_rodata_445E0[2];
    }
    else
    {
        x += -x * t;
        y += t * (lbl_1_rodata_445E0[2] - y);
    }
    evtSetFloat(script, args[3], x);
    evtSetFloat(script, args[4], y);
    return EVT_RET_CONTINUE;
}

}
