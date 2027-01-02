/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <msl/stdio.h>
#include <spm/memory.h>
#include <spm/effdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <msl/math.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/evt_npc.h>
#include <spm/spmario.h>
#include <evt_cmd.h>

extern "C" {

EffEntry * fn_800A14F4(f32 x, f32 y, f32 z, f32 scale, s32 variant, s32 limit, s32 interval,
                       s32 hitFlag);
void fn_800A1684(EffEntry * entry, s32 evtId, const char * name);
EffEntry * fn_800A9AB8(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CBCA4(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_8022E810(NPCEntry * npc, NPCPart * part);
void fn_8022E8BC(NPCEntry * npc);
void fn_8022E9B4(NPCEntry * npc);
void fn_8022EA14(NPCEntry * npc, NPCPart * part);
void fn_8022EA88(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_8022EA8C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_8022EA90(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_8022F340(NPCEntry * npc);
s32 fn_8022F38C(EvtEntry * script, bool isFirstCall);
s32 fn_8022F3E8(EvtEntry * script, bool isFirstCall);

s32 fn_8022EA94(EvtEntry * script, bool isFirstCall);
s32 fn_8022EB9C(void * param, s32 animGroupIdx, Mtx34 model);

// Cache the head and jaw groups and the two joints bounding each segment.
s32 fn_8022EA94(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * head = npcGetPartById(npc, 2);
    npcGetPartById(npc, 6); // US0 also requests this part before the joint loop.
    s32 pose = npc->m_Anim.m_nPoseId;
    head->work[0] = animPoseGetGroupIdx(pose, "born30|circle|c_3D");
    head->work[4] = animPoseGetGroupIdx(pose, "jaw_L|f_sita_waku|tooth4|toothShape4");
    head->work[8] = animPoseGetGroupIdx(pose, "jaw_R|f_sita_waku|tooth4|toothShape4");
    for (s32 i = 6; i < 18; i++)
    {
        NPCPart * part = npcGetPartById(npc, i);
        char start[16], end[16];
        sprintf(start, "joint%d", 19 - (i - 6));
        sprintf(end, "joint%d", 18 - (i - 6));
        part->work[0] = animPoseGetGroupIdx(pose, start);
        part->work[4] = animPoseGetGroupIdx(pose, end);
    }
    animPoseSetDispCallback(pose, fn_8022EB9C, npc);
    return EVT_RET_CONTINUE;
}

// Each group index in part work is followed by its three world coordinates.
static inline void saveJointPosition(NPCPart * part, s32 index, Mtx34 model)
{
    part->workF[index + 1] = model[0][3];
    part->workF[index + 2] = model[1][3];
    part->workF[index + 3] = model[2][3];
}

static inline void saveHeadPosition(NPCPart * head, s32 index, Mtx34 model, const Vec3 & offset)
{
    Mtx34 mtx, trans;
    PSMTXTrans(trans, offset.x, offset.y, offset.z);
    PSMTXConcat(model, trans, mtx);
    saveJointPosition(head, index, mtx);
}

s32 fn_8022EB9C(void * param, s32 animGroupIdx, Mtx34 model)
{
    NPCEntry * npc = (NPCEntry *) param;
    NPCPart * head = npcGetPartById(npc, 2);
    animGetPtr(); // The display callback does not use the result.
    if (animGroupIdx == head->work[0])
    {
        Vec3 offset = {-15.0f, -15.0f, 0.0f};
        saveHeadPosition(head, 0, model, offset);
        return 0;
    }
    if (animGroupIdx == head->work[4])
    {
        Vec3 offset = {0.0f, 0.0f, 0.0f};
        saveHeadPosition(head, 4, model, offset);
        return 0;
    }
    if (animGroupIdx == head->work[8])
    {
        Vec3 offset = {0.0f, 0.0f, 0.0f};
        saveHeadPosition(head, 8, model, offset);
        return 0;
    }
    for (s32 i = 6; i < 18; i++)
    {
        NPCPart * part = npcGetPartById(npc, i);
        if (animGroupIdx == part->work[0])
            saveJointPosition(part, 0, model);
        if (animGroupIdx == part->work[4])
            saveJointPosition(part, 4, model);
    }
    return 0;
}

// Shows the ice effect of an item on the NPC
static inline void startBlizzard(NPCEntry * npc, s32 variant)
{
    EffEntry * effect = fn_800A14F4(0.0f, 0.0f, 0.0f, 1.0f, variant, 1, 0, 0);
    fn_800A1684(effect, -1, npc->name);
}

static inline void hidePart(NPCEntry * npc, s32 id)
{
    NPCPart * part = npcGetPartById(npc, id);
    if (part != NULL)
        part->flag2c |= 6;
}

// Damages the player, shows the effects of the impact and removes the NPC
void fn_8022E810(NPCEntry * npc, NPCPart * part)
{
    Vec3 pos;
    fn_801B3F84(part, &pos);
    npcDamageMario(npc, part, &pos, 0, 4, 0);
    fn_800A9AB8(2, pos.x, pos.y, pos.z, 1.0f);
    startBlizzard(npc, 3);
    fn_801A9F04(npc);
}

// Ends the effect and the sound, and hides parts 18 to 21
void fn_8022E8BC(NPCEntry * npc)
{
    if (npc->unitWork[13] != 0)
    {
        effSoftDelete((EffEntry *) npc->unitWork[13]);
        npc->unitWork[13] = 0;
    }
    NPCPart * part = npcGetPartById(npc, 1);
    if (part->work[0] != -1)
    {
        spsndSFXOff(part->work[0]);
        part->work[0] = -1;
    }
    hidePart(npc, 18);
    hidePart(npc, 19);
    hidePart(npc, 20);
    hidePart(npc, 21);
}

void fn_8022E9B4(NPCEntry * npc)
{
    NPCPart * part = npcGetPartById(npc, 1);
    part->hitFlags |= 0x80000000;
    part->flag2c |= 0x800000;
    npc->flagC |= 4;
    npc->m_Anim.flags &= ~0x80;
}

void fn_8022EA14(NPCEntry * npc, NPCPart * part)
{
    npcDamageMario(npc, part, NULL, 0, part->attackPower, 0);
}

void fn_8022EA88(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    fn_801CAEE0(npc, part, pos);
}

void fn_8022EA8C(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    fn_801CB814(npc, part, pos);
}

void fn_8022EA90(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    fn_801CBCA4(npc, part, pos);
}

// Ends the scripts in unitWork[2] and unitWork[1]
void fn_8022F340(NPCEntry * npc)
{
    evtDeleteID(npc->unitWork[2]);
    npc->unitWork[2] = 0;
    evtDeleteID(npc->unitWork[1]);
    npc->unitWork[1] = 0;
}

s32 fn_8022F38C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    startBlizzard((NPCEntry *) script->ownerNPC, 3);
    return EVT_RET_CONTINUE;
}

s32 fn_8022F3E8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    startBlizzard((NPCEntry *) script->ownerNPC, 5);
    return EVT_RET_CONTINUE;
}

EffEntry * fn_8009DC8C(s32 type, s32 duration, f32 x, f32 y, f32 z);
void fn_8009DF18(EffEntry * entry, f32 angle);
EffEntry * fn_800BA170(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800BA264(EffEntry * entry, s32 evtId, const char * name);
EffEntry * fn_800BE430(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_800BE68C(EffEntry * entry, f32 angle);
void fn_801BBB80(NPCEntry * npc, s32 damageType);
s32 fn_8022F444(EvtEntry * script, bool isFirstCall);
s32 fn_8022FA50(EvtEntry * script, bool isFirstCall);
s32 fn_8022FCBC(EvtEntry * script, bool isFirstCall);
void fn_8022FD6C(NPCEntry * npc);
s32 fn_8022FF48(EvtEntry * script, bool isFirstCall);

// Handle active tribe 329 entries according to their movement state.
s32 fn_8022F444(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    NPCWork * work = npcGetWorkPtr();
    NPCEntry * npc = work->entries;
    for (s32 i = 0; i < work->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && !(npc->flag8 & 0x80000000) && npc->tribeId == 329)
        {
            switch ((s32) npc->moveMode)
            {
                case NPC_MOVE_WALK:
                    if (npc->unitWork[2] == 1)
                    {
                        fn_801BBB80(npc, 0);
                    }
                    else
                    {
                        npc->unitWork[4] = irand(500) + 20;
                        npc->unitWork[2] = 3;
                        npc->flags_398 |= 1;
                    }
                    break;
                case NPC_MOVE_STAY_NO_DAMAGE:
                case NPC_MOVE_GRABBED:
                case NPC_MOVE_THROWN:
                case 11: // 11 to 13 are not in the enum yet
                case 12:
                case 13:
                    fn_801BBB80(npc, 0);
                    break;
            }
        }
    }
    return EVT_RET_CONTINUE;
}

// Shows the effects of the cannon, in the direction the NPC is facing
s32 fn_8022FA50(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EffEntry * effect =
        fn_800BA170(0, npc->position.x, npc->position.y, npc->position.z, 1.0f);
    fn_800BA264(effect, -1, npc->name);
    f32 angle = npc->axisMovementUnit >= 0 ? 180.0f : 0.0f;
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    pos.y += 50.0f;
    effect = fn_800BE430(0, pos.x, pos.y, pos.z, 1.0f);
    fn_800BE68C(effect, angle);
    return EVT_RET_CONTINUE;
}

// Start two ice effects with independently randomized intervals.
s32 fn_8022FCBC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EffEntry * effect = fn_800A14F4(0.0f, 0.0f, 0.0f, 1.0f, 4, 0, irand(90) + 30, 0);
    npc->unitWork[2] = (s32) effect;
    fn_800A1684(effect, script->id, npc->name);
    effect = fn_800A14F4(0.0f, 0.0f, 0.0f, 1.0f, 4, 0, irand(90) + 30, 0);
    npc->unitWork[3] = (s32) effect;
    fn_800A1684(effect, script->id, npc->name);
    return EVT_RET_CONTINUE;
}

// Ends the two effects of fn_8022FCBC
void fn_8022FD6C(NPCEntry * npc)
{
    effDelete((EffEntry *) npc->unitWork[2]);
    npc->unitWork[2] = 0;
    effDelete((EffEntry *) npc->unitWork[3]);
    npc->unitWork[3] = 0;
}

s32 fn_8022F590(EvtEntry * script, bool isFirstCall);

// The two breath checks share a timer and both can advance it in the same update.
s32 fn_8022F590(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (npc->unitWork[5] == 0 &&
        npc->axisMovementUnit != (npc->position.x < mario->position.x ? 1 : -1))
    {
        npc->unitWork[5] = 5;
        return EVT_RET_CONTINUE;
    }
    if (npc->unitWork[4] == 0)
    {
        HitCheckQuery query;
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y += 5.0f;
        query.targetDistance = 120.0f;
        query.targetPos.x = pos.x;
        query.targetPos.y = pos.y;
        query.targetPos.z = pos.z;
        if (mario->motionId == MOT_33)
        {
            if (npc->unitWork[11] < 4000)
                npc->unitWork[11] = 4000;
        }
        else if (npc->unitWork[11] > 0)
        {
            npc->unitWork[11] -= (s32) (1000.0f * npc->deltaSeconds);
            if (npc->unitWork[11] <= 0)
                npc->unitWork[11] = 0;
        }
        else
        {
            if (npc->axisMovementUnit == -1)
            {
                Vec3 dir = {1.0f, 0.0f, 0.0f};
                query.targetDir.x = dir.x;
                query.targetDir.y = dir.y;
                query.targetDir.z = dir.z;
            }
            else
            {
                Vec3 dir = {-1.0f, 0.0f, 0.0f};
                query.targetDir.x = dir.x;
                query.targetDir.y = dir.y;
                query.targetDir.z = dir.z;
            }
            query.userWork = npc;
            if (hitCheckVecFilter(&query, fn_801BBC0C) && mario->motionId != MOT_33 &&
                animGroupBaseAsync("e_shinigami_ice", 0, NULL))
            {
                npc->unitWork[4] = 2;
                return EVT_RET_CONTINUE;
            }
        }
    }

    if (npc->unitWork[3] == 0 && animGroupBaseAsync("MOBJ_turara", 0, NULL))
    {
        Vec3 pos;
        fn_801B3F84(npcGetPartById(npc, 2), &pos);
        NPCWork * work = npcGetWorkPtr();
        NPCEntry * other = work->entries;
        s32 i;
        s32 count = 0;
        for (i = 0; i < work->num; i++, other++)
        {
            if (!(other->flag8 & 1) || other->tribeId != NPC_BONECHILL_ICICLE ||
                other->unitWork[2] != 0)
                continue;
            if (fabsf(mario->position.x - other->position.x) > 80.0f)
                continue;
            if (camCheck3d(CAM_ID_3D) && fabsf(mario->position.z - other->position.z) > 60.0f)
                continue;
            if (npcGetPartById(other, 1)->m_Anim.scale.y < 1.0f)
                continue;
            if (fabsf(other->position.x - pos.x) < 80.0f)
                continue;
            count++;
        }
        if (count >= 3)
        {
            npc->unitWork[3] = 4;
            return EVT_RET_CONTINUE;
        }
        work = npcGetWorkPtr();
        other = work->entries;
        count = 0;
        for (i = 0; i < work->num; i++, other++)
        {
            if ((other->flag8 & 1) && other->tribeId == NPC_BONECHILL_ICICLE)
                count++;
        }
        if (count < 6)
        {
            npc->unitWork[3] = 3;
            return EVT_RET_CONTINUE;
        }
    }

    if (npc->unitWork[3] == 0 && animGroupBaseAsync("e_shinigami_ice", 0, NULL))
    {
        if (mario->motionId == MOT_33)
        {
            if (npc->unitWork[11] < 4000)
                npc->unitWork[11] = 4000;
        }
        else if (npc->unitWork[11] > 0)
        {
            npc->unitWork[11] -= (s32) (1000.0f * npc->deltaSeconds);
            if (npc->unitWork[11] <= 0)
                npc->unitWork[11] = 0;
        }
        else
        {
            npc->unitWork[11] = irand(5000) + 2000;
            if (irand(99) < 40 && fabsf(npc->position.x - mario->position.x) < 250.0f)
                npc->unitWork[3] = 6;
            else if (npc->unitWork[12] <= 0)
            {
                npc->unitWork[12] = irand(4) + 2;
                npc->unitWork[3] = 2;
            }
            else
            {
                npc->unitWork[12]--;
                npc->unitWork[3] = 1;
            }
            return EVT_RET_CONTINUE;
        }
    }
    return EVT_RET_CONTINUE;
}

void fn_8009DFC0(EffEntry * entry, f32 value);
s32 fn_80230414(EvtEntry * script, bool isFirstCall);

static inline void startColdBreath(NPCEntry * npc, f32 dx, f32 dy, bool downward)
{
    npcGetPartById(npc, 1); // US0 retains this lookup in both attacks.
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    pos.x += dx * npc->axisMovementUnit;
    pos.y += dy;
    f32 angle = npc->axisMovementUnit >= 0 ? 180.0f : 0.0f;
    EffEntry * effect = fn_8009DC8C(0, 1000, pos.x, pos.y, pos.z);
    fn_8009DF18(effect, angle);
    if (downward)
        fn_8009DFC0(effect, -45.0f);
    spsndSFXOn_3D("SFX_BS_SINI_COLD_BREATH1", &pos);
    npc->unitWork[13] = (s32) effect;
}

s32 fn_8022FF48(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    startColdBreath((NPCEntry *) script->ownerNPC, 150.0f, 220.0f, false);
    return EVT_RET_CONTINUE;
}

s32 fn_80230414(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    startColdBreath((NPCEntry *) script->ownerNPC, 90.0f, 140.0f, true);
    return EVT_RET_CONTINUE;
}

f32 fn_801C2834(NPCEntry * npc);
s32 fn_80230518(EvtEntry * script, bool isFirstCall);
void fn_8023058C(NPCEntry * npc);
s32 fn_802305C4(EvtEntry * script, bool isFirstCall);
s32 fn_80230CA4(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags);
s32 fn_80230D10(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags);

s32 fn_80230518(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EffEntry * effect = fn_800A14F4(0.0f, 0.0f, 0.0f, 1.0f, 4, 0, irand(90) + 30, 0);
    npc->unitWork[5] = (s32) effect;
    fn_800A1684(effect, script->id, npc->name);
    return EVT_RET_CONTINUE;
}

void fn_8023058C(NPCEntry * npc)
{
    effDelete((EffEntry *) npc->unitWork[5]);
    npc->unitWork[5] = 0;
}

s32 fn_802305C4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 1);
    part->positionDelta.y = -part->hitboxScale.y * npc->m_Anim.scale.y;
    npc->m_Anim.unknown_0x4c.y = 0.0f;
    npc->unknown_0x4bc = 0.5f * -fn_801C2834(npc);
    npc->unknown_0x4a8 = fn_801C2834(npc);
    npc->unknown_0x3ac = -fn_801C2834(npc) + 10.0f * npc->m_Anim.scale.y;
    return EVT_RET_CONTINUE;
}

s32 fn_80230CA4(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) originalDamageType;
    (void) flags;
    NPCEntry * npc = part->owner;
    if (power <= 0)
    {
        switch (damageType)
        {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 22:
            case 23:
            case 24:
            case 25:
            case 26:
            case 31:
            case 36:
                if (npc->moveMode == NPC_MOVE_WALK)
                    return 1;
                break;
        }
    }
    return 4;
}

