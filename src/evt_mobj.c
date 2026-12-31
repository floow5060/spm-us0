/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/eff/eff_map_block_del.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/evt_mobj.h>
#include <spm/itemdrv.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/mario_pouch.h>
#include <spm/memory.h>
#include <spm/msgdrv.h>
#include <spm/npcdrv.h>
#include <spm/offscreendrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/swdrv.h>
#include <spm/system.h>
#include <spm/windowdrv.h>
#include <wii/os/OSTime.h>
#include <msl/math.h>
#include <msl/stdio.h>
#include <msl/string.h>

extern "C" {

typedef struct
{
/* 0x00 */ Vec3 pos;
/* 0x0C */ Vec3 prevPos;
/* 0x18 */ Vec3 delta;
/* 0x24 */ u32 soundPlayer;
} KazeWork;
SIZE_ASSERT(KazeWork, 0x28)

extern const char * lbl_803DB298[18];
extern const char * lbl_803DB2E0[2];
extern const char * lbl_803DB2E8[2];
extern const char * lbl_803DB2F0[4];
extern EvtScriptCode lbl_803DB300[];

// The six entry points in this US0 data symbol are separated by EVT_END.
typedef struct
{
    s32 unknown_0x0;
    EvtScriptCode normal[8];
    EvtScriptCode normalAlt[8];
    EvtScriptCode other[8];
    EvtScriptCode otherAlt[8];
    EvtScriptCode beforeOpen[5];
    EvtScriptCode giveItem[75];
} ChestEvents;
SIZE_ASSERT(ChestEvents, 0x1c4)

extern ChestEvents lbl_803DB38C;
extern EvtScriptCode lbl_803DB6A8[];
extern EvtScriptCode lbl_803DB704[];
extern MobjDropItem lbl_803DB760[8];

void fn_800582EC(s32 camId, s32 param);

// Empty in US0. Parameter groups follow the observed switch call.
void fn_800CD750(s32 type, f32 x, f32 y, f32 z, f32 arg4, f32 arg5, f32 arg6, s32 arg7);
s32 fn_800F405C(MobjEntry * entry);
s32 fn_800F64A8(MobjEntry * entry);
s32 fn_800F6DF8(MobjEntry * entry);
s32 fn_800F72A0(MobjEntry * entry);
s32 fn_800F76E0(MobjEntry * entry);
s32 fn_800F77CC(MobjEntry * entry);
s32 fn_800F799C(MobjEntry * entry);
s32 fn_800F7C50(MobjEntry * entry);
s32 fn_800F7E34(MobjEntry * entry);
s32 fn_800F8028(MobjEntry * entry);
s32 mobj_sui_15(MobjEntry * entry);
s32 fn_800F4AB8(MobjEntry * entry);
s32 fn_800F4DFC(MobjEntry * entry);
s32 fn_800F525C(MobjEntry * entry);
s32 fn_800F6228(MobjEntry * entry);
s32 fn_800F6374(MobjEntry * entry);
void fn_800AAA34(s32 type, f32 x, f32 y, f32 z, f32 arg4, f32 arg5, f32 arg6, f32 scale);
s32 fn_800F7E3C(MobjEntry * entry);
s32 fn_800F861C(MobjEntry * entry);

static inline MobjEntry * getObject(EvtEntry * script, const char * name)
{
    if (strcmp(name, "me") != 0)
        return mobjNameToPtr(name);
    return (MobjEntry *) script->ownerMOBJ;
}

s32 evt_mobj_entry(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * poseName = (const char *) evtGetValue(script, args[1]);
    if (!animGroupBaseAsync(poseName, 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    mobjEntry(name, poseName);
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_delete(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    mobjDelete(name);
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_exec_cancel(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    MobjEntry * entry = getObject(script, name);
    entry->flag0 |= 0x2000;
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_hit_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    if (on)
        mobjHitOn(name);
    else
        mobjHitOff(name);
    return EVT_RET_CONTINUE;
}

s32 fn_800F3464(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    u32 mask = (u32) evtGetValue(script, args[2]);
    if (on)
        fn_8002D604(name, mask);
    else
        fn_8002D6BC(name, mask);
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_get_joint_names(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    MobjEntry * entry = mobjNameToPtr(name);
    evtSetValue(script, args[1], (s32) entry->joints[0].name);
    evtSetValue(script, args[2], (s32) entry->joints[1].name);
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_flag_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    s32 flag4 = evtGetValue(script, args[1]);
    const char * name = (const char *) evtGetValue(script, args[2]);
    u32 mask = (u32) args[3];
    MobjEntry * entry = mobjNameToPtr(name);
    if (on)
    {
        if (flag4)
            entry->flag4 |= mask;
        else
            entry->flag0 |= mask;
    }
    else
    {
        if (flag4)
            entry->flag4 &= ~mask;
        else
            entry->flag0 &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800F3628(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * offscreen = (const char *) evtGetValue(script, args[1]);
    MobjEntry * entry = getObject(script, name);
    if (offscreen == NULL)
        entry->offscreenId = -1;
    else
        entry->offscreenId = offscreenNameToId(offscreen);
    return EVT_RET_CONTINUE;
}

s32 fn_800F36D0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    if (on)
        fn_8002D78C(name);
    else
        fn_8002D7F8(name);
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_get_position(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    MobjEntry * entry = getObject(script, name);
    evtSetFloat(script, args[1], entry->pos.x);
    evtSetFloat(script, args[2], entry->pos.y);
    evtSetFloat(script, args[3], entry->pos.z);
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_set_position(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    MobjEntry * entry = getObject(script, name);
    Vec3 value = {x, y, z};
    entry->pos = value;
    entry->flag0 |= 4;
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_set_scale(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    MobjEntry * entry = getObject(script, name);
    Vec3 value = {x, y, z};
    entry->scale = value;
    entry->flag0 |= 4;
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_set_rotation(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    MobjEntry * entry = getObject(script, name);
    Vec3 value = {x, y, z};
    entry->rotation = value;
    entry->flag0 |= 4;
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_set_anim(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * anim = (const char *) evtGetValue(script, args[1]);
    MobjEntry * entry = getObject(script, name);
    animPoseSetAnim(entry->animPoseId, anim, false);
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_wait_animation_end(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    evtGetValue(script, args[1]);
    MobjEntry * entry = getObject(script, name);
    if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_set_interact_script(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtScriptCode * value = (EvtScriptCode *) evtGetValue(script, args[1]);
    MobjEntry * entry = mobjNameToPtrNoAssert(name);
    if (entry != NULL)
        entry->interactScript = value;
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_set_item(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    MobjEntry * entry = mobjNameToPtrNoAssert(name);
    if (entry != NULL)
        entry->item = value;
    return EVT_RET_CONTINUE;
}

s32 fn_800F3CF8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    MobjEntry * entry = mobjNameToPtrNoAssert(name);
    if (entry != NULL)
        entry->unknown_0x21c = value;
    return EVT_RET_CONTINUE;
}

s32 fn_800F3D68(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    MobjEntry * entry = mobjNameToPtr(name);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    f32 height = evtGetFloat(script, args[4]);
    s32 duration = evtGetValue(script, args[5]);
    if (isFirstCall)
    {
        script->tempF[4] = entry->pos.x;
        script->tempF[5] = entry->pos.y;
        script->tempF[6] = entry->pos.z;
        script->startTime = script->lifetime;
        script->tempF[1] = -4.0f * height;
        script->tempF[2] = y - script->tempF[5] - script->tempF[1];
    }

    s32 elapsed = (s32) OSTicksToMilliseconds((u32) script->lifetime - (u32) script->startTime);
    if (elapsed < duration)
    {
        f32 t = (f32) elapsed / duration;
        entry->pos.x = script->tempF[4] * (1.0f - t) + x * t;
        entry->pos.z = script->tempF[6] * (1.0f - t) + z * t;
        entry->pos.y = t * (script->tempF[1] * t + script->tempF[2]) + script->tempF[5];
        return EVT_RET_BLOCK_WEAK;
    }

    Vec3 pos = {x, y, z};
    entry->pos = pos;
    entry->flag0 |= 4;
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_check(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    if (mobjNameToPtrNoAssert(name) == NULL)
        evtSetValue(script, args[1], 0);
    else
        evtSetValue(script, args[1], 1);
    return EVT_RET_CONTINUE;
}

s32 fn_800F3FEC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    MobjEntry * entry = mobjNameToPtrNoAssert(name);
    if (entry != NULL)
        entry->unknown_0x54 = value;
    return EVT_RET_CONTINUE;
}

static inline void startSwitchEvent(MobjEntry * entry)
{
    fn_8002EC74();
    mobjRunEvent(entry, entry->interactScript);
    if (entry->unknown_0x250 == 0x800000 || entry->unknown_0x250 == 0x2000000)
        marioChgMot(MOT_HIT_SUI);
    spsndSFXOn_3D("SFX_MOBJ_BLUE_SWITCH1", &entry->pos);
}

#define IS_DISPOSABLE_SWITCH(model) \
    (strcmp(model, "MOBJ_b_sui") == 0 || strcmp(model, "MOBJ_big_b_sui") == 0 || \
     strcmp(model, "MOBJ_p_b_sui") == 0 || strcmp(model, "MOBJ_STG3_p_b_sui") == 0 || \
     strcmp(model, "MOBJ_zun_sui") == 0 || strcmp(model, "HOBJ_BlueSwitch") == 0)

s32 fn_800F405C(MobjEntry * entry)
{
    switch (entry->state)
    {
        case 0:
            if (entry->flag0 & 8)
            {
                startSwitchEvent(entry);
                animPoseSetAnim(entry->animPoseId, "A_1", true);
                fn_800CD750(0, entry->pos.x, 12.5f + entry->pos.y, entry->pos.z,
                            0.0f, -1.0f, 0.0f, 4);
                entry->state++;
            }
            break;

        case 1:
        {
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            const char * model = mobjGetModelName(entry);
            if (IS_DISPOSABLE_SWITCH(model))
            {
                entry->flag0 |= 0x4000;
                mobjHitOff(entry->instanceName);
            }
            model = mobjGetModelName(entry);
            if (strcmp(model, "MOBJ_b_sui") == 0 || strcmp(model, "MOBJ_p_b_sui") == 0 ||
                strcmp(model, "MOBJ_STG3_p_b_sui") == 0 || strcmp(model, "MOBJ_zun_sui") == 0 ||
                strcmp(model, "HOBJ_BlueSwitch") == 0)
                effMapBlockDelEntry(entry->pos.x, 12.5f + entry->pos.y, entry->pos.z, 0.5f, 1);
            else if (strcmp(model, "MOBJ_big_b_sui") == 0)
                effMapBlockDelEntry(entry->pos.x, 12.5f + entry->pos.y, entry->pos.z, 1.0f, 1);
            else
                effMapBlockDelEntry(entry->pos.x, 12.5f + entry->pos.y, entry->pos.z, 1.0f, 0);
            entry->state++;
            break;
        }

        case 2:
            if ((s32) evtCheckID(entry->evtId) != 1)
            {
                animPoseSetAnim(entry->animPoseId, "S_1", true);
                if (entry->collectedVar != 0)
                    evtSetValue(NULL, entry->collectedVar, 1);
                fn_8002EC64();
                entry->flag0 &= ~8;
                entry->state = 0;
                const char * model = mobjGetModelName(entry);
                if (IS_DISPOSABLE_SWITCH(model))
                    mobjDelete(entry->instanceName);
            }
            break;
    }
    return 0;
}

#undef IS_DISPOSABLE_SWITCH

static inline void startSwitchAnim(MobjEntry * entry)
{
    if (strcmp(animPoseGetCurrentAnim(entry->animPoseId)->name, "S_1") == 0)
        animPoseSetAnim(entry->animPoseId, "A_1", true);
    else
        animPoseSetAnim(entry->animPoseId, "A_2", true);
}

static inline void finishSwitchAnim(MobjEntry * entry)
{
    if (strcmp(animPoseGetCurrentAnim(entry->animPoseId)->name, "A_1") == 0)
        animPoseSetAnim(entry->animPoseId, "S_2", true);
    else
        animPoseSetAnim(entry->animPoseId, "S_1", true);
}

s32 mobj_sui_15(MobjEntry * entry)
{
    switch (entry->state)
    {
        case 0:
            if (entry->flag0 & 8)
            {
                startSwitchEvent(entry);
                fn_800CD750(0, entry->pos.x, 12.5f + entry->pos.y, entry->pos.z,
                            0.0f, -1.0f, 0.0f, 4);
                startSwitchAnim(entry);
                const char ** names = entry->switchNames;
                if (names != NULL)
                {
                    for (; *names != NULL; names++)
                    {
                        MobjEntry * other = mobjNameToPtrNoAssert(*names);
                        if (!strcmp(entry->instanceName, *names))
                            __assert2(__FILE__, 654, "strcmp(mop->name, name_tbl[n])",
                                      "自分自身は連動できません。\nテーブル再確認 [ %s ]", entry->instanceName);
                        if (other != NULL &&
                            strcmp(mobjGetModelName(other), mobjGetModelName(entry)) == 0)
                            startSwitchAnim(other);
                    }
                }
                entry->state++;
            }
            break;

        case 1:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            if ((s32) evtCheckID(entry->evtId) == 1)
                break;
            finishSwitchAnim(entry);
            const char ** names = entry->switchNames;
            if (names != NULL)
            {
                for (; *names != NULL; names++)
                {
                    MobjEntry * other = mobjNameToPtrNoAssert(*names);
                    if (other != NULL &&
                        strcmp(mobjGetModelName(other), mobjGetModelName(entry)) == 0)
                        finishSwitchAnim(other);
                }
            }
            if (entry->collectedVar != 0)
                evtSetValue(NULL, entry->collectedVar, 1);
            fn_8002EC64();
            entry->flag0 &= ~8;
            entry->state = 0;
            break;
    }
    return 0;
}

s32 evt_mobj_sui(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    f32 x = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    EvtScriptCode * interact = (EvtScriptCode *) evtGetValue(script, args[5]);
    s32 collected = args[6];
    const char ** names = (const char **) evtGetValue(script, args[7]);
    if (!animGroupBaseAsync(lbl_803DB298[type], 0, NULL))
        return EVT_RET_BLOCK_WEAK;

    mobjEntry(name, lbl_803DB298[type]);
    MobjEntry * entry = mobjNameToPtr(name);
    switch (type)
    {
        case MOBJ_SUI_BLUE_2D:
        case MOBJ_SUI_RED_2D:
        case MOBJ_SUI_STG3_BLUE_2D:
            entry->flag0 |= 0x200;
            hitDelete(entry->joints[0].name);
            entry->joints[0].hitObj = NULL;
            break;

        case MOBJ_SUI_BLUE_3D:
        case MOBJ_SUI_RED_3D:
            entry->flag0 |= 0x400;
            entry->rotation.y = 270.0f;
            hitDelete(entry->joints[1].name);
            entry->joints[1].hitObj = NULL;
            break;
    }
    mobjSetPosition(name, x, y, z);
    switch (type)
    {
        case MOBJ_SUI_STG3_BLUE:
        case MOBJ_SUI_STG3_PINK:
            entry->updateFunction = mobj_sui_15;
            entry->switchNames = names;
            break;
        default:
            entry->updateFunction = fn_800F405C;
            break;
    }
    entry->interactScript = interact;
    entry->flag0 |= 4;
    entry->flag0 |= 0xeab00000;
    entry->collectedVar = collected;
    entry->state = 0;
    switch (type)
    {
        case MOBJ_SUI_BLUE_BIG:
        case MOBJ_SUI_RED_BIG:
            entry->flag0 &= 0x20fffff;
            break;
    }
    switch (type)
    {
        case MOBJ_SUI_BLUE_SMALL:
        case MOBJ_SUI_RED_SMALL:
        {
            Vec3 scale = {0.5f, 0.5f, 1.0f};
            entry->scale = scale;
            entry->flag0 |= 0x800;
            break;
        }
    }
    switch (type)
    {
        case MOBJ_SUI_STG3_PINK:
            animPoseSetAnim(entry->animPoseId, "S_2", true);
            break;
        default:
            animPoseSetAnim(entry->animPoseId, "S_1", true);
            break;
    }
    mobjCalcMtx(entry);
    if (collected != 0 && evtGetValue(script, collected))
        mobjDelete(name);
    return EVT_RET_CONTINUE;
}

static inline void resetSpringAnim(MobjEntry * entry)
{
    if (strcmp(animPoseGetCurrentAnim(entry->animPoseId)->name, "A_1") == 0 &&
        animPoseGetLoopTimes(entry->animPoseId) >= 1.0f)
        animPoseSetAnim(entry->animPoseId, "S_1", true);
}

s32 mobj_jump_kumo(MobjEntry * entry)
{
    marioGetPtr();
    switch (entry->state)
    {
        case 0:
            resetSpringAnim(entry);
            if (entry->flag0 & 8)
            {
                fn_801421C4(entry->unknown_0x228);
                spsndSFXOn_3D("SFX_MAP_JUMP_CLOUD1", &entry->pos);
                animPoseSetAnim(entry->animPoseId, "A_1", true);
                entry->flag0 &= ~8;
            }
            break;
    }
    return 0;
}

s32 fn_800F4AB8(MobjEntry * entry)
{
    marioGetPtr();
    switch (entry->state)
    {
        case 0:
            if (entry->flag0 & 8)
            {
                mobjRunEvent(entry, entry->interactScript);
                animPoseSetAnim(entry->animPoseId, "A_1", true);
                entry->flag0 &= ~8;
                entry->state++;
            }
            break;

        case 1:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            if ((s32) evtCheckID(entry->evtId) == 1)
                break;
            animPoseSetAnim(entry->animPoseId, "S_1", true);
            entry->state = 0;
            break;
    }
    return 0;
}

s32 evt_mobj_jump_kumo(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    f32 x = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    f32 springParam = evtGetFloat(script, args[5]);
    EvtScriptCode * interact = (EvtScriptCode *) evtGetValue(script, args[6]);
    if (!animGroupBaseAsync(lbl_803DB2E0[type], 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    mobjEntry(name, lbl_803DB2E0[type]);
    MobjEntry * entry = mobjNameToPtr(name);
    if (type == 0)
        mobjHitEntry(entry, 2);
    else
        mobjHitEntry(entry, 4);
    hitDelete(entry->joints[0].name);
    entry->joints[0].hitObj = NULL;
    mobjSetPosition(name, x, y, z);
    if (type == 0)
        entry->updateFunction = mobj_jump_kumo;
    else
        entry->updateFunction = fn_800F4AB8;
    entry->interactScript = interact;
    entry->flag0 |= 0x40;
    entry->flag0 |= 0x800000;
    entry->state = 0;
    entry->unknown_0x228 = springParam;
    if (type == 0)
        entry->scale.x = entry->scale.y = entry->scale.z = 0.75f;
    mobjCalcMtx(entry);
    if (type == 0)
    {
        entry->objSize.y = 70.0f * entry->scale.y;
        mobjCalcMtx2(entry);
    }
    else
    {
        entry->objSize.y = 95.0f * entry->scale.y;
        mobjCalcMtx2(entry);
    }
    animPoseSetAnim(entry->animPoseId, "S_1", true);
    for (s32 i = 0; i < 3; i++)
    {
        if (entry->joints[i].hitObj != NULL)
            entry->joints[i].hitObj->attr |= 0x100000;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800F4DFC(MobjEntry * entry)
{
    switch (entry->state)
    {
        case 0:
            resetSpringAnim(entry);
            if (entry->flag0 & 8)
            {
                mobjRunEvent(entry, entry->interactScript);
                if (strcmp(mobjGetModelName(entry), "MOBJ_BlueJumpStand") == 0)
                {
                    fn_801421C4(entry->unknown_0x228);
                    spsndSFXOn_3D("SFX_MOBJ_JUMPSTAND1_SMALL1", &entry->pos);
                }
                animPoseSetAnim(entry->animPoseId, "A_1", true);
                entry->flag0 &= ~8;
            }
            break;
    }
    return 0;
}

s32 evt_mobj_jumpstand(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    f32 arg2 = evtGetFloat(script, args[2]);
    f32 x = evtGetFloat(script, args[3]);
    f32 y = evtGetFloat(script, args[4]);
    f32 z = evtGetFloat(script, args[5]);
    EvtScriptCode * interact = (EvtScriptCode *) evtGetValue(script, args[6]);
    s32 collectedVar = args[7];
    if (!animGroupBaseAsync(lbl_803DB2E8[type], 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    mobjEntry(name, lbl_803DB2E8[type]);
    MobjEntry * entry = mobjNameToPtr(name);
    mobjSetPosition(name, x, y, z);
    entry->updateFunction = fn_800F4DFC;
    entry->interactScript = interact;
    entry->flag0 |= 0x24;
    entry->flag0 |= 0x800000;
    entry->collectedVar = collectedVar;
    entry->state = 0;
    entry->unknown_0x228 = arg2;
    mobjCalcMtx(entry);
    return EVT_RET_CONTINUE;
}

s32 mobj_hunmer_blk(MobjEntry * entry)
{
    switch (entry->state)
    {
        case 0:
            if (!(entry->flag0 & 8))
                break;
            mobjRunEvent(entry, entry->interactScript);
            if (entry->collectedVar != 0)
                evtSetValue(NULL, entry->collectedVar, 1);
            fn_800AAA34(7, entry->pos.x, entry->pos.y, entry->pos.z, 0.0f, 0.0f, 0.0f, 1.0f);
            entry->state = 99;
            // Fall through
        case 99:
            mobjDelete(entry->instanceName);
            break;
    }
    return 0;
}

s32 evt_mobj_hunmer_blk(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    f32 x = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    EvtScriptCode * interact = (EvtScriptCode *) evtGetValue(script, args[5]);
    s32 collectedVar = args[6];
    if (evtGetValue(script, collectedVar))
        return EVT_RET_CONTINUE;
    if (!animGroupBaseAsync(lbl_803DB2F0[type], 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    mobjEntry(name, lbl_803DB2F0[type]);
    MobjEntry * entry = mobjNameToPtr(name);
    entry->flag0 |= 0x24;
    Vec3 pos = {x, y, z};
    entry->pos = pos;
    entry->updateFunction = mobj_hunmer_blk;
    entry->interactScript = interact;
    entry->afterInteractScript = NULL;
    entry->flag0 |= 0x100000;
    entry->collectedVar = collectedVar;
    entry->state = 0;
    return EVT_RET_CONTINUE;
}

static inline void finishLockEvent()
{
    spsndClearFlag(0x80);
    spmarioSystemLevel(0);
    marioKeyOn();
}

s32 fn_800F525C(MobjEntry * entry)
{
    MarioWork * mario = marioGetPtr();
    switch (entry->state)
    {
        case 0:
            if (entry->flag0 & 8)
            {
                if (mario->motionId == MOT_SWIM)
                {
                    entry->flag0 &= ~8;
                    break;
                }
                if (spmarioGetSystemLevel() != 0)
                {
                    entry->flag0 &= ~8;
                    break;
                }
                spmarioSystemLevel(1);
                marioKeyOff();
                spsndSetFlag(0x80);
                mobjRunEvent(entry, entry->interactScript);
                entry->state++;
            }
            break;

        case 1:
            if ((s32) evtCheckID(entry->evtId) == 1)
                break;
            if (entry->flag0 & 0x2000)
            {
                entry->flag0 &= ~0x2000;
                entry->flag0 &= ~8;
                finishLockEvent();
                entry->evtId = 0;
                entry->state = 0;
                break;
            }
            entry->evtId = 0;
            entry->state++;
            break;

        case 2:
            if (pouchCheckHaveItem(entry->item))
            {
                pouchRemoveItem(entry->item);
                entry->state++;
            }
            else
            {
                entry->windowId = msgWindow_Entry(msgSearch("sys_nokey"), NULL, 0);
                entry->state = 10;
                spsndSFXOn_3D("SFX_MOBJ_LOCK_UNOPEN1", &entry->pos);
            }
            break;

        case 3:
        {
            EvtEntry * event = evtEntryType(lbl_803DB300, 0, 0, 0);
            event->lw[0] = FLOAT(entry->pos.x);
            event->lw[1] = FLOAT(entry->pos.y);
            event->lw[2] = FLOAT(entry->pos.z);
            animPoseSetAnim(entry->animPoseId, "A_1", true);
            entry->state++;
            break;
        }

        case 4:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            entry->unknown_0x228 = 0.0f;
            entry->unknown_0x22c = 0.5f;
            entry->workCounter = 0;
            if (entry->collectedVar != 0)
                evtSetValue(NULL, entry->collectedVar, 1);
            mobjRunEvent(entry, entry->afterInteractScript);
            entry->state++;
            break;

        case 5:
        {
            f32 x, y, z, distance, nx, ny, nz;
            distance = 1.0f + (f32) fabs(entry->unknown_0x228);
            if (hitCheckFilter(entry->pos.x, 1.0f + entry->pos.y, entry->pos.z,
                               0.0f, entry->unknown_0x228, 0.0f, NULL,
                               &x, &y, &z, &distance, &nx, &ny, &nz))
            {
                entry->pos.y = y;
                entry->unknown_0x228 *= -0.8f;
                entry->workCounter++;
            }
            else
            {
                entry->pos.y += entry->unknown_0x228;
                entry->unknown_0x228 -= entry->unknown_0x22c;
            }
            if (entry->workCounter >= 4)
            {
                entry->workCounter = 20;
                entry->state++;
            }
            break;
        }

        case 6:
            if (entry->workCounter > 0)
            {
                entry->workCounter--;
                if (entry->workCounter & 2)
                    entry->flag0 |= 0x4000;
                else
                    entry->flag0 &= ~0x4000;
                break;
            }
            entry->flag0 |= 0x4000;
            if ((s32) evtCheckID(entry->evtId) != 1)
            {
                finishLockEvent();
                mobjDelete(entry->instanceName);
            }
            break;

        case 10:
            if (!windowCheckID(entry->windowId))
            {
                entry->flag0 &= ~8;
                finishLockEvent();
                entry->state = 0;
            }
            break;
    }
    return 0;
}

s32 fn_800F5668(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(script, script->pCurData[0]);
    MobjEntry * entry = mobjNameToPtr(name);
    if (strcmp(mobjGetModelName(entry), "MOBJ_zyo") != 0)
        return EVT_RET_CONTINUE;
    if (entry->updateFunction == NULL)
        entry->updateFunction = fn_800F525C;
    entry->flag0 |= 8;
    marioKeyOff();
    entry->state = 3;
    return EVT_RET_CONTINUE;
}

s32 evt_mobj_zyo(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 key = evtGetValue(script, args[1]);
    f32 x = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    f32 rotation = evtGetFloat(script, args[5]);
    EvtScriptCode * interact = (EvtScriptCode *) evtGetValue(script, args[6]);
    EvtScriptCode * after = (EvtScriptCode *) evtGetValue(script, args[7]);
    s32 collected = args[8];
    const char * model = "MOBJ_zyo";
    if (collected != 0 && evtGetValue(script, collected))
        return EVT_RET_CONTINUE;
    if (!animGroupBaseAsync(model, 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    mobjEntry(name, model);
    MobjEntry * entry = mobjNameToPtr(name);
    mobjHitEntry(entry, 3);
    entry->item = key;
    mobjSetPosition(name, x, y, z);
    entry->rotation.y = rotation;
    entry->updateFunction = fn_800F525C;
    entry->interactScript = interact;
    entry->afterInteractScript = after;
    entry->flag0 |= 0x10004;
    entry->flag0 |= 0x400000;
    entry->collectedVar = collected;
    entry->state = 0;
    mobjCalcMtx(entry);
    animPoseSetAnim(entry->animPoseId, "S_1", true);
    return EVT_RET_CONTINUE;
}

static inline void startChestEvent(MobjEntry * entry, EvtScriptCode * script)
{
    EvtEntry * event = evtEntryType(script, 0, 0, 0);
    event->lw[0] = FLOAT(entry->pos.x);
    event->lw[1] = FLOAT(entry->pos.y);
    event->lw[2] = FLOAT(entry->pos.z);
}

s32 mobj_thako(MobjEntry * entry)
{
    MarioWork * mario = marioGetPtr();
    switch (entry->state)
    {
        case 0:
            if (entry->flag0 & 8)
            {
                marioKeyOff();
                npcFreezeAll();
                itemPausePhysics();
                entry->evtId = evtEntry(lbl_803DB38C.beforeOpen, 0, 0)->id;
                entry->state++;
            }
            break;

        case 1:
            if (!evtCheckID(entry->evtId))
            {
                marioKeyOn();
                entry->evtId = 0;
                mobjRunEvent(entry, entry->interactScript);
                entry->state++;
            }
            break;

        case 2:
            if (entry->evtId != 0)
            {
                if ((s32) evtCheckID(entry->evtId) == 1)
                    break;
                if (entry->flag0 & 0x2000)
                {
                    entry->flag0 &= ~0x2000;
                    entry->flag0 &= ~8;
                    marioKeyOn();
                    npcUnfreezeAll();
                    itemUnpausePhysics();
                    entry->evtId = 0;
                    entry->state = 0;
                    break;
                }
            }
            entry->state++;
            break;

        case 3:
            if (strcmp(mobjGetModelName(entry), "MOBJ_thako") != 0 &&
                camCheck3d(marioGetPtr()->camId))
            {
                fn_800582EC(marioGetPtr()->camId, 1);
                spsndSFXOn("SFX_SYS_2D1");
            }
            if (strcmp(mobjGetModelName(entry), "MOBJ_thako") == 0)
            {
                if (mario->miscFlags & 0x100)
                    startChestEvent(entry, lbl_803DB38C.normalAlt);
                else
                    startChestEvent(entry, lbl_803DB38C.normal);
            }
            else
            {
                if (mario->miscFlags & 0x100)
                    startChestEvent(entry, lbl_803DB38C.otherAlt);
                else
                    startChestEvent(entry, lbl_803DB38C.other);
            }
            animPoseSetAnim(entry->animPoseId, "A_1", true);
            if (entry->chestItem == 0)
            {
                entry->evtId = 0;
                mobjRunEvent(entry, entry->afterInteractScript);
            }
            else
            {
                entry->evtId = 0;
                EvtEntry * event = mobjRunEvent(entry, lbl_803DB38C.giveItem);
                event->lw[0] = entry->chestItem;
            }
            entry->state++;
            break;

        case 4:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            if (entry->evtId != 0 && (s32) evtCheckID(entry->evtId) == 1)
                break;
            marioKeyOn();
            npcUnfreezeAll();
            itemUnpausePhysics();
            entry->evtId = 0;
            entry->state = 99;
            // fall through
        case 99:
            mobjHitEntry(entry, 7);
            entry->objSize.y *= 1.4f;
            mobjCalcMtx2(entry);
            evtSetValue(NULL, entry->collectedVar, 1);
            entry->flag0 |= 8;
            for (s32 i = 0; i < 3; i++)
            {
                if (entry->joints[i].hitObj != NULL)
                    entry->joints[i].hitObj->attr &= 0x7fffffff;
            }
            animPoseSetAnim(entry->animPoseId, "A_2", true);
            entry->state++;
            break;
    }
    return 0;
}

s32 evt_mobj_thako(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    f32 x = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    EvtScriptCode * interact = (EvtScriptCode *) evtGetValue(script, args[5]);
    EvtScriptCode * openScript = (EvtScriptCode *) evtGetValue(script, args[6]);
    s32 item = evtGetValue(script, args[7]);
    s32 opened = args[8];
    MobjEntry * entry;
    const char * models[] = {"MOBJ_thako", "MOBJ_big_thako", "MOBJ_gw_ta", "MOBJ_gw_ta_big"};
    const char * model = models[type];
    if (strncmp(gp->mapName, "dan", 3) == 0)
        model = models[(u32) (type + 2)];
    if (!animGroupBaseAsync(model, 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    mobjEntry(name, model);
    entry = mobjNameToPtr(name);
    mobjHitEntry(entry, 6);
    mobjSetPosition(name, x, y, z);
    entry->updateFunction = mobj_thako;
    entry->interactScript = interact;
    entry->afterInteractScript = openScript;
    entry->chestItem = item;
    entry->flag0 |= 0x46;
    entry->flag0 |= 0x400000;
    entry->collectedVar = opened;
    entry->state = 0;
    mobjCalcMtx(entry);
    if (opened != 0 && (evtGetValue(script, opened) || opened == 1))
        entry->state = 99;
    return EVT_RET_CONTINUE;
}

s32 mobj_kan(MobjEntry * entry)
{
    switch (entry->state)
    {
        case 0:
            if (entry->flag0 & 8)
            {
                marioKeyOff();
                npcFreezeAll();
                itemPausePhysics();
                mobjRunEvent(entry, entry->interactScript);
                entry->state++;
            }
            break;

        case 1:
            if ((s32) evtCheckID(entry->evtId) != 1)
            {
                marioKeyOn();
                npcUnfreezeAll();
                itemUnpausePhysics();
                entry->evtId = 0;
                entry->flag0 &= ~8;
                entry->state = 0;
            }
            break;
    }
    return 0;
}

s32 evt_mobj_kan(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 rotate = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    f32 x = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    EvtScriptCode * interact = (EvtScriptCode *) evtGetValue(script, args[5]);
    s32 collected = args[6];
    MobjEntry * entry;
    const char * model = "MOBJ_kan";
    if (strncmp(gp->mapName, "dan", 3) == 0)
        model = "MOBJ_gw_kan";
    if (!animGroupBaseAsync(model, 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    mobjEntry(name, model);
    entry = mobjNameToPtr(name);
    mobjHitEntry(entry, 3);
    if (rotate)
    {
        entry->flag0 |= 0x400;
        entry->rotation.y = 270.0f;
        hitDelete(entry->joints[1].name);
        entry->joints[1].hitObj = NULL;
        hitObjAttrOff(false, entry->joints[2].name, 0x40000000);
        hitObjAttrOn(false, entry->joints[2].name, 0x20000000);
    }
    mobjSetPosition(name, x, y, z);
    entry->updateFunction = mobj_kan;
    entry->interactScript = interact;
    entry->flag0 |= 4;
    entry->flag0 |= 0x400000;
    entry->collectedVar = collected;
    entry->state = 0;
    mobjCalcMtx(entry);
    return EVT_RET_CONTINUE;
}

s32 fn_800F6228(MobjEntry * entry)
{
    (void) entry;
    return 0;
}

s32 evt_mobj_arrow(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    s32 collected = args[4];
    const char * model = "MOBJ_Arrow";
    if (strncmp(gp->mapName, "dan", 3) == 0)
        model = "MOBJ_gw_ya";
    if (!animGroupBaseAsync(model, 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    mobjEntry(name, model);
    MobjEntry * entry = mobjNameToPtr(name);
    mobjSetPosition(name, x, y, z);
    entry->updateFunction = fn_800F6228;
    entry->interactScript = NULL;
    entry->flag0 |= 4;
    entry->collectedVar = collected;
    entry->state = 99;
    return EVT_RET_CONTINUE;
}

s32 fn_800F6374(MobjEntry * entry)
{
    // US0 encodes a table pointer as a negative signed word in the item union.
    // The meaning of the fixed-item sentinel 0x226 is still unknown.
    MobjDropItem * table;
    if (entry->item < 0)
        table = entry->items;
    else
    {
        if (entry->item == 0)
            table = lbl_803DB760;
        else
            return entry->item == 0x226 ? 0 : entry->item;
    }

    s32 max = 0;
    s32 count = 0;
    for (; table[count].itemId != 0; count++)
        max += table[count].chance;
    if (!max)
        __assert2(__FILE__, 2473, "max", "テーブルおかしい");
    s32 pick = irand(max - 1);
    s32 total = 0;
    for (s32 i = 0; i < count; i++)
    {
        total += table[i].chance;
        if (pick < total)
            return table[i].itemId;
    }
    __assert2(__FILE__, 2487, "0", "ここにはこないはず");
    return 0;
}

void fn_801BE624(HitObj * hit3d, HitObj * hit2d);
void fn_8007CEA8(MobjEntry * entry);
void fn_800CB170(s32 type, f32 x, f32 y, f32 z);

static inline void markBlockCollected(MobjEntry * entry)
{
    if (entry->collectedVar)
    {
        if (entry->collectedVar != -1)
            evtSetValue(NULL, entry->collectedVar, 1);
    }
    else
        swCoinSet(entry->coinId);
}

static inline void setBlockItemGravity(ItemEntry * item)
{
    if (item != NULL)
    {
        switch (marioGetGravity())
        {
            case 0:
                item->flags |= ITEM_FLAG_GRAV_DOWN;
                break;
            case 2:
                item->flags |= ITEM_FLAG_GRAV_LEFT;
                break;
            case 1:
                item->flags |= ITEM_FLAG_GRAV_UP;
                break;
            case 3:
                item->flags |= ITEM_FLAG_GRAV_RIGHT;
                break;
        }
    }
}

static inline void blockHit(MobjEntry * entry)
{
    fn_801BE624(entry->joints[0].hitObj, entry->joints[1].hitObj);
    fn_8007CEA8(entry);
}

// US0 positions effects along the depth of the block, in pairs of 25-unit cells.
// The two break paths still differ in register allocation.
static inline void breakBlock(MobjEntry * entry)
{
    s32 count = ((s32) (entry->objSize.z / 25.0f) + 1) >> 1;
    f32 x = entry->pos.x;
    f32 y = 12.5f + entry->pos.y;
    f32 halfDepth = entry->objSize.z * 0.5f;
    f32 z = entry->pos.z + halfDepth - 12.5f;
    f32 spacing = entry->objSize.z / count;
    spsndSFXOn_3D("SFX_MOBJ_BLOCK_BREAK1", &entry->pos);
    if (entry->flag4 & 0x100)
    {
        for (s32 i = 0; i < count; i++)
            fn_800CB170(9, x, y, z - spacing * i);
    }
    else
    {
        for (s32 i = 0; i < count; i++)
            fn_800CB170(8, x, y, z - spacing * i);
    }
}

static inline void startBlockEvent(MobjEntry * entry, EvtScriptCode * code)
{
    EvtEntry * event = evtEntry(code, 0, 0);
    event->lw[0] = (s32) entry->instanceName;
    event->lw[1] = FLOAT(entry->pos.x);
    event->lw[2] = FLOAT(entry->pos.y);
    event->lw[3] = FLOAT(entry->pos.z);
    entry->itemEntry = NULL;
}

s32 fn_800F64A8(MobjEntry * entry)
{
    MarioWork * mario = marioGetPtr();
    switch (entry->state)
    {
        case 0:
        {
            if (!(entry->flag0 & 8))
                break;
            entry->flag0 &= ~0x100;
            if ((mario->flags & 0x40000000) || (entry->flag4 & 0x8000))
            {
                breakBlock(entry);
                markBlockCollected(entry);
                mobjDelete(entry->instanceName);
                break;
            }
            if (entry->flag4 & 0x40)
            {
                animPoseSetAnim(entry->animPoseId, "A_1", true);
                markBlockCollected(entry);
                entry->flag0 &= ~8;
                entry->flag4 &= ~0x40;
                entry->state = 90;
                break;
            }
            spsndSFXOn_3D("SFX_MOBJ_BLOCK_STRIKE1", &entry->pos);
            animPoseSetAnim(entry->animPoseId, "A_1", true);
            s32 type = fn_800F6374(entry);
            if (type == 0x224)
                startBlockEvent(entry, lbl_803DB6A8);
            else if (type == 0x225)
                startBlockEvent(entry, lbl_803DB704);
            else if (type == 1)
            {
                if (marioGetGravity() == 1)
                    entry->itemEntry = itemEntry(NULL, 1, 4, entry->pos.x, entry->pos.y - 25.0f,
                                                 entry->pos.z, NULL, 0);
                else
                    entry->itemEntry = itemEntry(NULL, 1, 4, entry->pos.x, 25.0f + entry->pos.y,
                                                 entry->pos.z, NULL, 0);
                spsndSFXOn_3D("SFX_ITEM_GET_COIN1", &entry->pos);
                pouchAddCoin(1);
            }
            else if (type)
            {
                f32 angle = DEG_TO_RAD(camGetPtr(5)->targetAngle);
                s32 noXp = 0;
                switch (type)
                {
                    case 0x227:
                        type = 6;
                        noXp = 1;
                        break;
                }
                s32 behaviour;
                switch (type)
                {
                    case 3:
                    case 4:
                    case 6:
                    case 7:
                    case 8:
                    case 10:
                        behaviour = 5;
                        break;
                    default:
                        behaviour = 7;
                        break;
                }
                if (entry->flag4 & 0x10)
                {
                    char name[64];
                    sprintf(name, "i_%s", entry->instanceName);
                    f32 dz = cosf(angle);
                    f32 dx = sinf(angle);
                    entry->itemEntry = itemEntry(name, type, behaviour, entry->pos.x + dx,
                                                 entry->pos.y, entry->pos.z - dz,
                                                 entry->pickupScript, 0);
                }
                else
                {
                    f32 dz = cosf(angle);
                    f32 dx = sinf(angle);
                    entry->itemEntry = itemEntry(NULL, type, behaviour, entry->pos.x + dx,
                                                 entry->pos.y, entry->pos.z - dz,
                                                 entry->pickupScript, 0);
                }
                if (noXp)
                    entry->itemEntry->flags |= ITEM_FLAG_NO_XP_GAIN;
            }
            setBlockItemGravity(entry->itemEntry);
            blockHit(entry);
            if (entry->interactScript != NULL)
                mobjRunEvent(entry, entry->interactScript);
            markBlockCollected(entry);
            if (entry->item == 9)
            {
                animGroupBaseAsync("p_dot_mario", 2, NULL);
                animGroupBaseAsync("p_dot_peach", 2, NULL);
                animGroupBaseAsync("p_dot_kuppa", 2, NULL);
                animGroupBaseAsync("p_dot_luigi", 2, NULL);
            }
            entry->state++;
            break;
        }
        case 1:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            animPoseSetAnim(entry->animPoseId, "S_2", true);
            entry->flag0 &= ~8;
            entry->state = 90;
            break;
        case 90:
            if (!(entry->flag0 & 8))
                break;
            if ((mario->flags & 0x40000000) || (entry->flag4 & 0x8000))
            {
                breakBlock(entry);
                mobjDelete(entry->instanceName);
                break;
            }
            if (entry->flag4 & 0x40)
            {
                animPoseSetAnim(entry->animPoseId, "A_2", true);
                entry->flag4 &= ~0x40;
                entry->state++;
                break;
            }
            animPoseSetAnim(entry->animPoseId, "A_2", true);
            spsndSFXOn_3D("SFX_MOBJ_BLOCK_STRIKE1", &entry->pos);
            blockHit(entry);
            entry->state++;
            break;
        case 91:
            if (!(entry->flag0 & 8))
            {
                entry->state = 90;
                break;
            }
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            animPoseSetAnim(entry->animPoseId, "S_2", true);
            entry->flag0 &= ~8;
            entry->state = 90;
            break;
    }
    return 0;
}

static inline ItemEntry * dispenseCoin(MobjEntry * entry)
{
    blockHit(entry);
    spsndSFXOn_3D("SFX_ITEM_GET_COIN1", &entry->pos);
    spsndSFXOn_3D("SFX_MOBJ_BLOCK_STRIKE1", &entry->pos);
    pouchAddCoin(1);
    return itemEntry(NULL, 1, 4, entry->pos.x, entry->pos.y, entry->pos.z, NULL, 0);
}

s32 fn_800F6DF8(MobjEntry * entry)
{
    switch (entry->state)
    {
        case 0:
            if (!(entry->flag0 & 8))
                break;
            entry->flag0 &= ~0x100;
            if (entry->flag4 & 0x40)
            {
                animPoseSetAnim(entry->animPoseId, "A_1", true);
                markBlockCollected(entry);
                entry->workCounter = 216;
                entry->coinsDispensed = 0;
                entry->flag0 &= ~8;
                entry->flag4 &= ~0x40;
                entry->state = 1;
                break;
            }
            animPoseSetAnim(entry->animPoseId, "A_1", true);
            markBlockCollected(entry);
            if (entry->interactScript != NULL)
                mobjRunEvent(entry, entry->interactScript);
            else
            {
                ItemEntry * coin = dispenseCoin(entry);
                entry->workCounter = 216;
                entry->coinsDispensed = 1;
                setBlockItemGravity(coin);
            }
            entry->state++;
            entry->flag0 &= ~8;
            break;
        case 1:
            if (entry->workCounter > 0)
                entry->workCounter--;
            // After timeout, the next hit finishes the block.
            if (entry->workCounter <= 0)
                entry->coinsDispensed = 999;
            if (entry->flag0 & 8)
            {
                ItemEntry * coin = dispenseCoin(entry);
                entry->coinsDispensed++;
                setBlockItemGravity(coin);
                entry->flag0 &= ~8;
                animPoseSetAnim(entry->animPoseId, "A_1", true);
                if (entry->coinsDispensed >= 1000)
                    entry->state = 20;
            }
            break;
        case 20:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            animPoseSetAnim(entry->animPoseId, "S_2", true);
            entry->state = 90;
            break;
        case 90:
            if (entry->flag0 & 8)
            {
                blockHit(entry);
                spsndSFXOn_3D("SFX_MOBJ_BLOCK_STRIKE1", &entry->pos);
                animPoseSetAnim(entry->animPoseId, "A_3", true);
                entry->flag0 &= ~8;
                entry->state++;
            }
            break;
        case 91:
            if (!(entry->flag0 & 8))
            {
                entry->state = 90;
                break;
            }
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            animPoseSetAnim(entry->animPoseId, "S_2", true);
            entry->flag0 &= ~8;
            entry->state = 90;
            break;
    }
    return 0;
}

void fn_8002DEA8();

static inline void breakBlockByModel(MobjEntry * entry)
{
    s32 count = ((s32) (entry->objSize.z / 25.0f) + 1) >> 1;
    f32 x = entry->pos.x;
    f32 y = 12.5f + entry->pos.y;
    f32 halfDepth = entry->objSize.z * 0.5f;
    f32 z = entry->pos.z + halfDepth - 12.5f;
    f32 spacing = entry->objSize.z / count;
    if (entry->flag4 & 0x100)
    {
        for (s32 i = 0; i < count; i++)
            fn_800CB170(9, x, y, z - spacing * i);
    }
    else if (!strcmp(animPoseGetAnimBaseDataPtr(entry->animPoseId)->modelName, "MOBJ_r_block_red"))
    {
        for (s32 i = 0; i < count; i++)
            fn_800CB170(14, x, y, z - spacing * i);
    }
    else
    {
        for (s32 i = 0; i < count; i++)
            fn_800CB170(8, x, y, z - spacing * i);
    }
}

s32 fn_800F72A0(MobjEntry * entry)
{
    marioGetPtr();
    switch (entry->state)
    {
        case 0:
            if (!(entry->flag0 & 8))
                break;
            if ((entry->flag4 & 0x80) && (entry->flag4 & 0x40))
            {
                markBlockCollected(entry);
                mobjDelete(entry->instanceName);
                break;
            }
            if (entry->unknown_0x250 == 0x40000000 || (entry->flag4 & 0x40))
            {
                blockHit(entry);
                entry->savedFlags = entry->flag0 & 0x8000;
                entry->flag0 &= ~0x8000;
                animPoseSetAnim(entry->animPoseId, "A_1", true);
                if (!(entry->flag4 & 0x40))
                    spsndSFXOn_3D("SFX_MOBJ_BLOCK_STRIKE1", &entry->pos);
                entry->flag4 &= ~0x40;
                entry->state = 5;
                break;
            }
            mobjRunEvent(entry, entry->interactScript);
            markBlockCollected(entry);
            entry->state = 10;
            break;
        case 5:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            entry->flag0 |= entry->savedFlags;
            animPoseSetAnim(entry->animPoseId, "S_1", true);
            entry->flag0 &= ~8;
            entry->state = 0;
            break;
        case 10:
            if (pouchCheckPixlSelected(0xe5))
                spsndSFXOn_3D("SFX_P_PIKYO_BREAK_BLOCK1", &entry->pos);
            else
                spsndSFXOn_3D("SFX_MOBJ_BLOCK_BREAK1", &entry->pos);
            if (entry->flag4 & 0x1000)
                spsndSFXOn_3D("SFX_P_TAMARA_SHOT_BLOCK1", &entry->pos);
            if (entry->joints[0].hitObj != NULL)
                entry->joints[0].hitObj->flags |= 1;
            if (entry->joints[1].hitObj != NULL)
                entry->joints[1].hitObj->flags |= 1;
            breakBlockByModel(entry);
            blockHit(entry);
            entry->state = 99;
            break;
        case 99:
            mobjDelete(entry->instanceName);
            fn_8002DEA8();
            break;
    }
    return 0;
}

s32 fn_800F76E0(MobjEntry * entry)
{
    switch (entry->state)
    {
        case 0:
            if (!(entry->flag0 & 8))
                break;
            entry->flag0 &= ~0x100;
            animPoseSetAnim(entry->animPoseId, "A_1", true);
            spsndSFXOn_3D("SFX_MOBJ_BLOCK_STRIKE1", &entry->pos);
            if (entry->interactScript != NULL)
                mobjRunEvent(entry, entry->interactScript);
            entry->state++;
            break;
        case 1:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            animPoseSetAnim(entry->animPoseId, "S_1", true);
            entry->flag0 &= ~8;
            entry->state = 0;
            break;
    }
    return 0;
}

s32 fn_800F77CC(MobjEntry * entry)
{
    MarioWork * mario = marioGetPtr();
    switch (entry->state)
    {
        case 0:
            if (!(entry->flag0 & 8))
                break;
            if (mario->miscFlags & 0x100)
            {
                entry->flag0 &= ~8;
                break;
            }
            entry->flag0 &= ~0x100;
            spsndSFXOn_3D("SFX_MOBJ_BEAN_GROW1", &entry->pos);
            animPoseSetAnim(entry->animPoseId, "A_1", true);
            if (entry->interactScript != NULL)
                mobjRunEvent(entry, entry->interactScript);
            markBlockCollected(entry);
            entry->state++;
            break;
        case 1:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            animPoseSetAnim(entry->animPoseId, "S_1", true);
            entry->flag0 &= ~8;
            entry->state = 99;
            break;
        case 99:
            if (!(entry->flag0 & 8))
                break;
            animPoseSetAnim(entry->animPoseId, "A_1", true);
            spsndSFXOn_3D("SFX_MOBJ_BLOCK_STRIKE1", &entry->pos);
            entry->state++;
            break;
        case 100:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            animPoseSetAnim(entry->animPoseId, "S_1", true);
            entry->flag0 &= ~8;
            entry->state = 99;
            break;
    }
    return 0;
}

s32 fn_800F799C(MobjEntry * entry)
{
    switch (entry->state)
    {
        case 0:
        {
            if (!(entry->flag0 & 8))
                break;
            MarioWork * mario = marioGetPtr();
            if (mario->hitObjRide != NULL)
            {
                s32 i;
                for (i = 0; i < 3; i++)
                {
                    if (entry->joints[i].hitObj != NULL &&
                        !strcmp(hitGetName(mario->hitObjRide), hitGetName(entry->joints[i].hitObj)))
                        break;
                }
                if (i < 3)
                {
                    entry->flag0 &= ~8;
                    break;
                }
            }
            spsndSFXOn_3D("SFX_MOBJ_ROLL_BLOCK_STRIKE1", &entry->pos);
            if (entry->flag0 & 0x200)
                animPoseSetAnim(entry->animPoseId, "A_1", true);
            else
                animPoseSetAnim(entry->animPoseId, "A_2", true);
            entry->rotation.y = 0.0f;
            if (entry->interactScript != NULL)
                mobjRunEvent(entry, entry->interactScript);
            entry->state++;
            break;
        }
        case 1:
        {
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            animPoseSetAnim(entry->animPoseId, "S_1", true);
            bool restoreAttr = false;
            for (s32 i = 0; i < 3; i++)
            {
                if (entry->joints[i].hitObj != NULL && (entry->joints[i].hitObj->attr & 0x10000000))
                    restoreAttr = true;
            }
            mobjHitEntry(entry, 0);
            if (entry->flag0 & 0x200)
            {
                entry->flag0 &= ~0x200;
                entry->flag0 |= 0x400;
                entry->rotation.y = 270.0f;
                hitDelete(entry->joints[1].name);
                entry->joints[1].hitObj = NULL;
            }
            else
            {
                entry->flag0 &= ~0x400;
                entry->flag0 |= 0x200;
                hitDelete(entry->joints[0].name);
                entry->joints[0].hitObj = NULL;
            }
            if (restoreAttr)
                fn_8002D604(entry->instanceName, 0x10000000);
            if (entry->collectedVar)
            {
                if (entry->collectedVar != -1)
                {
                    if (evtGetValue(NULL, entry->collectedVar))
                        evtSetValue(NULL, entry->collectedVar, 0);
                    else
                        evtSetValue(NULL, entry->collectedVar, 1);
                }
            }
            else if (swCoinGet(entry->coinId))
                swCoinClear(entry->coinId);
            else
                swCoinSet(entry->coinId);
            entry->flag0 &= ~8;
            entry->state = 0;
            break;
        }
    }
    return 0;
}

s32 fn_800F7C50(MobjEntry * entry)
{
    const char * model;
    switch (entry->state)
    {
        case 0:
            if (!(entry->flag0 & 8))
                break;
            entry->flag0 &= ~0x100;
            model = mobjGetModelName(entry);
            if (!strcmp(model, "MOBJ_at_sui_b") || !strcmp(model, "MOBJ_p_b_sui_block"))
                spsndSFXOn_3D("SFX_MOBJ_BLUE_SWITCH1", &entry->pos);
            animPoseSetAnim(entry->animPoseId, "A_1", true);
            if (entry->interactScript != NULL)
                mobjRunEvent(entry, entry->interactScript);
            entry->state++;
            break;
        case 1:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            animPoseSetAnim(entry->animPoseId, "S_1", true);
            entry->flag0 &= ~8;
            entry->state = 0;
            model = mobjGetModelName(entry);
            if (!strcmp(model, "MOBJ_at_sui_b") || !strcmp(model, "MOBJ_p_b_sui_block"))
                effMapBlockDelEntry(entry->pos.x, 12.5f + entry->pos.y, entry->pos.z, 1.0f, 1);
            else
                effMapBlockDelEntry(entry->pos.x, 12.5f + entry->pos.y, entry->pos.z, 1.0f, 0);
            model = mobjGetModelName(entry);
            if (!strcmp(model, "MOBJ_at_sui_b") || !strcmp(model, "MOBJ_p_b_sui_block"))
                mobjDelete(entry->instanceName);
            break;
    }
    return 0;
}

s32 fn_800F7E34(MobjEntry * entry)
{
    (void) entry;
    return 0;
}

static inline void setActiveAnim(MobjEntry * entry)
{
    switch (entry->animIndex)
    {
        case 0:
            animPoseSetAnim(entry->animPoseId, "A_1", true);
            break;
        case 1:
            animPoseSetAnim(entry->animPoseId, "A_2", true);
            break;
        case 2:
            animPoseSetAnim(entry->animPoseId, "A_3", true);
            break;
        case 3:
            animPoseSetAnim(entry->animPoseId, "A_4", true);
            break;
    }
}

static inline void setIdleAnim(MobjEntry * entry)
{
    switch (entry->animIndex)
    {
        case 0:
            animPoseSetAnim(entry->animPoseId, "S_1", true);
            break;
        case 1:
            animPoseSetAnim(entry->animPoseId, "S_2", true);
            break;
        case 2:
            animPoseSetAnim(entry->animPoseId, "S_3", true);
            break;
        case 3:
            animPoseSetAnim(entry->animPoseId, "S_4", true);
            break;
    }
}

s32 fn_800F7E3C(MobjEntry * entry)
{
    switch (entry->state)
    {
        case 0:
            if (entry->flag0 & 8)
            {
                setActiveAnim(entry);
                if (entry->interactScript != NULL)
                    mobjRunEvent(entry, entry->interactScript);
                entry->state++;
            }
            break;

        case 1:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            entry->animIndex = (entry->animIndex + 1) % 4;
            setIdleAnim(entry);
            entry->flag0 &= ~8;
            entry->state = 0;
            break;
    }
    return 0;
}

EffEntry * fn_800B7874(s32 type, f32 x, f32 y, f32 z);
void fn_80133340();

s32 fn_800F8028(MobjEntry * entry)
{
    MarioWork * mario = marioGetPtr();
    switch (entry->state)
    {
        case 0:
        {
            if (!(entry->flag0 & 8))
                break;
            if (mario->motionId == MOT_THUDLEY_AIR)
            {
                entry->flag0 &= ~8;
                break;
            }
            marioDropCatch();
            spsndSFXOn_3D("SFX_MAP_GRAVITY_CHANGE1", &entry->pos);
            Vec3 pos = entry->pos;
            pos.y += 15.0f;
            fn_800B7874(11, pos.x, pos.y, pos.z);
            mobjRunEvent(entry, entry->interactScript);
            if (entry->collectedVar && entry->collectedVar != -1)
                evtSetValue(NULL, entry->collectedVar, 1);
            spsndSFXOn_3D("SFX_MAP_GRAVITY_CHANGE2", &entry->pos);
            const char * map = gp->mapName;
            // These rooms flip vertically. Other rooms turn gravity by a quarter turn.
            if (!strcmp(map, "sp4_08") || !strcmp(map, "sp4_11") || !strcmp(map, "sp4_16"))
            {
                animPoseSetAnim(entry->animPoseId, "A_1", true);
                entry->state = 10;
            }
            else
            {
                switch (marioGetGravity())
                {
                    case 0:
                        animPoseSetAnim(entry->animPoseId, "A_1", true);
                        break;
                    case 2:
                        animPoseSetAnim(entry->animPoseId, "A_2", true);
                        break;
                    case 1:
                        animPoseSetAnim(entry->animPoseId, "A_3", true);
                        break;
                    case 3:
                        animPoseSetAnim(entry->animPoseId, "A_4", true);
                        break;
                }
                entry->state = 20;
            }
            entry->workCounter = 0;
            break;
        }
        case 10:
            if (++entry->workCounter > 10)
            {
                entry->workCounter = 0;
                marioCtrlOff();
                camGetPtr(11)->flag |= 0x4000;
                entry->state++;
            }
            break;
        case 11:
            if (marioGetGravity() == 0)
                mario->pivotPoint.y = marioGetHeight() / 2.0f;
            else
                mario->pivotPoint.y = -marioGetHeight() / 2.0f;
            mario->axisRotation.x = intplGetValue(11, 0.0f, 180.0f, entry->workCounter++, 60);
            if (entry->workCounter <= 60)
                break;
            mario->pivotPoint.y = 0.0f;
            mario->axisRotation.x = 0.0f;
            if (marioGetGravity() == 0)
            {
                marioSetGravity(1);
                mario->position.y += marioGetHeight();
            }
            else
            {
                marioSetGravity(0);
                mario->position.y -= marioGetHeight();
            }
            marioCtrlOn();
            fn_80133340();
            camGetPtr(11)->flag &= ~0x4000;
            entry->state = 30;
            break;
        case 20:
            if (++entry->workCounter > 10)
            {
                entry->workCounter = 0;
                marioCtrlOff();
                camGetPtr(11)->flag |= 0x4000;
                entry->state++;
            }
            break;
        case 21:
            switch (marioGetGravity())
            {
                case 0:
                    mario->pivotPoint.y = marioGetHeight() / 2.0f;
                    break;
                case 2:
                    mario->pivotPoint.x = marioGetHeight() / 2.0f;
                    break;
                case 1:
                    mario->pivotPoint.y = -marioGetHeight() / 2.0f;
                    break;
                case 3:
                    mario->pivotPoint.x = -marioGetHeight() / 2.0f;
                    break;
            }
            if (mario->dispDirectionCurrent < 90.0)
                mario->axisRotation.z = intplGetValue(11, 0.0f, -90.0f, entry->workCounter++, 30);
            else
                mario->axisRotation.z = intplGetValue(11, 0.0f, 90.0f, entry->workCounter++, 30);
            if (entry->workCounter <= 30)
                break;
            mario->pivotPoint.x = 0.0f;
            mario->pivotPoint.y = 0.0f;
            mario->axisRotation.z = 0.0f;
            switch (marioGetGravity())
            {
                case 0:
                    mario->dispDirectionCurrent = 180.0f - mario->dispDirectionCurrent;
                    mario->dispDirectionTarget = mario->dispDirectionCurrent;
                    mario->position.x -= marioGetHeight() / 2.0f;
                    mario->position.y += marioGetHeight() / 2.0f;
                    marioSetGravity(2);
                    break;
                case 2:
                    mario->position.x += marioGetHeight() / 2.0f;
                    mario->position.y += marioGetHeight() / 2.0f;
                    marioSetGravity(1);
                    break;
                case 1:
                    mario->dispDirectionCurrent = 180.0f - mario->dispDirectionCurrent;
                    mario->dispDirectionTarget = mario->dispDirectionCurrent;
                    mario->position.x += marioGetHeight() / 2.0f;
                    mario->position.y -= marioGetHeight() / 2.0f;
                    marioSetGravity(3);
                    break;
                case 3:
                    mario->position.x -= marioGetHeight() / 2.0f;
                    mario->position.y -= marioGetHeight() / 2.0f;
                    marioSetGravity(0);
                    break;
            }
            marioCtrlOn();
            fn_80133340();
            camGetPtr(11)->flag &= ~0x4000;
            entry->state = 30;
            break;
        case 30:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            animPoseSetAnim(entry->animPoseId, "S_1", true);
            entry->flag0 &= ~8;
            entry->state = 0;
            break;
    }
    return 0;
}

s32 fn_800F861C(MobjEntry * entry)
{
    switch (entry->state)
    {
        case 0:
            setIdleAnim(entry);
            entry->state++;
            break;

        case 1:
            if (entry->flag0 & 8)
            {
                mobjRunEvent(entry, entry->interactScript);
                setActiveAnim(entry);
                entry->state++;
            }
            break;

        case 2:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            entry->flag0 &= ~8;
            entry->state = 0;
            break;
    }
    return 0;
}

void fn_8002DD78(MobjEntry * entry);

s32 evt_mobj_blk(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 kind; // Low 12 bits after type 2 is remapped to the question block.
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    f32 x = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    s32 item = evtGetValue(script, args[5]);
    EvtScriptCode * event = (EvtScriptCode *) evtGetValue(script, args[6]);
    s32 collected = (s32) args[7];
    if (func_8012dab0())
        return EVT_RET_CONTINUE;

    const char * model;
    switch (type & 0xfff)
    {
        case 0:
            if (type & 0x4000)
                model = "MOBJ_tik_r_block";
            else
                model = "MOBJ_r_block";
            break;
        case 1:
            if (type & 0x4000)
                model = "MOBJ_tik_hatena_block";
            else
                model = "MOBJ_hatena_block";
            break;
        case 2:
            if (type & 0x4000)
                model = "MOBJ_tik_r_hatena_block";
            else
                model = "MOBJ_r_hatena_block";
            type = (type & ~0xfff) | 1;
            break;
        case 3:
            if (type & 0x4000)
                model = "MOBJ_tik_10Count_block";
            else
                model = "MOBJ_10Count_block";
            break;
        case 4:
            model = "MOBJ_su_block";
            break;
        case 6:
            model = "MOBJ_damar_block";
            break;
        case 7:
            model = "MOBJ_r_block_red";
            break;
        case 5:
            model = "MOBJ_mame_renga";
            break;
        case 8:
        case 9:
            model = "MOBJ_pera_r_block";
            break;
        case 10:
        case 11:
            model = "MOBJ_pera_hatena_block";
            break;
        case 12:
        case 13:
            model = "MOBJ_p_b_sui_block";
            break;
        case 14:
        case 15:
            model = "MOBJ_p_r_sui_block";
            break;
        case 16:
        case 17:
            model = "MOBJ_Roll_block";
            break;
        case 18:
            model = "MOBJ_RedSwitchBlock01";
            break;
        case 19:
            model = "MOBJ_RedSwitchBlock02";
            break;
        case 20:
            model = "MOBJ_RedSwitchBlock03";
            break;
        case 21:
            model = "MOBJ_RedSwitchBlock04";
            break;
        case 22:
            model = "MOBJ_nage_block";
            break;
        case 23:
            model = "MOBJ_stg5_block";
            break;
        case 24:
            model = "MOBJ_at_sui_r";
            break;
        case 25:
            model = "MOBJ_at_sui_b";
            break;
        case 26:
            model = "MOBJ_zyu_sui_a";
            break;
        case 27:
            model = "MOBJ_zyu_sui_b";
            break;
        case 28:
        case 29:
        case 30:
        case 31:
            model = "MOBJ_stg8_sui_block";
            break;
        default:
            __assert2(__FILE__, 3834, "0", "おかしい");
    }

    char variant[128];
    switch (type & 0xfff)
    {
        case 9:
        case 12:
        case 13:
        case 25:
            break;
        default:
            if (strncmp(gp->mapName, "ta", strlen("ta")) == 0)
            {
                sprintf(variant, "%s_STG3", model);
                model = variant;
            }
            break;
    }
    if (!animGroupBaseAsync(model, 0, NULL))
        return EVT_RET_BLOCK_WEAK;

    mobjEntry(name, model);
    MobjEntry * entry = mobjNameToPtr(name);
    if (type & 0x4000)
        entry->flag4 |= 0x100;
    type &= ~0x4000;
    mobjSetPosition(name, x, y, z);
    entry->flag4 |= 0x20;
    kind = type & 0xfff;
    if (kind == 6)
        entry->flag4 |= 0x80;
    switch (kind)
    {
        case 0:
        case 7:
            fn_8002DD78(entry);
            break;
    }
    if (type & 0x8000)
        entry->flag0 |= 0x100;
    switch (kind)
    {
        case 0:
        case 6:
        case 7:
        case 8:
        case 9:
            entry->updateFunction = fn_800F72A0;
            entry->flag0 |= 0x6200000;
            break;
        case 1:
        case 10:
        case 11:
            entry->updateFunction = fn_800F64A8;
            entry->flag4 |= 0x400;
            entry->flag0 |= 0x6000000;
            break;
        case 3:
            entry->updateFunction = fn_800F6DF8;
            break;
        case 4:
            entry->updateFunction = fn_800F76E0;
            break;
        case 5:
            entry->updateFunction = fn_800F77CC;
            break;
        case 12:
        case 13:
        case 14:
        case 15:
        case 18:
        case 19:
        case 20:
        case 21:
            entry->updateFunction = fn_800F7C50;
            break;
        case 16:
        case 17:
            entry->updateFunction = fn_800F799C;
            break;
        case 22:
            entry->updateFunction = fn_800F7E34;
            entry->flag0 |= 0x10000000;
            entry->flag0 |= 0x20;
            break;
        case 23:
            entry->updateFunction = fn_800F7E3C;
            entry->animIndex = 0;
            break;
        case 24:
        case 25:
            entry->updateFunction = fn_800F7C50;
            entry->flag4 |= 0x400;
            break;
        case 26:
        case 27:
            entry->updateFunction = fn_800F8028;
            break;
        case 28:
        case 29:
        case 30:
        case 31:
            entry->updateFunction = fn_800F861C;
            entry->animIndex = kind - 28;
            break;
    }
    switch (kind)
    {
        case 8:
        case 10:
        case 12:
        case 14:
        case 16:
        case 26:
        case 27:
            entry->flag0 |= 0x200;
            mobjHitEntry(entry, 0);
            hitDelete(entry->joints[0].name);
            entry->joints[0].hitObj = NULL;
            break;
        case 9:
        case 11:
        case 13:
        case 15:
        case 17:
            entry->flag0 |= 0x400;
            entry->rotation.y = 270.0f;
            mobjHitEntry(entry, 0);
            hitDelete(entry->joints[1].name);
            entry->joints[1].hitObj = NULL;
            break;
    }
    entry->interactScript = event;
    entry->flag0 |= 4;
    entry->flag0 |= 0xe9100000;
    entry->flag4 |= 1;
    entry->collectedVar = collected;
    entry->state = 0;
    switch (kind)
    {
        case 26:
        case 27:
            entry->flag0 &= 0x10fffff;
            break;
    }
    switch (kind)
    {
        case 7:
            entry->flag0 &= 0xfffff;
            entry->flag0 |= 0xa300000;
            break;
    }
    entry->item = item;
    mobjCalcMtx(entry);
    animPoseSetAnim(entry->animPoseId, "S_1", true);
    entry->coinId = swGetCoinId();
    if (collected != -1 &&
        ((collected && evtGetValue(script, collected)) || swCoinGet(entry->coinId)))
    {
        entry->flag0 &= ~0x100;
        switch (kind)
        {
            case 0:
            case 6:
            case 7:
            case 8:
            case 9:
                mobjDelete(name);
                break;
            case 1:
                animPoseSetAnim(entry->animPoseId, "S_2", true);
                entry->state = 90;
                break;
            case 3:
                animPoseSetAnim(entry->animPoseId, "S_2", true);
                entry->state = 90;
                break;
            case 10:
            case 11:
                animPoseSetAnim(entry->animPoseId, "S_2", true);
                entry->state = 90;
                break;
            case 4:
                animPoseSetAnim(entry->animPoseId, "S_1", true);
                entry->state = 0;
                break;
            case 5:
            case 14:
            case 15:
            case 18:
            case 19:
            case 20:
            case 21:
                animPoseSetAnim(entry->animPoseId, "S_1", true);
                entry->state = 99;
                break;
            case 12:
            case 13:
                mobjDelete(name);
                break;
            case 16:
                mobjHitEntry(entry, 0);
                entry->flag0 &= ~0x200;
                entry->flag0 |= 0x400;
                entry->rotation.y = 270.0f;
                hitDelete(entry->joints[1].name);
                entry->joints[1].hitObj = NULL;
                break;
            case 17:
                mobjHitEntry(entry, 0);
                entry->flag0 &= ~0x400;
                entry->flag0 |= 0x200;
                entry->rotation.y = 0.0f;
                hitDelete(entry->joints[0].name);
                entry->joints[0].hitObj = NULL;
                break;
        }
    }
    return EVT_RET_CONTINUE;
}

void fn_801555FC(s32 arg);
void fn_800AD174(s32 type, f32 x, f32 y, f32 z, f32 scale);
bool fn_8012AA30();
bool fn_8016FBD4();
EffEntry * fn_800AF42C(s32 arg);
bool fn_800AF4AC(EffEntry * effect);

extern EvtScriptCode lbl_803DBC84[];

s32 mobj_eria_block(MobjEntry * entry)
{
    MarioWork * mario = marioGetPtr();
    switch (entry->state)
    {
        case 0:
            if (!(entry->flag0 & 8))
                break;
            if (mario->caught.mobj != NULL)
            {
                entry->flag0 &= ~8;
                break;
            }
            fn_801555FC(8);
            marioKeyOff();
            if (camCheck3d(marioGetPtr()->camId))
            {
                fn_800582EC(marioGetPtr()->camId, 1);
                spsndSFXOn("SFX_SYS_2D1");
            }
            entry->flag0 &= ~0x100;
            spsndSFXOn_3D("SFX_MOBJ_AREA_BLOCK_STRIKE1", &entry->pos);
            fn_800AD174(0, entry->pos.x, 95.0f + entry->pos.y, entry->pos.z, 1.0f);
            entry->workCounter = 0;
            animPoseSetAnim(entry->animPoseId, "A_1", true);
            spsndSFX_flagOn((u32) spsndSFXOn("SFX_EVT_MAP_CLEAR1"), 0x204);
            blockHit(entry);
            entry->clearEventId = evtEntry(lbl_803DBC84, 0, 0)->id;
            entry->state++;
            break;
        case 1:
            entry->workCounter++;
            if (!fn_8012AA30() && !(mario->miscFlags & 0x800000))
            {
                if (mario->hitObjRide == NULL || fn_8016FBD4())
                    break;
                marioChgPose("I_2");
                mario->dispFlags |= 2;
            }
            entry->clearEffect = fn_800AF42C(0);
            entry->state++;
            break;
        case 2:
            if (++entry->workCounter > 180 && fn_800AF4AC(entry->clearEffect))
            {
                spsndSFXOn("SFX_EVT_MAP_CLEAR_MOJI1");
                entry->state++;
            }
            break;
        case 3:
            if (++entry->workCounter >= 600 && !evtCheckID(entry->clearEventId))
            {
                if (entry->interactScript != NULL)
                    mobjRunEvent(entry, entry->interactScript);
                entry->state++;
            }
            break;
        case 4:
            break;
        case 99:
            mobjDelete(entry->instanceName);
            break;
    }
    return 0;
}

s32 evt_mobj_eria_block(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    EvtScriptCode * event = (EvtScriptCode *) evtGetValue(script, args[4]);
    s32 collected = (s32) args[5];
    const char * model = "MOBJ_eria_block";
    if (!animGroupBaseAsync(model, 0, NULL))
        return EVT_RET_BLOCK_WEAK;

    mobjEntry(name, model);
    MobjEntry * entry = mobjNameToPtr(name);
    mobjSetPosition(name, x, y, z);
    entry->updateFunction = mobj_eria_block;
    entry->interactScript = event;
    entry->flag0 |= 4;
    entry->collectedVar = collected;
    entry->flag0 |= 0x1000000;
    entry->state = 0;
    entry->flag0 |= 0x40;
    entry->flag4 |= 0x400;
    mobjCalcMtx(entry);
    animPoseSetAnim(entry->animPoseId, "S_1", true);
    if (collected && evtGetValue(script, collected))
        mobjDelete(name);
    return EVT_RET_CONTINUE;
}

// evt_mobj_fire_block allocates this work area and asserts numFire < 16.
typedef struct
{
/* 0x000 */ s32 unknown_0x0;
/* 0x004 */ f32 speed;
/* 0x008 */ f32 angle;
/* 0x00C */ s32 count;
/* 0x010 */ s32 poseIds[16];
/* 0x050 */ Vec3 positions[16];
/* 0x110 */ bool rotating[16];
/* 0x120 */ bool rotateX[16];
/* 0x130 */ f32 rotations[16];
/* 0x170 */ s32 trailId;
} FireBarWork;
SIZE_ASSERT(FireBarWork, 0x174)

void fn_800F9404(s32 cameraId, void * param);
void fn_800F9728(s32 cameraId, void * param);
BOOL fn_8012A634();
BOOL fn_80157E3C();
void fn_8005F998(GXColor color);
void fn_8005F714(s32 id, Mtx34 mtx, f32 value);

void fn_800F9404(s32 cameraId, void * param)
{
    (void) cameraId;
    MobjEntry * entry = (MobjEntry *) param;
    FireBarWork * work = (FireBarWork *) entry->userWork;
    Mtx34 base, rotation, model, spin;
    PSMTXTrans(base, entry->pos.x, 12.5f + entry->pos.y, entry->pos.z);
    PSMTXRotRad(DEG_TO_RAD(work->angle), rotation, 'z');
    PSMTXConcat(base, rotation, base);
    for (s32 i = 0; i < work->count; i++)
    {
        PSMTXTrans(model, 0.0f, 18.0f * i, 25.0f + i);
        PSMTXConcat(base, model, model);
        if (work->rotateX[i])
        {
            PSMTXRotRad(DEG_TO_RAD(work->rotations[i]), spin, 'x');
            PSMTXConcat(model, spin, model);
        }
        else
        {
            PSMTXRotRad(DEG_TO_RAD(work->rotations[i]), spin, 'y');
            PSMTXConcat(model, spin, model);
        }
        PSMTXRotRad(DEG_TO_RAD(gp->frameCounter * 10), spin, 'z');
        PSMTXConcat(model, spin, model);
        animPoseMain(work->poseIds[i]);
        animPoseDrawMtx(work->poseIds[i], model, 1, 0.0f, 2.0f);
        animPoseDrawMtx(work->poseIds[i], model, 2, 0.0f, 2.0f);
        animPoseDrawMtx(work->poseIds[i], model, 3, 0.0f, 2.0f);
        work->positions[i].x = model[0][3];
        work->positions[i].y = model[1][3];
        work->positions[i].z = model[2][3];

        if (work->rotating[i])
        {
            work->rotations[i] += 5.0f;
            if (work->rotations[i] >= 120.0f)
                work->rotating[i + 1 < work->count ? i + 1 : 0] = true;
            if (work->rotations[i] >= 360.0f)
            {
                work->rotations[i] = 0.0f;
                work->rotating[i] = false;
                work->rotateX[i] = (bool) (1 - work->rotateX[i]);
            }
        }
    }
}

static inline void resetTrailColor()
{
    GXColor white = {255, 255, 255, 255};
    fn_8005F998(white);
}

static inline GXColor fireTrailColor(s32 tint, s32 alpha)
{
    GXColor color = {255, (u8) tint, (u8) tint, (u8) alpha};
    return color;
}

void fn_800F9728(s32 cameraId, void * param)
{
    MobjEntry * entry = (MobjEntry *) param;
    FireBarWork * work = (FireBarWork *) entry->userWork;
    Mtx34 facing, model, depth, scale, rotation;
    f32 x = entry->pos.x;
    f32 y = 12.5f + entry->pos.y;
    f32 z = entry->pos.z;
    PSMTXRotRad(DEG_TO_RAD(-camGetPtr(cameraId)->targetAngle), facing, 'y');
    PSMTXTrans(depth, 0.0f, 0.0f, 10.0f);
    s32 j;
    for (s32 i = 0; i < 10; i++)
    {
        f32 angle = work->angle - i * (2.0f * (work->speed * gp->gameSpeed));
        PSMTXRotRad(DEG_TO_RAD(angle), rotation, 'z');
        f32 scaleFactor = 1.0f;
        PSMTXScale(scale, scaleFactor, scaleFactor, scaleFactor);
        s32 tint = 255 - i * 25;
        s32 alpha = 255 - i * 20;
        if (alpha >= 0)
        {
            fn_8005F998(fireTrailColor(tint, alpha));
            for (j = 0; j < work->count; j++)
            {
                Vec3 pos = {0};
                pos.y = 18.0f * j;
                pos.z = 25.0f + j;
                if (i > j * 10 / work->count)
                    continue;
                PSMTXMultVec(rotation, &pos, &pos);
                pos.x += x;
                pos.y += y;
                pos.z += z;
                facing[0][3] = pos.x;
                facing[1][3] = pos.y;
                facing[2][3] = pos.z;
                PSMTXConcat(facing, depth, model);
                PSMTXConcat(model, scale, model);
                fn_8005F714(work->trailId, model, 0.0f);
            }
        }
    }
    resetTrailColor();
}

s32 mobj_fire_block(MobjEntry * entry)
{
    FireBarWork * work = (FireBarWork *) entry->userWork;
    if (entry->state < 10)
    {
        marioGetPtr();
        if (spmarioGetSystemLevel() == 0)
            work->angle = work->speed * gp->gameSpeed + work->angle;
    }
    MarioWork * mp = marioGetPtr();
    if (spmarioGetSystemLevel() == 0 && mp && fn_8012A634() && marioChkKey() &&
        marioCtrlOnChk() && !fn_80157E3C())
    {
        for (s32 i = 1; i < work->count; i++)
        {
            for (s32 j = 0; j < 3; j++)
            {
                f32 dx = work->positions[i].x - mp->position.x;
                f32 dy = work->positions[i].y - (mp->position.y + j * (fn_80130E40() / 2.0f));
                f32 dz = work->positions[i].z - mp->position.z;
                f32 distance = !camCheck3d(mp->camId) ? sqrtf(dx * dx + dy * dy) :
                               sqrtf(dx * dx + dy * dy + dz * dz);
                if (distance < 10.0f)
                {
                    marioTakeDamage(&work->positions[i], 0, 1);
                    // One hit per update, even if several samples overlap.
                    goto draw;
                }
            }
        }
    }
draw:
    dispEntry(CAM_ID_3D, 7, 0.0f, fn_800F9404, entry);
    dispEntry(CAM_ID_3D, 10, 0.0f, fn_800F9728, entry);
    return 0;
}

s32 fn_8005FB4C(const char * name, const char * anim);

static inline void setFireBlockPos(MobjEntry * entry, f32 x, f32 y, f32 z)
{
    Vec3 pos = {x, y, z};
    entry->pos = pos;
}

s32 evt_mobj_fire_block(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    s32 numFire = evtGetValue(script, args[4]);
    f32 angle = evtGetFloat(script, args[5]);
    f32 speed = evtGetFloat(script, args[6]);
    EvtScriptCode * event = (EvtScriptCode *) evtGetValue(script, args[7]);
    s32 stationary = (s32) args[8];
    if (!animGroupBaseAsync("e_fire_block", 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    if (!animGroupBaseAsync("e_fire_ber", 0, NULL))
        return EVT_RET_BLOCK_WEAK;

    mobjEntry(name, "e_fire_block");
    MobjEntry * entry = mobjNameToPtr(name);
    entry->flag0 |= 6;
    entry->flag0 |= 0x10000;
    setFireBlockPos(entry, x, y, z);
    Vec3 scale = {0.2f, 0.2f, 0.2f};
    entry->scale = scale;
    entry->updateFunction = mobj_fire_block;
    entry->interactScript = event;
    entry->afterInteractScript = NULL;
    entry->collectedVar = stationary;
    entry->state = 0;
    animPoseSetAnim(entry->animPoseId, "fire_block_Z_1", true);
    if (evtGetValue(script, stationary))
        entry->state = 99;
    if (0.0f == speed)
        speed = 1.0f;

    FireBarWork * work = (FireBarWork *) __memAlloc(HEAP_MAP, sizeof(FireBarWork));
    entry->userWork = work;
    memset(work, 0, sizeof(FireBarWork));
    SPM_ASSERT_(4621, numFire < 16, "火の玉おおすぎ")
    work->count = numFire;
    work->unknown_0x0 = 0;
    if (-1.0f == angle)
        work->angle = rand() % 360;
    else
        work->angle = angle;
    work->speed = speed;
    for (s32 i = 0; i < numFire; i++)
    {
        work->poseIds[i] = animPoseEntry("e_fire_ber", 0);
        animPoseSetAnim(work->poseIds[i], "fire_ber_Z_1", true);
        if (i == 0)
            work->rotating[i] = true;
        else
            work->rotating[i] = false;
        animPoseSetMaterialLightFlagOn(work->poseIds[i], 1);
        Vec3 hidden = {0.0f, -100000.0f, 0.0f};
        work->positions[i] = hidden;
        work->rotations[i] = 0.0f;
        work->rotateX[i] = false;
    }
    // Three unreferenced model names follow "A" in the US0 pool. Keep their bytes here
    // until their original use is known. Only "A" is passed as the animation name.
    work->trailId = fn_8005FB4C("map_fireBar", "A"
        "\0MOBJ_ta4_box_1\0MOBJ_ta4_box_2\0MOBJ_ta4_box_3");
    return EVT_RET_CONTINUE;
}

s32 mobj_hip_kui(MobjEntry * entry)
{
    MarioWork * mario = marioGetPtr();
    switch (entry->state)
    {
        case 0:
            if (entry->flag0 & 8)
            {
                if (mario->miscFlags & 0x100)
                    spsndSFXOn_3D("SFX_MOBJ_PALING_PUSH1_UMI", &entry->pos);
                else
                    spsndSFXOn_3D("SFX_MOBJ_PALING_PUSH1", &entry->pos);
                if (strcmp(animPoseGetCurrentAnim(entry->animPoseId)->name, "S_1") == 0)
                    animPoseSetAnim(entry->animPoseId, "A_1", true);
                else
                    animPoseSetAnim(entry->animPoseId, "A_2", true);
                mobjRunEvent(entry, entry->interactScript);
                if (entry->collectedVar)
                    evtSetValue(NULL, entry->collectedVar, 1);
                entry->state++;
            }
            break;

        case 1:
            if (strcmp(animPoseGetCurrentAnim(entry->animPoseId)->name, "A_1") == 0)
                entry->objSize.y = 50.0f * (1.0f - animPoseGetLoopTimes(entry->animPoseId));
            else
                entry->objSize.y = 75.0f * (1.0f - animPoseGetLoopTimes(entry->animPoseId));
            if (entry->objSize.y < 10.0f)
                entry->objSize.y = 10.0f;
            mobjCalcMtx2(entry);
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            if ((s32) evtCheckID(entry->evtId) != 1 && !fn_8016FBD4())
            {
                entry->flag0 &= ~8;
                entry->state++;
            }
            break;

        case 2:
            if ((entry->flag0 & 8) && !fn_8016FBD4())
            {
                mobjRunEvent(entry, entry->afterInteractScript);
                spsndSFXOn_3D("SFX_MOBJ_PALING_BORN1", &entry->pos);
                if (strcmp(animPoseGetCurrentAnim(entry->animPoseId)->name, "A_1") == 0)
                    animPoseSetAnim(entry->animPoseId, "M_1", true);
                else
                    animPoseSetAnim(entry->animPoseId, "M_2", true);
                if (entry->collectedVar)
                    evtSetValue(NULL, entry->collectedVar, 0);
                entry->state++;
            }
            break;

        case 3:
            if (strcmp(animPoseGetCurrentAnim(entry->animPoseId)->name, "M_1") == 0)
            {
                entry->objSize.y = 40.0f * animPoseGetLoopTimes(entry->animPoseId) + 10.0f;
                if (entry->objSize.y > 50.0f)
                    entry->objSize.y = 50.0f;
            }
            else
            {
                entry->objSize.y = 65.0f * animPoseGetLoopTimes(entry->animPoseId) + 10.0f;
                if (entry->objSize.y > 75.0f)
                    entry->objSize.y = 75.0f;
            }
            mobjCalcMtx2(entry);
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            if ((s32) evtCheckID(entry->evtId) != 1)
            {
                if (strcmp(animPoseGetCurrentAnim(entry->animPoseId)->name, "M_1") == 0)
                    animPoseSetAnim(entry->animPoseId, "S_1", true);
                else
                    animPoseSetAnim(entry->animPoseId, "S_2", true);
                entry->flag0 &= ~8;
                entry->state = 0;
            }
            break;

        case 99:
            break;
    }
    return 0;
}

s32 evt_mobj_hip_kui(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    f32 x = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    EvtScriptCode * descend = (EvtScriptCode *) evtGetValue(script, args[5]);
    EvtScriptCode * ascend = (EvtScriptCode *) evtGetValue(script, args[6]);
    s32 state = (s32) args[7];
    if (!animGroupBaseAsync("MOBJ_hip_kui", 0, NULL))
        return EVT_RET_BLOCK_WEAK;

    mobjEntry(name, "MOBJ_hip_kui");
    MobjEntry * entry = mobjNameToPtr(name);
    mobjSetPosition(name, x, y, z);
    entry->updateFunction = mobj_hip_kui;
    entry->interactScript = descend;
    entry->afterInteractScript = ascend;
    entry->flag0 |= 0x2000000;
    entry->flag4 |= 1;
    entry->collectedVar = state;
    entry->state = 0;
    mobjCalcMtx(entry);
    switch (type)
    {
        case 0:
            animPoseSetAnim(entry->animPoseId, "S_1", true);
            entry->objSize.y = 50.0f;
            mobjCalcMtx2(entry);
            break;
        case 1:
            animPoseSetAnim(entry->animPoseId, "S_2", true);
            entry->objSize.y = 75.0f;
            mobjCalcMtx2(entry);
            break;
    }
    if (state && evtGetValue(script, state))
    {
        if (strcmp(animPoseGetCurrentAnim(entry->animPoseId)->name, "S_1") == 0)
        {
            animPoseSetAnim(entry->animPoseId, "A_1", true);
            entry->objSize.y = 10.0f;
            mobjCalcMtx2(entry);
        }
        else
        {
            animPoseSetAnim(entry->animPoseId, "A_2", true);
            entry->objSize.y = 10.0f;
            mobjCalcMtx2(entry);
        }
        entry->state = 2;
    }
    return EVT_RET_CONTINUE;
}

void fn_8015E28C(HitObj * hit, f32 x, f32 y, f32 z);

s32 mobj_kaze(MobjEntry * entry)
{
    KazeWork * work = (KazeWork *) entry->userWork;
    MarioWork * mp = marioGetPtr();
    entry->pos = work->pos;
    mobjCalcMtx(entry);
    PSVECSubtract(&entry->pos, &work->prevPos, &work->delta);
    work->prevPos = entry->pos;
    entry->pos.y += 16.0f;
    entry->scale.x = intplGetValue(11, 0.95f, 1.0f,
                                   (s32) gp->frameCounter + 7 * entry->animPoseId, 40);
    entry->scale.y = entry->scale.x;
    if (entry->joints[1].hitObj)
    {
        if (mp->hitObjRide == entry->joints[1].hitObj)
        {
            mp->unknown_0x134 = work->delta;
            if (work->soundPlayer == (u32) -1)
                work->soundPlayer = (u32) spsndSFXOn_3D("SFX_MAP_RED_WIND1", &entry->pos);
        }
        fn_8015E28C(entry->joints[1].hitObj, work->delta.x, work->delta.y, work->delta.z);
    }
    else if (work->soundPlayer != (u32) -1)
    {
        spsndSFXOff((s32) work->soundPlayer);
        work->soundPlayer = (u32) -1;
    }
    if (work->soundPlayer != (u32) -1)
        spsndSetSfxPlayerPos(work->soundPlayer, &entry->pos);
    return 0;
}

static inline void setKazePos(Vec3 * pos, f32 x, f32 y, f32 z)
{
    Vec3 point = {x, y, z};
    *pos = point;
}

void mobjGetKazePosition(const char * name, f32 * x, f32 * y, f32 * z)
{
    KazeWork * work = (KazeWork *) mobjNameToPtr(name)->userWork;
    *x = work->pos.x;
    *y = work->pos.y;
    *z = work->pos.z;
}

void updateKazePosition(const char * name, f32 x, f32 y, f32 z)
{
    KazeWork * work = (KazeWork *) mobjNameToPtr(name)->userWork;
    Vec3 pos = {x, y, z};
    work->pos = pos;
}

void mobjDeleteKaze(const char * name)
{
    KazeWork * work = (KazeWork *) mobjNameToPtr(name)->userWork;
    if (work->soundPlayer != (u32) -1)
    {
        spsndSFXOff((s32) work->soundPlayer);
        work->soundPlayer = (u32) -1;
    }
    __memFree(HEAP_MAP, work);
    mobjDelete(name);
}

s32 evt_mobj_kaze(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    f32 x = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    if (!animGroupBaseAsync("MOBJ_ta3_kaze_aka", 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    if (!animGroupBaseAsync("MOBJ_ta3_kaze_siro", 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    // All five US0 calls in relF section 5 pass a literal 0 or 1.
    MobjEntry * entry;
    switch (type)
    {
        case 0:
            mobjEntry(name, "MOBJ_ta3_kaze_aka");
            entry = mobjNameToPtr(name);
            break;
        case 1:
            mobjEntry(name, "MOBJ_ta3_kaze_siro");
            entry = mobjNameToPtr(name);
            break;
    }
    mobjSetPosition(name, x, y, z);
    entry->updateFunction = mobj_kaze;
    entry->flag0 |= 4;
    entry->flag4 |= 3;
    entry->state = 0;
    Vec3 scale = {1.2f, 1.2f, 1.2f};
    entry->scale = scale;
    mobjHitEntry(entry, 2);
    entry->flag0 |= 0x200;
    hitDelete(entry->joints[0].name);
    entry->joints[0].hitObj = NULL;
    if (type == 1)
    {
        entry->flag0 |= 0x200;
        hitDelete(entry->joints[1].name);
        entry->joints[1].hitObj = NULL;
    }
    else
        hitObjFlagOn(0, entry->joints[1].name, 2);
    mobjCalcMtx(entry);
    animPoseSetAnim(entry->animPoseId, "S_1", true);

    entry->userWork = __memAlloc(HEAP_MAP, sizeof(KazeWork));
    KazeWork * work = (KazeWork *) entry->userWork;
    memset(work, 0, sizeof(KazeWork));
    setKazePos(&work->pos, x, y, z);
    setKazePos(&work->prevPos, x, y, z);
    Vec3 delta = {0.0f, 0.0f, 0.0f};
    work->delta = delta;
    work->soundPlayer = (u32) -1;
    return EVT_RET_CONTINUE;
}

s32 mobj_save_blk(MobjEntry * entry)
{
    MarioWork * mp = marioGetPtr();
    switch (entry->state)
    {
        case 0:
            if (!(entry->flag0 & 8))
                break;
            if (mp->caught.npc != NULL)
            {
                entry->flag0 &= ~8;
                break;
            }
            if (mp->motionId == MOT_FIRE)
            {
                entry->flag0 &= ~8;
                break;
            }
            marioKeyOff();
            spmarioSystemLevel(1);
            spsndSFXOn_3D("SFX_MOBJ_SAVE_BLOCK1", &entry->pos);
            if (marioGetGravity() == 1)
                animPoseSetAnim(entry->animPoseId, "A_2", true);
            else
                animPoseSetAnim(entry->animPoseId, "A_1", true);
            entry->state++;
            break;

        case 1:
            if (animPoseGetLoopTimes(entry->animPoseId) < 1.0f)
                break;
            animPoseSetAnim(entry->animPoseId, "S_1", true);
            if (entry->interactScript)
            {
                mobjRunEvent(entry, entry->interactScript);
                entry->state++;
            }
            else
                entry->state = 3;
            break;

        case 2:
            if ((s32) evtCheckID(entry->evtId) == 1)
                break;
            entry->evtId = 0;
            entry->state++;
            break;

        case 3:
            mobjRunEvent(entry, entry->afterInteractScript);
            entry->state++;
            break;

        case 4:
            if ((s32) evtCheckID(entry->evtId) == 1)
                break;
            spmarioSystemLevel(0);
            entry->flag0 &= ~8;
            marioKeyOn();
            entry->state = 0;
            break;
    }
    return 0;
}

s32 evt_mobj_save_blk(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    EvtScriptCode * event = (EvtScriptCode *) evtGetValue(script, args[4]);
    const char * model = "MOBJ_save_block";
    if (!animGroupBaseAsync(model, 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    mobjEntry(name, model);
    MobjEntry * entry = mobjNameToPtr(name);
    mobjSetPosition(name, x, y, z);
    entry->updateFunction = mobj_save_blk;
    entry->interactScript = event;
    entry->afterInteractScript = mobj_save_blk_sysevt;
    entry->flag0 |= 0x10004;
    entry->flag0 |= 0x1000000;
    entry->flag4 |= 0x401;
    entry->collectedVar = 0;
    entry->state = 0;
    mobjCalcMtx(entry);
    animPoseSetAnim(entry->animPoseId, "S_1", true);
    return EVT_RET_CONTINUE;
}

}
