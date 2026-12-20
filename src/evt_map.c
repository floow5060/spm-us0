/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/evt_map.h>
#include <spm/mapdrv.h>
#include <spm/system.h>
#include <wii/mtx.h>

extern "C" {

s32 evt_mapobj_trans(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    mapObjTranslate(name, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 evt_mapobj_rotate(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    mapObjRotate(name, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 evt_mapobj_scale(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    mapObjScale(name, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 evt_map_set_fog(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 groupId = evtGetValue(script, args[0]);
    s32 type = evtGetValue(script, args[1]);
    f32 startZ = evtGetFloat(script, args[2]);
    f32 endZ = evtGetFloat(script, args[3]);
    s32 r = evtGetValue(script, args[4]);
    s32 g = evtGetValue(script, args[5]);
    s32 b = evtGetValue(script, args[6]);
    mapSetFog(groupId, type, (GXColor) { (u8) r, (u8) g, (u8) b, 255 }, startZ, endZ);
    return EVT_RET_CONTINUE;
}

s32 evt_map_fog_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    if (evtGetValue(script, script->pCurData[0]))
        mapFogOn();
    else
        mapFogOff();
    return EVT_RET_CONTINUE;
}

s32 evt_map_set_blend(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 index = evtGetValue(script, args[0]);
    s32 r = evtGetValue(script, args[1]);
    s32 g = evtGetValue(script, args[2]);
    s32 b = evtGetValue(script, args[3]);
    s32 a = evtGetValue(script, args[4]);
    if (index == 0)
        mapSetBlend((GXColor) { (u8) r, (u8) g, (u8) b, (u8) a });
    else
        mapSetBlend2((GXColor) { (u8) r, (u8) g, (u8) b, (u8) a });
    return EVT_RET_CONTINUE;
}

s32 evt_map_blend_off(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    if (evtGetValue(script, script->pCurData[0]) == 0)
        mapBlendOff();
    else
        mapBlendOff2();
    return EVT_RET_CONTINUE;
}

s32 func_800edab4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 r = evtGetValue(script, args[0]);
    s32 g = evtGetValue(script, args[1]);
    s32 b = evtGetValue(script, args[2]);
    s32 a = evtGetValue(script, args[3]);
    mapSetColor((GXColor) { (u8) r, (u8) g, (u8) b, (u8) a });
    return EVT_RET_CONTINUE;
}

s32 evt_mapobj_color(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 group = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    s32 r = evtGetValue(script, args[2]);
    s32 g = evtGetValue(script, args[3]);
    s32 b = evtGetValue(script, args[4]);
    s32 a = evtGetValue(script, args[5]);
    if (group == 0)
        mapObjSetColor(name, (GXColor) { (u8) r, (u8) g, (u8) b, (u8) a });
    else
        mapGrpSetColor(name, (GXColor) { (u8) r, (u8) g, (u8) b, (u8) a });
    return EVT_RET_CONTINUE;
}

s32 evt_map_playanim(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 mode = evtGetValue(script, args[1]);
    s32 level = evtGetValue(script, args[2]);
    mapPlayAnimationLv(name, mode, level);
    return EVT_RET_CONTINUE;
}

s32 func_800edca8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    mapDeleteAnimation(name);
    return EVT_RET_CONTINUE;
}

s32 evt_map_checkanim(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 finished;
    f32 remaining;
    mapCheckAnimation(name, &finished, &remaining);
    evtSetValue(script, args[1], finished);
    evtSetValue(script, args[2], (s32) remaining);
    return EVT_RET_CONTINUE;
}

s32 func_800edd50(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 all = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    if (all)
        mapPauseAnimationAll();
    else
        mapPauseAnimation(name);
    return EVT_RET_CONTINUE;
}

s32 func_800eddb4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 all = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    if (all)
        mapReStartAnimationAll();
    else
        mapReStartAnimation(name);
    return EVT_RET_CONTINUE;
}

s32 evt_map_set_playrate(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 rate = evtGetFloat(script, args[1]);
    mapSetPlayRate(name, rate);
    return EVT_RET_CONTINUE;
}

s32 func_800ede70(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 progress = evtGetFloat(script, args[1]);
    mapSetPlayProgress(name, progress);
    return EVT_RET_CONTINUE;
}

s32 func_800edec8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    evtSetValue(script, args[1], (s32) mapGetPlayDuration(name));
    return EVT_RET_CONTINUE;
}

s32 evt_mapobj_flag_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 group = evtGetValue(script, args[0]);
    s32 on = evtGetValue(script, args[1]);
    const char * name = (const char *) evtGetValue(script, args[2]);
    u32 mask = (u32) args[3];

    if (group == 0)
    {
        if (!on)
            mapObjFlagOff(false, name, mask);
        else
            mapObjFlagOn(false, name, mask);
    }
    else
    {
        if (!on)
            mapGrpFlagOff(false, name, mask);
        else
            mapGrpFlagOn(false, name, mask);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_mapobj_flag4_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 group = evtGetValue(script, args[0]);
    s32 on = evtGetValue(script, args[1]);
    const char * name = (const char *) evtGetValue(script, args[2]);
    u32 mask = (u32) args[3];

    if (group == 0)
    {
        if (!on)
            mapObjFlag4Off(false, name, mask);
        else
            mapObjFlag4On(false, name, mask);
    }
    else
    {
        if (!on)
            mapGrpFlag4Off(false, name, mask);
        else
            mapGrpFlag4On(false, name, mask);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ee0b4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 group = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    const char * ofsName = (const char *) evtGetValue(script, args[2]);
    if (group == 0)
        mapObjSetOffScreen(name, ofsName);
    else
        mapGrpSetOffScreen(name, ofsName);
    return EVT_RET_CONTINUE;
}

s32 func_800ee13c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 group = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    const char * ofsName = (const char *) evtGetValue(script, args[2]);
    if (group == 0)
        mapObjClearOffScreen(name, ofsName);
    else
        mapGrpClearOffScreen(name, ofsName);
    return EVT_RET_CONTINUE;
}

s32 evt_mapobj_get_position(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    Vec3 pos;
    mapObjGetPos(name, &pos);
    evtSetValue(script, args[1], FLOAT(pos.x));
    evtSetValue(script, args[2], FLOAT(pos.y));
    evtSetValue(script, args[3], FLOAT(pos.z));
    return EVT_RET_CONTINUE;
}

void func_800ee290(MapObj * obj, MapMaterialCallback * callback)
{
    if (obj == NULL)
        return;
    obj->materialCallback = callback;
    if (obj->firstChild != NULL)
        func_800ee290(obj->firstChild, callback);
    if (obj->nextSibling != NULL)
        func_800ee290(obj->nextSibling, callback);
}

s32 func_800ee51c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    MapEntryUnloadCb * callback = (MapEntryUnloadCb *) evtGetValue(script, script->pCurData[0]);
    mapGetWork()->entries[0].unloadCb = callback;
    return EVT_RET_CONTINUE;
}

s32 evt_mapdisp_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    if (evtGetValue(script, script->pCurData[0]))
        mapDispOn();
    else
        mapDispOff();
    return EVT_RET_CONTINUE;
}