s32 fn_80230D10(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) originalDamageType;
    (void) flags;
    NPCEntry * npc = part->owner;
    if (power <= 0)
    {
        switch (damageType)
        {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 22:
            case 23:
            case 24:
            case 25:
            case 26:
            case 28:
            case 29:
            case 30:
            case 31:
            case 36:
                if (npc->moveMode == NPC_MOVE_WALK)
                    return 1;
                break;
        }
    }
    return 4;
}

void fn_80230D78(NPCEntry * npc, NPCPart * part);

void fn_80230D78(NPCEntry * npc, NPCPart * part)
{
    if (part->id != 18 && part->id != 19 && part->id != 20 && part->id != 21)
    {
        Vec3 pos;
        fn_801B3F84(part, &pos);
        npcDamageMario(npc, part, &pos, 0, part->attackPower, 0);
    }
    else
    {
        // Parts 18 to 21 share a damage timer on part 18.
        NPCPart * first = npcGetPartById(npc, 18);
        if (first != NULL)
        {
            first->work[0] += 1000.0f * npc->deltaSeconds;
            if (first->work[0] >= 1000)
            {
                Vec3 pos;
                fn_801B3F84(part, &pos);
                npcDamageMario(npc, part, &pos, 0x2000, 4, 0);
                first->work[0] = 0;
            }
        }
    }
}

