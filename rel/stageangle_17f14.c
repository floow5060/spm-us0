// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mapdrv.h>
#include <spm/system.h>
#include <msl/math.h>

extern "C" {

extern const char lbl_1_rodata_24498[];
extern const f32 lbl_1_rodata_244C0[];

// Shared stage constants: 0, 0.5, -0.5, 1000, 315, 45, 10 and 1.5.
static inline f32 roundToThousandth(const f32 & value)
{
    f32 bias = value >= lbl_1_rodata_244C0[0] ? lbl_1_rodata_244C0[1] : lbl_1_rodata_244C0[2];
    return (s32) (lbl_1_rodata_244C0[3] * value + bias) / lbl_1_rodata_244C0[3];
}

static inline void roundPosition(Vec3 & out, const Vec3 & in)
{
    out.x = roundToThousandth(in.x);
    out.y = roundToThousandth(in.y);
    out.z = roundToThousandth(in.z);
}

s32 fn_1_17F14(EvtEntry * script, bool isFirstCall);
s32 fn_1_18204(EvtEntry * script, bool isFirstCall);
s32 fn_1_182D4(EvtEntry * script, bool isFirstCall);
s32 fn_1_183CC(EvtEntry * script, bool isFirstCall);

s32 fn_1_17F14(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mario = marioGetPtr();
    Vec3 origin, player;
    mapObjGetPos(lbl_1_rodata_24498 + 27, &origin); // "yossy"
    roundPosition(origin, origin);
    roundPosition(player, mario->position);

    evtSetFloat(script, args[0], angleABf(origin.x, origin.z, player.x, player.z));
    evtSetFloat(script, args[1], distABf(origin.x, origin.z, player.x, player.z));
    return EVT_RET_CONTINUE;
}

s32 fn_1_18204(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 first = evtGetFloat(script, args[0]);
    f32 second = evtGetFloat(script, args[1]);
    s32 result;
    if (first > lbl_1_rodata_244C0[4] && second < lbl_1_rodata_244C0[5])
        result = 0;
    else if (first < lbl_1_rodata_244C0[5] && second > lbl_1_rodata_244C0[4])
        result = 1;
    else
        result = first < second ? 0 : 1;
    evtSetValue(script, args[2], result);
    return EVT_RET_CONTINUE;
}

s32 fn_1_182D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 angle = evtGetFloat(script, args[0]);
    f32 first = evtGetFloat(script, args[1]);
    f32 second = evtGetFloat(script, args[2]);
    f32 a = compAngle(angle, first);
    f32 b = compAngle(angle, second);
    s32 between = 0;
    if (a * b < lbl_1_rodata_244C0[0] && fabsf(a) < lbl_1_rodata_244C0[5] && fabsf(b) < lbl_1_rodata_244C0[5])
        between = 1;
    evtSetValue(script, args[3], between);
    return EVT_RET_CONTINUE;
}

s32 fn_1_183CC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MarioWork * mario = marioGetPtr();
    s32 result = 0;
    if (mario->hitObjShadow != NULL)
    {
        if (mario->shadowY > lbl_1_rodata_244C0[6])
            result = 1;
    }
    else
    {
        result = 1;
    }
    evtSetValue(script, args[0], result);
    return EVT_RET_CONTINUE;
}

}
