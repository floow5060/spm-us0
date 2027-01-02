/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/memory.h>
#include <spm/effdrv.h>
#include <spm/acdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <msl/math.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/item_data_ids.h>
#include <spm/wpadmgr.h>
#include <spm/npcdrv.h>
#include <spm/npc_player_range.h>
#include <evt_cmd.h>

extern "C" {

extern NPCTribeAnimDef lbl_80448E90[21];
extern NPCTribeAnimDef lbl_80448F38[19];

void fn_800582EC(s32 camId, s32 param);
bool fn_8016FBD4();
void fn_801BBB80(NPCEntry * npc, s32 damageType);
s32 fn_801FFFF8(EvtEntry * script, bool isFirstCall);
void fn_80200814(NPCEntry * npc);

// Cast a horizontal ray from the first point to the second point's x coordinate.
s32 fn_801FFFF8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    HitCheckQuery query;
    Vec3 start, end;
    start.x = evtGetFloat(script, args[0]);
    start.y = evtGetFloat(script, args[1]);
    start.z = evtGetFloat(script, args[2]);
    end.x = evtGetFloat(script, args[3]);
    end.y = evtGetFloat(script, args[4]);
    end.z = evtGetFloat(script, args[5]);
    EvtScriptCode result = args[6];
    evtSetValue(script, result, 0);
    query.targetPos.x = start.x;
    query.targetPos.y = start.y;
    query.targetPos.z = start.z;
    f32 dx = end.x - start.x;
    query.targetDistance = fabsf(dx);
    if (dx >= 0.0f)
        query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
    else
        query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
    query.userWork = npc;
    if (hitCheckVecFilter(&query, npc->hitFilter))
        evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

void fn_80200814(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    NPCPart * part = npcGetPartById(npc, 2);
    part->flag2c |= 6;
    part->hitFlags |= 0x80000000;
    switch (npc->unitWork[4])
    {
        case 1:
        case 2:
            marioKeyOn();
            marioCtrlOn();
            mario->dispFlags &= ~1;
            camGetPtr(CAM_ID_2D)->flag &= ~0x4000;
            npc->unknown_0x6e4 = 0;
            break;
    }
    npc->unitWork[4] = 0;
    for (s32 i = 9; i < 15; i++)
    {
        if (npc->unitWork[i] != -1)
        {
            spsndSFXOff(npc->unitWork[i]);
            npc->unitWork[i] = -1;
        }
    }
}

s32 fn_801FF7BC(EvtEntry * script, bool isFirstCall);
s32 fn_801FFB64(EvtEntry * script, bool isFirstCall);
s32 fn_801FFC2C(EvtEntry * script, bool isFirstCall);
s32 fn_801FFFC4(EvtEntry * script, bool isFirstCall);
s32 fn_80200178(EvtEntry * script, bool isFirstCall);
s32 fn_80200948(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags);
s32 fn_80200994(EvtEntry * script, bool isFirstCall);
s32 fn_80200A64(EvtEntry * script, bool isFirstCall);

s32 fn_801FF7BC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    NPCEntry * owner = (NPCEntry *) script->ownerNPC;
    evtSetValue(script, result, 0);
    NPCWork * work = npcGetWorkPtr();
    NPCEntry * npc = work->entries;
    for (s32 i = 0; i < work->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && npc->tribeId == NPC_MEOWBOMB_SURPRISEMEOW &&
            !(fabsf(owner->position.x - npc->position.x) > 90.0f) && npc->unitWork[0] == 3)
            return EVT_RET_CONTINUE;
    }
    evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

s32 fn_801FFB64(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode result = args[0];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npcGetMainPart(npc, marioCheck3d() != 0); // the original doesn't use the result
    evtSetValue(script, result, 0);
    if (fn_8016FBD4())
    {
        evtSetValue(script, result, 1);
        return EVT_RET_CONTINUE;
    }
    else if (npc->unitWork[5] != 0)
    {
        npc->unitWork[5] = 0;
        npc->fireImmunityTime = 1.0f;
        evtSetValue(script, result, 1);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801FFC2C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode out = args[0];
    s32 count = 0;
    NPCWork * work = npcGetWorkPtr();
    NPCEntry * npc = work->entries;
    for (s32 i = 0; i < work->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && npc->tribeId == NPC_MEOWBOMB_SURPRISEMEOW)
            count++;
    }
    s32 result;
    if (count < 6)
    {
        result = 6 - count;
        if (result > 3)
            result = 3;
    }
    else
    {
        result = 0;
    }
    evtSetValue(script, out, result);
    return EVT_RET_CONTINUE;
}