void fn_8022EA28(NPCPart * part, Unk arg);
void fn_8022EA44(NPCPart * part, Unk arg);

void fn_8022EA28(NPCPart * part, Unk arg)
{
    (void) arg;
    part->position.x = part->workF[1];
    part->position.y = part->workF[2];
    part->position.z = part->workF[3];
}

void fn_8022EA44(NPCPart * part, Unk arg)
{
    (void) arg;
    part->position.x = 0.5f * (part->workF[1] + part->workF[5]);
    part->position.y = 0.5f * (part->workF[2] + part->workF[6]);
    part->position.z = 0.5f * (part->workF[3] + part->workF[7]);
}

s32 fn_80230040(EvtEntry * script, bool isFirstCall);

s32 fn_80230040(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtVar varX = args[0];
    f32 x = evtGetFloat(script, varX);
    EvtVar varY = args[1];
    f32 y = evtGetFloat(script, varY);
    EvtVar varZ = args[2];
    f32 z = evtGetFloat(script, varZ);
    x += irand(20) - 10.0f;
    y = (s32) (y / 25.0f) * 25;
    z += irand(40) - 20;
    evtSetFloat(script, varX, x);
    evtSetFloat(script, varY, y);
    evtSetFloat(script, varZ, z);
    return EVT_RET_CONTINUE;
}
// NOT_DECOMPILED fn_8022ED88
s32 fn_8022F55C(EvtEntry * script, bool isFirstCall);

