#include <common.h>
#include <evt_cmd.h>
#include <msl/math.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/evt_sub.h>
#include <spm/filemgr.h>
#include <spm/hitdrv.h>
#include <spm/hud.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/mario_motion.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <wii/gx.h>
#include <wii/os/OSTime.h>

extern "C" {

s32 fn_800B6950();
void fn_80192B5C(s32 value);
void fn_80192B70(s32 value);
BOOL fn_80165F0C();
void fn_8017C148(const char * mapName);
s32 fn_800D39B4(EvtEntry * script, bool isFirstCall);
s32 fn_800D453C(EvtEntry * script, bool isFirstCall);
s32 fn_800D4688(EvtEntry * script, bool isFirstCall);
s32 fn_800D472C(EvtEntry * script, bool isFirstCall);
s32 fn_800D4780(EvtEntry * script, bool isFirstCall);
s32 fn_800D48CC(EvtEntry * script, bool isFirstCall);
s32 fn_800D4A0C(EvtEntry * script, bool isFirstCall);
s32 fn_800D4BFC(EvtEntry * script, bool isFirstCall);
BOOL fn_800D4D74(HitCheckQuery * query, HitObj * hit);
s32 fn_800D4D88(EvtEntry * script, bool isFirstCall);
s32 fn_800D4FD8(EvtEntry * script, bool isFirstCall);
s32 fn_800D500C(EvtEntry * script, bool isFirstCall);
s32 fn_800D7994(EvtEntry * script, bool isFirstCall);
s32 fn_800D7A80(EvtEntry * script, bool isFirstCall);

typedef struct
{
/* 0x00 */ s32 count;
/* 0x04 */ f32 * knots; // count entries
/* 0x08 */ Vec3 * points; // owned by the script
/* 0x0C */ Vec3 * coeff; // count entries
/* 0x10 */ s32 frame;
/* 0x14 */ s32 durationFrames;
/* 0x18 */ s32 mode; // interpolation mode
/* 0x1C */ s32 durationMsec;
/* 0x20 */ OSTime startTime;
/* 0x28 */ s32 useTime; // 0 counts frames, otherwise milliseconds
} SplineWork;
SIZE_ASSERT(SplineWork, 0x30)

static inline s32 getElapsedMsec(EvtEntry * script)
{
    // The timer subtracts the low words before widening the signed difference.
    s32 ticks = (s32) ((u32) script->lifetime - (u32) script->startTime);
    return (s32) OSTicksToMilliseconds((u64) ticks);
}

static inline void freeSpline(SplineWork * work)
{
    __memFree(HEAP_MAP, work->knots);
    __memFree(HEAP_MAP, work->coeff);
    __memFree(HEAP_MAP, work);
}

s32 fn_800D39B4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], fn_800B6950());
    return EVT_RET_CONTINUE;
}

s32 evt_sub_intpl_msec_init(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 mode = evtGetValue(script, args[0]);
    s32 start = evtGetValue(script, args[1]);
    s32 end = evtGetValue(script, args[2]);
    s32 duration = evtGetValue(script, args[3]);
    script->lw[11] = mode;
    script->lw[12] = start;
    script->lw[13] = end;
    script->lw[15] = duration;
    script->startTime = script->lifetime;
    return EVT_RET_CONTINUE;
}

