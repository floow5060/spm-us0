#include <common.h>
#include <spm/animdrv.h>
#include <spm/evt_guide.h>
#include <spm/guide.h>
#include <spm/mario.h>
#include <spm/mario_sbr.h>
#include <spm/system.h>
#include <msl/math.h>
#include <wii/mtx.h>

extern "C" {

s32 evt_guide_set_pos(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    GuideWork * guide = guideGetWork();
    Vec3 pos = {x, y, z};
    guide->pos = pos;
    return EVT_RET_CONTINUE;
}

s32 evt_guide_get_pos(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    GuideWork * guide = guideGetWork();
    evtSetFloat(script, args[0], guide->pos.x);
    evtSetFloat(script, args[1], guide->pos.y);
    evtSetFloat(script, args[2], guide->pos.z);
    return EVT_RET_CONTINUE;
}

s32 fn_800E9B7C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    GuideWork * guide = guideGetWork();
    Vec3 pos = {x, y, z};
    guide->scale = pos;
    return EVT_RET_CONTINUE;
}

s32 fn_800E9C38(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    GuideWork * guide = guideGetWork();
    guide->moveAngle = 270.0f;
    guide->angle = 0.0f;
    guide->targetAngle = 0.0f;
    return EVT_RET_CONTINUE;
}

s32 fn_800E9C70(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    GuideWork * guide = guideGetWork();
    guide->moveAngle = 90.0f;
    guide->angle = 180.0f;
    guide->targetAngle = 180.0f;
    return EVT_RET_CONTINUE;
}

s32 fn_800E9CA8(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 angle = evtGetFloat(script, args[0]);
    s32 msec = evtGetValue(script, args[1]);
    GuideWork * guide = guideGetWork();
    f32 frames = 60.0f * msec / 1000.0f;
    if (!fn_80121328())
        return EVT_RET_CONTINUE;

    if (isFirstCall)
    {
        script->tempF[0] = guide->angle;
        script->tempF[1] = 0.0f;
        if (frames <= 0.0f)
        {
            guide->angle = fn_8014F9F4(270.0f - angle);
            guide->targetAngle = guide->angle;
            guide->moveAngle = fn_8014FB94(guide->angle);
            return EVT_RET_CONTINUE;
        }
    }

    s32 result = EVT_RET_BLOCK_WEAK;
    f32 target = fn_8014F9F4(270.0f - angle);
    f32 step = (target - script->tempF[0]) / frames * fn_801213F4();
    guide->angle = fn_8014F9F4(guide->angle + step);
    script->tempF[1] += fn_801213F4();
    if (script->tempF[1] >= frames)
    {
        guide->angle = target;
        result = EVT_RET_CONTINUE;
    }
    else if (step == 0.0f || (step > 0.0f && guide->angle >= target) ||
             (step < 0.0f && guide->angle <= target))
    {
        guide->angle = target;
    }
    guide->targetAngle = guide->angle;
    guide->moveAngle = fn_8014FB94(guide->angle);
    return result;
}

s32 fn_800E9E8C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 angle = evtGetFloat(script, args[0]);
    GuideWork * guide = guideGetWork();
    guide->angle = reviseAngle(angle);
    guide->targetAngle = guide->angle;
    return EVT_RET_CONTINUE;
}

s32 fn_800E9EF0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    GuideWork * guide = guideGetWork();
    evtSetFloat(script, args[0], guide->angle);
    return EVT_RET_CONTINUE;
}

