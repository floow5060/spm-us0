/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/evt_frame.h>
#include <spm/framedrv.h>

extern "C" {

s32 fn_800E9260(EvtEntry * script, bool isFirstCall);

s32 evt_frame_offscreen_draw_flag_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    if (on)
        frameNameToPtr(name)->flags |= FRAME_OFFSCREEN_DRAW;
    else
        frameNameToPtr(name)->flags &= ~FRAME_OFFSCREEN_DRAW;
    return EVT_RET_CONTINUE;
}

s32 evt_frame_offscreen_entry(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * poseName = (const char *) evtGetValue(script, args[1]);
    const char * anim = (const char *) evtGetValue(script, args[2]);
    s32 x = evtGetValue(script, args[3]);
    s32 y = evtGetValue(script, args[4]);
    s32 width = evtGetValue(script, args[5]);
    s32 height = evtGetValue(script, args[6]);
    frameOffscreenEntry(name, poseName, anim, x, y, width, height);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_bind_offscreen(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * offscreen = (const char *) evtGetValue(script, args[1]);
    void * callback = (void *) evtGetValue(script, args[2]);
    frameBindOffscreenEntry(name, offscreen);
    frameOffscreenSetCallback(name, callback);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_img_anim(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * anim = (const char *) evtGetValue(script, args[1]);
    frameOffscreenSetImgAnim(name, anim);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_color(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 r = evtGetValue(script, args[1]);
    s32 g = evtGetValue(script, args[2]);
    s32 b = evtGetValue(script, args[3]);
    s32 a = evtGetValue(script, args[4]);
    FrameEntry * entry = frameNameToPtr(name);
    entry->color.r = (u8) r;
    entry->color.g = (u8) g;
    entry->color.b = (u8) b;
    entry->color.a = (u8) a;
    return EVT_RET_CONTINUE;
}

s32 evt_frame_flag_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    u32 mask = (u32) evtGetValue(script, args[2]);
    FrameEntry * entry = frameNameToPtr(name);
    if (on)
        entry->flags = (u16) (entry->flags | mask);
    else
        entry->flags = (u16) (entry->flags & ~mask);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_wire_entry(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * poseName = (const char *) evtGetValue(script, args[1]);
    const char * anim = (const char *) evtGetValue(script, args[2]);
    f32 x = evtGetFloat(script, args[3]);
    f32 y = evtGetFloat(script, args[4]);
    f32 z = evtGetFloat(script, args[5]);
    f32 scale = evtGetFloat(script, args[6]);
    Vec3 pos = (Vec3) {x, y, z};
    frameWireEntry(name, poseName, anim, &pos, scale);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_wire_wait_draw_finished(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    if (!frameWireCheckDrawFinished(name))
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_draw_speed(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 speed = (f32) evtGetValue(script, args[1]);
    frameNameToPtr(name)->drawSpeed = speed;
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_wire_color(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 r = evtGetValue(script, args[1]);
    s32 g = evtGetValue(script, args[2]);
    s32 b = evtGetValue(script, args[3]);
    s32 a = evtGetValue(script, args[4]);
    FrameEntry * entry = frameNameToPtr(name);
    entry->wireColor.r = (u8) r;
    entry->wireColor.g = (u8) g;
    entry->wireColor.b = (u8) b;
    entry->wireColor.a = (u8) a;
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_wire_line_width(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 width = evtGetValue(script, args[1]);
    frameNameToPtr(name)->wireLineWidth = width;
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_wire_draw_rotation(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    frameNameToPtr(name)->wireDrawRotation.x = x;
    frameNameToPtr(name)->wireDrawRotation.y = y;
    frameNameToPtr(name)->wireDrawRotation.z = z;
    return EVT_RET_CONTINUE;
}

s32 evt_frame_evt_entry(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    f32 width = evtGetFloat(script, args[4]);
    f32 height = evtGetFloat(script, args[5]);
    Vec3 pos = (Vec3) {x, y, z};
    frameEvtEntry(name, &pos, width, height);
    return EVT_RET_CONTINUE;
}

s32 evt_frame_set_rotation(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    frameNameToPtr(name)->rotation.x = x;
    frameNameToPtr(name)->rotation.y = y;
    frameNameToPtr(name)->rotation.z = z;
    return EVT_RET_CONTINUE;
}

s32 fn_800E9260(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 r = evtGetValue(script, args[1]);
    s32 g = evtGetValue(script, args[2]);
    s32 b = evtGetValue(script, args[3]);
    s32 a = evtGetValue(script, args[4]);
    FrameEntry * entry = frameNameToPtr(name);
    entry->color.r = (u8) r;
    entry->color.g = (u8) g;
    entry->color.b = (u8) b;
    entry->color.a = (u8) a;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800E92F4

}
