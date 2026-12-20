/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/casedrv.h>
#include <spm/evt_case.h>
#include <spm/evt_door.h>
#include <spm/fairy.h>
#include <spm/guide.h>
#include <spm/hitdrv.h>
#include <spm/icondrv.h>
#include <spm/imgdrv.h>
#include <spm/itemdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/mario_motion.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>

extern "C" {

#define DOOR_MAX 16

void fn_80175CAC();
s32 fn_80175CE0();
s32 fn_800E2618(EvtEntry * script, bool isFirstCall);
void fn_800E26C8(DoorDesc * desc);
s32 fn_800E2D40(EvtEntry * script, bool isFirstCall);
s32 fn_800E3218(EvtEntry * script, bool isFirstCall);
s32 fn_800E3468(EvtEntry * script, bool isFirstCall);
s32 fn_800E3504(EvtEntry * script, bool isFirstCall);
s32 fn_800E36B8(EvtEntry * script, bool isFirstCall);
s32 fn_800E3C9C(EvtEntry * script, bool isFirstCall);
extern const char * lbl_803D3340[4];
extern EvtScriptCode lbl_803D16B8[];
extern EvtScriptCode lbl_803D2620[];
extern EvtScriptCode lbl_803D645C[];
extern EvtScriptCode lbl_803D7BF0[];

extern const char * lbl_803D6348[24 * 2];
extern const char * lbl_803D6408[7 * 3];

static EvtDoorWork work;
static EvtDoorWork * wp = &work;

void evtDoorInit()
{
    memset(wp, 0, sizeof(*wp));
}

s32 evt_door_flag_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 mode = args[0];
    if (mode == 0)
        wp->flags &= ~args[1];
    else if (mode == 1)
        wp->flags |= args[1];
    else if (mode == 2)
        evtSetValue(script, args[1], wp->flags);
    return EVT_RET_CONTINUE;
}

s32 fn_800E1208()
{
    return wp->flags & ~0x8c30;
}

s32 fn_800E1220()
{
    return wp->flags & ~0x8030;
}

bool fn_800E1238()
{
    return (wp->flags & 0x20) != 0;
}

bool evtDoorCheckMapDoorDescExists(const char * name)
{
    EvtDoorWork * doorWork = wp;
    s32 i;
    for (i = 0; i < doorWork->map_door_desc_num; i++)
    {
        if (strcmp(doorWork->mapDoorDescs[i].name_l, name) == 0)
            break;
    }
    if (i >= wp->map_door_desc_num)
        return false;
    return (doorWork->mapDoorEnabledMask & (1u << i)) != 0;
}

bool evtDoorCheckMapDoorDescInUnkMask(const char * name)
{
    EvtDoorWork * doorWork = wp;
    s32 i;
    for (i = 0; i < doorWork->map_door_desc_num; i++)
    {
        if (strcmp(doorWork->mapDoorDescs[i].name_l, name) == 0)
            break;
    }
    if (i >= wp->map_door_desc_num)
        return false;
    return (doorWork->mapDoorUnkMask & (1u << i)) != 0;
}

DoorDesc * evtDoorGetActiveDoorDesc()
{
    if (wp->flags & 0x800)
        return wp->activeDoorDesc;
    return NULL;
}

bool fn_800E1398()
{
    return (wp->flags & 0x400) != 0;
}