s32 evt_guide_move_pos(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 z = evtGetFloat(script, args[1]);
    s32 msec = evtGetValue(script, args[2]);
    GuideWork * guide = guideGetWork();
    if (!fn_80121328())
        return EVT_RET_CONTINUE;

    if (isFirstCall)
    {
        f32 frames = 60.0f * msec / 1000.0f;
        f32 distance = distABf(guide->pos.x, guide->pos.z, x, z);
        f32 angle = angleABf(guide->pos.x, guide->pos.z, x, z);
        f32 radians = DEG_TO_RAD(angle);

        Vec3 direction = {0};
        direction.x = (f32) sin(radians);
        direction.z = -(f32) cos(radians);
        if (msec <= 0)
            __assert2(__FILE__, 224, "msec > 0", "GUIDE_MOVE_POS() の時間がおかしい");
        guideEnterRunMode5(frames, distance / frames, &direction);
    }
    if (guide->runMode == 5)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_guide_move_pos2(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 z = evtGetFloat(script, args[1]);
    f32 speed = evtGetFloat(script, args[2]);
    GuideWork * guide = guideGetWork();
    if (!fn_80121328())
        return EVT_RET_CONTINUE;

    if (isFirstCall)
    {
        f32 distance = distABf(guide->pos.x, guide->pos.z, x, z);
        f32 angle = angleABf(guide->pos.x, guide->pos.z, x, z);
        f32 radians = DEG_TO_RAD(angle);
        f32 v = speed / 60.0f;

        Vec3 direction = {0};
        direction.x = (f32) sin(radians);
        direction.z = -(f32) cos(radians);
        if (!(v > 0.0f))
            __assert2(__FILE__, 254, "v > 0.0f", "GUIDE_MOVE_POS2() の速度がおかしい");
        guideEnterRunMode5(distance / v, v, &direction);
    }
    if (guide->runMode == 5)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_guide_fly_pos(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    s32 msec = evtGetValue(script, args[3]);
    GuideWork * guide = guideGetWork();
    if (!fn_80121328())
        return EVT_RET_CONTINUE;

    if (isFirstCall)
    {
        f32 frames = 60.0f * msec / 1000.0f;
        Vec3 target = {x, y, z};
        if (msec <= 0)
            __assert2(__FILE__, 284, "msec > 0", "GUIDE_FLY_POS() の時間がおかしい");
        f32 distance = PSVECDistance(&guide->pos, &target);
        if (!distance)
            return EVT_RET_CONTINUE;
        Vec3 direction;
        PSVECSubtract(&target, &guide->pos, &direction);
        PSVECNormalize(&direction, &direction);
        guideEnterRunMode5(frames, distance / frames, &direction);
    }
    if (guide->runMode == 5)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_guide_fly_pos2(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    f32 speed = evtGetFloat(script, args[3]);
    GuideWork * guide = guideGetWork();
    if (!fn_80121328())
        return EVT_RET_CONTINUE;

    if (isFirstCall)
    {
        f32 v = speed / 60.0f;
        Vec3 target = {x, y, z};
        if (!(v > 0.0f))
            __assert2(__FILE__, 323, "v > 0.0f", "GUIDE_FLY_POS2() の速度がおかしい");
        f32 distance = PSVECDistance(&guide->pos, &target);
        if (!distance)
            return EVT_RET_CONTINUE;
        Vec3 direction;
        PSVECSubtract(&target, &guide->pos, &direction);
        PSVECNormalize(&direction, &direction);
        guideEnterRunMode5(distance / v, v, &direction);
    }
    if (guide->runMode == 5)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 fn_800EA5AC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    guideSetAnim(name);
    return EVT_RET_CONTINUE;
}

s32 fn_800EA5DC(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    GuideWork * guide = guideGetWork();
    if (guide->flag3 & 2)
        return EVT_RET_BLOCK_WEAK;
    if (animPoseGetLoopTimes(guide->animPoseId) >= 1.0f)
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

s32 evt_guide_enter_run_mode_1(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    guideEnterRunMode1();
    return EVT_RET_CONTINUE;
}

s32 evt_guide_enter_runmode_2(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    guideEnterRunMode2();
    return EVT_RET_CONTINUE;
}

s32 fn_800EA67C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    Vec3 pos;
    fn_80121148(&pos);
    evtSetFloat(script, args[0], pos.x);
    evtSetFloat(script, args[1], pos.y);
    evtSetFloat(script, args[2], pos.z);
    return EVT_RET_CONTINUE;
}

s32 fn_800EA6EC(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fn_8012116C();
    return EVT_RET_CONTINUE;
}

s32 evt_guide_flag2_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    s32 mask = evtGetValue(script, args[1]);
    GuideWork * guide = guideGetWork();
    if (guide == NULL)
        return EVT_RET_CONTINUE;
    if (on)
        guide->flag2 |= mask;
    else
        guide->flag2 &= ~mask;
    return EVT_RET_CONTINUE;
}

s32 evt_guide_flag0_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    s32 mask = evtGetValue(script, args[1]);
    GuideWork * guide = guideGetWork();
    if (on)
        guide->flag0 |= mask;
    else
        guide->flag0 &= ~mask;
    return EVT_RET_CONTINUE;
}

s32 evt_guide_check_flag0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 mask = evtGetValue(script, args[0]);
    GuideWork * guide = guideGetWork();
    evtSetValue(script, args[1], (guide->flag0 & mask) != 0);
    return EVT_RET_CONTINUE;
}

s32 fn_800EA888(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    GuideWork * guide = guideGetWork();
    if (!fn_80121328())
        return EVT_RET_CONTINUE;
    if (on)
    {
        guide->flag0 |= 0x100;
        if (guide->runMode == 2)
            guideEnterRunMode(1);
    }
    else
    {
        guide->flag0 &= ~0x100;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_guide_get_can_search(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], guideCanSearch() != 0);
    return EVT_RET_CONTINUE;
}

s32 fn_800EA970(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 value = evtGetValue(script, args[0]);
    GuideWork * guide = guideGetWork();
    guide->cameraId = value;
    return EVT_RET_CONTINUE;
}

}
