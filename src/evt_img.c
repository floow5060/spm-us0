#include <common.h>
#include <spm/animdrv.h>
#include <spm/evt_img.h>
#include <spm/imgdrv.h>
#include <spm/offscreendrv.h>
#include <spm/spmario.h>
#include <wii/gx/GXFrameBuf.h>

extern "C" {

GXRenderModeObj * fn_801A8898();

s32 evt_img_entry(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    fn_80076B74(name, gp->unknown_0xc4 != 0);
    return EVT_RET_CONTINUE;
}

s32 evt_img_set_position(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    ImgEntry * img = fn_80076F54(name, gp->unknown_0xc4 != 0);
    img->x = x;
    img->y = y;
    return EVT_RET_CONTINUE;
}

s32 evt_img_set_paper(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * paper = (const char *) evtGetValue(script, args[1]);
    s32 releaseType = gp->unknown_0xc4 != 0;
    ImgEntry * img = fn_80076F54(name, releaseType);
    img->paperPoseId = animPaperPoseGetId(paper, releaseType);
    img->paperStartTime = animTimeGetTime(releaseType);
    animPoseSetMaterialFlagOn(img->paperPoseId, 0x60000000);
    return EVT_RET_CONTINUE;
}

s32 evt_img_set_paper_anim(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * paper = (const char *) evtGetValue(script, args[1]);
    s32 releaseType = gp->unknown_0xc4 != 0;
    ImgEntry * img = fn_80076F54(name, releaseType);
    img->paperAnimName = paper;
    img->paperStartTime = animTimeGetTime(releaseType);
    return EVT_RET_CONTINUE;
}

s32 evt_img_alloc_capture(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 index = evtGetValue(script, args[1]);
    const char * offscreen = (const char *) evtGetValue(script, args[2]);
    s32 param = evtGetValue(script, args[3]);
    s32 x = evtGetValue(script, args[4]);
    s32 y = evtGetValue(script, args[5]);
    s32 width = evtGetValue(script, args[6]);
    s32 height = evtGetValue(script, args[7]);
    ImgEntry * img = fn_80076F54(name, gp->unknown_0xc4 != 0);
    ImgCapture * capture = &img->captures[index];
    s32 offscreenId = offscreen != NULL ? offscreenNameToId(offscreen) : -1;
    if (capture->flags & 4)
        return EVT_RET_CONTINUE;

    // Capture origins round down to even pixels and extents round up.
    x -= x & 1;
    y -= y & 1;
    width += width & 1;
    height += height & 1;
    for (s32 i = 0; i < 3; i++)
    {
        if (i != index && (img->captures[i].flags & 4))
        {
            if (img->width != (u16) width || img->height != (u16) height)
                return EVT_RET_CONTINUE;
        }
    }

    if (x == 0 && y == 0 && width == 0 && height == 0 && offscreenId != -1)
    {
        img->width = 0;
        img->height = 0;
        capture->x = 0;
        capture->y = 0;
        if (index == 2)
        {
            capture->unknown_0x14 = 39;
            capture->unknown_0x18 = 1;
        }
        else
        {
            capture->unknown_0x14 = 6;
            capture->unknown_0x18 = 6;
        }
        img->flags |= 4;
    }
    else
    {
        if (x < 0 || y < 0 || width <= 0 || height <= 0 ||
            x + width > fn_801A8898()->fbWidth || y + height > fn_801A8898()->efbHeight)
            return EVT_RET_CONTINUE;
        img->width = (u16) width;
        img->height = (u16) height;
        capture->x = (u16) x;
        capture->y = (u16) y;
        if (index == 2)
        {
            capture->unknown_0x14 = 39;
            capture->unknown_0x18 = 1;
        }
        else
        {
            capture->unknown_0x14 = 6;
            capture->unknown_0x18 = 6;
        }
    }
    capture->offscreenId = offscreenId;
    capture->flags = 0x14;
    capture->unknown_0x40 = param;
    if (param != 0)
        capture->flags |= 0x100;
    return EVT_RET_CONTINUE;
}

s32 evt_img_free_capture(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    ImgEntry * img = fn_80076F54(name, gp->unknown_0xc4 != 0);
    if (value)
        img->flags &= ~2;
    else
        img->flags |= 2;
    return EVT_RET_CONTINUE;
}

s32 evt_img_clear_virtual_space(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    ImgEntry * img = fn_80076F54(name, gp->unknown_0xc4 != 0);
    fn_80077060(img);
    return EVT_RET_CONTINUE;
}

s32 evt_img_release(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    ImgEntry * img = fn_80076F54(name, gp->unknown_0xc4 != 0);
    fn_80077070(img, gp->unknown_0xc4 != 0);
    return EVT_RET_CONTINUE;
}

s32 evt_img_wait_animend(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    ImgEntry * img = fn_80076F54(name, gp->unknown_0xc4 != 0);
    if (isFirstCall)
        return EVT_RET_BLOCK_WEAK;
    if (img->paperLoops < 1.0f)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 func_800ec998(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    u8 r = (u8) evtGetValue(script, args[1]);
    u8 g = (u8) evtGetValue(script, args[2]);
    u8 b = (u8) evtGetValue(script, args[3]);
    u8 a = (u8) evtGetValue(script, args[4]);
    ImgEntry * img = fn_80076F54(name, gp->unknown_0xc4 != 0);
    animPoseSetMaterialFlagOn(img->paperPoseId, 0x2000);
    animPoseSetMaterialEvtColor(img->paperPoseId, (GXColor) {r, g, b, a});
    return EVT_RET_CONTINUE;
}

s32 evt_img_set_z(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 z = evtGetFloat(script, args[1]);
    ImgEntry * img = fn_80076F54(name, gp->unknown_0xc4 != 0);
    img->z = z;
    return EVT_RET_CONTINUE;
}

s32 func_800ecae0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    ImgEntry * img = fn_80076F54(name, gp->unknown_0xc4 != 0);
    img->unknown_0x150 = value;
    return EVT_RET_CONTINUE;
}

s32 func_800ecb5c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    ImgEntry * img = fn_80076F54(name, gp->unknown_0xc4 != 0);
    img->unknown_0x154 = value;
    return EVT_RET_CONTINUE;
}

s32 func_800ecbd8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 on = evtGetValue(script, args[1]);
    u32 mask = (u32) evtGetValue(script, args[2]);
    ImgEntry * img = fn_80076F54(name, gp->unknown_0xc4 != 0);
    if (on)
        img->flags |= mask;
    else
        img->flags &= ~mask;
    return EVT_RET_CONTINUE;
}

}