s32 evt_door_wait_flag(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    if (wp->flags & args[0])
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

static inline void doorPosition(const char * name, Vec3 * out, f32 distance, f32 side, s32 direction,
                                Vec3 * pos, Vec3 * normal)
{
    if (name != NULL)
    {
        hitObjGetPos(name, pos);
        hitObjGetNormal(name, normal);
        if (direction == 1)
            out->x = pos->x + normal->x * distance - normal->z * side;
        else if (direction == -1)
            out->x = pos->x + normal->x * distance + normal->z * side;
        else
            out->x = pos->x + normal->x * distance;
        out->y = marioGetPtr()->position.y;
        if (direction == 1)
            out->z = pos->z + normal->z * distance + normal->x * side;
        else if (direction == -1)
            out->z = pos->z + normal->z * distance - normal->x * side;
        else
            out->z = pos->z + normal->z * distance;
    }
    else
    {
        *out = marioGetPtr()->position;
    }
}

void fn_800E13D4(EvtEntry * script, DoorDesc * desc, Vec3 * closePos, Vec3 * openPos)
{
    (void) script;
    s32 type = desc->type;
    const char * closeName = desc->closeCase1Name;
    const char * openName = desc->openCase1Name;
    mapGetMapObj(desc->name);

    f32 side = 40.0f;
    f32 distance = 40.0f;
    f32 closeDistance = 30.0f;
    if (desc->flags & 2)
    {
        distance = 10.0f;
        side = 5.0f;
        closeDistance = 10.0f;
    }

    Vec3 pos, normal;
    switch (type)
    {
        case 0:
        case 1:
            doorPosition(openName, openPos, distance, side, 1, &pos, &normal);
            doorPosition(closeName, closePos, closeDistance, side, 0, &pos, &normal);
            break;
        case 2:
            doorPosition(openName, openPos, distance, side, -1, &pos, &normal);
            doorPosition(closeName, closePos, closeDistance, side, 0, &pos, &normal);
            break;
        case 3:
            doorPosition(openName, openPos, distance, side, 0, &pos, &normal);
            doorPosition(closeName, closePos, distance, side, 0, &pos, &normal);
            break;
    }
}

s32 evt_door_cmd(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    DoorDesc * desc = (DoorDesc *) evtGetValue(script, args[0]);
    s32 command = evtGetValue(script, args[1]);
    Vec3 closePos = {0.0f, 0.0f, 0.0f};
    Vec3 openPos = {0.0f, 0.0f, 0.0f};

    switch (command)
    {
        case 0:
            evtSetValue(script, args[2], desc->type);
            break;
        case 1:
            evtSetValue(script, args[2], (s32) desc->name);
            evtSetValue(script, args[3], (s32) desc->closeCase1Name);
            evtSetValue(script, args[4], (s32) desc->openCase1Name);
            evtSetValue(script, args[5], (s32) desc->closeCase2Name);
            evtSetValue(script, args[6], (s32) desc->openCase2Name);
            break;
        case 2:
            evtSetValue(script, args[2], (s32) desc->field8_0x20);
            evtSetValue(script, args[3], (s32) desc->field9_0x24);
            evtSetValue(script, args[4], (s32) desc->field10_0x28);
            break;
        case 3:
            evtSetValue(script, args[2], (s32) desc->mapGrpName);
            evtSetValue(script, args[3], (s32) desc->hitGrpName1);
            evtSetValue(script, args[4], (s32) desc->hitGrpName2);
            break;
        case 4:
            fn_800E13D4(script, desc, &closePos, &openPos);
            evtSetValue(script, args[2], (s32) closePos.x);
            evtSetValue(script, args[3], (s32) closePos.y);
            evtSetValue(script, args[4], (s32) closePos.z);
            break;
        case 5:
            fn_800E13D4(script, desc, &closePos, &openPos);
            evtSetValue(script, args[2], (s32) openPos.x);
            evtSetValue(script, args[3], (s32) openPos.y);
            evtSetValue(script, args[4], (s32) openPos.z);
            break;
        case 6:
            evtSetValue(script, args[2], (s32) desc->interactScript);
            break;
        case 7:
            evtSetValue(script, args[2], (s32) desc->initScript);
            evtSetValue(script, args[3], (s32) desc->moveScript);
            break;
        case 8:
            evtSetValue(script, args[2], desc->field2_0x8);
            break;
        case 9:
            evtSetValue(script, args[2], (s32) desc->flags);
            break;
        case 10:
            evtSetValue(script, args[2], (s32) desc->field14_0x38);
            evtSetValue(script, args[3], (s32) desc->field15_0x3c);
            break;
        case 11:
            wp->unknown_0x2d4 = evtGetValue(script, args[2]);
            break;
        case 12:
            evtSetValue(script, args[2], wp->unknown_0x2d4);
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800E1A34(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    MapObj * obj = mapGetMapObj(name);
    if (obj == NULL)
    {
        mapErrorEntry(0, name);
        return EVT_RET_CONTINUE;
    }
    wp->savedMapFlags = obj->flag0;
    return EVT_RET_CONTINUE;
}

s32 fn_800E1A98(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    MapObj * obj = mapGetMapObj(name);
    if (obj == NULL)
    {
        mapErrorEntry(0, name);
        return EVT_RET_CONTINUE;
    }
    obj->flag0 = wp->savedMapFlags;
    return EVT_RET_CONTINUE;
}

static inline void setDoorMaterial(s32 poseId, bool on)
{
    if (on)
        animPoseSetMaterialFlagOn(poseId, 0x20000000);
    else
        animPoseSetMaterialFlagOff(poseId, 0x20000000);
}

static inline void setDoorMaterials(const char ** npcNames, const char ** mobjNames,
                                    const char ** itemNames, bool on)
{
    MarioWork * mp = marioGetPtr();
    if (mp != NULL)
    {
        for (s32 i = 0; i < 5; i++)
        {
            if (mp->animPoseIds[i] != -1)
                setDoorMaterial(mp->animPoseIds[i], on);
        }
    }
    GuideWork * guide = guideGetWork();
    if (guide != NULL)
        setDoorMaterial(guide->animPoseId, on);

    FairyEntry * fairy = fairyGetEntries();
    s32 count = fairyGetNum();
    for (s32 i = 0; i < count; i++, fairy++)
    {
        if (fairy->animPoseId != -1)
            setDoorMaterial(fairy->animPoseId, on);
    }

    if (npcNames != NULL)
    {
        for (; *npcNames != NULL; npcNames++)
        {
            NPCEntry * npc = npcNameToPtr_NoAssert(*npcNames);
            if (npc == NULL)
                continue;
            NPCPart * part = npc->parts;
            if (npc->m_Anim.m_nPoseId != -1)
                setDoorMaterial(npc->m_Anim.m_nPoseId, on);
            for (; part != NULL; part = part->nextPart)
            {
                if (on)
                    part->flag2c &= ~1;
                else
                    part->flag2c |= 1;
                if (part->m_Anim.m_nPoseId != -1)
                    setDoorMaterial(part->m_Anim.m_nPoseId, on);
            }
        }
    }
    if (mobjNames != NULL)
    {
        for (; *mobjNames != NULL; mobjNames++)
        {
            MobjEntry * obj = mobjNameToPtrNoAssert(*mobjNames);
            if (obj != NULL)
                setDoorMaterial(obj->animPoseId, on);
        }
    }
    if (itemNames != NULL)
    {
        for (; *itemNames != NULL; itemNames++)
        {
            ItemEntry * item = itemNameToPtr(*itemNames);
            if (item != NULL)
            {
                if (on)
                    iconFlagOn(item->name, 0x40);
                else
                    iconFlagOff(item->name, 0x40);
            }
        }
    }
}

s32 fn_800E1AFC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    DoorDesc * desc = (DoorDesc *) evtGetValue(script, args[0]);
    s32 on = evtGetValue(script, args[1]);
    marioGetPtr();
    const char ** npcs = desc->npcNameList;
    const char ** objects = desc->mobjNameList;
    const char ** items = desc->itemNameList;
    if (on)
        setDoorMaterials(npcs, objects, items, true);
    else
        setDoorMaterials(npcs, objects, items, false);
    return EVT_RET_CONTINUE;
}

s32 fn_800E1E34(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    DoorDesc * desc = (DoorDesc *) evtGetValue(script, args[0]);
    s32 enable = evtGetValue(script, args[1]);
    const char ** names = desc->npcNameList;
    if (enable)
    {
        if (names != NULL)
        {
            for (; *names != NULL; names++)
            {
                NPCEntry * npc = npcNameToPtr_NoAssert(*names);
                if (npc != NULL)
                    npc->flag8 &= ~0x40000000;
            }
        }
    }
    else
    {
        if (names != NULL)
        {
            for (; *names != NULL; names++)
            {
                NPCEntry * npc = npcNameToPtr_NoAssert(*names);
                if (npc != NULL)
                    npc->flag8 |=  0x40000000;
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800E1EFC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    DoorDesc * desc = (DoorDesc *) evtGetValue(script, args[0]);
    const char ** p;
    const char ** names = desc->npcNameList;
    NPCWork * npcs = npcGetWorkPtr();
    s32 i;
    NPCEntry * npc = npcs->entries;
    memset(wp->savedNpcs, 0, sizeof(wp->savedNpcs));
    s32 count = 0;
    for (i = 0; i < npcs->num; i++, npc++)
    {
        if (!(npc->flag8 & 1) || !(npc->flag8 & 0x400000) || (npc->flag8 & 0x40000000))
            continue;
        if (names != NULL)
        {
            bool found = false;
            for (p = names; *p != NULL; p++)
            {
                NPCEntry * other = npcNameToPtr_NoAssert(*p);
                if (other != NULL && strcmp(npc->name, other->name) == 0)
                    found = true;
            }
            if (found)
                continue;
        }
        npc->flag8 |= 0x40000000;
        // The original loop assumes at most 80 qualifying entries.
        wp->savedNpcs[count++] = npc;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800E2000(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    for (s32 i = 0; i < 80; i++)
    {
        NPCEntry * npc = wp->savedNpcs[i];
        if (npc != NULL && (npc->flag8 & 1))
            npc->flag8 &= ~0x40000000;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800E20FC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    DoorDesc * desc = (DoorDesc *) evtGetValue(script, args[0]);
    s32 enable = evtGetValue(script, args[1]);
    const char ** names = desc->mobjNameList;
    if (enable)
    {
        if (names != NULL)
        {
            for (; *names != NULL; names++)
            {
                MobjEntry * mobj = mobjNameToPtrNoAssert(*names);
                if (mobj != NULL)
                {
                    mobj->flag0 &= ~0x4000;
                    mobjHitOn(mobj->instanceName);
                }
            }
        }
    }
    else
    {
        if (names != NULL)
        {
            for (; *names != NULL; names++)
            {
                MobjEntry * mobj = mobjNameToPtrNoAssert(*names);
                if (mobj != NULL)
                {
                    mobj->flag0 |=  0x4000;
                    mobjHitOff(mobj->instanceName);
                }
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800E21D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    DoorDesc * desc = (DoorDesc *) evtGetValue(script, args[0]);
    s32 enable = evtGetValue(script, args[1]);
    const char ** names = desc->itemNameList;
    if (enable)
    {
        if (names != NULL)
        {
            for (; *names != NULL; names++)
            {
                ItemEntry * item = itemNameToPtr(*names);
                if (item != NULL)
                    item->flags &= ~0x802;
            }
        }
    }
    else
    {
        if (names != NULL)
        {
            for (; *names != NULL; names++)
            {
                ItemEntry * item = itemNameToPtr(*names);
                if (item != NULL)
                    item->flags |=  0x802;
            }
        }

        ItemWork * items = itemGetWork();
        s32 i, j;
        ItemEntry * entry = items->entries;
        for (i = 0; i < items->num; i++, entry++)
        {
            if (!(entry->flags & 1))
                continue;

            DoorDesc * door;
            bool found = false;
            door = wp->doorDescs;
            for (j = 0; j < wp->door_desc_num; j++, door++)
            {
                const char ** list = door->itemNameList;
                if (list == NULL)
                    continue;
                for (; *list != NULL; list++)
                {
                    ItemEntry * item = itemNameToPtr(*list);
                    if (item != NULL && strcmp(entry->name, item->name) == 0)
                    {
                        found = true;
                        break;
                    }
                }
            }
            if (!found && (entry->icon->flags & 0xc0))
                itemDelete(entry->name);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 evt_door_set_active_door_desc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    wp->activeDoorDesc = (DoorDesc *) evtGetValue(script, args[0]);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800E2398
// NOT_DECOMPILED fn_800E23A0
// NOT_DECOMPILED fn_800E23A8

s32 fn_800E2618(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    DoorDesc * desc = wp->doorDescs;
    s32 i;
    for (i = 0; i < wp->door_desc_num; i++, desc++)
    {
        if (strcmp(desc->name, name) == 0)
            break;
    }
    SPM_ASSERT_(1130, i < wp->door_desc_num, "そんな名前のドアはない %s\n", name);
    evtSetValue(script, args[1], (s32) desc);
    return EVT_RET_CONTINUE;
}

void fn_800E26C8(DoorDesc * desc)
{
    MarioWork * mario = marioGetPtr();
    const char * map = gp->mapName;
    if (strcmp(map, "mac_09") == 0 && strcmp(desc->name, "ie_02_doa") == 0 &&
        mario->position.z > 1810.0f && mario->position.z < 1960.0f)
        return;
    if (strcmp(map, "mac_19") == 0 && strcmp(desc->name, "ie_12_doa") == 0 &&
        mario->position.z > -1940.0f && mario->position.z < -1810.0f)
        return;

    Vec3 pos;
    hitObjGetPos(desc->closeCase1Name, &pos);
    mario->position.x = pos.x;
    mario->previousPosition.x = pos.x;
    mario->olderPosition.x = pos.x;
}

// NOT_DECOMPILED fn_800E27D4

s32 evt_door_set_door_descs(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    DoorDesc * desc = (DoorDesc *) evtGetValue(script, args[0]);
    s32 n = evtGetValue(script, args[1]);
    SPM_ASSERT_(1944, n < DOOR_MAX, "登録できません");
    wp->flags &= ~EVT_DOOR_FLAG_DOOR_OPEN;
    wp->doorDescs = desc;
    wp->door_desc_num = n;
    for (s32 i = 0; i < n; i++, desc++)
    {
        s32 count;
        s32 type = CASE_UP;
        if (desc->flags & 2)
            type |= 0x4000;
        s32 lw[16];
        // US0 provides the descriptor in LW(0), as in the enable command.
        lw[0] = (s32) desc;
        if (desc->mapGrpName != NULL)
            mapGrpFlagOn(false, desc->mapGrpName, 1);
        if (desc->hitGrpName1 != NULL)
            hitGrpFlagOn(false, desc->hitGrpName1, 1);
        if (desc->hitGrpName2 != NULL)
            hitGrpFlagOn(false, desc->hitGrpName2, 1);

        const char ** npcNames = desc->npcNameList;
        if (npcNames != NULL)
        {
            for (; *npcNames != NULL; npcNames++)
            {
                NPCEntry * npc = npcNameToPtr_NoAssert(*npcNames);
                if (npc != NULL)
                {
                    npc->flag8 |= 0x40000000;
                    npc->flagC |= 0x1000000;
                    npcFinishFlipInstant(npc);
                    fn_801C90E4(npc);
                }
            }
        }
        const char ** mobjNames = desc->mobjNameList;
        if (mobjNames != NULL)
        {
            for (; *mobjNames != NULL; mobjNames++)
            {
                MobjEntry * mobj = mobjNameToPtrNoAssert(*mobjNames);
                if (mobj != NULL)
                {
                    mobj->flag0 |= 0x4000;
                    mobjHitOff(mobj->instanceName);
                }
            }
        }
        const char ** itemNames = desc->itemNameList;
        if (itemNames != NULL)
        {
            for (; *itemNames != NULL; itemNames++)
            {
                ItemEntry * item = itemNameToPtr(*itemNames);
                if (item != NULL)
                    item->flags |= 0x802;
            }
        }

        count = 0;
        if (desc->closeCase1Name != NULL)
            wp->doorCaseIds[i][count++] =
                evtRunCaseEntry(type, 1, desc->closeCase1Name, NULL, lbl_803D2620, lw);
        if (desc->openCase1Name != NULL)
            wp->doorCaseIds[i][count++] =
                evtRunCaseEntry(type, 1, desc->openCase1Name, NULL, lbl_803D16B8, lw);
        if (desc->closeCase2Name != NULL)
            wp->doorCaseIds[i][count++] =
                evtRunCaseEntry(type, 1, desc->closeCase2Name, NULL, lbl_803D2620, lw);
        if (desc->openCase2Name != NULL)
            wp->doorCaseIds[i][count++] =
                evtRunCaseEntry(type, 1, desc->openCase2Name, NULL, lbl_803D16B8, lw);
        wp->doorEnabledMask |= 1u << i;
    }
    animPoseEntry("OFF_house_01", 0);
    return EVT_RET_CONTINUE;
}

s32 evt_door_enable_disable_door_desc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 enable = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    EvtDoorWork * doorWork = wp;
    s32 i;
    for (i = 0; i < doorWork->door_desc_num; i++)
    {
        if (strcmp(doorWork->doorDescs[i].name, name) == 0)
            break;
    }
    if (i >= wp->door_desc_num)
        return EVT_RET_CONTINUE;

    if (enable)
    {
        if (wp->doorEnabledMask & (1u << i))
            return EVT_RET_CONTINUE;
        DoorDesc * desc = &wp->doorDescs[i];
        s32 count;
        s32 type = CASE_UP;
        if (desc->flags & 2)
            type |= 0x4000;
        s32 lw[16];
        // The case copies all 16 locals. Only LW(0) is initialized here.
        lw[0] = (s32) desc;
        count = 0;
        if (desc->closeCase1Name != NULL)
            wp->doorCaseIds[i][count++] =
                evtRunCaseEntry(type, 1, desc->closeCase1Name, NULL, lbl_803D2620, lw);
        if (desc->openCase1Name != NULL)
            wp->doorCaseIds[i][count++] =
                evtRunCaseEntry(type, 1, desc->openCase1Name, NULL, lbl_803D16B8, lw);
        if (desc->closeCase2Name != NULL)
            wp->doorCaseIds[i][count++] =
                evtRunCaseEntry(type, 1, desc->closeCase2Name, NULL, lbl_803D2620, lw);
        if (desc->openCase2Name != NULL)
            wp->doorCaseIds[i][count++] =
                evtRunCaseEntry(type, 1, desc->openCase2Name, NULL, lbl_803D16B8, lw);
        wp->doorEnabledMask |= 1u << i;
    }
    else
    {
        if (!(wp->doorEnabledMask & (1u << i)))
            return EVT_RET_CONTINUE;
        caseDelete(wp->doorCaseIds[i][0]);
        caseDelete(wp->doorCaseIds[i][1]);
        caseDelete(wp->doorCaseIds[i][2]);
        caseDelete(wp->doorCaseIds[i][3]);
        wp->doorEnabledMask &= ~(1u << i);
    }
    return EVT_RET_CONTINUE;
}

// US0 case 6 still differs in scheduling of the destination lookup and output arguments.
s32 fn_800E2D40(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 command = evtGetValue(script, args[0]);
    DokanDesc * desc = (DokanDesc *) evtGetValue(script, args[1]);
    switch (command)
    {
        case 0:
            evtSetValue(script, args[2], desc->scriptNumber);
            break;
        case 1:
            evtSetValue(script, args[2], (s32) desc->mapName);
            evtSetValue(script, args[3], (s32) desc->hitName2d);
            evtSetValue(script, args[4], (s32) desc->hitName3d);
            break;
        case 2:
            evtSetValue(script, args[2], (s32) desc->destMapName);
            evtSetValue(script, args[3], (s32) desc->destDoorName);
            break;
        case 3:
            evtSetValue(script, args[2], (s32) desc->name);
            break;
        case 4:
        {
            HitObj * hit = NULL;
            s32 i;
            for (i = 0; i < wp->dokan_desc_num; i++)
            {
                if (strcmp(wp->dokanDescs[i].name, desc->destDoorName) == 0)
                    break;
            }
            SPM_ASSERT_(2212, i < wp->dokan_desc_num, "この名前のドカンがない [%s]",
                        desc->destDoorName);
            Vec3 pos;
            f32 x, y, z, distance, nx, ny, nz;
            hitObjGetPos(wp->dokanDescs[i].hitName3d, &pos);
            if (wp->dokanDescs[i].scriptNumber == IN_DOWN)
            {
                distance = 1000.0f;
                hit = hitCheckFilter(pos.x, 50.0f + pos.y, pos.z, 0.0f, -1.0f, 0.0f, NULL,
                                     &x, &y, &z, &distance, &nx, &ny, &nz);
            }
            else if (wp->dokanDescs[i].scriptNumber == IN_UP)
            {
                distance = 1000.0f;
                hit = hitCheckFilter(pos.x, pos.y - 50.0f, pos.z, 0.0f, 1.0f, 0.0f, NULL,
                                     &x, &y, &z, &distance, &nx, &ny, &nz);
                if (hit != NULL)
                    y -= 5.0f + marioGetHeight();
            }
            else if (wp->dokanDescs[i].scriptNumber == IN_LEFT)
            {
                distance = 1000.0f;
                hit = hitCheckFilter(50.0f + pos.x, pos.y, pos.z, -1.0f, 0.0f, 0.0f, NULL,
                                     &x, &y, &z, &distance, &nx, &ny, &nz);
                if (hit != NULL)
                    x += fn_80130D24() / 2.0f;
            }
            else if (wp->dokanDescs[i].scriptNumber == IN_RIGHT)
            {
                if (wp->dokanDescs[i].flags & 0x800)
                {
                    distance = 1000.0f;
                    hit = hitCheckFilter(50.0f + pos.x, pos.y, pos.z, -1.0f, 0.0f, 0.0f, NULL,
                                         &x, &y, &z, &distance, &nx, &ny, &nz);
                    if (hit != NULL)
                        x += fn_80130D24() / 2.0f;
                }
                else
                {
                    distance = 1000.0f;
                    hit = hitCheckFilter(pos.x - 50.0f, pos.y, pos.z, 1.0f, 0.0f, 0.0f, NULL,
                                         &x, &y, &z, &distance, &nx, &ny, &nz);
                    if (hit != NULL)
                        x -= fn_80130D24() / 2.0f;
                }
            }

            if (hit != NULL)
            {
                evtSetFloat(script, args[2], x);
                evtSetFloat(script, args[3], y);
                evtSetFloat(script, args[4], z);
            }
            else
            {
                evtSetFloat(script, args[2], pos.x);
                evtSetFloat(script, args[3], pos.y);
                evtSetFloat(script, args[4], pos.z);
            }
            break;
        }
        case 5:
            evtSetValue(script, args[2], desc->flags);
            break;
        case 6:
        {
            s32 i;
            for (i = 0; i < wp->dokan_desc_num; i++)
            {
                if (strcmp(wp->dokanDescs[i].name, desc->destDoorName) == 0)
                    break;
            }
            DokanDesc * dest;
            if (i < wp->dokan_desc_num)
                dest = &wp->dokanDescs[i];
            else
                dest = NULL;
            evtSetValue(script, args[2], (s32) dest);
            break;
        }
        case 7:
            evtSetValue(script, args[2], (s32) wp->unknown_0x368);
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800E3218(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    DokanDesc * desc = (DokanDesc *) evtGetValue(script, args[0]);
    s32 direction = evtGetValue(script, args[1]);
    MarioWork * mario = marioGetPtr();
    if (isFirstCall)
    {
        script->tempS[0] = 0;
        script->tempS[1] = 0;
    }
    switch (script->tempS[0])
    {
        case 0:
            if (animGroupBaseAsync(lbl_803D3340[mario->character], 0, NULL))
                script->tempS[0]++;
            break;

        case 1:
            if (direction == IN_UP)
            {
                Vec3 pos;
                hitObjGetPos(desc->hitName3d, &pos);
                mario->position.x = pos.x;
                mario->position.z = pos.z;
            }
            else
            {
                Vec3 pos;
                hitObjGetPos(desc->hitName3d, &pos);
                mario->position.z = pos.z;
            }
            marioPaperOn(lbl_803D3340[mario->character]);
            switch (direction)
            {
                case IN_UP:
                    marioChgPaper("enter_up");
                    break;
                case IN_DOWN:
                    marioChgPaper("enter_down");
                    break;
                case IN_LEFT:
                    marioChgPaper("enter_left");
                    break;
                case IN_RIGHT:
                    marioChgPaper("enter_left");
                    break;
            }
            if (mario->flags & MARIO_FLAG_BG_MODE)
                spsndSFXOn_3D("SFX_MAP_FAR_DOKAN_PIECE_IN1", &mario->position);
            else
                spsndSFXOn_3D("SFX_MAP_DOKAN_PIECE_IN1", &mario->position);
            if (mario->flags & MARIO_FLAG_BG_MODE)
                spsndSFXOn_3D("SFX_MAP_FAR_DOKAN_IN1", &mario->position);
            else
                spsndSFXOn_3D("SFX_MAP_DOKAN_IN1", &mario->position);
            script->tempS[0]++;
            break;

        case 2:
            if (animPoseGetLoopTimes(mario->animPoseIds[5]) < 1.0f)
                break;
            return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_800E3468(EvtEntry * script, bool isFirstCall)
{
    evtGetValue(script, script->pCurData[0]);
    MarioWork * mario = marioGetPtr();
    if (isFirstCall)
        script->tempS[0] = 0;
    switch (script->tempS[0])
    {
        case 0:
            if (animGroupBaseAsync(lbl_803D3340[mario->character], 0, NULL))
                return EVT_RET_CONTINUE;
            break;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_800E3504(EvtEntry * script, bool isFirstCall)
{
    DokanDesc * desc = (DokanDesc *) evtGetValue(script, script->pCurData[0]);
    s32 direction = desc->scriptNumber;
    MarioWork * mario = marioGetPtr();
    if (isFirstCall)
        script->tempS[0] = 0;
    switch (script->tempS[0])
    {
        case 0:
            marioPaperOn(lbl_803D3340[mario->character]);
            switch (direction)
            {
                case IN_UP:
                    marioChgPaper("out_up");
                    break;
                case IN_DOWN:
                    marioChgPaper("out_down");
                    break;
                case IN_LEFT:
                    marioChgPaper("out_right");
                    break;
                case IN_RIGHT:
                    marioChgPaper("out_right");
                    break;
            }
            if (mario->flags & MARIO_FLAG_BG_MODE)
                spsndSFXOn_3D("SFX_MAP_FAR_DOKAN_OUT1", &mario->position);
            else
                spsndSFXOn_3D("SFX_MAP_DOKAN_OUT1", &mario->position);
            if (mario->flags & MARIO_FLAG_BG_MODE)
                spsndSFXOn_3D("SFX_MAP_FAR_DOKAN_PIECE_OUT1", &mario->position);
            else
                spsndSFXOn_3D("SFX_MAP_DOKAN_PIECE_OUT1", &mario->position);
            script->tempS[0]++;
            break;

        case 1:
            if (animPoseGetLoopTimes(mario->animPoseIds[5]) < 1.0f)
                break;
            marioPaperOff();
            return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_800E36B8(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    MarioWork * mario = marioGetPtr();
    if (!(mario->flags & 0x100000))
        return EVT_RET_CONTINUE;
    if (isFirstCall)
    {
        mario->flags &= ~0xf0000;
        mario->miscFlags &= ~1;
        marioChgMot2(MOT_SLIT);
        mario->flags |= 0x100;
        fn_80175CAC();
    }
    if (!fn_80175CE0())
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED evt_door_set_dokan_descs
// NOT_DECOMPILED evt_door_enable_disable_dokan_desc

s32 fn_800E3C9C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    wp->unknown_0x368 = (u32) evtGetValue(script, script->pCurData[0]);
    return EVT_RET_CONTINUE;
}

s32 fn_800E3CD0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    if (evtGetValue(script, args[0]))
        wp->flags |= 0x10;
    else
        wp->flags &= ~0x10;
    return EVT_RET_CONTINUE;
}

s32 fn_800E3D28(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MapDoorDesc * desc = (MapDoorDesc *) evtGetValue(script, *args++);
    s32 command = evtGetValue(script, *args++);
    MarioWork * mp = marioGetPtr();
    switch (command)
    {
        case 0:
            evtSetValue(script, args[0], (s32) desc->flags);
            break;
        case 1:
            evtSetValue(script, args[0], (s32) desc->name_l);
            evtSetValue(script, args[1], (s32) desc->name_r);
            evtSetValue(script, args[2], (s32) desc->hitName2d);
            evtSetValue(script, args[3], (s32) desc->hitName3d);
            break;
        case 2:
            evtSetValue(script, args[0], (s32) desc->destMapName);
            evtSetValue(script, args[1], (s32) desc->destDoorName);
            break;
        case 3:
            evtSetValue(script, args[0], (s32) desc->doorSfxIdx);
            break;
        case 4:
        {
            Vec3 offset;
            f32 angle = frand(PIx2);
            f32 radius = frand(30.0f);
            offset.x = radius * (f32) sin(angle);
            offset.y = 15.0f + frand(20.0f);
            offset.z = radius * (f32) cos(angle);
            switch (marioGetGravity())
            {
                case MARIO_GRAVITY_DOWN:
                    evtSetFloat(script, *args++, mp->position.x + offset.x);
                    evtSetFloat(script, *args++, mp->position.y + offset.y);
                    evtSetFloat(script, *args++, mp->position.z + offset.z);
                    break;
                case MARIO_GRAVITY_UP:
                    evtSetFloat(script, *args++, mp->position.x + offset.x);
                    evtSetFloat(script, *args++, mp->position.y - offset.y);
                    evtSetFloat(script, *args++, mp->position.z + offset.z);
                    break;
                case MARIO_GRAVITY_LEFT:
                    evtSetFloat(script, *args++, mp->position.x + offset.y);
                    evtSetFloat(script, *args++, mp->position.y + offset.x);
                    evtSetFloat(script, *args++, mp->position.z + offset.z);
                    break;
                case MARIO_GRAVITY_RIGHT:
                    evtSetFloat(script, *args++, mp->position.x - offset.y);
                    evtSetFloat(script, *args++, mp->position.y + offset.x);
                    evtSetFloat(script, *args++, mp->position.z + offset.z);
                    break;
            }
            // Fall through to the event lookup after the three position outputs.
        }
        case 5:
        {
            EvtDoorWork * doorWork = wp;
            s32 i;
            for (i = 0; i < doorWork->map_door_desc_num; i++)
            {
                if (strcmp(doorWork->mapDoorDescs[i].name_l, desc->name_l) == 0)
                    break;
            }
            if (i >= wp->map_door_desc_num)
            {
                evtSetValue(script, args[0], 0);
                return EVT_RET_CONTINUE;
            }
            s32 index = evtGetValue(script, args[0]);
            evtSetValue(script, args[1], (s32) wp->mapDoorEvents[i][index]);
            break;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800E40BC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(script, script->pCurData[0]);
    if (name != NULL)
    {
        ImgEntry * img = fn_80076F54(name, 0);
        animPoseSetMaterialFlagOn(img->paperPoseId, 0x2000);
        GXColor black = {0, 0, 0, 255};
        animPoseSetMaterialEvtColor(img->paperPoseId, black);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_800E413C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * map = gp->mapName;
    for (u32 i = 0; i < sizeof(lbl_803D6348) / (2 * sizeof(const char *)); i++)
    {
        if (strcmp(map, lbl_803D6348[i * 2]) == 0)
        {
            evtSetValue(script, args[0], (s32) lbl_803D6348[i * 2 + 1]);
            return EVT_RET_CONTINUE;
        }
    }
    evtSetValue(script, args[0], 0);
    return EVT_RET_CONTINUE;
}

s32 fn_800E41DC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    MapDoorDesc * desc = (MapDoorDesc *) evtGetValue(script, LW(0));
    const char * name = desc->name_l;
    const char * map = gp->mapName;
    for (u32 i = 0; i < sizeof(lbl_803D6408) / (3 * sizeof(const char *)); i++)
    {
        if (strcmp(map, lbl_803D6408[i * 3]) == 0 && strcmp(name, lbl_803D6408[i * 3 + 1]) == 0)
        {
            evtSetValue(script, args[0], (s32) lbl_803D6408[i * 3 + 2]);
            return EVT_RET_CONTINUE;
        }
    }
    evtSetValue(script, args[0], 0);
    return EVT_RET_CONTINUE;
}

s32 fn_800E42A8(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    SmartAllocation * allocation = smartAlloc(3 * 1024 * 1024, 1);
    if (allocation != NULL)
        smartFree(allocation);
    return EVT_RET_CONTINUE;
}
// NOT_DECOMPILED evt_door_set_map_door_descs

s32 evt_door_enable_disable_map_door_desc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 enable = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    EvtDoorWork * doorWork = wp;
    s32 i;
    for (i = 0; i < doorWork->map_door_desc_num; i++)
    {
        if (strcmp(doorWork->mapDoorDescs[i].name_l, name) == 0)
            break;
    }
    if (i >= wp->map_door_desc_num)
        return EVT_RET_CONTINUE;

    if (enable)
    {
        if (wp->mapDoorEnabledMask & (1u << i))
            return EVT_RET_CONTINUE;
        MapDoorDesc * desc = &wp->mapDoorDescs[i];
        s32 lw[16];
        // The case copies all 16 locals. Only LW(0) is initialized here.
        lw[0] = (s32) desc;
        s32 type = CASE_UP;
        EvtScriptCode * event = lbl_803D645C;
        if (desc->flags & 0x8000)
            type |= 0x4000;
        if (desc->flags & 0x10)
            type |= 0x100;
        if (desc->flags & 0x20)
            type |= 0x200;
        if (desc->flags & 0x40)
            type |= 0x400;
        if (desc->flags & 0x400)
            event = lbl_803D7BF0;

        if (desc->hitName2d != NULL)
            wp->mapDoor2dCaseIds[i] = evtRunCaseEntry(type, 1, desc->hitName2d, NULL, event, lw);
        if (desc->hitName3d != NULL)
            wp->mapDoor3dCaseIds[i] = evtRunCaseEntry(type, 1, desc->hitName3d, NULL, event, lw);
        wp->mapDoorEnabledMask |= 1u << i;
    }
    else
    {
        if (!(wp->mapDoorEnabledMask & (1u << i)))
            return EVT_RET_CONTINUE;
        caseDelete(wp->mapDoor2dCaseIds[i]);
        caseDelete(wp->mapDoor3dCaseIds[i]);
        wp->mapDoorEnabledMask &= ~(1u << i);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_door_add_map_door_desc_to_unk_mask(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 clear = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    EvtDoorWork * doorWork = wp;
    s32 i;
    for (i = 0; i < doorWork->map_door_desc_num; i++)
    {
        if (strcmp(doorWork->mapDoorDescs[i].name_l, name) == 0)
            break;
    }
    if (i >= wp->map_door_desc_num)
        return EVT_RET_CONTINUE;
    if (clear)
        doorWork->mapDoorUnkMask &= ~(1u << i);
    else
        doorWork->mapDoorUnkMask |= 1u << i;
    return EVT_RET_CONTINUE;
}

s32 evt_door_set_event(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 index = evtGetValue(script, args[1]);
    EvtScriptCode * event = (EvtScriptCode *) evtGetValue(script, args[2]);
    EvtDoorWork * doorWork = wp;
    s32 i;
    for (i = 0; i < doorWork->map_door_desc_num; i++)
    {
        if (strcmp(doorWork->mapDoorDescs[i].name_l, name) == 0)
            break;
    }
    if (i >= wp->map_door_desc_num)
        return EVT_RET_CONTINUE;
    doorWork->mapDoorEvents[i][index] = event;
    return EVT_RET_CONTINUE;
}

s32 fn_800E4854(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    if (evtGetValue(script, args[0]))
        wp->flags |= 0x20;
    else
        wp->flags &= ~0x20;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_800E48AC
// NOT_DECOMPILED fn_800E4970

s32 fn_800E5830(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * headName = (const char *) evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    MarioWork * mp = marioGetPtr();
    if (mp->hitObjRide != NULL && strcmp(hitGetName(mp->hitObjRide), name) == 0)
        return EVT_RET_BLOCK_WEAK;
    if (mp->hitObjHead != NULL)
    {
        if (strcmp(hitGetName(mp->hitObjHead), headName) == 0)
            return EVT_RET_BLOCK_WEAK;
        if (strcmp(hitGetName(mp->hitObjHead), name) == 0)
            return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE;
}

DokanDesc * evt_door_get_dokan_descs()
{
    return wp->dokanDescs;
}

s32 evt_door_get_dokan_desc_num()
{
    return wp->dokan_desc_num;
}

MapDoorDesc * evt_door_get_map_door_descs()
{
    return wp->mapDoorDescs;
}

s32 evt_door_get_map_door_desc_num()
{
    return wp->map_door_desc_num;
}

}