s32 fn_8022F55C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 5);
    part->m_Anim.unknown_0x84 = 0.0f;
    return EVT_RET_CONTINUE;
}
static inline void initChildSetup(MiscSetupDataV6 * setup, NPCEntry * parent)
{
    memset(setup, 0, sizeof(*setup));
    setup->unknown_0x04 = 4000;
    setup->unknown_0x08 = 4000;
    setup->unknown_0x50 = (u32) parent->axisMovementUnit;
    setup->unknown_0x54 = (u32) parent->flippedTo3d;
}

static inline void startChildScript(NPCEntry * child)
{
    EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
    entry->ownerNPC = child;
    child->unkEvtId = entry->id;
    child->elapsedTicks = 0;
}

s32 fn_8022FAFC(EvtEntry * script, bool isFirstCall);

s32 fn_8022FAFC(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 * setup = &data;
    marioGetPtr(); // the original does not use the result
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y += 50.0f;
        if (!npc->flippedTo3d)
            pos.x += 80 * npc->axisMovementUnit;
        else
            pos.z += 80 * npc->axisMovementUnit;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        child = npcEntryFromSetupEnemy(0, &pos, 190, setup);
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
    }
    child = (NPCEntry *) script->tempS[0];
    if (script->tempS[1] != 0)
    {
        if (evtCheckID(script->tempS[1]))
            return EVT_RET_BLOCK_WEAK;
        script->tempS[1] = 0;
    }
    if (script->tempS[1] == 0)
    {
        startChildScript(child);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}


