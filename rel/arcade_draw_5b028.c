// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/effdrv.h>
#include <wii/mtx.h>

extern "C" {

EffEntry * fn_800B4468(s32 type, s32 duration, f32 x, f32 y, f32 z);

s32 fn_1_5B028(EvtEntry * script, bool isFirstCall);

s32 fn_1_5B028(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 count = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    Vec3 origin = {x, y, z};
    Vec3 point;
    Vec3 offset;

    if (count > 7)
    {
        offset = (Vec3) {0.0f, 60.0f, 10.0f};
        PSVECAdd(&origin, &offset, &point);
        fn_800B4468(2, 120, point.x, point.y, point.z);
    }
    if (count > 5)
    {
        offset = (Vec3) {-100.0f, 0.0f, 10.0f};
        PSVECAdd(&origin, &offset, &point);
        fn_800B4468(2, 120, point.x, point.y, point.z);
    }
    if (count > 4)
    {
        offset = (Vec3) {100.0f, 0.0f, 10.0f};
        PSVECAdd(&origin, &offset, &point);
        fn_800B4468(2, 120, point.x, point.y, point.z);
    }
    if (count > 3)
    {
        offset = (Vec3) {0.0f, 0.0f, 10.0f};
        PSVECAdd(&origin, &offset, &point);
        fn_800B4468(2, 120, point.x, point.y, point.z);
    }
    if (count > 2)
    {
        offset = (Vec3) {100.0f, 60.0f, 10.0f};
        PSVECAdd(&origin, &offset, &point);
        fn_800B4468(2, 120, point.x, point.y, point.z);
    }
    if (count > 1)
    {
        offset = (Vec3) {-100.0f, 60.0f, 10.0f};
        PSVECAdd(&origin, &offset, &point);
        fn_800B4468(2, 120, point.x, point.y, point.z);
    }
    if (count > 0)
    {
        offset = (Vec3) {0.0f, 160.0f, 10.0f};
        PSVECAdd(&origin, &offset, &point);
        fn_800B4468(2, 120, point.x, point.y, point.z);
    }
    return EVT_RET_CONTINUE;
}

}
