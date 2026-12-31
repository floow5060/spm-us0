#include <common.h>
#include <evt_cmd.h>
#include <msl/math.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/evt_sub.h>
#include <spm/filemgr.h>
#include <spm/fontmgr.h>
#include <spm/gxsub.h>
#include <spm/hitdrv.h>
#include <spm/hud.h>
#include <spm/item_data_ids.h>
#include <spm/itemdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/mario_motion.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/msgdrv.h>
#include <spm/parse.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <wii/cx.h>
#include <wii/gx.h>
#include <wii/os/OSTime.h>
#include <wii/tpl.h>
#include <wii/wpad.h>

extern "C" {

char * fn_80181EF0();
void fn_80181EFC();
void fn_80181FD0();
s32 fn_80181FDC();
s32 fn_800D88D0(EvtEntry * script, bool isFirstCall);
extern WPADInfo lbl_804C98B8[4];
extern u8 lbl_8056D8F0[4]; // request completion flags

void fn_800D47D4(s32 channel, s32 result);
s32 fn_800D4804(EvtEntry * script, bool isFirstCall);
s32 fn_800D686C(EvtEntry * script, bool isFirstCall);
void fn_800D689C(s32 cameraId, void * param);

extern s32 lbl_8056D034; // replaces the second script argument once, -1 if unused

typedef struct
{
/* 0x00 */ s32 unknown_0x0; // first script argument
/* 0x04 */ s32 unknown_0x4; // second script argument or lbl_8056D034
/* 0x08 */ s32 state; // 0 start, 1 move in, 2 wait, 3 move out, 4 finished
/* 0x0C */ s32 position;
/* 0x10 */ OSTime startTime; // start of the current state
/* 0x18 */ u8 unknown_0x18[0x28 - 0x18];
} RoomNameWork;
SIZE_ASSERT(RoomNameWork, 0x28)

void fn_800954EC(EffEntry * entry, f32 * x, f32 * y, f32 * z);
void fn_8009550C(EffEntry * entry, s32 * type);
void fn_8009556C(EffEntry * entry, s32 cameraId);
EffEntry * fn_800ADB9C(s32 type, f32 x, f32 y, f32 z, f32 scale);
s32 fn_800D43D0(EvtEntry * script, bool isFirstCall);
s32 fn_800D4CE0(EvtEntry * script, bool isFirstCall);
s32 fn_800D6370(EvtEntry * script, bool isFirstCall);
s32 fn_800D63D4(EvtEntry * script, bool isFirstCall);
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

s32 fn_800D43D0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 msec = evtGetValue(script, args[0]);
    evtSetValue(script, args[1], sysMsec2Frame(msec));
    return EVT_RET_CONTINUE;
}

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

void fn_800D47D4(s32 channel, s32 result)
{
    if (result != 0)
        lbl_804C98B8[channel].lowBat = 0;
    lbl_8056D8F0[channel] = 1;
}

// The script supplies a controller channel from 0 to 3.
s32 fn_800D4804(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 channel = evtGetValue(script, args[0]);
    if (isFirstCall)
    {
        script->tempS[0] = 0;
        lbl_8056D8F0[channel] = 0;
        WPADGetInfoAsync(channel, &lbl_804C98B8[channel], fn_800D47D4);
    }
    if (!lbl_8056D8F0[channel])
        return EVT_RET_BLOCK_WEAK;
    evtSetValue(script, args[1], lbl_804C98B8[channel].lowBat != 0);
    return EVT_RET_CONTINUE;
}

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

s32 evt_sub_set_entername(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(script, script->pCurData[0]);
    strcpy(gp->doorName, name);
    return EVT_RET_CONTINUE;
}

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

s32 fn_800D4CE0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    static char buffer[32];
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 number = evtGetValue(script, args[1]);
    sprintf(buffer, "%s_%d", name, number);
    evtSetValue(script, args[2], (s32) buffer);
    return EVT_RET_CONTINUE;
}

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

s32 fn_800D5070(EvtEntry * script, bool isFirstCall);