BOOL fn_801AFFBC(s32 mode, NPCPart * a, NPCPart * b);
s32 fn_8022FDB8(EvtEntry * script, bool isFirstCall);

s32 fn_8022FDB8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtVar result = script->pCurData[0];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCWork * work = npcGetWorkPtr();
    NPCEntry * bullet = work->entries;
    for (s32 i = 0; i < work->num; i++, bullet++)
    {
        if (!(bullet->flag8 & 1) || bullet->tribeId != NPC_BONECHILL_ICE_BULLET)
            continue;
        BOOL check = false;
        // Unlike the icicle handler, only one movement mode is eligible here.
        switch (bullet->moveMode)
        {
            case NPC_MOVE_STAY_NO_DAMAGE:
                if (bullet->lastAttackedDamageType == 44 || bullet->lastAttackedDamageType == 34)
                    check = true;
                break;
        }
        if (!check)
            continue;
        s32 mode = 0;
        if (camGetPtr(CAM_ID_3D)->projectionType != GX_ORTHOGRAPHIC)
            mode = 1;
        if (fn_801AFFBC(mode, npcGetPartById(npc, 1), npcGetPartById(bullet, 1)))
        {
            npcTakeDamage(bullet, npcGetPartById(bullet, 1), 0, 5, 0x400, 0);
            fn_800A9AB8(2, bullet->position.x, bullet->position.y, bullet->position.z, 1.0f);
            fn_800A14F4(bullet->position.x, bullet->position.y, bullet->position.z, 1.0f,
                        3, 1, 0, 0);
            evtSetValue(script, result, 1);
            return EVT_RET_CONTINUE;
        }
    }
    evtSetValue(script, result, 0);
    return EVT_RET_CONTINUE;
}