s32 fn_801FFFC4(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    if (wpadGetButtonsPressed(0))
        return EVT_RET_CONTINUE;
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_80200178(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    MarioWork * mario = marioGetPtr();
    camGetPtr(CAM_ID_3D); // the original doesn't use the result
    if (isFirstCall)
    {
        if (!camCheck3d(mario->camId))
            return EVT_RET_CONTINUE;
        fn_800582EC(mario->camId, 1);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80200948(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) originalDamageType;
    (void) power;
    (void) flags;
    NPCEntry * npc = part->owner;
    if (npc->unitWork[4] != 0)
        return 3;
    if (damageType != 10)
        return 4;
    if (!npc->unitWork[2])
        return 4;
    npc->unitWork[5] = 1;
    return 3;
}

s32 fn_80200994(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    NPCWork * work = npcGetWorkPtr();
    NPCEntry * npc = work->entries;
    for (s32 i = 0; i < work->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && !(npc->flag8 & 0x80000000) &&
            npc->tribeId == NPC_MEOWBOMB_SURPRISEMEOW)
        {
            switch ((s32) npc->moveMode)
            {
                case NPC_MOVE_WALK:
                case NPC_MOVE_STAY_NO_DAMAGE:
                case NPC_MOVE_GRABBED:
                case NPC_MOVE_THROWN:
                case 11:
                case 12:
                case 13:
                    npc->flag10 |= 0x1000000;
                    fn_801BBB80(npc, 0);
                    break;
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80200A64(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    npc->m_Anim.tribeAnims = lbl_80448E90;
    if (npc->unitWork[2] != 0)
        npc->m_Anim.tribeAnims = lbl_80448F38;
    return EVT_RET_CONTINUE;
}

bool fn_8014A104();
s32 fn_801FF888(EvtEntry * script, bool isFirstCall);

s32 fn_801FF888(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtVar out = args[0];
    MarioWork * mario = marioGetPtr();
    evtSetValue(script, out, 0);
    if (!npc->flippedTo3d && marioCheck3d())
        return EVT_RET_CONTINUE;
    if (npc->flippedTo3d == 1 && !marioCheck3d())
        return EVT_RET_CONTINUE;
    if (!fn_8014A104())
        return EVT_RET_CONTINUE;

    Vec3 pos;
    pos.x = mario->position.x;
    pos.y = mario->position.y;
    pos.z = mario->position.z;
    s32 sign = compAngle(fn_80126410(), 0.0f) < 90.0f ? -1 : 1;
    f32 width = 110.0f;
    f32 depth = 40.0f;
    if (!marioCheck3d())
        pos.x += 70.0f * sign;
    else
        pos.z += 70.0f * sign;
    // Only overlapping bounds change result 2 to 1.
    evtSetValue(script, out, 2);
    return checkPlayerRange(script, out, npc, pos, width, depth, 0.5f);
}

EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);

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


s32 fn_801FFCDC(EvtEntry * script, bool isFirstCall);

s32 fn_801FFCDC(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * child;
    MiscSetupDataV6 data;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MiscSetupDataV6 * setup = &data;
    MarioWork * mario = marioGetPtr();
    if (isFirstCall)
    {
        Vec3 pos;
        pos.x = mario->position.x;
        pos.y = mario->position.y;
        pos.z = mario->position.z;
        do
        {
            pos.y = npc->position.y;
            if (fabsf(pos.x) > 310.0f)
                pos.x = pos.x > 0.0f ? 310.0f : -310.0f;
            pos.y += 180.0f;
            pos.y += irand(45);
            pos.x += irand(300) - 150;
            pos.z += irand(100) - 50;
            if (pos.z > 120.0f)
                pos.z = 120.0f;
            if (pos.z < -120.0f)
                pos.z = -120.0f;
        } while (fabsf(pos.x) > 310.0f);
        initChildSetup(&data, npc);
        setup->unknown_0x58 = 0xffffff;
        setup->gravityRotation = npc->gravRotation;
        fn_800C7B40(0, pos.x, 12.0f + pos.y, pos.z, 2.0f);
        child = npcEntryFromSetupEnemy(0, &pos, 135, setup);
        script->tempS[0] = (s32) child;
        child->gravity = 0.33f;
        spsndSFXOn_3D("SFX_E_CAMEREBOM2_APPEAR1", &pos);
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
// NOT_DECOMPILED fn_802001E8
f32 fn_8023ED2C(AcEntry * entry);
s32 fn_802003DC(EvtEntry * script, bool isFirstCall);

static inline AcEntry * getActionCommand(EvtEntry * script)
{
    return (AcEntry *) script->tempS[0];
}

s32 fn_802003DC(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    wpadGetWork();
    marioGetPtr();
    MarioPouchWork * pouch = pouchGetPtr();
    if (isFirstCall)
    {
        script->tempF[2] = 1.0f;
        script->tempF[1] = 100.0f;
        script->tempS[3] = 1;
        script->tempS[4] = 1;
        script->tempS[5] = 1;
        script->tempS[0] = (s32) acEntry(16);
    }
    if (acReturnResults(getActionCommand(script)) >= 2)
    {
        acDelete(getActionCommand(script));
        return EVT_RET_CONTINUE;
    }
    if (fn_8023ED2C(getActionCommand(script)) >= 75.0f && npc->m_Anim.currentAnim != 53)
        npcSetAnim(npc, 53, 1);
    if (pouch->hp <= 1)
    {
        acDelete(getActionCommand(script));
        return EVT_RET_CONTINUE;
    }

    script->tempF[2] -= npc->deltaSeconds;
    if (script->tempF[2] <= 0.0f)
    {
        if (fn_8023ED2C(getActionCommand(script)) < 100.0f)
        {
            script->tempF[2] = 1.0f;
            marioTakeDamage(NULL, 1, 1);
            if (pouch->hp <= 1)
            {
                acDelete(getActionCommand(script));
                return EVT_RET_CONTINUE;
            }
        }
        else
            script->tempF[2] = 1.0f;
    }
    return EVT_RET_BLOCK_WEAK;
}
// NOT_DECOMPILED fn_80200544

}
