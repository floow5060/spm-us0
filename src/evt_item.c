#include <common.h>
#include <spm/evt_item.h>
#include <spm/icondrv.h>
#include <spm/itemdrv.h>
#include <spm/mario.h>
#include <spm/system.h>
#include <msl/math.h>

extern "C" {

s32 evt_item_entry(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, *args++);
    s32 type = evtGetValue(script, *args++);
    evtGetValue(script, *args++);
    f32 x = evtGetFloat(script, *args++);
    f32 y = evtGetFloat(script, *args++);
    f32 z = evtGetFloat(script, *args++);
    s32 behaviour = evtGetValue(script, *args++);
    EvtScriptCode * pickupScript = (EvtScriptCode *) *args++;
    EvtVar switchNumber = *args++;
    // Test the original output argument, then fetch its destination after itemEntry.
    EvtScriptCode out = args[0];
    ItemEntry * item = itemEntry(name, type, behaviour, x, y, z, pickupScript, switchNumber);
    if (out != 0)
        evtSetValue(script, args[0], (s32) item);
    return EVT_RET_CONTINUE;
}

s32 evt_item_delete(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    itemDelete(name);
    return EVT_RET_CONTINUE;
}

s32 evt_item_set_position(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    ItemEntry * item = itemNameToPtr(name);
    if (item != NULL)
    {
        item->position.x = x;
        item->position.y = y;
        item->position.z = z;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_item_get_position(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    ItemEntry * item = itemNameToPtr(name);
    if (item != NULL)
    {
        evtSetFloat(script, args[1], item->position.x);
        evtSetFloat(script, args[2], item->position.y);
        evtSetFloat(script, args[3], item->position.z);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_item_flag_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    u32 mask = (u32) evtGetValue(script, args[2]);
    ItemEntry * item = itemNameToPtr(name);
    if (item != NULL)
    {
        if (on)
            item->flags |= mask;
        else
            item->flags &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_item_icon_flag_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    u32 mask = (u32) evtGetValue(script, args[2]);
    ItemEntry * item = itemNameToPtr(name);
    if (item != NULL)
    {
        if (on)
            iconFlagOn(item->name, mask);
        else
            iconFlagOff(item->name, mask);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_item_set_alpha(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    evtGetValue(script, args[1]);
    evtGetValue(script, args[2]);
    evtGetValue(script, args[3]);
    s32 alpha = evtGetValue(script, args[4]);
    ItemEntry * item = itemNameToPtr(name);
    if (item != NULL)
        iconSetAlpha(item->name, (u8) alpha);
    return EVT_RET_CONTINUE;
}

s32 evt_item_set_scale(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 scale = evtGetFloat(script, args[1]);
    ItemEntry * item = itemNameToPtr(name);
    if (item != NULL)
        item->scale = scale;
    return EVT_RET_CONTINUE;
}

s32 evt_item_wait_collected(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    if (isFirstCall)
        return EVT_RET_BLOCK_WEAK;
    if (itemCheckCollected(name))
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_item_get_ptr(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    evtSetValue(script, args[1], (s32) itemNameToPtr(name));
    return EVT_RET_CONTINUE;
}

s32 evt_item_arc_to(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    s32 frames = evtGetValue(script, args[4]);
    f32 speed = evtGetFloat(script, args[5]);
    f32 gravity = evtGetFloat(script, args[6]);
    ItemEntry * item = itemNameToPtr(name);
    // US0 calculates both values again on the first frame.
    f32 distance = distABf(item->position.x, item->position.z, x, z);
    f32 angle = angleABf(item->position.x, item->position.z, x, z);

    if (isFirstCall)
    {
        distance = distABf(item->position.x, item->position.z, x, z);
        angle = angleABf(item->position.x, item->position.z, x, z);
        f32 dy = y - item->position.y;
        if (!speed)
            script->tempS[0] = frames;
        else
        {
            script->tempS[0] = (s32) (distance / speed);
            if (script->tempS[0] == 0)
                script->tempS[0] = 20;
        }
        script->tempF[1] = dy / script->tempS[0] + gravity * script->tempS[0] / 2.0f;
    }

    item->position.x += speed * (f32) sin(DEG_TO_RAD(angle));
    item->position.z += speed * -(f32) cos(DEG_TO_RAD(angle));
    item->position.y += script->tempF[1];
    script->tempF[1] -= gravity;
    if (--script->tempS[0] < 0)
    {
        item->position.x = x;
        item->position.y = y;
        item->position.z = z;
        return EVT_RET_CONTINUE_WEAK;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 evt_item_player_hold(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    ItemEntry * item = itemNameToPtr(name);
    if (item != NULL)
    {
        MarioWork * mario = marioGetPtr();
        Vec3 pos = mario->position;
        switch (mario->character)
        {
            case PLAYER_MARIO:
                pos.x += 20.0f * (mario->dispDirectionCurrent > 90.0f ? 1 : -1);
                pos.y += 20.0f;
                break;
            case PLAYER_PEACH:
                pos.x += 20.0f * (mario->dispDirectionCurrent > 90.0f ? 1 : -1);
                pos.y += 20.0f;
                break;
            case PLAYER_BOWSER:
                pos.x += 40.0f * (mario->dispDirectionCurrent > 90.0f ? 1 : -1);
                pos.y += 20.0f;
                break;
            case PLAYER_LUIGI:
                pos.x += 20.0f * (mario->dispDirectionCurrent > 90.0f ? 1 : -1);
                pos.y += 20.0f;
                break;
        }
        item->position = pos;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_item_get_entry_name(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    ItemEntry * item = (ItemEntry *) evtGetValue(script, args[0]);
    evtSetValue(script, args[1], (s32) item->name);
    return EVT_RET_CONTINUE;
}

}