s32 fn_80230198(EvtEntry * script, bool isFirstCall);
s32 fn_80230AD4(EvtEntry * script, bool isFirstCall);

// Spawn an icicle only if the requested position is in bounds and clear.
s32 fn_80230198(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 * setup = &data;
    marioGetPtr();
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    f32 y = evtGetFloat(script, args[1]);
    f32 z = evtGetFloat(script, args[2]);
    if (isFirstCall)
    {
        Vec3 pos = {x, y, z};
        bool valid = true;
        NPCWork * work = npcGetWorkPtr();
        NPCEntry * entry = work->entries;
        for (s32 i = 0; i < work->num; i++, entry++)
        {
            if ((entry->flag8 & 1) && entry->tribeId == NPC_BONECHILL_ICICLE)
            {
                if (fabsf(entry->position.x - x) >= fn_801C2824(entry))
                    continue;
                if (fabsf(entry->position.y - y) >= fn_801C2834(entry))
                    continue;
                if (fabsf(entry->position.z - z) >= fn_801C2824(entry))
                    continue;
                valid = false;
                break;
            }
        }
        if (x > 450.0f || x < -450.0f || z > 100.0f || z < -100.0f)
            valid = false;
        if (!valid)
            return EVT_RET_CONTINUE;
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        child = npcEntryFromSetupEnemy(0, &pos, 191, setup);
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
    }
    child = (NPCEntry *) script->tempS[0];
    if (script->tempS[1] != 0)
    {
        if (evtCheckID(script->tempS[1]))
            return EVT_RET_BLOCK_WEAK;
        script->tempS[1] = 0;
    }
    if (script->tempS[1] == 0)
    {
        startChildScript(child);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}


s32 fn_80230658(EvtEntry * script, bool isFirstCall);

static inline NPCEntry * findBonechill()
{
    NPCWork * work = npcGetWorkPtr();
    NPCEntry * entry = work->entries;
    for (s32 i = 0; i < work->num; i++, entry++)
    {
        if ((entry->flag8 & 1) && !(entry->flag8 & 0x80000000) && entry->tribeId == NPC_BONECHILL)
            return entry;
    }
    return NULL;
}

// Check the event flags and the time spent away from Bonechill.
s32 fn_80230658(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtVar out = args[0];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCWork * work = npcGetWorkPtr();
    if (work->unknown_0x40 != 0)
    {
        evtSetValue(script, out, 1);
        return EVT_RET_CONTINUE;
    }
    if (work->unknown_0x38 != 0 && irand(99) < 33)
    {
        evtSetValue(script, out, 1);
        return EVT_RET_CONTINUE;
    }
    if (work->unknown_0x3c != 0 && irand(99) < 50)
    {
        evtSetValue(script, out, 1);
        return EVT_RET_CONTINUE;
    }
    if (work->unknown_0x44 != 0 && irand(99) < 25)
    {
        evtSetValue(script, out, 1);
        return EVT_RET_CONTINUE;
    }

    if (npcGetPartById(npc, 1)->m_Anim.scale.y >= 1.0f)
    {
        NPCEntry * boss = findBonechill();
        if (boss != NULL)
        {
            Vec3 pos;
            fn_801B3F84(npcGetPartById(boss, 2), &pos);
            if (fabsf(pos.x - npc->position.x) > 100.0f)
            {
                npc->unitWork[3] -= (s32) (1000.0f * npc->deltaSeconds);
                if (npc->unitWork[3] <= 0)
                {
                    npc->unitWork[3] = 0;
                    evtSetValue(script, out, 1);
                    return EVT_RET_CONTINUE;
                }
            }
        }
    }
    evtSetValue(script, out, 0);
    return EVT_RET_CONTINUE;
}

s32 fn_80230864(EvtEntry * script, bool isFirstCall);

s32 fn_80230864(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 mode = evtGetValue(script, args[0]);
    s32 dimension = evtGetValue(script, args[1]);
    EvtVar result = args[2];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * source = npcGetPartById(npc, 1);
    NPCWork * work = npcGetWorkPtr();
    NPCEntry * other = work->entries;
    NPCPart * part;
    s32 hitMode;
    s32 i;
    NPCPart * hit;
    s32 best = -1;
    hit = NULL;
    BOOL hitPart5 = false;
    // Part 5 counts even if another part has a higher minimum damage.
    for (i = 0; i < work->num; i++, other++)
    {
        if (!(other->flag8 & 1) || other->tribeId != NPC_BONECHILL ||
            other->moveMode != NPC_MOVE_WALK)
            continue;
        hitMode = 0;
        if (dimension == 1)
            hitMode = 1;
        for (part = other->parts; part != NULL; part = part->nextPart)
        {
            if (fn_801AFFBC(hitMode, source, part))
            {
                if (part->id == 5)
                    hitPart5 = true;
                if (part->minimum_damage > best)
                {
                    best = part->minimum_damage;
                    hit = part;
                }
            }
        }
        if (hit != NULL)
        {
            if (mode == 0)
            {
                switch (hit->id)
                {
                    case 2:
                    case 3:
                    case 4:
                        npcTakeDamage(npc, npcGetPartById(hit->owner, 2), 0, 4, 0x4000000, 0);
                        break;
                }
                evtSetValue(script, result, 1);
                return EVT_RET_CONTINUE;
            }
            if (hitPart5)
            {
                evtSetValue(script, result, 1);
                return EVT_RET_CONTINUE;
            }
        }
    }

    // Projectiles are checked after the boss and return a different event result.
    other = work->entries;
    best = -1;
    hit = NULL;
    for (i = 0; i < work->num; i++, other++)
    {
        if (!(other->flag8 & 1) || other->tribeId != NPC_BONECHILL_ICE_BULLET ||
            other->moveMode != NPC_MOVE_WALK)
            continue;
        hitMode = 0;
        if (dimension == 1)
            hitMode = 1;
        for (part = other->parts; part != NULL; part = part->nextPart)
        {
            if (fn_801AFFBC(hitMode, source, part) && part->minimum_damage > best)
            {
                best = part->minimum_damage;
                hit = part;
            }
        }
        if (hit != NULL)
        {
            evtSetValue(script, result, 2);
            return EVT_RET_CONTINUE;
        }
    }
    evtSetValue(script, result, 0);
    return EVT_RET_CONTINUE;
}

// Mark full-height icicles within range, excluding those near part 2.
s32 fn_80230AD4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x = evtGetFloat(script, args[0]);
    evtGetFloat(script, args[1]); // the original does not use the result
    f32 z = evtGetFloat(script, args[2]);
    f32 rangeX = evtGetFloat(script, args[3]);
    f32 rangeZ = evtGetFloat(script, args[4]);
    NPCWork * work = npcGetWorkPtr();
    NPCEntry * entry = work->entries;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    Vec3 pos;
    fn_801B3F84(npcGetPartById(npc, 2), &pos);
    for (s32 i = 0; i < work->num; i++, entry++)
    {
        if ((entry->flag8 & 1) && entry->tribeId == NPC_BONECHILL_ICICLE &&
            entry->unitWork[2] == 0)
        {
            if (npcGetPartById(entry, 1)->m_Anim.scale.y < 1.0f)
                continue;
            if (fabsf(entry->position.x - x) >= rangeX)
                continue;
            if (camCheck3d(CAM_ID_3D) && fabsf(entry->position.z - z) >= rangeZ)
                continue;
            if (fabsf(entry->position.x - pos.x) < 80.0f)
                continue;
            entry->unitWork[2] = 1;
        }
    }
    return EVT_RET_CONTINUE;
}

}
