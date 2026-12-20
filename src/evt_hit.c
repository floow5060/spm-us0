#include <common.h>
#include <spm/evt_hit.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/system.h>
#include <msl/string.h>
#include <wii/mtx.h>

extern "C" {

s32 func_800eab1c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    func_8006f7cc(name, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 func_800eabb8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    func_8006f884(name, x, y, z);
    return EVT_RET_CONTINUE;
}

s32 evt_hitobj_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 group = evtGetValue(script, args[1]);
    s32 on = evtGetValue(script, args[2]);

    if (group == 0)
    {
        if (on)
            hitObjFlagOff(false, name, HITOBJ_FLAG_DISABLE);
        else
            hitObjFlagOn(false, name, HITOBJ_FLAG_DISABLE);
    }
    else
    {
        if (on)
            hitGrpFlagOff(false, name, HITOBJ_FLAG_DISABLE);
        else
            hitGrpFlagOn(false, name, HITOBJ_FLAG_DISABLE);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ead20(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 group = evtGetValue(script, args[1]);
    s32 on = evtGetValue(script, args[2]);

    if (group == 0)
    {
        if (on)
            hitObjFlagOff(true, name, HITOBJ_FLAG_DISABLE);
        else
            hitObjFlagOn(true, name, HITOBJ_FLAG_DISABLE);
    }
    else
    {
        if (on)
            hitGrpFlagOff(true, name, HITOBJ_FLAG_DISABLE);
        else
            hitGrpFlagOn(true, name, HITOBJ_FLAG_DISABLE);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800eadec(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    u32 mask = (u32) evtGetValue(script, args[0]);
    MarioWork * mp = marioGetPtr();
    if (mp->hitObjRide != NULL)
    {
        for (s32 i = 0; i < mp->numHitObjRideArray; i++)
        {
            if (mp->hitObjRideArray[i] != NULL && (hitGetAttr(mp->hitObjRideArray[i]) & mask))
            {
                evtSetValue(script, args[1], 1);
                return EVT_RET_CONTINUE;
            }
        }
    }
    else if (mp->hitObjUnder != NULL && (hitGetAttr(mp->hitObjUnder) & mask))
    {
        evtSetValue(script, args[1], 1);
        return EVT_RET_CONTINUE;
    }
    evtSetValue(script, args[1], 0);
    return EVT_RET_CONTINUE;
}

void func_800eaed0(HitObj * hit, s32 value)
{
    if (hit == NULL)
        return;
    hit->unknown_0xe2 = (u16) value;
    if (hit->child != NULL)
        func_800eaed0(hit->child, value);
    if (hit->nextSibling != NULL)
        func_800eaed0(hit->nextSibling, value);
}

s32 func_800eb15c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 group = evtGetValue(script, args[1]);
    s32 value = evtGetValue(script, args[2]);
    if (group == 0)
    {
        HitObj * hit = hitNameToPtr(name);
        if (hit != NULL)
            hit->unknown_0xe2 = (u16) value;
    }
    else
    {
        HitObj * hit = hitNameToPtr(name);
        if (hit != NULL)
        {
            hit->unknown_0xe2 = (u16) value;
            if (hit->child != NULL)
                func_800eaed0(hit->child, value);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_hit_bind_mapobj(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * hit_name = (const char *) evtGetValue(script, args[0]);
    const char * map_name = (const char *) evtGetValue(script, args[1]);
    SPM_ASSERT_(228, hit_name, "そんな名前のオブジェはない");
    SPM_ASSERT_(229, map_name, "そんな名前のオブジェはない");
    hitBindMapObj(hit_name, map_name);
    return EVT_RET_CONTINUE;
}

s32 evt_hit_bind_update(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * hit_name = (const char *) evtGetValue(script, args[0]);
    SPM_ASSERT_(244, hit_name, "そんな名前のオブジェはない");
    hitBindUpdate(hit_name);
    return EVT_RET_CONTINUE;
}

s32 evt_hitobj_get_pos(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    Vec3 pos;
    hitObjGetPos(name, &pos);
    evtSetFloat(script, args[1], pos.x);
    evtSetFloat(script, args[2], pos.y);
    evtSetFloat(script, args[3], pos.z);
    return EVT_RET_CONTINUE;
}

s32 func_800eb5dc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    Vec3 normal;
    hitObjGetNormal(name, &normal);
    evtSetFloat(script, args[1], normal.x);
    evtSetFloat(script, args[2], normal.y);
    evtSetFloat(script, args[3], normal.z);
    return EVT_RET_CONTINUE;
}

s32 func_800eb654(EvtEntry * script, bool isFirstCall)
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
            hitObjFlagOff(false, name, (u16) mask);
        else
            hitObjFlagOn(false, name, (u16) mask);
    }
    else
    {
        if (!on)
            hitGrpFlagOff(false, name, (u16) mask);
        else
            hitGrpFlagOn(false, name, (u16) mask);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_hitobj_attr_onoff(EvtEntry * script, bool isFirstCall)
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
            hitObjAttrOff(false, name, mask);
        else
            hitObjAttrOn(false, name, mask);
    }
    else
    {
        if (!on)
            hitGrpAttrOff(false, name, mask);
        else
            hitGrpAttrOn(false, name, mask);
    }
    return EVT_RET_CONTINUE;
}

s32 func_800eb7f4(EvtEntry * script, bool isFirstCall)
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
            hitObjAttrOff(true, name, mask);
        else
            hitObjAttrOn(true, name, mask);
    }
    else
    {
        if (!on)
            hitGrpAttrOff(true, name, mask);
        else
            hitGrpAttrOn(true, name, mask);
    }
    return EVT_RET_CONTINUE;
}

BOOL func_800eb8bc(const char * name, HitObj * hit)
{
    if (strcmp(hit->joint->name, name) == 0)
        return true;
    // The original returns the child result directly even when it is false.
    if (hit->child != NULL)
        return func_800eb8bc(name, hit->child);
    if (hit->nextSibling != NULL)
        return func_800eb8bc(name, hit->nextSibling);
    return false;
}

s32 func_800ebd74(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * rootName = (const char *) evtGetValue(script, args[1]);
    HitObj * root = hitNameToPtr(rootName);
    if (name == NULL)
    {
        evtSetValue(script, args[2], 0);
        return EVT_RET_CONTINUE;
    }
    if (strcmp(root->joint->name, name) == 0)
    {
        evtSetValue(script, args[2], 1);
        return EVT_RET_CONTINUE;
    }
    if (root->child == NULL)
    {
        evtSetValue(script, args[2], 0);
        return EVT_RET_CONTINUE;
    }
    evtSetValue(script, args[2], func_800eb8bc(name, root->child));
    return EVT_RET_CONTINUE;
}

}
