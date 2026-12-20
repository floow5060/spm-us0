/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/evt_fairy.h>
#include <spm/evtmgr.h>
#include <spm/fairy.h>
#include <spm/framedrv.h>
#include <spm/evt_frame.h>
#include <spm/mario.h>
#include <spm/mario_fairy.h>
#include <spm/mario_sbr.h>
#include <spm/system.h>
#include <wii/os/OSTime.h>
#include <msl/math.h>

extern "C" {

void fn_8011CE98();

s32 evt_fairy_get_num(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], fairyGetNum() + fairyGetNumExtra());
    return EVT_RET_CONTINUE;
}

s32 fn_800E74A0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    s32 mode = evtGetValue(script, args[1]);
    fairyIdEnterRunMode(id, mode);
    return EVT_RET_CONTINUE;
}

s32 fn_800E74FC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    fairyIdEnterRunMode0(id);
    return EVT_RET_CONTINUE;
}

s32 fn_800E752C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    fairyIdEnterRunMode1(id);
    return EVT_RET_CONTINUE;
}

s32 fn_800E755C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fairyAllEnterRunMode0();
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_all_enter_run_mode1(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fairyAllEnterRunMode1();
    return EVT_RET_CONTINUE;
}

s32 fn_800E75A4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    fairyIdEnterRunMode2(id);
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_all_enter_run_mode2(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fairyAllEnterRunMode2();
    return EVT_RET_CONTINUE;
}