// Shared by the user functions of the chapter intro
typedef struct
{
/* 0x00 */ s32 state;
/* 0x04 */ u32 flags;
/* 0x08 */ OSTime startTime;
/* 0x10 */ s32 alpha;
/* 0x14 */ s32 chapter;
/* 0x18 */ s32 section;
/* 0x1C */ EffEntry * effect;
/* 0x20 */ s32 poseId;
/* 0x24 */ u8 unknown_0x24[4];
/* 0x28 */ s32 textAlpha;
/* 0x2C */ TPLHeader * tpl;
/* 0x30 */ s32 borderAlpha;
/* 0x34 */ u8 unknown_0x34[4];
} ChapterIntroWork;
SIZE_ASSERT(ChapterIntroWork, 0x38)

extern ChapterIntroWork * lbl_8056D030;
extern const char * lbl_803CC6E8[32]; // first map of each section, four per chapter
extern const u8 lbl_80329400[0x1968]; // compressed TPL

s32 fn_800D5070(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    if (isFirstCall)
    {
        lbl_8056D030->state = 0;
        lbl_8056D030->flags = 0;
        lbl_8056D030->alpha = 0;
        lbl_8056D030->textAlpha = 0;
        lbl_8056D030->poseId = -1;

        s32 i;
        for (i = 0; i < 32; i++)
        {
            if (strcmp(gp->mapName, lbl_803CC6E8[i]) == 0)
                break;
        }
        if (i < 32)
        {
            lbl_8056D030->chapter = i / 4 + 1;
            lbl_8056D030->section = i % 4 + 1;
        }
        else
        {
            lbl_8056D030->chapter = 6;
            lbl_8056D030->section = 1;
        }

        lbl_8056D030->tpl = (TPLHeader *) __memAlloc(HEAP_MAP, CXGetUncompressedSize(lbl_80329400));
        CXUncompressLZ(lbl_80329400, lbl_8056D030->tpl);
        TPLBind(lbl_8056D030->tpl);
        lbl_8056D030->borderAlpha = 0;
    }

    char name[64];
    sprintf(name, "etc_opening%d", lbl_8056D030->chapter);
    if (!animGroupBaseAsync(name, 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    lbl_8056D030->poseId = animPoseEntry(name, 0);
    animPoseSetAnim(lbl_8056D030->poseId, "S_1", true);
    animPoseMain(lbl_8056D030->poseId);
    return EVT_RET_CONTINUE;
}

EffEntry * fn_800B9BF0(s32 chapter, s32 section);
bool fn_800B9C8C(EffEntry * entry);
void fn_800B9CB4(EffEntry * entry, s32 mode);
void fn_800D522C(s32 cameraId, void * param);
void fn_800D54D0(s32 cameraId, void * param);
s32 fn_800D57B0(EvtEntry * script, bool isFirstCall);
s32 fn_800D5BD4(EvtEntry * script, bool isFirstCall);
s32 fn_800D5C18(EvtEntry * script, bool isFirstCall);
s32 fn_800D5C4C(EvtEntry * script, bool isFirstCall);
s32 fn_800D5C88(EvtEntry * script, bool isFirstCall);

void fn_800D522C(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    if (!lbl_8056D030->alpha)
        return;
    if (lbl_8056D030->flags & 1)
        return;
    if (lbl_8056D030->poseId == -1)
        return;

    char name[64];
    Mtx34 mtx, scale;
    f32 heights[8] = {128, 128, 128, 128, 144, 128, 128, 176};
    f32 height = heights[lbl_8056D030->chapter - 1u];
    f32 y = -240.0f + height / 2.0f;
    PSMTXTrans(mtx, 0.0f, 75.0f + y, 0.0f);
    animPoseMain(lbl_8056D030->poseId);
    animPoseSetMaterialFlagOn(lbl_8056D030->poseId, 0x2000);
    animPoseSetMaterialEvtColor(lbl_8056D030->poseId,
        (GXColor) {255, 255, 255, (u8) (lbl_8056D030->alpha / 2)});
    animPoseDrawMtx(lbl_8056D030->poseId, mtx, 1, 0.0f, 1.0f);
    animPoseDrawMtx(lbl_8056D030->poseId, mtx, 2, 0.0f, 1.0f);
    animPoseDrawMtx(lbl_8056D030->poseId, mtx, 3, 0.0f, 1.0f);

    sprintf(name, "sub_title_stg%d_%d", lbl_8056D030->chapter, lbl_8056D030->section);
    const char * title = msgSearch(name);
    f32 width = FontGetMessageWidth(title);
    f32 maxWidth = 400.0f;
    if (width > maxWidth)
    {
        PSMTXTrans(mtx, -maxWidth / 2.0f, -130.0f, 0.0f);
        PSMTXScale(scale, maxWidth / width, 1.0f, 1.0f);
        PSMTXConcat(mtx, scale, mtx);
    }
    else
    {
        PSMTXTrans(mtx, -width / 2.0f, -130.0f, 0.0f);
    }
    FontDrawStart_alpha((u8) lbl_8056D030->textAlpha);
    FontDrawColor((GXColor) {255, 255, 255, 255});
    FontDrawEdge();
    FontDrawStringMtx(mtx, title);
}

void fn_800D54D0(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    if (!(camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9))
        return;
    if (!lbl_8056D030->borderAlpha)
        return;
    if (lbl_8056D030->flags & 1)
        return;
    if (strcmp(gp->mapName, "ls1_01") == 0)
        return;

    CamEntry * cam = camGetPtr(CAM_ID_2D);
    f32 projection[GX_PROJECTION_SZ];
    GXGetProjectionv(projection);
    GXSetProjection(cam->projMtx, cam->projectionType);
    f32 height = gp->framebufferHeight;
    f32 width = cam->aspect * height;
    f32 side = width - gp->framebufferWidth;
    side *= 0.5f;
    height *= 1.2f;
    GXColor color = {255, 255, 255, 0};
    color.a = (u8) lbl_8056D030->borderAlpha;
    gxsubInit();
    gxsubDrawQuad(-width / 2.0f, height / 2.0f, side / 2.0f, height, color);
    gxsubDrawQuad(width / 2.0f, height / 2.0f, -side / 2.0f, height, color);

    width -= side;
    gxsubInit_Tpl(lbl_8056D030->tpl);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    f32 texWidth = gxsubGetTexWidth(0);
    f32 texHeight = gxsubGetTexHeight(0);
    gxsubEnableTexAlpha();
    gxsubDrawTexture(0, -width / 2.0f, height / 2.0f, width - texWidth, height - texHeight, color);
    gxsubEnableTexAlpha();
    gxsubDrawTexture(0, width / 2.0f, height / 2.0f, -texWidth, height - texHeight, color);
    gxsubEnableTexAlpha();
    gxsubDrawTexture(0, -width / 2.0f, -height / 2.0f, width - texWidth, -texHeight, color);
    gxsubEnableTexAlpha();
    gxsubDrawTexture(0, width / 2.0f, -height / 2.0f, -texWidth, -texHeight, color);
    GXSetProjectionv(projection);

    if (lbl_8056D030->borderAlpha != 255)
    {
        lbl_8056D030->borderAlpha -= 3;
        if (lbl_8056D030->borderAlpha < 0)
            lbl_8056D030->borderAlpha = 0;
    }
}

// Runs and draws the chapter intro until a script sets state 100.
s32 fn_800D57B0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 skipFade = evtGetValue(script, args[0]);
    u32 elapsed;
    switch (lbl_8056D030->state)
    {
        case 0:
            break;
        case 1:
            lbl_8056D030->effect = fn_800B9BF0(lbl_8056D030->chapter, lbl_8056D030->section);
            spsndSFXOn("SFX_EVT_AREA_START_MOJI1");
            lbl_8056D030->state++;
            break;
        case 2:
            if (fn_800B9C8C(lbl_8056D030->effect))
            {
                lbl_8056D030->startTime = script->lifetime;
                lbl_8056D030->state++;
            }
            break;
        case 3:
            elapsed = OSTicksToMilliseconds((u32) script->lifetime - (u32) lbl_8056D030->startTime);
            if (elapsed >= 3000)
            {
                lbl_8056D030->startTime = script->lifetime;
                lbl_8056D030->state++;
            }
            break;
        case 4:
            if (skipFade == 0)
            {
                elapsed = OSTicksToMilliseconds((u32) script->lifetime - (u32) lbl_8056D030->startTime);
                if (elapsed > 1500)
                    elapsed = 1500;
                // The text starts to appear half a second after the picture.
                if (elapsed < 1000)
                    lbl_8056D030->alpha =
                        (s32) intplGetValue(11, 0.0f, 255.0f, (s32) elapsed, 1000);
                else
                    lbl_8056D030->alpha = 255;
                if (elapsed > 500)
                    lbl_8056D030->textAlpha =
                        (s32) intplGetValue(11, 0.0f, 255.0f, (s32) elapsed - 500, 1000);
                if (elapsed >= 1500)
                {
                    lbl_8056D030->startTime = script->lifetime;
                    lbl_8056D030->state++;
                }
            }
            else
            {
                lbl_8056D030->startTime = script->lifetime;
                lbl_8056D030->state++;
            }
            break;
        case 5:
            elapsed = OSTicksToMilliseconds((u32) script->lifetime - (u32) lbl_8056D030->startTime);
            if (elapsed > 6700 || (wpadGetButtonsPressed(0) & (WPAD_BTN_1 | WPAD_BTN_2)))
            {
                // The first section of each chapter
                if (strcmp(gp->mapName, "he1_01") == 0 || strcmp(gp->mapName, "mi1_01") == 0 ||
                    strcmp(gp->mapName, "ta1_01") == 0 || strcmp(gp->mapName, "sp1_01") == 0 ||
                    strcmp(gp->mapName, "gn1_01") == 0 || strcmp(gp->mapName, "wa1_01") == 0 ||
                    strcmp(gp->mapName, "an1_01") == 0 || strcmp(gp->mapName, "ls1_01") == 0)
                {
                    fn_800B9CB4(lbl_8056D030->effect, 0);
                    lbl_8056D030->effect = NULL;
                }
                lbl_8056D030->state++;
            }
            break;
        case 6:
            // The event script waits for state 6 before requesting cleanup.
            break;
        case 50:
            if (lbl_8056D030->effect != NULL)
                fn_800B9CB4(lbl_8056D030->effect, 1);
            animPoseRelease(lbl_8056D030->poseId);
            lbl_8056D030->poseId = -1;
            lbl_8056D030->alpha = 0;
            lbl_8056D030->state++;
            break;
        case 100:
            __memFree(HEAP_MAP, lbl_8056D030->tpl);
            return EVT_RET_CONTINUE;
    }

    dispEntry(CAM_ID_2D, 4, 0.0f, fn_800D522C, NULL);
    if (camGetPtr(CAM_ID_2D)->flag & CAMFLAG_16_9)
        dispEntry(CAM_ID_12, 14, 0.0f, fn_800D54D0, NULL);
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_800D5BD4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 state = evtGetValue(script, args[0]);
    return state == lbl_8056D030->state ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

s32 fn_800D5C18(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    lbl_8056D030->state = evtGetValue(script, args[0]);
    return EVT_RET_CONTINUE;
}

s32 fn_800D5C4C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    lbl_8056D030->flags |= (u32) evtGetValue(script, args[0]);
    return EVT_RET_CONTINUE;
}

s32 fn_800D5C88(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    lbl_8056D030->borderAlpha = evtGetValue(script, args[0]);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800D5CBC
// Pairs of item IDs and weights, followed by a single -1.
extern s32 lbl_803CEAE4[47];
extern const u8 lbl_80358180[]; // compressed recipes

s32 fn_800D5CF4(EvtEntry * script, bool isFirstCall);

s32 fn_800D5CF4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 pair = evtGetValue(script, args[0]);
    s32 first = evtGetValue(script, args[1]);
    s32 second = evtGetValue(script, args[2]);
    s32 result = ITEM_ID_COOK_FAIL_COOKING1;
    if (first == ITEM_ID_USE_NANIGA_OKORUKANA || second == ITEM_ID_USE_NANIGA_OKORUKANA)
    {
        s32 total = 0;
        s32 i;
        for (i = 0; lbl_803CEAE4[2 * i] != -1; i++)
            total += lbl_803CEAE4[2 * i + 1];

        s32 choice = irand(total - 1);
        i = 0;
        s32 weight = lbl_803CEAE4[1];
        while (weight <= choice)
        {
            i++;
            weight += lbl_803CEAE4[2 * i + 1];
        }
        evtSetValue(script, args[3], lbl_803CEAE4[2 * i]);
        return EVT_RET_CONTINUE;
    }

    CXParsedHeader header = CXGetCompressionHeader(lbl_80358180);
    SmartAllocation * recipes = smartAlloc(header.decompSize, 1);
    CXUncompressLZ(lbl_80358180, recipes->data);
    parseInit((const char *) recipes->data, header.decompSize);
    if (!pair)
    {
        while (parsePush("<cooking_x1>"))
        {
            char name[128];
            parseTagGet1("<item>", PARSE_VALUE_TYPE_STRING, name);
            s32 item = itemTypeNameToId(name);
            SPM_ASSERT_(3197, item >= ITEM_ID_USE_START && item < ITEM_ID_USE_MAX,
                        "そんなアイテムはありません [%s][%d]", name, item)
            parseTagGet1("<cook>", PARSE_VALUE_TYPE_STRING, name);
            s32 cook = itemTypeNameToId(name);
            SPM_ASSERT_(3201, cook >= ITEM_ID_USE_START && cook < ITEM_ID_USE_MAX,
                        "そんなアイテムはありません [%s][%d]", name, cook)
            if (item == first)
            {
                result = cook;
                break;
            }
            parsePopNext();
        }
    }
    else
    {
        while (parsePush("<cooking_x2>"))
        {
            char name[128];
            parseTagGet1("<item>", PARSE_VALUE_TYPE_STRING, name);
            s32 item = itemTypeNameToId(name);
            SPM_ASSERT_(3220, item >= ITEM_ID_USE_START && item < ITEM_ID_USE_MAX,
                        "そんなアイテムはありません [%s][%d]", name, item)
            parseTagGet1("<item2>", PARSE_VALUE_TYPE_STRING, name);
            s32 item2 = itemTypeNameToId(name);
            SPM_ASSERT_(3224, item2 >= ITEM_ID_USE_START && item2 < ITEM_ID_USE_MAX,
                        "そんなアイテムはありません [%s][%d]", name, item2)
            parseTagGet1("<cook>", PARSE_VALUE_TYPE_STRING, name);
            s32 cook = itemTypeNameToId(name);
            SPM_ASSERT_(3228, cook >= ITEM_ID_USE_START && cook < ITEM_ID_USE_MAX,
                        "そんなアイテムはありません [%s][%d]", name, cook)
            if (item == first && item2 == second)
            {
                result = cook;
                break;
            }
            if (item2 == first && item == second)
            {
                result = cook;
                break;
            }
            parsePopNext();
        }
    }
    parsePop();
    smartFree(recipes);
    evtSetValue(script, args[3], result);
    return EVT_RET_CONTINUE;
}

void fn_800954D8(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_800954EC(EffEntry * entry, f32 * x, f32 * y, f32 * z);
s32 fn_800D60A8(EvtEntry * script, bool isFirstCall);

// Moves a pure heart to a position in an arc. With LF(1) set, the name is that of a map object.
s32 fn_800D60A8(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EffEntry * effect = effNameToPtr(name);
    f32 targetX = evtGetFloat(script, args[1]);
    f32 targetY = evtGetFloat(script, args[2]);
    f32 targetZ = evtGetFloat(script, args[3]);
    f32 height = evtGetFloat(script, args[4]);
    s32 duration = evtGetValue(script, args[5]);
    f32 * startX = &script->tempF[3];
    f32 * startY = &script->tempF[4];
    f32 * startZ = &script->tempF[5];
    MobjEntry * mobj = NULL;
    if (evtGetValue(script, LF(1)))
        mobj = mobjNameToPtr(name);

    if (isFirstCall)
    {
        if (mobj == NULL)
            fn_800954EC(effect, startX, startY, startZ);
        else
        {
            *startX = mobj->pos.x;
            *startY = mobj->pos.y;
            *startZ = mobj->pos.z;
        }
        // Quadratic and linear coefficients for the vertical motion.
        script->tempF[1] = -4.0f * height;
        script->tempF[2] = targetY - *startY - script->tempF[1];
        script->startTime = script->lifetime;
    }

    s32 elapsed =
        (s32) OSTicksToMilliseconds((u32) script->lifetime - (u32) script->startTime);
    if (elapsed < duration)
    {
        f32 t = (f32) elapsed / (f32) duration;
        Vec3 pos;
        pos.x = *startX * (1.0f - t) + targetX * t;
        pos.y = *startY + t * (script->tempF[1] * t + script->tempF[2]);
        pos.z = *startZ * (1.0f - t) + targetZ * t;
        if (mobj == NULL)
            fn_800954D8(effect, pos.x, pos.y, pos.z);
        else
            mobj->pos = pos;
        spsndSetSfxPlayerPos((u32) spsndSFX_getIdPlayingName("SFX_EVT_PUREHEART1"), &pos);
        return EVT_RET_BLOCK_WEAK;
    }

    if (mobj == NULL)
        fn_800954D8(effect, targetX, targetY, targetZ);
    else
    {
        mobj->pos.x = targetX;
        mobj->pos.y = targetY;
        mobj->pos.z = targetZ;
    }
    return EVT_RET_CONTINUE;
}
s32 fn_800D6370(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 cameraId = evtGetValue(script, args[1]);
    fn_8009556C(effNameToPtr(name), cameraId);
    return EVT_RET_CONTINUE;
}
s32 fn_800D63D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(script, script->pCurData[0]);
    EffEntry * entry = effNameToPtr(name);
    s32 type;
    f32 x, y, z;
    fn_8009550C(entry, &type);
    fn_800954EC(entry, &x, &y, &z);
    fn_800ADB9C(type % 8, x, y, z, 1.0f);
    return EVT_RET_CONTINUE;
}
EffEntry * fn_800ACE50(s32 type);
BOOL fn_800ACED0(EffEntry * entry);
EffEntry * fn_800AF42C(s32 type);
bool fn_800AF4AC(EffEntry * entry);
s32 fn_800D6458(EvtEntry * script, bool isFirstCall);
s32 fn_800D64C0(EvtEntry * script, bool isFirstCall);
s32 fn_800D6530(EvtEntry * script, bool isFirstCall);

s32 fn_800D6458(EvtEntry * script, bool isFirstCall)
{
    if (isFirstCall)
    {
        script->tempS[0] = (s32) fn_800ACE50(0);
        spsndSFXOn("SFX_EVT_PUREHEART_GET_MOJI1");
    }
    if (!fn_800ACED0((EffEntry *) script->tempS[0]))
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 fn_800D64C0(EvtEntry * script, bool isFirstCall)
{
    if (isFirstCall)
        script->tempS[0] = (s32) fn_800AF42C(0);
    if (!fn_800AF4AC((EffEntry *) script->tempS[0]))
        return EVT_RET_BLOCK_WEAK;
    spsndSFX_flagOn((u32) spsndSFXOn("SFX_EVT_MAP_CLEAR_MOJI1"), 0x204);
    return EVT_RET_CONTINUE;
}

// Requests the files for a later scene, one every ten calls. It does not wait for them.
s32 fn_800D6530(EvtEntry * script, bool isFirstCall)
{
    if (isFirstCall)
        script->tempS[0] = 0;
    switch (script->tempS[0])
    {
        case 0:
            fileAsyncf(FILETYPE_GENERIC, NULL, "%s/ls4_12.bin", getMapdataDvdRoot());
            break;
        case 10:
            animGroupBaseAsync("e_jigen", 0, NULL);
            break;
        case 20:
            animGroupBaseAsync("e_2D_manera2", 0, NULL);
            break;
        case 30:
            animGroupBaseAsync("e_2D_manera3", 0, NULL);
            break;
        case 40:
            animGroupBaseAsync("e_2D_manera4", 0, NULL);
            break;
        case 50:
            animGroupBaseAsync("e_2D_manera5", 0, NULL);
            break;
        case 60:
            animGroupBaseAsync("e_2D_manera6", 0, NULL);
            break;
        case 70:
            animGroupBaseAsync("e_2D_manera7", 0, NULL);
            break;
        case 80:
            animGroupBaseAsync("e_2D_manera8", 0, NULL);
            break;
        case 90:
            animGroupBaseAsync("e_2D_manera9", 0, NULL);
            break;
        case 100:
            animGroupBaseAsync("e_2D_manera10", 0, NULL);
            break;
        case 110:
            animGroupBaseAsync("e_ddtas", 0, NULL);
            break;
        case 120:
            animGroupBaseAsync("p_wii_luigi_e", 0, NULL);
            break;
        case 130:
            animGroupBaseAsync("p_wii_kuppa_e", 0, NULL);
            break;
        case 140:
            animGroupBaseAsync("p_wii_peach_e", 0, NULL);
            break;
        case 150:
            animGroupBaseAsync("n_yogen", 0, NULL);
            break;
        case 160:
            animGroupBaseAsync("n_nasta", 0, NULL);
            break;
        case 170:
            animGroupBaseAsync("e_dmen", 0, NULL);
            break;
        case 180:
            return EVT_RET_CONTINUE;
    }
    script->tempS[0]++;
    return EVT_RET_BLOCK_WEAK;
}
s32 fn_800D686C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    lbl_8056D034 = evtGetValue(script, args[0]);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800D689C

// Moves the room name in, shows it for two seconds and moves it out again.
s32 evt_sub_display_room_name(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 arg0 = evtGetValue(script, args[0]);
    s32 arg1 = evtGetValue(script, args[1]);
    RoomNameWork * work;
    u32 elapsed;
    if (isFirstCall)
    {
        work = (RoomNameWork *) __memAlloc(HEAP_MAP, sizeof(RoomNameWork));
        memset(work, 0, sizeof(RoomNameWork));
        work->state = 0;
        work->unknown_0x0 = arg0;
        work->unknown_0x4 = arg1;
        if (lbl_8056D034 != -1)
            work->unknown_0x4 = lbl_8056D034;
        lbl_8056D034 = -1;
        script->tempS[0] = (s32) work;
        evtSetValue(NULL, GSWF(422), 1);
    }

    work = (RoomNameWork *) script->tempS[0];
    switch (work->state)
    {
        case 0:
            work->startTime = script->lifetime;
            work->state++;
            break;

        case 1:
            elapsed = OSTicksToMilliseconds((u32) script->lifetime - (u32) work->startTime);
            if (elapsed < 1000)
            {
                work->position = (s32) intplGetValue(INTPL_MODE_COS_IN_OUT, -256.0f, 256.0f,
                                                     (s32) elapsed, 1000);
            }
            else
            {
                work->startTime = script->lifetime;
                work->state++;
            }
            dispEntry(CAM_ID_2D, 4, 300.0f, fn_800D689C, work);
            break;

        case 2:
            elapsed = OSTicksToMilliseconds((u32) script->lifetime - (u32) work->startTime);
            if (elapsed > 2000)
            {
                work->startTime = script->lifetime;
                work->state++;
            }
            dispEntry(CAM_ID_2D, 4, 300.0f, fn_800D689C, work);
            break;

        case 3:
            elapsed = OSTicksToMilliseconds((u32) script->lifetime - (u32) work->startTime);
            if (elapsed < 1000)
            {
                work->position = (s32) intplGetValue(INTPL_MODE_COS_IN_OUT, 256.0f, -256.0f,
                                                     (s32) elapsed, 1000);
            }
            else
                work->state++;
            dispEntry(CAM_ID_2D, 4, 300.0f, fn_800D689C, work);
            break;

        case 4:
            __memFree(HEAP_MAP, work);
            evtSetValue(NULL, GSWF(422), 0);
            return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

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
// Write the entered name or a null pointer to the script output.
s32 fn_800D88D0(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    if (isFirstCall)
    {
        fn_80181EFC();
        script->tempS[0] = 0;
    }

    switch (script->tempS[0])
    {
        case 0:
            switch (fn_80181FDC())
            {
                case 0:
                    break;
                case 1:
                    fn_80181FD0();
                    script->tempS[0] = 10;
                    break;
                case -1: // Cancelled
                default:
                    fn_80181FD0();
                    script->tempS[0] = 20;
                    break;
            }
            break;

        case 10:
            evtSetValue(script, args[0], (s32) fn_80181EF0());
            return EVT_RET_CONTINUE;

        case 20:
            evtSetValue(script, args[0], 0);
            return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