s32 evt_sub_intpl_msec_get_value(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 elapsed = getElapsedMsec(script);
    s32 duration = script->lw[15];
    if (elapsed < duration)
    {
        script->lw[0] = (s32) intplGetValue(script->lw[11], (f32) script->lw[12],
                                            (f32) script->lw[13], elapsed, duration);
        script->lw[1] = 1;
    }
    else
    {
        script->lw[0] = script->lw[13];
        script->lw[1] = 0;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_sub_intpl_msec_get_value_para(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 elapsed = getElapsedMsec(script);
    s32 duration = script->lw[15];
    if (elapsed < duration)
    {
        f32 value = intplGetValue(script->lw[11], (f32) script->lw[12], (f32) script->lw[13],
                                  elapsed, duration);
        evtSetFloat(script, args[0], value);
        evtSetValue(script, args[1], 1);
    }
    else
    {
        evtSetFloat(script, args[0], (f32) script->lw[13]);
        evtSetValue(script, args[1], 0);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_sub_spline_init(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 useTime = evtGetValue(script, args[0]);
    s32 mode = evtGetValue(script, args[1]);
    Vec3 * points = (Vec3 *) evtGetValue(script, args[2]);
    s32 count = evtGetValue(script, args[3]);
    s32 frames = evtGetValue(script, args[4]);
    s32 msec = evtGetValue(script, args[5]);
    SplineWork * work = (SplineWork *) __memAlloc(HEAP_MAP, sizeof(SplineWork));
    script->lw[15] = (s32) work;
    work->count = count;
    work->knots = (f32 *) __memAlloc(HEAP_MAP, count * sizeof(f32));
    work->points = points;
    work->coeff = (Vec3 *) __memAlloc(HEAP_MAP, count * sizeof(Vec3));
    spline_maketable(count, work->points, work->knots, work->coeff);
    work->useTime = useTime;
    work->mode = mode;
    work->frame = 0;
    work->durationFrames = frames;
    work->durationMsec = msec;
    work->startTime = script->lifetime;
    return EVT_RET_CONTINUE;
}

s32 evt_sub_spline_get_value(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    SplineWork * work = (SplineWork *) script->lw[15];
    // The timing mode stays fixed from spline initialization through the last sample.
    f32 elapsed;
    f32 t;
    if (work->useTime == 0)
        t = intplGetValue(work->mode, 0.0f, 1.0f, work->frame, work->durationFrames);
    else
    {
        elapsed = (f32) OSTicksToMilliseconds((u64) (script->lifetime - work->startTime));
        t = intplGetValue(work->mode, 0.0f, 1.0f, (s32) elapsed, work->durationMsec);
    }

    Vec3 value;
    spline_getvalue(&value, work->count, work->points, work->knots, work->coeff, t);
    evtSetValue(script, args[0], FLOAT(value.x));
    evtSetValue(script, args[1], FLOAT(value.y));
    evtSetValue(script, args[2], FLOAT(value.z));
    work->frame++;
    if (work->useTime == 0)
    {
        if (work->frame <= work->durationFrames)
        {
            evtSetValue(script, args[3], 1);
            return EVT_RET_CONTINUE;
        }
    }
    else if (elapsed <= (f32) work->durationMsec)
    {
        evtSetValue(script, args[3], 1);
        return EVT_RET_CONTINUE;
    }
    freeSpline(work);
    evtSetValue(script, args[3], 0);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_spline_get_value_manual(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    SplineWork * work = (SplineWork *) script->lw[15];
    f32 time = (f32) evtGetValue(script, args[0]);
    f32 t = time / (work->useTime ? (f32) work->durationMsec : (f32) work->durationFrames);
    Vec3 value;
    spline_getvalue(&value, work->count, work->points, work->knots, work->coeff, t);
    evtSetValue(script, args[1], FLOAT(value.x));
    evtSetValue(script, args[2], FLOAT(value.y));
    evtSetValue(script, args[3], FLOAT(value.z));
    return EVT_RET_CONTINUE;
}

s32 evt_sub_spline_free(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    freeSpline((SplineWork *) script->lw[15]);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_get_sincos(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 angle = evtGetFloat(script, args[0]);
    evtSetValue(script, args[1], FLOAT(sinf(3.141592f * angle / 180.0f)));
    evtSetValue(script, args[2], FLOAT(cosf(3.141592f * angle / 180.0f)));
    return EVT_RET_CONTINUE;
}

s32 evt_sub_rumble_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 mode = evtGetValue(script, args[0]);
    s32 controller = evtGetValue(script, args[1]);
    switch (mode)
    {
        case 0:
            wpadRumbleOn(controller);
            break;
        case 1:
            wpadRumbleOff(controller);
            break;
        case 2:
            wpadRumbleOff(controller);
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_sub_random(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 max = evtGetValue(script, args[0]);
    evtSetValue(script, args[1], rand() % (max + 1));
    return EVT_RET_CONTINUE;
}

s32 evt_sub_get_stopwatch(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtEntry * target = evtGetPtrID(evtGetValue(script, args[0]));
    s32 msec = (s32) OSTicksToMilliseconds(target->lifetime);
    if (msec > 600000)
        msec = 600000;
    evtSetValue(script, args[1], msec);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800D43D0

s32 evt_sub_get_dist(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x1 = (f32) evtGetValue(script, args[0]);
    f32 z1 = (f32) evtGetValue(script, args[1]);
    f32 x2 = (f32) evtGetValue(script, args[2]);
    f32 z2 = (f32) evtGetValue(script, args[3]);
    evtSetFloat(script, args[4], distABf(x1, z1, x2, z2));
    return EVT_RET_CONTINUE;
}

s32 fn_800D453C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x1 = (f32) evtGetValue(script, args[0]);
    f32 z1 = (f32) evtGetValue(script, args[1]);
    f32 x2 = (f32) evtGetValue(script, args[2]);
    f32 z2 = (f32) evtGetValue(script, args[3]);
    evtSetFloat(script, args[4], angleABf(x1, z1, x2, z2));
    return EVT_RET_CONTINUE;
}

s32 evt_sub_get_system_flag(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], (s32) gp->flags);
    return EVT_RET_CONTINUE;
}

s32 fn_800D4688(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtGetValue(script, args[0]);
    evtSetValue(script, args[1], 0);
    return EVT_RET_CONTINUE;
}

s32 evt_key_get_button(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 controller = evtGetValue(script, args[0]);
    evtSetValue(script, args[1], (s32) wpadGetButtonsHeld(controller));
    return EVT_RET_CONTINUE;
}

s32 fn_800D472C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 controller = evtGetValue(script, args[0]);
    evtSetValue(script, args[1], (s32) wpadGetButtonsHeldRepeat(controller));
    return EVT_RET_CONTINUE;
}

s32 fn_800D4780(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 controller = evtGetValue(script, args[0]);
    evtSetValue(script, args[1], (s32) wpadGetButtonsPressed(controller));
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800D47D4
// NOT_DECOMPILED fn_800D4804

s32 fn_800D48CC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetFloat(script, args[0], gp->gameSpeed);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_set_game_speed(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    gp->gameSpeed = evtGetFloat(script, args[0]);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_get_mapname(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name;
    if (evtGetValue(script, args[0]) == 0)
        name = gp->mapName;
    else
        name = gp->prevMapName;
    evtSetValue(script, args[1], (s32) name);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_get_entername(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], (s32) gp->doorName);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED evt_sub_set_entername

s32 fn_800D4A0C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 centred = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    f32 screenX, screenY, screenZ;
    GXProject(x, y, z, cam->viewMtx, cam->projection, cam->viewport, &screenX, &screenY,
              &screenZ);
    if (centred)
    {
        screenX -= 304.0f;
        screenY = 240.0f - screenY;
        screenX *= ((f32) gp->framebufferHeight * cam->aspect) / (f32) gp->framebufferWidth;
    }
    evtSetFloat(script, args[4], screenX);
    evtSetFloat(script, args[5], screenY);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_get_language(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], gp->language);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_animgroup_async(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    if (animGroupBaseAsync(name, 0, NULL))
        return EVT_RET_CONTINUE_WEAK;
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_800D4BFC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 fileType = evtGetValue(script, args[0]);
    const char * path = (const char *) evtGetValue(script, args[1]);
    if (fileAsyncf(fileType, NULL, "%s/%s", getSpmarioDVDRoot(), path))
        return EVT_RET_CONTINUE_WEAK;
    return EVT_RET_BLOCK_WEAK;
}

s32 evt_sub_load_mapdata_bin(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    fn_8017C148((const char *) evtGetValue(script, args[0]));
    return EVT_RET_CONTINUE_WEAK;
}

s32 evt_sub_get_fps(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], gp->fps);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800D4CE0

BOOL fn_800D4D74(HitCheckQuery * query, HitObj * hit)
{
    (void) query;
    return !(hit->attr & 0x80000000);
}

s32 fn_800D4D88(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    f32 dx = evtGetFloat(script, args[3]);
    f32 dy = evtGetFloat(script, args[4]);
    f32 dz = evtGetFloat(script, args[5]);
    f32 hitX, hitY, hitZ;
    f32 distance = evtGetFloat(script, args[6]);
    f32 normalX, normalY, normalZ;
    if (hitCheckFilter(x, y, z, dx, dy, dz, fn_800D4D74, &hitX, &hitY, &hitZ, &distance,
                       &normalX, &normalY, &normalZ) != NULL)
    {
        evtSetFloat(script, args[7], hitX);
        evtSetFloat(script, args[8], hitY);
        evtSetFloat(script, args[9], hitZ);
        evtSetFloat(script, args[10], distance);
    }
    else
    {
        evtSetFloat(script, args[7], 0.0f);
        evtSetFloat(script, args[8], 0.0f);
        evtSetFloat(script, args[9], 0.0f);
        evtSetFloat(script, args[10], -1.0f);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_sub_hud_configure(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    switch (evtGetValue(script, args[0]))
    {
        case 0:
            hudUnhideAlt();
            break;
        case 1:
            hudHide();
            break;
        case 2:
            hudUnhide();
            break;
        case 3:
            hudUnblockDisp();
            break;
        case 4:
            hudBlockDisp();
            break;
        case 5:
            func_80199b0c();
            break;
        case 6:
            func_80199b5c();
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800D4FD8(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    return hudCheckStatsDesynced() ? EVT_RET_BLOCK_WEAK : EVT_RET_CONTINUE;
}

s32 fn_800D500C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    if (on)
        fn_80192B70(value);
    else
        fn_80192B5C(value);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800D5070
// NOT_DECOMPILED fn_800D522C
// NOT_DECOMPILED fn_800D54D0
// NOT_DECOMPILED fn_800D57B0
// NOT_DECOMPILED fn_800D5BD4
// NOT_DECOMPILED fn_800D5C18
// NOT_DECOMPILED fn_800D5C4C
// NOT_DECOMPILED fn_800D5C88
// NOT_DECOMPILED fn_800D5CBC
// NOT_DECOMPILED fn_800D5CF4
// NOT_DECOMPILED fn_800D60A8
// NOT_DECOMPILED fn_800D6370
// NOT_DECOMPILED fn_800D63D4
// NOT_DECOMPILED fn_800D6458
// NOT_DECOMPILED fn_800D64C0
// NOT_DECOMPILED fn_800D6530
// NOT_DECOMPILED fn_800D686C
// NOT_DECOMPILED fn_800D689C
// NOT_DECOMPILED evt_sub_display_room_name

s32 fn_800D7994(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 count = evtGetValue(script, args[0]);
    MarioWork * mp = marioGetPtr();
    if (isFirstCall)
    {
        script->tempS[0] = count;
        script->tempS[1] = 0;
    }
    if (mp->motionId == MOT_FLIP || mp->motionId == MOT_CHAR_CHANGE ||
        mp->motionId == MOT_FAIRY_CHANGE || fn_80165F0C())
    {
        script->tempS[1] = 1;
        script->flags |= EVT_FLAG_STOP_TIME;
        return EVT_RET_BLOCK_WEAK;
    }
    if (script->tempS[1] != 0)
    {
        script->tempS[1] = 0;
        script->flags &= ~EVT_FLAG_STOP_TIME;
    }
    if (script->tempS[0] == 0)
        return EVT_RET_CONTINUE;
    script->tempS[0]--;
    if (script->tempS[0] == 0)
        return EVT_RET_CONTINUE_WEAK;
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_800D7A80(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    return fn_80146528() ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

s32 evt_sub_get_save_name(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], (s32) gp->saveName);
    return EVT_RET_CONTINUE;
}

s32 evt_sub_zero_vector(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    Vec3 zero = {0.0f, 0.0f, 0.0f};
    evtSetFloat(script, args[0], zero.x);
    evtSetFloat(script, args[1], zero.y);
    evtSetFloat(script, args[2], zero.z);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED evt_sub_item_select_menu
// NOT_DECOMPILED fn_800D7DC4
// NOT_DECOMPILED fn_800D8088
// NOT_DECOMPILED fn_800D8350
// NOT_DECOMPILED evt_sub_keypad
// NOT_DECOMPILED fn_800D88D0

}