s32 fn_800E75F8(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    FairyEntry * fairy = fairyGetEntries();
    s32 count = fairyGetNum();
    if (fairy == NULL)
        return EVT_RET_CONTINUE;
    for (s32 i = 0; i < count; i++, fairy++)
    {
        if (fairy->moveSpeed)
            return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_set_pos(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy != NULL)
    {
        fairy->position.x = x;
        fairy->position.y = y;
        fairy->position.z = z;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_set_pos_all(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    Vec3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    fairySetAllPositions(&pos);
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_get_pos(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    FairyEntry * fairy = fairyIdToPtr(id);
    f32 x, y, z;
    if (fairy != NULL)
    {
        x = fairy->position.x;
        y = fairy->position.y;
        z = fairy->position.z;
    }
    else
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
    evtSetFloat(script, args[1], x);
    evtSetFloat(script, args[2], y);
    evtSetFloat(script, args[3], z);
    return EVT_RET_CONTINUE;
}

s32 func_800e76d4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy != NULL)
    {
        fairy->unknown_0x80.x = x;
        fairy->unknown_0x80.y = y;
        fairy->unknown_0x80.z = z;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e7784(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy != NULL)
    {
        fairy->moveAngle = 270.0f;
        fairy->angle = 0.0f;
        fairy->targetAngle = 0.0f;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800E794C(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    s32 i;
    s32 count = fairyGetNum() + fairyGetNumExtra();
    for (i = 0; i < count; i++)
    {
        FairyEntry * fairy = fairyIdToPtr(i);
        if (fairy != NULL)
        {
            fairy->moveAngle = 270.0f;
            fairy->angle = 0.0f;
            fairy->targetAngle = 0.0f;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800E79E4(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    s32 i;
    s32 count = fairyGetNum() + fairyGetNumExtra();
    for (i = 0; i < count; i++)
    {
        FairyEntry * fairy = fairyIdToPtr(i);
        if (fairy != NULL)
        {
            fairy->moveAngle = 90.0f;
            fairy->angle = 180.0f;
            fairy->targetAngle = 180.0f;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800E7A7C(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    f32 angle = evtGetFloat(script, args[1]);
    s32 msec = evtGetValue(script, args[2]);
    FairyEntry * fairy = fairyIdToPtr(id);
    f32 frames = 60.0f * msec / 1000.0f;
    if (fairy == NULL)
        return EVT_RET_CONTINUE;

    if (isFirstCall)
    {
        script->tempF[0] = fairy->angle;
        script->tempF[1] = 0.0f;
        if (frames <= 0.0f)
        {
            fairy->angle = angle;
            fairy->targetAngle = fairy->angle;
            fairy->moveAngle = fn_8014FB94(fairy->targetAngle);
            return EVT_RET_CONTINUE;
        }
    }

    s32 result = EVT_RET_BLOCK_WEAK;
    f32 target = fn_8014F9F4(270.0f - angle);
    f32 step = (target - script->tempF[0]) / frames * fn_801213F4();
    fairy->angle = reviseAngle(fairy->angle + step);
    script->tempF[1] += fn_801213F4();
    if (script->tempF[1] >= frames)
    {
        fairy->targetAngle = fairy->angle;
        result = EVT_RET_CONTINUE;
    }
    else if (step == 0.0f || (step > 0.0f && fairy->angle >= target) ||
             (step < 0.0f && fairy->angle <= target))
    {
        fairy->angle = target;
    }
    fairy->targetAngle = fairy->angle;
    fairy->moveAngle = fn_8014FB94(fairy->targetAngle);
    return result;
}

s32 func_800e7aec(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    f32 angle = evtGetFloat(script, args[1]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy != NULL)
    {
        fairy->angle = reviseAngle(angle);
        fairy->targetAngle = fairy->angle;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800E7CF4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    FairyEntry * fairy = fairyIdToPtr(id);
    f32 angle = fairy != NULL ? fairy->angle : 0.0f;
    evtSetFloat(script, args[1], angle);
    return EVT_RET_CONTINUE;
}

s32 fn_800E7D58(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    f32 speed = evtGetFloat(script, args[3]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
        return EVT_RET_CONTINUE;

    if (isFirstCall)
    {
        f32 distance = distABf(fairy->position.x, fairy->position.z, x, z);
        f32 angle = angleABf(fairy->position.x, fairy->position.z, x, z);
        f32 radians = DEG_TO_RAD(angle);
        Vec3 direction = {0};
        direction.x = (f32) sin(radians);
        direction.z = -(f32) cos(radians);
        f32 v = speed / 60.0f;
        if (!(v > 0.0f))
            __assert2(__FILE__, 525, "v > 0.0f", "FAIRY_MOVE_POS2() の速度がおかしい");
        fn_8011E954(fairy, distance / v, v, &direction);
    }
    if (fairy->runMode == 4)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_fly_to(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    s32 msec = evtGetValue(script, args[4]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
        return EVT_RET_CONTINUE;

    if (isFirstCall)
    {
        f32 frames = 60.0f * msec / 1000.0f;
        Vec3 target = {x, y, z};
        if (msec <= 0)
            __assert2(__FILE__, 558, "msec > 0", "FAIRY_FLY_POS() の時間がおかしい");
        f32 distance = PSVECDistance(&fairy->position, &target);
        if (!distance)
            return EVT_RET_CONTINUE;
        Vec3 direction;
        PSVECSubtract(&target, &fairy->position, &direction);
        PSVECNormalize(&direction, &direction);
        fn_8011E954(fairy, frames, distance / frames, &direction);
    }
    if (fairy->runMode == 4)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 fn_800E80B8(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    f32 speed = evtGetFloat(script, args[4]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
        return EVT_RET_CONTINUE;

    if (isFirstCall)
    {
        f32 v = speed / 60.0f;
        Vec3 target = {x, y, z};
        if (!(v > 0.0f))
            __assert2(__FILE__, 600, "v > 0.0f", "FAIRY_FLY_POS2() の速度がおかしい");
        f32 distance = PSVECDistance(&fairy->position, &target);
        if (!distance)
            return EVT_RET_CONTINUE;
        Vec3 direction;
        PSVECSubtract(&target, &fairy->position, &direction);
        PSVECNormalize(&direction, &direction);
        fn_8011E954(fairy, distance / v, v, &direction);
    }
    if (fairy->runMode == 4)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 func_800e80ec(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    Unk value = (Unk) evtGetValue(script, args[1]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
        return EVT_RET_CONTINUE;
    fairy->unknown_0x8 = value;
    return EVT_RET_CONTINUE;
}

s32 fn_800E82E0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    s32 id = evtGetValue(script, args[1]);
    u32 mask = (u32) evtGetValue(script, args[2]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
        return EVT_RET_CONTINUE;
    if (on)
        fairy->flag0 |= mask;
    else
        fairy->flag0 &= ~mask;
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_flag_onoff_all(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    u32 mask = (u32) evtGetValue(script, args[1]);
    FairyEntry * fairy = fairyGetEntries();
    s32 count = fairyGetNum() + fairyGetNumExtra();
    if (fairy == NULL)
        return EVT_RET_CONTINUE;
    for (s32 i = 0; i < count; i++, fairy++)
    {
        if (on)
            fairy->flag0 |= mask;
        else
            fairy->flag0 &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e82dc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
        evtSetValue(script, args[1], 0);
    else
        evtSetValue(script, args[1], fairy->runMode);
    return EVT_RET_CONTINUE;
}

s32 func_800e8350(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
    {
        evtSetFloat(script, args[1], 0.0f);
        evtSetFloat(script, args[2], 0.0f);
        evtSetFloat(script, args[3], 0.0f);
    }
    else
    {
        evtSetFloat(script, args[1], fairy->unknown_0x60.x);
        evtSetFloat(script, args[2], fairy->unknown_0x60.y);
        evtSetFloat(script, args[3], fairy->unknown_0x60.z);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800e840c(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    s32 i;
    s32 count = fairyGetNum() + fairyGetNumExtra();
    for (i = 0; i < count; i++)
        fn_8011C8A4(i);
    return EVT_RET_CONTINUE;
}

s32 func_800e8468(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    s32 i;
    s32 count = fairyGetNum() + fairyGetNumExtra();
    for (i = 0; i < count; i++)
    {
        FairyEntry * fairy = fairyIdToPtr(i);
        if (fairy != NULL)
        {
            fairy->position.x = fairy->unknown_0x60.x;
            fairy->position.y = fairy->unknown_0x60.y;
            fairy->position.z = fairy->unknown_0x60.z;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_reset(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fn_80130204(7);
    fn_8011CE98();
    fn_80130204(8);
    return EVT_RET_CONTINUE;
}

s32 fn_800E8694(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    s32 from = evtGetValue(script, args[1]);
    s32 to = evtGetValue(script, args[2]);
    s32 duration = evtGetValue(script, args[3]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (isFirstCall)
    {
        if (fairy == NULL)
            return EVT_RET_CONTINUE;
        if (from < 0)
            script->tempS[0] = fairy->materialEvtColor.a;
        else if (from <= 255)
            script->tempS[0] = from;
        else
            script->tempS[0] = 255;
        if (to < 0)
            script->tempS[1] = 0;
        else if (to <= 255)
            script->tempS[1] = to;
        else
            script->tempS[1] = 255;
        fairy->materialEvtColor.a = (u8) script->tempS[0];
        fairyUpdateAnimPose(fairy);
        script->startTime = script->lifetime;
    }

    s32 result = EVT_RET_BLOCK_WEAK;
    s32 ticks = (s32) script->lifetime - (s32) script->startTime;
    s32 elapsed = (s32) OSTicksToMilliseconds((u64) ticks);
    u8 alpha;
    if (elapsed < duration)
    {
        alpha = (u8) intplGetValue(0, script->tempS[0], script->tempS[1], elapsed, duration);
    }
    else
    {
        alpha = (u8) script->tempS[1];
        result = EVT_RET_CONTINUE;
    }
    fairySetMaterialEvtAlpha(fairy, alpha);
    return result;
}

s32 evt_fairy_set_anim(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    const char * anim = (const char *) evtGetValue(script, args[1]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy != NULL)
        fairySetAnim(fairy, anim);
    return EVT_RET_CONTINUE;
}

s32 evt_fairy_wait_anim_end(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
        return EVT_RET_CONTINUE;
    if (fairy->flag2 & 2)
        return EVT_RET_BLOCK_WEAK;
    if (!fn_8011DFEC(fairy))
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 func_800e87ac(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    FairyAnimChangeHandler * handler = (FairyAnimChangeHandler *) evtGetValue(script, args[1]);
    FairyEntry * fairy = fairyIdToPtr(id);
    if (fairy == NULL)
        return EVT_RET_CONTINUE;
    fairy->animChangeHandler = handler;
    return EVT_RET_CONTINUE;
}

// This command is in the existing US0 evt_fairy split, immediately before evt_frame.
s32 evt_frame_delete(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    frameDeleteEntry((const char *) evtGetValue(script, script->pCurData[0]));
    return EVT_RET_CONTINUE;
}
}