void func_800ee59c(MapObj * obj, s32 mode, bool isRoot)
{
    obj->blendMode = (u8) mode;
    if (obj->firstChild != NULL)
        func_800ee59c(obj->firstChild, mode, false);
    if (!isRoot && obj->nextSibling != NULL)
        func_800ee59c(obj->nextSibling, mode, false);
}

s32 evt_mapobj_blendmode(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 group = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    s32 mode = evtGetValue(script, args[2]);
    MapObj * obj = mapGetMapObj(name);
    if (group == 0)
        obj->blendMode = (u8) mode;
    else
        func_800ee59c(obj, mode, true);
    return EVT_RET_CONTINUE;
}

void func_800ee9f4(MapObj * obj, s32 value, bool isRoot)
{
    obj->unknown_0x9 = (u8) value;
    if (obj->firstChild != NULL)
        func_800ee9f4(obj->firstChild, value, false);
    if (!isRoot && obj->nextSibling != NULL)
        func_800ee9f4(obj->nextSibling, value, false);
}

s32 func_800eec8c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 group = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    s32 value = evtGetValue(script, args[2]);
    MapObj * obj = mapGetMapObj(name);
    if (obj == NULL)
    {
        mapErrorEntry(0, name);
        return EVT_RET_CONTINUE;
    }
    if (group == 0)
        obj->unknown_0x9 = (u8) value;
    else
        func_800ee9f4(obj, value, true);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800EECFC
// NOT_DECOMPILED fn_800EF02C
}
