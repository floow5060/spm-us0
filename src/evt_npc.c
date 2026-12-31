/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/effdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/evt_npc.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/mario_pouch.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/os/OSTime.h>

extern "C" {

f32 fn_801C2834(NPCEntry * npc);
EffEntry * fn_80097620(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_80097784(EffEntry * effect, s32 eventId, const char * name);
s32 fn_80104E48(EvtEntry * script, bool isFirstCall);

s32 fn_8010B6A8(EvtEntry * script, bool isFirstCall);
s32 fn_8010B97C(EvtEntry * script, bool isFirstCall);

extern const char * lbl_803DC320[7];
extern const char * lbl_803DC340[4];
extern const char * lbl_803DC350[12];
extern const char * lbl_803DC380[4];
extern const char * lbl_803DC390[9];
extern const char * lbl_803DC3B8[4];
extern const char * lbl_803DC3C8[7];
extern const char * lbl_803DC3E8[4];
extern const char * lbl_803DC3F8[3];

BOOL fn_80157E3C();
BOOL fn_80148B8C();
s32 fn_80105F24(EvtEntry * script, bool isFirstCall);
s32 fn_8010661C(EvtEntry * script, bool isFirstCall);
s32 fn_80106BD8(EvtEntry * script, bool isFirstCall);
s32 fn_80107258(EvtEntry * script, bool isFirstCall);
s32 npc_dimeen_l_box_deal_damage(EvtEntry * script, bool isFirstCall);
bool fn_8014A104();
s32 fn_80102604(EvtEntry * script, bool isFirstCall);
s32 fn_80103B9C(EvtEntry * script, bool isFirstCall);
s32 fn_80103BCC(EvtEntry * script, bool isFirstCall);
s32 fn_80106C20(EvtEntry * script, bool isFirstCall);
s32 fn_8010804C(EvtEntry * script, bool isFirstCall);
s32 fn_80108AD4(EvtEntry * script, bool isFirstCall);
s32 fn_80109628(EvtEntry * script, bool isFirstCall);
s32 fn_801097E4(EvtEntry * script, bool isFirstCall);
s32 fn_801098B8(EvtEntry * script, bool isFirstCall);
s32 fn_80109DA8(EvtEntry * script, bool isFirstCall);
s32 fn_8010B264(EvtEntry * script, bool isFirstCall);
s32 fn_8010B57C(EvtEntry * script, bool isFirstCall);
s32 fn_8010B648(EvtEntry * script, bool isFirstCall);
s32 fn_8010B730(EvtEntry * script, bool isFirstCall);
s32 fn_8010BA08(EvtEntry * script, bool isFirstCall);
BOOL fn_801B15A8(NPCEntry * npc);
s32 npcHandleHitXp(MarioWork * mp, NPCEntry * npc, s32 baseXp, s32 combo);
void fn_801CF8F8(NPCEntry * npc);
BOOL fn_801D0A68(NPCEntry * npc, BOOL * enabled, BOOL * special);
s32 fn_801D0B64();
void fn_801CC0CC(NPCEntry * npc, f32 duration);
void fn_80100AA0(EvtEntry * script, u32 flags, NPCEntry * npc, const char * name,
                 f32 * dx, f32 * dz, s32 * facing);
bool fn_80100BF0(NPCEntry * npc, Vec3 target, s32 * result, f32 radius, f32 distance, u32 flags);
bool fn_80101480(NPCEntry * npc, s32 * result, f32 limit, f32 distance);

f32 _intplGetFloat(s32 mode, f32 t)
{
    if (t > 1.0f)
        t = 1.0f;

    f32 remaining;
    f32 result;
    switch (mode)
    {
        case INTPL_MODE_LINEAR:
            result = t;
            break;
        case INTPL_MODE_QUADRATIC_IN:
            result = t * t;
            break;
        case INTPL_MODE_CUBIC_IN:
            result = t * t * t;
            break;
        case INTPL_MODE_QUARTIC_IN:
            result = t * t * t * t;
            break;
        case INTPL_MODE_COS_SLOW_OVERSHOOT:
            result = 1.0f - (1.0f - t) * ((1.0f - t) * cosf(4.0f * (t / PI)));
            break;
        case INTPL_MODE_COS_FAST_OVERSHOOT:
            result = 1.0f - (1.0f - t) * ((1.0f - t) * cosf(4.0f * (t * t / PI) / 15.0f));
            break;
        case INTPL_MODE_QUADRATIC_OUT:
            remaining = 1.0f - t;
            result = 1.0f - remaining * remaining;
            break;
        case INTPL_MODE_CUBIC_OUT:
            remaining = 1.0f - t;
            result = 1.0f - remaining * remaining * remaining;
            break;
        case INTPL_MODE_QUARTIC_OUT:
            remaining = 1.0f - t;
            result = 1.0f - remaining * remaining * remaining * remaining;
            break;
        case INTPL_MODE_COS_BOUNCE:
        {
            f32 bounce = (1.0f - t) * ((1.0f - t) * cosf(4.0f * (t * t / PI) / 40.0f));
            if (bounce < 0.0f)
                bounce = -bounce;
            result = 1.0f - bounce;
            break;
        }
        case INTPL_MODE_COS_IN_OUT:
            result = (1.0f - cosf(PI * t)) / 2.0f;
            break;
        case INTPL_MODE_SIN_OUT:
            result = sinf((PI / 2.0f) * t);
            break;
        case INTPL_MODE_COS_IN:
            result = 1.0f - cosf((PI / 2.0f) * t);
            break;
        default:
            result = 0.0f;
            break;
    }
    return result;
}

// The target and mario aliases return MarioWork through the shared event interface.
NPCEntry * evtNpcNameToPtr(EvtEntry * entry, const char * name)
{
    if (strcmp(name, "me") == 0)
        return (NPCEntry *) entry->ownerNPC;
    if (strcmp(name, "target") == 0)
        return (NPCEntry *) marioGetPtr();
    if (strcmp(name, "master") == 0)
        return ((NPCEntry *) entry->ownerNPC)->master;
    if (strcmp(name, "slave_0") == 0)
        return ((NPCEntry *) entry->ownerNPC)->slaves[0];
    if (strcmp(name, "slave_1") == 0)
        return ((NPCEntry *) entry->ownerNPC)->slaves[1];
    if (strcmp(name, "slave_2") == 0)
        return ((NPCEntry *) entry->ownerNPC)->slaves[2];
    if (strcmp(name, "slave_3") == 0)
        return ((NPCEntry *) entry->ownerNPC)->slaves[3];
    if (strcmp(name, "mario") != 0)
        return npcNameToPtr(name);
    return (NPCEntry *) marioGetPtr();
}

NPCEntry * evtNpcNameToPtr_NoAssert(EvtEntry * entry, const char * name)
{
    if (name == NULL)
        return NULL;
    if (strcmp(name, "me") == 0)
        return (NPCEntry *) entry->ownerNPC;
    if (strcmp(name, "target") == 0)
        return (NPCEntry *) marioGetPtr();
    if (strcmp(name, "mario") == 0)
        return (NPCEntry *) marioGetPtr();
    if (strcmp(name, "master") == 0)
        return ((NPCEntry *) entry->ownerNPC)->master;
    if (strcmp(name, "slave_0") == 0)
        return ((NPCEntry *) entry->ownerNPC)->slaves[0];
    if (strcmp(name, "slave_1") == 0)
        return ((NPCEntry *) entry->ownerNPC)->slaves[1];
    if (strcmp(name, "slave_2") == 0)
        return ((NPCEntry *) entry->ownerNPC)->slaves[2];
    if (strcmp(name, "slave_3") != 0)
        return npcNameToPtr_NoAssert(name);
    return ((NPCEntry *) entry->ownerNPC)->slaves[3];
}

s32 evt_npc_get_position(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar x = args[1];
    EvtVar y = args[2];
    EvtVar z = args[3];
    if (strcmp(name, "target") == 0 || strcmp(name, "mario") == 0)
    {
        MarioWork * mp = marioGetPtr();
        evtSetFloat(script, x, mp->position.x);
        evtSetFloat(script, y, mp->position.y);
        evtSetFloat(script, z, mp->position.z);
    }
    else
    {
        NPCEntry * npc = evtNpcNameToPtr(script, name);
        evtSetFloat(script, x, npc->position.x);
        evtSetFloat(script, y, npc->position.y);
        evtSetFloat(script, z, npc->position.z);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_position(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    if (strcmp(name, "target") == 0 || strcmp(name, "mario") == 0)
    {
        MarioWork * mp = (MarioWork *) evtNpcNameToPtr(script, name);
        mp->position.x = x;
        mp->position.y = y;
        mp->position.z = z;
    }
    else
    {
        NPCEntry * npc = evtNpcNameToPtr(script, name);
        npc->position.x = x;
        npc->position.y = y;
        npc->position.z = z;
        if (npc->flag10 & 0x4000)
        {
            npc->flag10 &= ~0x4000;
            npc->unknown_0x3c8 = fn_80053BB0(&npc->position);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800fe338(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    EvtVar x = args[2];
    EvtVar y = args[3];
    EvtVar z = args[4];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    NPCPart * part = npcGetPartById(npc, partId);

    if (x != EVT_NULLPTR)
        evtSetFloat(script, x, part->position.x);
    if (y != EVT_NULLPTR)
        evtSetFloat(script, y, part->position.y);
    if (z != EVT_NULLPTR)
        evtSetFloat(script, z, part->position.z);
    return EVT_RET_CONTINUE;
}

s32 func_800fe404(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    EvtVar xArg = args[2];
    f32 x = evtGetFloat(script, xArg);
    EvtVar yArg = args[3];
    f32 y = evtGetFloat(script, yArg);
    EvtVar zArg = args[4];
    f32 z = evtGetFloat(script, zArg);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    NPCPart * part = npcGetPartById(npc, partId);

    if (xArg != EVT_NULLPTR)
        part->position.x = x;
    if (yArg != EVT_NULLPTR)
        part->position.y = y;
    if (zArg != EVT_NULLPTR)
        part->position.z = z;
    return EVT_RET_CONTINUE;
}

s32 func_800fe4e8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    EvtVar x = args[2];
    EvtVar y = args[3];
    EvtVar z = args[4];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    NPCPart * part = npcGetPartById(npc, partId);
    Vec3 pos;
    fn_801B3F84(part, &pos);

    if (x != EVT_NULLPTR)
        evtSetFloat(script, x, pos.x);
    if (y != EVT_NULLPTR)
        evtSetFloat(script, y, pos.y);
    if (z != EVT_NULLPTR)
        evtSetFloat(script, z, pos.z);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_rotation(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar x = args[1];
    EvtVar y = args[2];
    EvtVar z = args[3];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (x != EVT_NULLPTR)
        evtSetFloat(script, x, npc->m_Anim.rotation.x);
    if (y != EVT_NULLPTR)
        evtSetFloat(script, y, npc->m_Anim.rotation.y);
    if (z != EVT_NULLPTR)
        evtSetFloat(script, z, npc->m_Anim.rotation.z);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_rotate(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar xArg = args[1];
    f32 x = evtGetFloat(script, xArg);
    EvtVar yArg = args[2];
    f32 y = evtGetFloat(script, yArg);
    EvtVar zArg = args[3];
    f32 z = evtGetFloat(script, zArg);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;

    if (xArg != EVT_NULLPTR)
        npc->m_Anim.rotation.x = reviseAngle(x);
    if (yArg != EVT_NULLPTR)
        npc->m_Anim.rotation.y = reviseAngle(y);
    if (zArg != EVT_NULLPTR)
        npc->m_Anim.rotation.z = reviseAngle(z);
    return EVT_RET_CONTINUE;
}

s32 func_800fe760(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    EvtVar x = args[2];
    EvtVar y = args[3];
    EvtVar z = args[4];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    NPCPart * part = npcGetPartById(npc, partId);

    if (x != EVT_NULLPTR)
        evtSetFloat(script, x, part->m_Anim.rotation.x);
    if (y != EVT_NULLPTR)
        evtSetFloat(script, y, part->m_Anim.rotation.y);
    if (z != EVT_NULLPTR)
        evtSetFloat(script, z, part->m_Anim.rotation.z);
    return EVT_RET_CONTINUE;
}

s32 func_800fe82c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    EvtVar xArg = args[2];
    f32 x = evtGetFloat(script, xArg);
    EvtVar yArg = args[3];
    f32 y = evtGetFloat(script, yArg);
    EvtVar zArg = args[4];
    f32 z = evtGetFloat(script, zArg);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    NPCPart * part = npcGetPartById(npc, partId);

    if (xArg != EVT_NULLPTR)
        part->m_Anim.rotation.x = reviseAngle(x);
    if (yArg != EVT_NULLPTR)
        part->m_Anim.rotation.y = reviseAngle(y);
    if (zArg != EVT_NULLPTR)
        part->m_Anim.rotation.z = reviseAngle(z);
    return EVT_RET_CONTINUE;
}

s32 func_800fe92c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar xArg = args[1];
    f32 x = evtGetFloat(script, xArg);
    EvtVar yArg = args[2];
    f32 y = evtGetFloat(script, yArg);
    EvtVar zArg = args[3];
    f32 z = evtGetFloat(script, zArg);
    if (strcmp(name, "mario") == 0 || strcmp(name, "target") == 0)
    {
        MarioWork * mp = marioGetPtr();
        if (xArg != EVT_NULLPTR)
            mp->pivotPoint.x = x;
        if (yArg != EVT_NULLPTR)
            mp->pivotPoint.y = y;
        if (zArg != EVT_NULLPTR)
            mp->pivotPoint.z = z;
    }
    else
    {
        NPCEntry * npc = evtNpcNameToPtr(script, name);
        if (npc == NULL)
            return EVT_RET_CONTINUE;
        if (xArg != EVT_NULLPTR)
            npc->m_Anim.pivotPoint.x = x;
        if (yArg != EVT_NULLPTR)
            npc->m_Anim.pivotPoint.y = y;
        if (zArg != EVT_NULLPTR)
            npc->m_Anim.pivotPoint.z = z;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800fea70(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    EvtVar xArg = args[2];
    f32 x = evtGetFloat(script, xArg);
    EvtVar yArg = args[3];
    f32 y = evtGetFloat(script, yArg);
    EvtVar zArg = args[4];
    f32 z = evtGetFloat(script, zArg);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    NPCPart * part = npcGetPartById(npc, partId);

    if (xArg != EVT_NULLPTR)
        part->m_Anim.pivotPoint.x = x;
    if (yArg != EVT_NULLPTR)
        part->m_Anim.pivotPoint.y = y;
    if (zArg != EVT_NULLPTR)
        part->m_Anim.pivotPoint.z = z;
    return EVT_RET_CONTINUE;
}

s32 func_800feb54(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar x = args[1];
    EvtVar y = args[2];
    EvtVar z = args[3];
    NPCEntry * npc = evtNpcNameToPtr(script, name);

    if (x != EVT_NULLPTR)
        evtSetFloat(script, x, npc->m_Anim.unknown_0x4c.x);
    if (y != EVT_NULLPTR)
        evtSetFloat(script, y, npc->m_Anim.unknown_0x4c.y);
    if (z != EVT_NULLPTR)
        evtSetFloat(script, z, npc->m_Anim.unknown_0x4c.z);
    return EVT_RET_CONTINUE;
}

s32 func_800fec04(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar xArg = args[1];
    f32 x = evtGetFloat(script, xArg);
    EvtVar yArg = args[2];
    f32 y = evtGetFloat(script, yArg);
    EvtVar zArg = args[3];
    f32 z = evtGetFloat(script, zArg);
    NPCEntry * npc = evtNpcNameToPtr(script, name);

    if (xArg != EVT_NULLPTR)
        npc->m_Anim.unknown_0x4c.x = x;
    if (yArg != EVT_NULLPTR)
        npc->m_Anim.unknown_0x4c.y = y;
    if (zArg != EVT_NULLPTR)
        npc->m_Anim.unknown_0x4c.z = z;
    return EVT_RET_CONTINUE;
}

s32 func_800fecd0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    EvtVar x = args[2];
    EvtVar y = args[3];
    EvtVar z = args[4];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    NPCPart * part = npcGetPartById(npc, partId);

    if (x != EVT_NULLPTR)
        evtSetFloat(script, x, part->m_Anim.unknown_0x4c.x);
    if (y != EVT_NULLPTR)
        evtSetFloat(script, y, part->m_Anim.unknown_0x4c.y);
    if (z != EVT_NULLPTR)
        evtSetFloat(script, z, part->m_Anim.unknown_0x4c.z);
    return EVT_RET_CONTINUE;
}

s32 func_800fed9c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    EvtVar xArg = args[2];
    f32 x = evtGetFloat(script, xArg);
    EvtVar yArg = args[3];
    f32 y = evtGetFloat(script, yArg);
    EvtVar zArg = args[4];
    f32 z = evtGetFloat(script, zArg);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    NPCPart * part = npcGetPartById(npc, partId);

    if (xArg != EVT_NULLPTR)
        part->m_Anim.unknown_0x4c.x = x;
    if (yArg != EVT_NULLPTR)
        part->m_Anim.unknown_0x4c.y = y;
    if (zArg != EVT_NULLPTR)
        part->m_Anim.unknown_0x4c.z = z;
    return EVT_RET_CONTINUE;
}

s32 func_800fee80(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar x = args[1];
    EvtVar y = args[2];
    EvtVar z = args[3];
    NPCEntry * npc = evtNpcNameToPtr(script, name);

    if (x != EVT_NULLPTR)
        evtSetFloat(script, x, npc->m_Anim.scale.x);
    if (y != EVT_NULLPTR)
        evtSetFloat(script, y, npc->m_Anim.scale.y);
    if (z != EVT_NULLPTR)
        evtSetFloat(script, z, npc->m_Anim.scale.z);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_scale(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar xArg = args[1];
    f32 x = evtGetFloat(script, xArg);
    EvtVar yArg = args[2];
    f32 y = evtGetFloat(script, yArg);
    EvtVar zArg = args[3];
    f32 z = evtGetFloat(script, zArg);
    NPCEntry * npc = evtNpcNameToPtr(script, name);

    if (xArg != EVT_NULLPTR)
        npc->m_Anim.scale.x = x;
    if (yArg != EVT_NULLPTR)
        npc->m_Anim.scale.y = y;
    if (zArg != EVT_NULLPTR)
        npc->m_Anim.scale.z = z;
    return EVT_RET_CONTINUE;
}

s32 func_800feffc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar xArg = args[1];
    f32 x = evtGetFloat(script, xArg);
    EvtVar yArg = args[2];
    f32 y = evtGetFloat(script, yArg);
    EvtVar zArg = args[3];
    f32 z = evtGetFloat(script, zArg);
    NPCEntry * npc = evtNpcNameToPtr(script, name);

    if (xArg != EVT_NULLPTR)
        npc->m_Anim.scale.x += x;
    if (yArg != EVT_NULLPTR)
        npc->m_Anim.scale.y += y;
    if (zArg != EVT_NULLPTR)
        npc->m_Anim.scale.z += z;
    return EVT_RET_CONTINUE;
}

s32 func_800ff100(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar xArg = args[1];
    f32 x = evtGetFloat(script, xArg);
    EvtVar yArg = args[2];
    f32 y = evtGetFloat(script, yArg);
    EvtVar zArg = args[3];
    f32 z = evtGetFloat(script, zArg);
    NPCEntry * npc = evtNpcNameToPtr(script, name);

    if (xArg != EVT_NULLPTR)
        npc->m_Anim.unknown_0xac.x = x;
    if (yArg != EVT_NULLPTR)
        npc->m_Anim.unknown_0xac.y = y;
    if (zArg != EVT_NULLPTR)
        npc->m_Anim.unknown_0xac.z = z;
    return EVT_RET_CONTINUE;
}

s32 func_800ff1cc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    EvtVar x = args[2];
    EvtVar y = args[3];
    EvtVar z = args[4];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    NPCPart * part = npcGetPartById(npc, partId);

    if (x != EVT_NULLPTR)
        evtSetFloat(script, x, part->m_Anim.scale.x);
    if (y != EVT_NULLPTR)
        evtSetFloat(script, y, part->m_Anim.scale.y);
    if (z != EVT_NULLPTR)
        evtSetFloat(script, z, part->m_Anim.scale.z);
    return EVT_RET_CONTINUE;
}

s32 func_800ff2a8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    EvtVar xArg = args[2];
    f32 x = evtGetFloat(script, xArg);
    EvtVar yArg = args[3];
    f32 y = evtGetFloat(script, yArg);
    EvtVar zArg = args[4];
    f32 z = evtGetFloat(script, zArg);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    if (partId == -1)
    {
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
        {
            if (xArg != EVT_NULLPTR)
                part->m_Anim.scale.x = x;
            if (yArg != EVT_NULLPTR)
                part->m_Anim.scale.y = y;
            if (zArg != EVT_NULLPTR)
                part->m_Anim.scale.z = z;
        }
    }
    else
    {
        NPCPart * part = npcGetPartById(npc, partId);

        if (xArg != EVT_NULLPTR)
            part->m_Anim.scale.x = x;
        if (yArg != EVT_NULLPTR)
            part->m_Anim.scale.y = y;
        if (zArg != EVT_NULLPTR)
            part->m_Anim.scale.z = z;
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ff3ec(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 partId = evtGetValue(script, args[1]);
    NPCPart * part = npcGetPartById(npc, partId);
    part->m_Anim.unknown_0xcc = (u8) evtGetValue(script, args[2]);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_color(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    EvtVar redArg = args[1];
    s32 red = evtGetValue(script, redArg);
    EvtVar greenArg = args[2];
    s32 green = evtGetValue(script, greenArg);
    EvtVar blueArg = args[3];
    s32 blue = evtGetValue(script, blueArg);
    EvtVar alphaArg = args[4];
    s32 alpha = evtGetValue(script, alphaArg);

    if (redArg != EVT_NULLPTR)
    {
        if (red < 0)
            red = 0;
        if (red > 255)
            red = 255;
        npc->m_Anim.color.r = (u8) red;
    }
    if (greenArg != EVT_NULLPTR)
    {
        if (green < 0)
            green = 0;
        if (green > 255)
            green = 255;
        npc->m_Anim.color.g = (u8) green;
    }
    if (blueArg != EVT_NULLPTR)
    {
        if (blue < 0)
            blue = 0;
        if (blue > 255)
            blue = 255;
        npc->m_Anim.color.b = (u8) blue;
    }
    if (alphaArg != EVT_NULLPTR)
    {
        if (alpha < 0)
            alpha = 0;
        if (alpha > 255)
            alpha = 255;
        npc->m_Anim.color.a = (u8) alpha;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_part_color(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 partId = evtGetValue(script, args[1]);
    NPCPart * part = npcGetPartById(npc, partId);
    EvtVar redArg = args[2];
    s32 red = evtGetValue(script, redArg);
    EvtVar greenArg = args[3];
    s32 green = evtGetValue(script, greenArg);
    EvtVar blueArg = args[4];
    s32 blue = evtGetValue(script, blueArg);
    EvtVar alphaArg = args[5];
    s32 alpha = evtGetValue(script, alphaArg);

    if (redArg != EVT_NULLPTR)
    {
        if (red < 0)
            red = 0;
        if (red > 255)
            red = 255;
        part->m_Anim.color.r = (u8) red;
    }
    if (greenArg != EVT_NULLPTR)
    {
        if (green < 0)
            green = 0;
        if (green > 255)
            green = 255;
        part->m_Anim.color.g = (u8) green;
    }
    if (blueArg != EVT_NULLPTR)
    {
        if (blue < 0)
            blue = 0;
        if (blue > 255)
            blue = 255;
        part->m_Anim.color.b = (u8) blue;
    }
    if (alphaArg != EVT_NULLPTR)
    {
        if (alpha < 0)
            alpha = 0;
        if (alpha > 255)
            alpha = 255;
        part->m_Anim.color.a = (u8) alpha;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_all_part_color(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    EvtVar redArg = args[1];
    s32 red = evtGetValue(script, redArg);
    EvtVar greenArg = args[2];
    s32 green = evtGetValue(script, greenArg);
    EvtVar blueArg = args[3];
    s32 blue = evtGetValue(script, blueArg);
    EvtVar alphaArg = args[4];
    s32 alpha = evtGetValue(script, alphaArg);
    evt_npc_set_color(script, isFirstCall);
    if (npc->m_Anim.animGroupMask != 0)
    {
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
        {
            if (!(part->m_Anim.animGroupMask & npc->m_Anim.animGroupMask))
                continue;
            if (redArg != EVT_NULLPTR)
            {
                if (red < 0)
                    red = 0;
                if (red > 255)
                    red = 255;
                part->m_Anim.color.r = (u8) red;
            }
            if (greenArg != EVT_NULLPTR)
            {
                if (green < 0)
                    green = 0;
                if (green > 255)
                    green = 255;
                part->m_Anim.color.g = (u8) green;
            }
            if (blueArg != EVT_NULLPTR)
            {
                if (blue < 0)
                    blue = 0;
                if (blue > 255)
                    blue = 255;
                part->m_Anim.color.b = (u8) blue;
            }
            if (alphaArg != EVT_NULLPTR)
            {
                if (alpha < 0)
                    alpha = 0;
                if (alpha > 255)
                    alpha = 255;
                part->m_Anim.color.a = (u8) alpha;
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_800ff86c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar x = args[1];
    EvtVar y = args[2];
    EvtVar z = args[3];
    NPCEntry * npc = evtNpcNameToPtr(script, name);

    evtSetFloat(script, x, npc->unknown_0x2e0.x);
    evtSetFloat(script, y, npc->unknown_0x2e0.y);
    evtSetFloat(script, z, npc->unknown_0x2e0.z);
    return EVT_RET_CONTINUE;
}

s32 func_800ff8f8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);

    npc->unknown_0x2e0.x = x;
    npc->unknown_0x2e0.y = y;
    npc->unknown_0x2e0.z = z;
    return EVT_RET_CONTINUE;
}

s32 fn_800FEFF8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode out = args[0];
    f32 min = evtGetFloat(script, args[1]);
    f32 max = evtGetFloat(script, args[2]);
    f32 angle = evtGetFloat(script, out);
    f32 range = max - min;
    if (range <= 0.0f)
        angle += min;
    else
        angle += min + rand() % (s32) range;
    evtSetFloat(script, out, reviseAngle(angle));
    return EVT_RET_CONTINUE;
}

s32 fn_800FF108(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode xOut = args[0];
    EvtScriptCode zOut = args[1];
    f32 cosine, sine, radians;
    f32 angle = reviseAngle(evtGetFloat(script, args[2]));
    f32 distance = evtGetFloat(script, args[3]);
    f32 x = evtGetFloat(script, xOut);
    f32 z = evtGetFloat(script, zOut);
    radians = DEG_TO_RAD(angle);
    sine = sinf(radians);
    cosine = cosf(radians);
    x += distance * sine;
    z -= distance * cosine;
    evtSetFloat(script, xOut, x);
    evtSetFloat(script, zOut, z);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED evt_npc_walk_to
s32 evt_npc_jump_to(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = evtNpcNameToPtr(script, (const char *) evtGetValue(script, args[0]));
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    f32 height = evtGetFloat(script, args[4]);
    s32 duration = evtGetValue(script, args[5]);

    if (isFirstCall)
    {
        npc->jumpStart = npc->position;
        script->startTime = script->lifetime;
        script->tempF[1] = -4.0f * height;
        script->tempF[2] = y - npc->jumpStart.y - script->tempF[1];
        script->tempU[3] = npc->flag8 & 8;
        npc->flag8 &= ~8;
    }

    s32 elapsed = (s32) OSTicksToMilliseconds((u32) script->lifetime - (u32) script->startTime);
    if (elapsed < duration)
    {
        f32 t = (f32) elapsed / duration;
        npc->position.x = npc->jumpStart.x * (1.0f - t) + x * t;
        npc->position.z = npc->jumpStart.z * (1.0f - t) + z * t;
        npc->position.y = t * (script->tempF[1] * t + script->tempF[2]) + npc->jumpStart.y;
        npc->flag8 |= script->tempU[3];
        return EVT_RET_BLOCK_WEAK;
    }
    npc->position = (Vec3) {x, y, z};
    return EVT_RET_CONTINUE;
}
s32 fn_80175E3C();

static inline void updateArcDirection(NPCEntry * npc, EvtEntry * script, u32 flags)
{
    if ((flags & 0x10) && npc->unknown_0x408 != NULL)
        npc->moveAngle = reviseAngle(180.0f + npc->moveAngle);
    if (npc->flag46C & 8)
    {
        npc->flag46C &= ~8;
        if (!(flags & 0x100))
            npc->moveAngle = reviseAngle(180.0f + npc->moveAngle);
    }
    if (flags & 0x10000)
    {
        if (!(npc->flag10 & 0x10000000) && !npc->unknown_0x58c && !npc->unknown_0x590)
            script->tempS[1] = 0;
        if (!fn_80175E3C() &&
            ((0.0f == marioGetPtr()->invincibilityTimer && (npc->flag10 & 0x10000000)) ||
             (npc->unknown_0x58c && !script->tempS[1]) ||
             (npc->unknown_0x590 && !script->tempS[1])))
            npc->moveAngle = reviseAngle(180.0f + npc->moveAngle);
    }
}

static inline void finishArc(NPCEntry * npc)
{
    npc->moveSpeed = 0.0f;
    npc->unknown_0x3bc = 0.0f;
    npc->unknown_0x498 = 1.0f;
    npc->gravity = 1.0f;
    fn_801C98AC(npc, &npc->moveSound);
    if (npc->moveResult != 1 && !(npc->flag46C & 0x80000000) &&
        npc->unknown_0x430 > 0 && npc->moveSound.landingSound != NULL)
        spsndSFXOn_3D(npc->moveSound.landingSound, &npc->position);
}

s32 evt_npc_arc_to(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 horizontal = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    f32 duration = evtGetValue(script, args[4]) / 1000.0f;
    f32 speed = evtGetFloat(script, args[5]);
    f32 height = evtGetFloat(script, args[6]);
    s32 type = evtGetValue(script, args[7]);
    u32 flags = (u32) args[8];
    u8 soundMode = (u8) evtGetValue(script, args[9]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    f32 peak = height;
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    Vec3 delta;
    if (isFirstCall)
    {
        script->tempS[1] = 1;
        npc->moveResult = 0;
        npc->unknown_0x42c = 0;
        npc->unknown_0x428 = 0;
        npc->unknown_0x418 = 0;
        npc->moveTarget.x = horizontal;
        npc->moveTarget.y = y;
        npc->moveTarget.z = z;
        npc->jumpStart.x = npc->position.x;
        npc->jumpStart.y = npc->position.y;
        npc->jumpStart.z = npc->position.z;
        PSVECSubtract(&npc->moveTarget, &npc->jumpStart, &delta);
        // Reuse the X argument for horizontal distance after storing the target.
        horizontal = sqrtf(delta.x * delta.x + delta.z * delta.z);
        npc->moveAngle = angleABf(0.0f, 0.0f, delta.x, delta.z);
        npc->moveSpeed = speed;
        npc->moveDuration = 0.0f;
        npc->moveDelta.y = 0.0f;
        npc->unknown_0x3bc = 0.0f;
        npc->unknown_0x498 = 1.0f;
        f32 rise = npc->moveTarget.y - npc->jumpStart.y;
        if (height)
        {
            if (rise > 0.0f)
                peak = height + rise;
            npc->unknown_0x3bc = 0.0f;
            switch (type)
            {
                case 0:
                {
                    if (0.0f == duration)
                    {
                        npc->unknown_0x3bc = height;
                        break;
                    }
                    f32 time;
                    if (npc->moveSpeed > 0.1)
                    {
                        time = horizontal / npc->moveSpeed;
                        if (0.0f == time)
                            time = duration;
                    }
                    else
                    {
                        npc->moveSpeed = horizontal / duration;
                        time = duration;
                    }
                    if (0.0f == time)
                        time = 1.0f;
                    f32 halfTime = 0.5f * time;
                    npc->unknown_0x3bc = -(time * (-686.0f * npc->gravity * time)) / time;
                    f32 arcHeight = npc->unknown_0x3bc * halfTime +
                                    halfTime * (-686.0f * npc->gravity * halfTime);
                    if (0.0f != arcHeight)
                        npc->unknown_0x498 = peak / arcHeight;
                    break;
                }
                case 1:
                {
                    if (0.0f == duration)
                    {
                        npc->unknown_0x3bc = height;
                        break;
                    }
                    f32 halfTime = 0.5f * duration;
                    npc->unknown_0x3bc =
                        -(duration * (-686.0f * npc->gravity * duration)) / duration;
                    f32 arcHeight = npc->unknown_0x3bc * halfTime +
                                    halfTime * (-686.0f * npc->gravity * halfTime);
                    if (0.0f != arcHeight)
                        npc->unknown_0x498 = peak / arcHeight;
                    break;
                }
                default:
                    __assert2(__FILE__, 1719, "0", "存在しないタイプを指定\n");
                    return EVT_RET_CONTINUE_WEAK;
            }
        }
        else
        {
            if (rise >= 0.0f)
                return EVT_RET_CONTINUE_WEAK;
            switch (type)
            {
                case 0:
                    if (npc->moveSpeed > 0.1)
                    {
                        f32 time = duration > 0.0f ? duration : horizontal / npc->moveSpeed;
                        if (time > 0.0f)
                            npc->unknown_0x498 =
                                rise / (time * (-686.0f * npc->gravity * time));
                        else
                            npc->unknown_0x498 = 1.0f;
                    }
                    else if (duration > 0.0f)
                        npc->gravity = rise / (duration * duration) / -686.0f;
                    break;
                case 1:
                    break;
                default:
                    __assert2(__FILE__, 1764, "0", "存在しないタイプを指定\n");
                    return EVT_RET_CONTINUE_WEAK;
            }
        }

        fn_801C9540(npc, &npc->moveSound, soundMode);
        fn_801C9560(npc, &npc->moveSound, &npc->position);
        if (flags & 0x1000)
            npc->flag46C |= 0x100;
        if (flags & 0x100000)
            npc->moveDuration = duration;
        return EVT_RET_BLOCK_WEAK;
    }

    fn_801C9560(npc, &npc->moveSound, &npc->position);
    updateArcDirection(npc, script, flags);
    npc->moveDelta.x += npc->deltaSeconds * (npc->moveSpeed * sinf(DEG_TO_RAD(npc->moveAngle)));
    npc->moveDelta.z += npc->deltaSeconds * (npc->moveSpeed * -cosf(DEG_TO_RAD(npc->moveAngle)));
    if ((flags & 4) && npc->unknown_0x408 != NULL)
    {
        npc->moveResult = 1;
        return EVT_RET_CONTINUE_WEAK;
    }
    if (npc->moveDuration > 0.0f && npc->unknown_0x420 >= npc->moveDuration)
    {
        npc->moveResult = 6;
        return EVT_RET_CONTINUE_WEAK;
    }
    if (npc->flag46C & 1)
        return EVT_RET_BLOCK_WEAK;
    finishArc(npc);
    return EVT_RET_CONTINUE_WEAK;
}

s32 fn_8010044C(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    f32 horizontal = evtGetFloat(script, args[2]);
    f32 y = evtGetFloat(script, args[3]);
    f32 z = evtGetFloat(script, args[4]);
    f32 duration = evtGetValue(script, args[5]) / 1000.0f;
    f32 speed = evtGetFloat(script, args[6]);
    f32 height = evtGetFloat(script, args[7]);
    s32 type = evtGetValue(script, args[8]);
    u32 flags = (u32) args[9];
    NPCPart * part = npcGetPartById(evtNpcNameToPtr(script, name), partId);
    f32 peak = height;
    if (isFirstCall)
    {
        Vec3 delta;
        part->moveResult = 0;
        part->unknown_0x304 = 0;
        part->unknown_0x300 = 0;
        part->unknown_0x30c = 0;
        part->unknown_0x308 = 0;
        part->moveTarget.x = horizontal;
        part->moveTarget.y = y;
        part->moveTarget.z = z;
        part->jumpStart.x = part->position.x;
        part->jumpStart.y = part->position.y;
        part->jumpStart.z = part->position.z;
        PSVECSubtract(&part->moveTarget, &part->jumpStart, &delta);
        // Reuse the X argument for horizontal distance after storing the target.
        horizontal = sqrtf(delta.x * delta.x + delta.z * delta.z);
        part->reflectAngle = angleABf(0.0f, 0.0f, delta.x, delta.z);
        part->moveSpeed = speed;
        part->unknown_0x328 = 0.0f;
        part->moveDelta.y = 0.0f;
        part->unknown_0x350 = 0.0f;
        part->unknown_0x354 = 1.0f;
        f32 rise = part->moveTarget.y - part->jumpStart.y;
        if (height)
        {
            if (rise > 0.0f)
                peak = height + rise;
            part->unknown_0x350 = 0.0f;
            switch (type)
            {
                case 0:
                {
                    if (0.0f == duration)
                    {
                        part->unknown_0x350 = height;
                        break;
                    }
                    f32 time;
                    if (part->moveSpeed > 0.1)
                    {
                        time = horizontal / part->moveSpeed;
                        if (0.0f == time)
                            time = duration;
                    }
                    else
                    {
                        part->moveSpeed = horizontal / duration;
                        time = duration;
                    }
                    if (0.0f == time)
                        time = 1.0f;
                    f32 halfTime = 0.5f * time;
                    part->unknown_0x350 = -(time * (-686.0f * part->gravity * time)) / time;
                    f32 arcHeight = part->unknown_0x350 * halfTime +
                                    halfTime * (-686.0f * part->gravity * halfTime);
                    if (0.0f != arcHeight)
                        part->unknown_0x354 = peak / arcHeight;
                    break;
                }
                case 1:
                {
                    if (0.0f == duration)
                    {
                        part->unknown_0x350 = height;
                        break;
                    }
                    f32 halfTime = 0.5f * duration;
                    part->unknown_0x350 =
                        -(duration * (-686.0f * part->gravity * duration)) / duration;
                    f32 arcHeight = part->unknown_0x350 * halfTime +
                                    halfTime * (-686.0f * part->gravity * halfTime);
                    if (0.0f != arcHeight)
                        part->unknown_0x354 = peak / arcHeight;
                    break;
                }
                default:
                    __assert2(__FILE__, 1988, "0", "存在しないタイプを指定\n");
                    return EVT_RET_CONTINUE_WEAK;
            }
        }
        else
        {
            if (rise >= 0.0f)
                return EVT_RET_CONTINUE_WEAK;
            switch (type)
            {
                case 0:
                    if (part->moveSpeed > 0.1)
                    {
                        f32 time = duration > 0.0f ? duration : horizontal / part->moveSpeed;
                        if (time > 0.0f)
                            part->unknown_0x354 =
                                rise / (time * (-686.0f * part->gravity * time));
                        else
                            part->unknown_0x354 = 1.0f;
                    }
                    else if (duration > 0.0f)
                        part->gravity = rise / (duration * duration) / -686.0f;
                    break;
                case 1:
                    break;
                default:
                    __assert2(__FILE__, 2033, "0", "存在しないタイプを指定\n");
                    return EVT_RET_CONTINUE_WEAK;
            }
        }
        return EVT_RET_BLOCK_WEAK;
    }

    if ((flags & 0x10) && part->moveHit != NULL)
        part->reflectAngle = reviseAngle(180.0f + part->reflectAngle);
    part->moveDelta.x +=
        part->deltaSeconds * (part->moveSpeed * sinf(DEG_TO_RAD(part->reflectAngle)));
    part->moveDelta.z +=
        part->deltaSeconds * (part->moveSpeed * -cosf(DEG_TO_RAD(part->reflectAngle)));
    if ((flags & 4) && part->moveHit != NULL)
        part->moveResult = 1;
    if (part->flag38 & 1)
        return EVT_RET_BLOCK_WEAK;
    part->moveSpeed = 0.0f;
    part->unknown_0x350 = 0.0f;
    part->unknown_0x354 = 1.0f;
    part->gravity = 1.0f;
    return EVT_RET_CONTINUE_WEAK;
}

// NOT_DECOMPILED fn_8010097C

void fn_80100AA0(EvtEntry * script, u32 flags, NPCEntry * npc, const char * name,
                 f32 * dx, f32 * dz, s32 * facing)
{
    f32 x, z;
    if (strcmp(name, "mario") == 0 || strcmp(name, "target") == 0)
    {
        script->tempS[0] = 0;
        MarioWork * mp = marioGetPtr();
        script->tempS[1] = (s32) mp;
        x = mp->position.x - npc->position.x;
        z = mp->position.z - npc->position.z;
    }
    else
    {
        script->tempS[0] = 1;
        NPCEntry * target = evtNpcNameToPtr(script, name);
        script->tempS[1] = (s32) target;
        x = target->position.x - npc->position.x;
        z = target->position.z - npc->position.z;
    }
    s32 direction;
    if (!npc->flippedTo3d)
    {
        if (x >= 0.0f)
            direction = 1;
        else
            direction = -1;
    }
    else
    {
        if (z >= 0.0f)
            direction = 1;
        else
            direction = -1;
    }
    s32 axis = npc->axisMovementUnit;
    if (flags & 4)
        axis = -1;
    if (flags & 8)
        axis = 1;
    *dx = x;
    *dz = z;
    *facing = axis == direction;
}

bool fn_80100BF0(NPCEntry * npc, Vec3 target, s32 * result, f32 radius, f32 distance, u32 flags)
{
    Vec3 delta;
    s32 done = 0;
    PSVECSubtract(&target, &npc->position, &delta);
    // The initial distance is evaluated even though the first check uses the argument.
    (void) sqrt(delta.x * delta.x + delta.z * delta.z);
    if (npc->moveDuration && npc->moveDuration <= npc->moveElapsed)
    {
        *result = 6;
        done = 1;
    }
    else if (radius > 0.0f)
    {
        bool close;
        if ((flags & 0x10) && camCheck3d(CAM_ID_3D))
        {
            if (distance < 0.2f * radius)
                close = true;
            else
                close = false;
        }
        else
            close = distance < radius;
        if (close)
        {
            if (flags & 0x10)
            {
                if (camCheck3d(CAM_ID_3D))
                {
                    Vec3 pos;
                    pos.x = npc->position.x;
                    pos.y = npc->position.y;
                    pos.z = npc->position.z;
                    pos.z += 0.7f * radius;
                    PSVECSubtract(&target, &pos, &delta);
                    f32 horizontal = sqrtf(delta.x * delta.x + delta.z * delta.z);
                    if (horizontal < 0.3f * radius)
                    {
                        *result = 7;
                        done = 1;
                    }
                    else
                    {
                        pos.z -= 0.7f * radius;
                        PSVECSubtract(&target, &pos, &delta);
                        horizontal = sqrtf(delta.x * delta.x + delta.z * delta.z);
                        if (horizontal < 0.3f * radius)
                        {
                            *result = 7;
                            done = 1;
                        }
                    }
                }
                else if (flags & 0x20)
                {
                    *result = 7;
                    done = 1;
                }
            }
            else
            {
                *result = 7;
                done = 1;
            }
        }
    }
    return done != 0;
}

s32 fn_80100E0C(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * target = (const char *) evtGetValue(script, args[1]);
    f32 duration = evtGetValue(script, args[2]) / 1000.0f;
    f32 speed = evtGetFloat(script, args[3]);
    f32 radius = evtGetFloat(script, args[4]);
    f32 turnRate = evtGetFloat(script, args[5]);
    u32 flags = (u32) args[6];
    u8 soundMode = (u8) evtGetValue(script, args[7]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    Vec3 delta;
    Vec3 targetPos = {0.0f, 0.0f, 0.0f};
    s32 facing;
    f32 dx, dz;
    if (isFirstCall)
    {
        npc->unknown_0x42c = 0;
        npc->unknown_0x428 = 0;
        npc->moveResult = 0;
        fn_80100AA0(script, flags, npc, target, &dx, &dz, &facing);
        if ((flags & 3) && !facing && (!(flags & 2) || npc->unknown_0x40c != NULL))
        {
            npc->moveResult = 8;
            return EVT_RET_CONTINUE_WEAK;
        }
        npc->moveAngle = angleABf(0.0f, 0.0f, dx, dz);
        npc->moveSpeed = speed;
        if (0.0f == speed)
            return EVT_RET_CONTINUE;
        npc->moveDuration = duration;
        targetPos.x = dx;
        targetPos.z = dz;
        f32 distance = sqrtf(dx * dx + dz * dz);
        if (fn_80100BF0(npc, targetPos, &npc->moveResult, radius, distance, flags))
        {
            npc->moveSpeed = 0.0f;
            return EVT_RET_CONTINUE_WEAK;
        }
        fn_801C9540(npc, &npc->moveSound, soundMode);
        fn_801C9560(npc, &npc->moveSound, &npc->position);
        return EVT_RET_BLOCK_WEAK;
    }
    if (flags & 3)
    {
        fn_80100AA0(script, flags, npc, target, &dx, &dz, &facing);
        if (!facing && (!(flags & 2) || npc->unknown_0x40c != NULL))
        {
            npc->moveResult = 8;
            return EVT_RET_CONTINUE;
        }
    }
    fn_801C9560(npc, &npc->moveSound, &npc->position);
    f32 distance = 1000.0f;
    if (!(npc->flag46C & 1))
    {
        if (script->tempS[0] == 0)
        {
            MarioWork * mp = (MarioWork *) script->tempS[1];
            npc->moveTarget.x = mp->position.x;
            npc->moveTarget.y = mp->position.y;
            npc->moveTarget.z = mp->position.z;
        }
        else
        {
            NPCEntry * other = (NPCEntry *) script->tempS[1];
            npc->moveTarget.x = other->position.x;
            npc->moveTarget.y = other->position.y;
            npc->moveTarget.z = other->position.z;
        }
        targetPos.x = npc->moveTarget.x;
        targetPos.y = npc->moveTarget.y;
        targetPos.z = npc->moveTarget.z;
        if ((flags & 0x10) && camCheck3d(CAM_ID_3D))
        {
            Vec3 front = targetPos;
            Vec3 back = targetPos;
            Vec3 offset;
            front.z += 0.7f * radius;
            back.z -= 0.7f * radius;
            PSVECSubtract(&front, &npc->position, &offset);
            f32 frontDist = sqrtf(offset.x * offset.x + offset.z * offset.z);
            PSVECSubtract(&back, &npc->position, &offset);
            f32 backDist = sqrtf(offset.x * offset.x + offset.z * offset.z);
            if (frontDist < backDist)
            {
                npc->moveTarget.x = front.x;
                npc->moveTarget.y = front.y;
                npc->moveTarget.z = front.z;
            }
            else
            {
                npc->moveTarget.x = back.x;
                npc->moveTarget.y = back.y;
                npc->moveTarget.z = back.z;
            }
        }
        if ((flags & 0x1000) && npc->unknown_0x408 != NULL)
            turnRate = 360.0f * npc->deltaSeconds;
        npc->jumpStart.x = npc->position.x;
        npc->jumpStart.y = npc->position.y;
        npc->jumpStart.z = npc->position.z;
        PSVECSubtract(&npc->moveTarget, &npc->jumpStart, &delta);
        distance = sqrtf(delta.x * delta.x + delta.z * delta.z);
        f32 angle = angleABf(0.0f, 0.0f, delta.x, delta.z);
        f32 difference = compAngle(npc->moveAngle, angle);
        if ((f32) fabs(difference) <= turnRate * npc->deltaSeconds)
            npc->moveAngle = angle;
        else
        {
            if (difference > 0.0f)
                npc->moveAngle += turnRate * npc->deltaSeconds;
            else
                npc->moveAngle -= turnRate * npc->deltaSeconds;
            npc->moveAngle = reviseAngle(npc->moveAngle);
        }
    }
    if (fn_80100BF0(npc, targetPos, &npc->moveResult, radius, distance, flags))
    {
        npc->moveSpeed = 0.0f;
        fn_801C98AC(npc, &npc->moveSound);
        return EVT_RET_CONTINUE_WEAK;
    }
    npc->moveSpeed = speed;
    Vec3 step;
    step.x = npc->deltaSeconds * (npc->moveSpeed * sinf(DEG_TO_RAD(npc->moveAngle)));
    step.z = npc->deltaSeconds * (npc->moveSpeed * -cosf(DEG_TO_RAD(npc->moveAngle)));
    if (flags & 0x100000)
    {
        if (step.x > 0.0f)
        {
            if (npc->position.x >= 750.0f)
                step.x = 0.0f;
        }
        else if (npc->position.x <= -750.0f)
            step.x = 0.0f;
        if (step.z > 0.0f)
        {
            if (npc->position.z >= 175.0f)
                step.z = 0.0f;
        }
        else if (npc->position.z <= -175.0f)
            step.z = 0.0f;
    }
    npc->moveDelta.x += step.x;
    npc->moveDelta.z += step.z;
    return EVT_RET_BLOCK_WEAK;
}

bool fn_80101480(NPCEntry * npc, s32 * result, f32 limit, f32 distance)
{
    s32 done = 0;
    Vec3 delta;
    PSVECSubtract(&npc->moveTarget, &npc->position, &delta);
    // US0 calculates the planar distance but branches on the caller's distance.
    (void) sqrt(delta.x * delta.x + delta.z * delta.z);
    if (npc->moveDuration && npc->moveDuration <= npc->moveElapsed)
    {
        *result = 6;
        done = 1;
    }
    else if (limit > 0.0f && distance > limit)
    {
        *result = 7;
        done = 1;
    }
    return done != 0;
}

// US0 calls the movement stop check out of line at both sites.
#pragma dont_inline on
s32 fn_80101568(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * target = (const char *) evtGetValue(script, args[1]);
    f32 duration = evtGetValue(script, args[2]) / 1000.0f;
    f32 speed = evtGetFloat(script, args[3]);
    f32 radius = evtGetFloat(script, args[4]);
    f32 turnRate = evtGetFloat(script, args[5]);
    u32 flags = (u32) args[6];
    u8 soundMode = (u8) evtGetValue(script, args[7]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    Vec3 delta;
    f32 dx, dz;
    s32 facing;
    if (isFirstCall)
    {
        npc->unknown_0x42c = 0;
        npc->unknown_0x428 = 0;
        npc->moveResult = 0;
        fn_80100AA0(script, flags, npc, target, &dx, &dz, &facing);
        npc->moveAngle = angleABf(dx, dz, 0.0f, 0.0f);
        npc->moveSpeed = speed;
        if (0.0f == speed)
            return EVT_RET_CONTINUE;
        npc->moveDuration = duration;
        f32 distance = sqrtf(dx * dx + dz * dz);
        if (fn_80101480(npc, &npc->moveResult, radius, distance))
        {
            npc->moveSpeed = 0.0f;
            return EVT_RET_CONTINUE_WEAK;
        }
        fn_801C9540(npc, &npc->moveSound, soundMode);
        fn_801C9560(npc, &npc->moveSound, &npc->position);
        return EVT_RET_BLOCK_WEAK;
    }
    fn_801C9560(npc, &npc->moveSound, &npc->position);
    f32 distance = 1000.0f;
    if (!(npc->flag46C & 1))
    {
        if (script->tempS[0] == 0)
        {
            MarioWork * mp = (MarioWork *) script->tempS[1];
            npc->moveTarget.x = mp->position.x;
            npc->moveTarget.y = mp->position.y;
            npc->moveTarget.z = mp->position.z;
        }
        else
        {
            NPCEntry * other = (NPCEntry *) script->tempS[1];
            npc->moveTarget.x = other->position.x;
            npc->moveTarget.y = other->position.y;
            npc->moveTarget.z = other->position.z;
        }
        npc->jumpStart.x = npc->position.x;
        npc->jumpStart.y = npc->position.y;
        npc->jumpStart.z = npc->position.z;
        PSVECSubtract(&npc->moveTarget, &npc->jumpStart, &delta);
        distance = sqrtf(delta.x * delta.x + delta.z * delta.z);
        f32 angle = angleABf(delta.x, delta.z, 0.0f, 0.0f);
        f32 difference = compAngle(npc->moveAngle, angle);
        if ((f32) fabs(difference) <= turnRate * npc->deltaSeconds)
            npc->moveAngle = angle;
        else
        {
            if (difference > 0.0f)
                npc->moveAngle += turnRate * npc->deltaSeconds;
            else
                npc->moveAngle -= turnRate * npc->deltaSeconds;
            npc->moveAngle = reviseAngle(npc->moveAngle);
        }
    }
    if (fn_80101480(npc, &npc->moveResult, radius, distance))
    {
        npc->moveSpeed = 0.0f;
        fn_801C98AC(npc, &npc->moveSound);
        return EVT_RET_CONTINUE_WEAK;
    }
    if (flags & 0x10000000)
    {
        if (strcmp(target, "mario") == 0 || strcmp(target, "target") == 0)
        {
            if (marioGetPtr()->hitObjRide != NULL)
            {
                npc->moveResult = 11;
                npc->moveSpeed = 0.0f;
                fn_801C98AC(npc, &npc->moveSound);
                return EVT_RET_CONTINUE_WEAK;
            }
        }
        else if (((NPCEntry *) script->tempS[1])->unknown_0x40c != NULL)
        {
            npc->moveResult = 11;
            npc->moveSpeed = 0.0f;
            fn_801C98AC(npc, &npc->moveSound);
            return EVT_RET_CONTINUE_WEAK;
        }
    }
    if (flags & 0x20000000)
    {
        if (!fn_8014A104())
        {
            npc->moveResult = 12;
            npc->moveSpeed = 0.0f;
            fn_801C98AC(npc, &npc->moveSound);
            return EVT_RET_CONTINUE_WEAK;
        }
        if ((flags & 0x40000000) && !npc->flippedTo3d &&
            fabsf(npc->position.x - marioGetPtr()->position.x) >= 240.0f)
        {
            npc->moveResult = 13;
            npc->moveSpeed = 0.0f;
            fn_801C98AC(npc, &npc->moveSound);
            return EVT_RET_CONTINUE_WEAK;
        }
    }
    npc->moveDelta.x += npc->deltaSeconds * (npc->moveSpeed * sinf(DEG_TO_RAD(npc->moveAngle)));
    npc->moveDelta.z += npc->deltaSeconds * (npc->moveSpeed * -cosf(DEG_TO_RAD(npc->moveAngle)));
    return EVT_RET_BLOCK_WEAK;
}
#pragma dont_inline reset

s32 fn_80101A44(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode xOut = args[0];
    f32 x = evtGetFloat(script, xOut);
    EvtScriptCode yOut = args[1];
    f32 y = evtGetFloat(script, yOut);
    EvtScriptCode zOut = args[2];
    f32 z = evtGetFloat(script, zOut);
    f32 offset = evtGetFloat(script, args[3]);
    f32 hitX, hitY, hitZ;
    f32 distance = evtGetFloat(script, args[4]);
    f32 normalX, normalY, normalZ;
    if (hitCheckAttr(x, 1.0f + y, z, 0.0f, -1.0f, 0.0f, 0x20000000,
                     &hitX, &hitY, &hitZ, &distance, &normalX, &normalY, &normalZ))
        y = hitY + offset;
    evtSetFloat(script, xOut, x);
    evtSetFloat(script, yOut, y);
    evtSetFloat(script, zOut, z);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED evt_npc_glide_to

s32 evt_npc_restart_evt_id(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (isFirstCall)
    {
        npc->flag10 &= ~3;
        npc->flags_398 |= 1;
    }
    if (npc == script->ownerNPC)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_hp(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar result = args[1];
    if (strcmp(name, "mario") == 0 || strcmp(name, "target") == 0)
    {
        MarioPouchWork * pouch = pouchGetPtr();
        evtSetValue(script, result, pouch->hp);
    }
    else
    {
        NPCEntry * npc = evtNpcNameToPtr(script, name);
        evtSetValue(script, result, (s32) npc->hp);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_max_hp(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar result = args[1];
    if (strcmp(name, "mario") == 0 || strcmp(name, "target") == 0)
    {
        MarioPouchWork * pouch = pouchGetPtr();
        evtSetValue(script, result, pouch->maxHp);
    }
    else
    {
        NPCEntry * npc = evtNpcNameToPtr(script, name);
        evtSetValue(script, result, (s32) npc->maxHp);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_hp(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    u32 hp = (u32) evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->hp = hp;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_delete(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->flag8 |= 0x80000000;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_stats_set_up(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 tribeId = evtGetValue(script, args[0]);
    BOOL includeFlagged = evtGetValue(script, args[1]);
    NPCWork * work = npcGetWorkPtr();
    s32 i;
    NPCEntry * npc = work->entries;
    for (i = 0; i < work->num; i++, npc++)
    {
        if (!(npc->flag8 & 1))
            continue;
        if (!includeFlagged && (npc->flag8 & 0x40000000))
            continue;
        if (npc->tribeId2 == tribeId)
            fn_801A9F04(npc);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_entry(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * poseName = (const char *) evtGetValue(script, args[1]);
    s32 id = evtGetValue(script, args[2]);
    NPCEntry * npc = npcEntry(name, poseName, id, false);
    npc->flag8 |= 0x40000;
    return EVT_RET_CONTINUE;
}

s32 fn_80102604(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCPartDef * part = (NPCPartDef *) evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npcAddPart(npc, part);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED evt_npc_add_flip_part

s32 evt_npc_set_anim(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 animId = evtGetValue(script, args[1]);
    s32 forceReset = evtGetValue(script, args[2]);
    if (npcSetAnim(npc, animId, forceReset))
        fn_801C144C(npc, 1);
    return EVT_RET_CONTINUE;
}

s32 func_801031a0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 partId = evtGetValue(script, args[1]);
    s32 animId = evtGetValue(script, args[2]);
    s32 forceReset = evtGetValue(script, args[3]);
    NPCPart * part = npcGetPartById(npc, partId);
    func_801c018c(part, animId, forceReset);
    if (part->updateFunc != NULL)
        part->updateFunc(part, 1);
    return EVT_RET_CONTINUE;
}

s32 func_80103268(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 animId = evtGetValue(script, args[1]);
    s32 forceReset = evtGetValue(script, args[2]);
    u32 mask = (u32) args[3];
    if (func_801c01c0(npc, animId, forceReset, mask))
        fn_801C144C(npc, 1);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_cur_anim(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, args[1], npc->m_Anim.currentAnim);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_search_anim_defs(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 id = evtGetValue(script, args[1]);
    EvtVar result = args[2];
    evtSetValue(script, result, 0);
    if (npcSearchAnimDefs(npc->m_Anim.tribeAnims, id) != NULL)
        evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_wait_anim_end(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 flags = evtGetValue(script, args[1]);
    if (npc->m_Anim.m_nPoseId == -1)
        return EVT_RET_CONTINUE;
    if (isFirstCall)
    {
        script->tempF[0] = 1.0f;
        if (flags & 2)
        {
            f32 loops = animPoseGetLoopTimes(npc->m_Anim.m_nPoseId);
            AnimPoseData_AnimData * data = animPoseGetAnimDataPtr(npc->m_Anim.m_nPoseId);
            s32 duration = (s32) data->loopData->unknown_0x8;
            script->tempF[0] = (f32) (s32) (loops + 0.99f);
            if (duration <= 0)
                return EVT_RET_CONTINUE;
        }
        return EVT_RET_BLOCK_WEAK;
    }
    if ((s32) animPoseGetAnimDataPtr(npc->m_Anim.m_nPoseId)->loopData->unknown_0x8 <= 0)
        return EVT_RET_CONTINUE;
    if (animPoseGetLoopTimes(npc->m_Anim.m_nPoseId) < script->tempF[0])
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 func_80103574(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 partId = evtGetValue(script, args[1]);
    NPCPart * part = npcGetPartById(npc, partId);
    if (isFirstCall)
    {
        script->tempS[0] = 1;
        if ((s32) animPoseGetAnimDataPtr(part->m_Anim.m_nPoseId)->loopData->unknown_0x8 <= 0)
            return EVT_RET_CONTINUE;
    }
    if (script->tempS[0] > 0)
    {
        script->tempS[0]--;
        return EVT_RET_BLOCK_WEAK;
    }
    if ((s32) animPoseGetAnimDataPtr(part->m_Anim.m_nPoseId)->loopData->unknown_0x8 <= 0)
        return EVT_RET_CONTINUE;
    if (animPoseGetLoopTimes(part->m_Anim.m_nPoseId) < 1.0f)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_flag8_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 on = evtGetValue(script, args[1]);
    u32 mask = (u32) args[2];
    if (on)
        npc->flag8 |= mask;
    else
        npc->flag8 &= ~mask;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_flagC_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 on = evtGetValue(script, args[1]);
    u32 mask = (u32) args[2];
    if (on)
        npc->flagC |= mask;
    else
        npc->flagC &= ~mask;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_flag46C_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 on = evtGetValue(script, args[1]);
    u32 mask = (u32) args[2];
    if (on)
        npc->flag46C |= mask;
    else
        npc->flag46C &= ~mask;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_flag10_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 on = evtGetValue(script, args[1]);
    u32 mask = (u32) args[2];
    if (on)
        npc->flag10 |= mask;
    else
        npc->flag10 &= ~mask;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_part_flag_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 partId = evtGetValue(script, args[1]);
    s32 on = evtGetValue(script, args[2]);
    u32 mask = (u32) args[3];
    if (partId == -1)
    {
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
        {
            if (on)
                part->flag2c |= mask;
            else
                part->flag2c &= ~mask;
        }
    }
    else
    {
        NPCPart * part = npcGetPartById(npc, partId);
        if (on)
            part->flag2c |= mask;
        else
            part->flag2c &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_animflag_onoff(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 on = evtGetValue(script, args[1]);
    u32 mask = (u32) args[2];
    if (on)
        npc->m_Anim.flags |= mask;
    else
        npc->m_Anim.flags &= ~mask;
    return EVT_RET_CONTINUE;
}

s32 func_80103a44(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 partId = evtGetValue(script, args[1]);
    s32 on = evtGetValue(script, args[2]);
    u32 mask = (u32) args[3];
    if (partId != -1)
    {
        NPCPart * part = npcGetPartById(npc, partId);
        if (on)
            part->m_Anim.flags |= mask;
        else
            part->m_Anim.flags &= ~mask;
    }
    else
    {
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
        {
            if (on)
                part->m_Anim.flags |= mask;
            else
                part->m_Anim.flags &= ~mask;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80103b40(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 on = evtGetValue(script, args[1]);
    u32 mask = (u32) args[2];
    if (on)
        npc->m_Anim.flags |= mask;
    else
        npc->m_Anim.flags &= ~mask;

    if (npc->m_Anim.animGroupMask)
    {
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
        {
            if (part->m_Anim.animGroupMask & npc->m_Anim.animGroupMask)
            {
                if (on)
                    part->m_Anim.flags |= mask;
                else
                    part->m_Anim.flags &= ~mask;
            }
        }
    }
    return EVT_RET_CONTINUE;
}

s32 func_80103c24(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 partId = evtGetValue(script, args[1]);
    s32 on = evtGetValue(script, args[2]);
    u32 mask = (u32) args[3];
    NPCPart * part = npcGetPartById(npc, partId);
    if (partId == -1)
    {
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
        {
            if (on)
                part->hitFlags |= mask;
            else
                part->hitFlags &= ~mask;
        }
    }
    else
    {
        if (on)
            part->hitFlags |= mask;
        else
            part->hitFlags &= ~mask;
    }
    return EVT_RET_CONTINUE;
}

s32 func_80103d20(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    u32 mask = (u32) args[1];
    s32 out = args[2];
    s32 second = evtGetValue(script, args[3]);
    u32 flags = second ? npc->flagC : npc->flag8;
    if (flags & mask)
        evtSetValue(script, out, 1);
    else
        evtSetValue(script, out, 0);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED evt_npc_get_unitwork
// NOT_DECOMPILED evt_npc_set_unitwork
// NOT_DECOMPILED fn_801035B4
// NOT_DECOMPILED fn_801036A4

s32 func_80104174(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    EvtVar x = args[1];
    EvtVar y = args[2];
    EvtVar z = args[3];
    if (x != EVT_NULLPTR)
        evtSetFloat(script, x, npc->unknown_0x550.x);
    if (y != EVT_NULLPTR)
        evtSetFloat(script, y, npc->unknown_0x550.y);
    if (z != EVT_NULLPTR)
        evtSetFloat(script, z, npc->unknown_0x550.z);
    return EVT_RET_CONTINUE;
}

s32 func_80104230(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    if (x != EVT_NULLPTR)
        npc->unknown_0x550.x = x;
    if (y != EVT_NULLPTR)
        npc->unknown_0x550.y = y;
    if (z != EVT_NULLPTR)
        npc->unknown_0x550.z = z;
    return EVT_RET_CONTINUE;
}

s32 func_80104304(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    EvtVar x = args[1];
    EvtVar y = args[2];
    EvtVar z = args[3];
    if (x != EVT_NULLPTR)
        evtSetFloat(script, x, npc->unknown_0x55c.x);
    if (y != EVT_NULLPTR)
        evtSetFloat(script, y, npc->unknown_0x55c.y);
    if (z != EVT_NULLPTR)
        evtSetFloat(script, z, npc->unknown_0x55c.z);
    return EVT_RET_CONTINUE;
}

s32 func_801043c0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    if (x != EVT_NULLPTR)
        npc->unknown_0x55c.x = x;
    if (y != EVT_NULLPTR)
        npc->unknown_0x55c.y = y;
    if (z != EVT_NULLPTR)
        npc->unknown_0x55c.z = z;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_80103AB4
// NOT_DECOMPILED fn_80103B28

s32 fn_80103B9C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * offscreen = (const char *) evtGetValue(script, script->pCurData[0]);
    func_801c37e4(offscreen);
    return EVT_RET_CONTINUE;
}

s32 fn_80103BCC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * offscreen = (const char *) evtGetValue(script, script->pCurData[0]);
    func_801c3848(offscreen);
    return EVT_RET_CONTINUE;
}

s32 func_801045dc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, args[1], npc->moveMode);
    return EVT_RET_CONTINUE;
}

s32 func_80104638(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, args[1], npc->unknown_0x2f4);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_move_mode(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->moveMode = (NPCMoveMode) evtGetValue(script, args[1]);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_damage_type(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, args[1], npc->lastAttackedDamageType);
    return EVT_RET_CONTINUE;
}

s32 func_80104750(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, args[1], npc->unknown_0x1c);
    return EVT_RET_CONTINUE;
}

s32 func_801047ac(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->lastAttackedDamageType = evtGetValue(script, args[1]);
    return EVT_RET_CONTINUE;
}

s32 func_8010480c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->unknown_0x1c = evtGetValue(script, args[1]);
    return EVT_RET_CONTINUE;
}

s32 func_8010486c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->attackedDamageType = evtGetValue(script, args[1]);
    return EVT_RET_CONTINUE;
}

s32 func_801048cc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    u32 mask = (u32) evtGetValue(script, args[1]);
    s32 out = args[2];
    if (npc->flag10 & mask)
        evtSetValue(script, out, 1);
    else
        evtSetValue(script, out, 0);
    return EVT_RET_CONTINUE;
}

s32 func_8010495c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    u32 mask = (u32) evtGetValue(script, args[1]);
    s32 out = args[2];
    if (npc->flag46C & mask)
        evtSetValue(script, out, 1);
    else
        evtSetValue(script, out, 0);
    return EVT_RET_CONTINUE;
}

s32 func_801049ec(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->moveSpeed = 0.0f;
    npc->unknown_0x3bc = 0.0f;
    return EVT_RET_CONTINUE;
}

s32 func_80104a3c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->unknown_0x418 = 0;
    npc->unknown_0x420 = 0.0f;
    return EVT_RET_CONTINUE;
}

s32 func_80104a94(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, args[1], npc->hitPower);
    return EVT_RET_CONTINUE;
}

s32 func_80104af0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, args[1], (s32) npc->hitFlags);
    return EVT_RET_CONTINUE;
}

s32 func_80104b4c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, args[1], npc->hitPartId);
    return EVT_RET_CONTINUE;
}

s32 func_80104ba8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    EvtScriptCode * data = (EvtScriptCode *) evtGetValue(script, args[1]);
    fn_801C257C(npc, data);
    return EVT_RET_CONTINUE;
}

s32 func_80104c10(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 key = evtGetValue(script, args[1]);
    s32 out = args[2];
    evtSetValue(script, out, fn_801C258C(npc, key));
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_property(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 propertyId = evtGetValue(script, args[1]);
    s32 value = evtGetValue(script, args[2]);
    f32 valueF = evtGetFloat(script, args[2]);
    switch (propertyId)
    {
        case 1:
            npc->templateMoveScript = (EvtScriptCode *) value;
            break;
        case 2:
            npc->templateOnHitScript = (EvtScriptCode *) value;
            break;
        case 3:
            npc->templatePickupScript = (EvtScriptCode *) value;
            break;
        case 4:
            npc->templateThrowScript = (EvtScriptCode *) value;
            break;
        case 5:
            npc->templateKouraKickScript = (EvtScriptCode *) value;
            break;
        case 6:
            npc->templateDeathScript = (EvtScriptCode *) value;
            break;
        case 7:
            npc->templateAtkScript = (EvtScriptCode *) value;
            break;
        case 8:
            npc->templateMiscScript = (EvtScriptCode *) value;
            break;
        case 9:
            npc->unknown_0x380 = (EvtScriptCode *) value;
            break;
        case 10:
            npc->tribeScaleY = (f32) value;
            break;
        case 11:
            npc->tribeScaleX = (f32) value;
            break;
        case 12:
            npc->tribeScaleZ = (f32) value;
            break;
        case 36:
            npc->unknown_0x3ac = valueF;
            break;
        case 13:
            npc->tribeId = value;
            npc->tribeField0x54 = (u32) npcTribes[value].unknown_0x54;
            break;
        case 14:
            npc->m_Anim.tribeAnims = (NPCTribeAnimDef *) value;
            break;
        case 18:
            npc->m_Anim.scale.x = valueF;
            break;
        case 19:
            npc->m_Anim.scale.y = valueF;
            break;
        case 20:
            npc->m_Anim.scale.z = valueF;
            break;
        case 21:
            npc->m_Anim.unknown_0xac.x = valueF;
            break;
        case 22:
            npc->m_Anim.unknown_0xac.y = valueF;
            break;
        case 23:
            npc->m_Anim.unknown_0xac.z = valueF;
            break;
        case 24:
            npc->m_Anim.unknown_0x4c.x = valueF;
            break;
        case 25:
            npc->m_Anim.unknown_0x4c.y = valueF;
            break;
        case 26:
            npc->m_Anim.unknown_0x4c.z = valueF;
            break;
        case 27:
            npc->m_Anim.unknown_0x64.x = valueF;
            break;
        case 28:
            npc->m_Anim.unknown_0x64.y = valueF;
            break;
        case 29:
            npc->m_Anim.unknown_0x64.z = valueF;
            break;
        case 33:
            npc->unknown_0x4a4 = valueF;
            break;
        case 34:
            npc->unknown_0x4a8 = valueF;
            break;
        case 37:
            npc->gravity = valueF;
            break;
        case 38:
            npc->unknown_0x498 = valueF;
            break;
        case 39:
            npc->tribeField0x54 = (u32) value;
            break;
        case 41:
            npc->unknown_0x640 = valueF;
            break;
        case 42:
            npc->m_Anim.unknown_0x24c = valueF;
            break;
        case 16:
            npc->unknown_0x6f4 = (Unk) value;
            break;
        case 44:
            npc->unknown_0x705 = (u8) value;
            break;
        case 45:
            npc->unknown_0x474 = valueF;
            break;
    }
    return EVT_RET_CONTINUE;
}

void modifyPartProperty(NPCPart * part, s32 propertyId, s32 value, f32 valueF)
{
    switch (propertyId)
    {
        case 14:
            part->m_Anim.tribeAnims = (NPCTribeAnimDef *) value;
            break;
        case 15:
            part->unknown_0x4c = (Unk) value;
            break;
        case 16:
            part->owner->unknown_0x6f4 = (Unk) value;
            break;
        case 17:
            part->updateFunc = (NPCPartUpdateFunc *) value;
            break;
        case 18:
            part->m_Anim.scale.x = valueF;
            break;
        case 19:
            part->m_Anim.scale.y = valueF;
            break;
        case 20:
            part->m_Anim.scale.z = valueF;
            break;
        case 21:
            part->m_Anim.unknown_0xac.x = valueF;
            break;
        case 22:
            part->m_Anim.unknown_0xac.y = valueF;
            break;
        case 23:
            part->m_Anim.unknown_0xac.z = valueF;
            break;
        case 24:
            part->m_Anim.unknown_0x4c.x = valueF;
            break;
        case 25:
            part->m_Anim.unknown_0x4c.y = valueF;
            break;
        case 26:
            part->m_Anim.unknown_0x4c.z = valueF;
            break;
        case 30:
            part->positionDelta.x = valueF;
            break;
        case 31:
            part->positionDelta.y = valueF;
            break;
        case 32:
            part->positionDelta.z = valueF;
            break;
        case 10:
            part->hitboxScale.y = valueF;
            break;
        case 11:
            part->hitboxScale.x = valueF;
            break;
        case 12:
            part->hitboxScale.z = valueF;
            break;
        case 40:
            part->attackPower = value;
            break;
        case 42:
            part->m_Anim.unknown_0x24c = valueF;
            break;
    }
}

s32 evt_npc_modify_part(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 partId = evtGetValue(script, args[1]);
    s32 propertyId = evtGetValue(script, args[2]);
    s32 value = evtGetValue(script, args[3]);
    f32 valueF = evtGetFloat(script, args[3]);
    if (partId == -1)
    {
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
        {
            modifyPartProperty(part, propertyId, value, valueF);
        }
    }
    else
    {
        NPCPart * part = npcGetPartById(npc, partId);
        modifyPartProperty(part, propertyId, value, valueF);
    }
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED evt_npc_get_property

s32 func_80105248(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 partId = evtGetValue(script, args[1]);
    s32 propertyId = evtGetValue(script, args[2]);
    EvtVar out = args[3];
    f32 valueF = 0.0f;
    s32 value = 0;
    s32 isFloat = 0;
    NPCPart * part = npcGetPartById(npc, partId);
    switch (propertyId)
    {
        case 10:
            valueF = part->hitboxScale.y;
            isFloat = 1;
            break;
        case 11:
            valueF = part->hitboxScale.x;
            isFloat = 1;
            break;
        case 12:
            valueF = part->hitboxScale.z;
            isFloat = 1;
            break;
        case 30:
            valueF = part->positionDelta.x;
            isFloat = 1;
            break;
        case 31:
            valueF = part->positionDelta.y;
            isFloat = 1;
            break;
        case 32:
            valueF = part->positionDelta.z;
            isFloat = 1;
            break;
        case 15:
            value = (s32) part->unknown_0x4c;
            isFloat = 0;
            break;
        case 42:
            valueF = part->m_Anim.unknown_0x24c;
            isFloat = 1;
            break;
        case 18:
            valueF = part->m_Anim.scale.x;
            isFloat = 1;
            break;
        case 19:
            valueF = part->m_Anim.scale.y;
            isFloat = 1;
            break;
        case 20:
            valueF = part->m_Anim.scale.z;
            isFloat = 1;
            break;
    }
    if (isFloat)
        evtSetFloat(script, out, valueF);
    else
        evtSetValue(script, out, value);
    return EVT_RET_CONTINUE;
}

s32 fn_801049D4(EvtEntry * script, bool isFirstCall);

// Reads a default property by ID. The IDs are those of evt_npc_set_property.
s32 fn_801049D4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 templateId = evtGetValue(script, args[0]);
    s32 tribeId = evtGetValue(script, args[1]);
    s32 propertyId = evtGetValue(script, args[2]);
    EvtScriptCode out = args[3];
    NPCTribe * tribe = &npcTribes[tribeId];
    NPCEnemyTemplate * enemyTemplate = &npcEnemyTemplates[templateId];
    s32 value;
    switch (propertyId)
    {
        case 1:
            value = (s32) enemyTemplate->moveScript;
            break;
        case 2:
            value = (s32) enemyTemplate->onHitScript;
            break;
        case 3:
            value = (s32) enemyTemplate->pickupScript;
            break;
        case 4:
            value = (s32) enemyTemplate->throwScript;
            break;
        case 5:
            value = (s32) enemyTemplate->kouraKickScript;
            break;
        case 6:
            value = (s32) enemyTemplate->deathScript;
            break;
        case 7:
            value = (s32) enemyTemplate->atkScript;
            break;
        case 8:
            value = (s32) enemyTemplate->miscScript;
            break;
        case 10:
            value = tribe->height;
            break;
        case 11:
            value = tribe->width;
            break;
        case 12:
            value = tribe->length;
            break;
        case 13:
            value = tribeId;
            break;
        case 14:
            value = (s32) tribe->animDefs;
            break;
        case 39:
            value = tribe->unknown_0x54;
            break;
        case 33:
            evtSetFloat(script, out, (f32) tribe->unknown_0x14);
            return EVT_RET_CONTINUE;
        case 34:
            evtSetFloat(script, out, (f32) tribe->unknown_0x16);
            return EVT_RET_CONTINUE;
        default:
            // US0 also returns the tribe ID for unsupported properties.
            value = tribeId;
            break;
    }
    evtSetValue(script, out, value);
    return EVT_RET_CONTINUE;
}
// NOT_DECOMPILED fn_80104B68

s32 evt_npc_wait_flip_finished(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (!npcCheckFlipFinished(npc))
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_finish_flip_instant(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npcFinishFlipInstant(npc);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_check_3d(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar result = args[1];
    if (strcmp(name, "target") == 0)
    {
        evtNpcNameToPtr(script, name);
        evtSetValue(script, result, marioCheck3d() == 1 ? 1 : 0);
    }
    else if (strcmp(name, "camera") == 0)
    {
        if (camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
            evtSetValue(script, result, 0);
        else
            evtSetValue(script, result, 1);
    }
    else
    {
        NPCEntry * npc = evtNpcNameToPtr(script, name);
        evtSetValue(script, result, npc->flippedTo3d);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_flip_to(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->flippedTo3d = evtGetValue(script, args[1]);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_flip(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (npc->flippedTo3d == 0)
        npc->flippedTo3d = 1;
    else
        npc->flippedTo3d = 0;
    return EVT_RET_CONTINUE;
}

s32 func_801057cc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, args[1], npc->moveResult);
    return EVT_RET_CONTINUE;
}

s32 fn_80104E48(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    // US0 evaluates the second argument and queries the height but uses the position unchanged.
    evtGetValue(script, args[1]);
    fn_801C2834(npc);
    if (!(npc->flagC & 0x80000000))
    {
        EffEntry * effect = fn_80097620(0, npc->position.x, npc->position.y, npc->position.z, 1.0f);
        fn_80097784(effect, script->id, name);
    }
    return EVT_RET_CONTINUE;
}

s32 func_801058c8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetFloat(script, args[1], npc->moveAngle);
    return EVT_RET_CONTINUE;
}

static inline s32 playerAxisMovementUnit()
{
    return compAngle(fn_80126410(), 0.0f) < 90.0f ? -1 : 1;
}

s32 evt_npc_get_axis_movement_unit(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtScriptCode out = args[1];
    s32 unit;
    if (!strcmp(name, "target"))
        unit = playerAxisMovementUnit();
    else
        unit = evtNpcNameToPtr(script, name)->axisMovementUnit;
    evtSetValue(script, out, unit);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_axis_movement_unit(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->axisMovementUnit = evtGetValue(script, args[1]);
    return EVT_RET_CONTINUE;
}

s32 fn_80105050(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    EvtScriptCode out = args[2];
    s32 unit;
    if (!strcmp(name, "target"))
        unit = playerAxisMovementUnit();
    else
        unit = npcGetPartById(evtNpcNameToPtr(script, name), partId)->axisMovementUnit;
    evtSetValue(script, out, unit);
    return EVT_RET_CONTINUE;
}

s32 func_80105b00(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 unit = evtGetValue(script, args[2]);
    npcGetPartById(npc, partId)->axisMovementUnit = unit;
    return EVT_RET_CONTINUE;
}

s32 fn_801051B4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    fn_801C90E4(npc);
    return EVT_RET_CONTINUE;
}

enum NpcPlane
{
    NPC_XZ,
    NPC_XY,
    NPC_ZY
};

// evtNpcNameToPtr returns MarioWork for "target". US0 only special-cases
// this spelling here, and looks up a nonzero part id before testing it.
static inline void npcPlanePosition(EvtEntry * script, const char * name, s32 partId,
                                    NpcPlane plane, f32 * pointX, f32 * pointY)
{
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (!partId)
    {
        if (!strcmp(name, "target"))
        {
            MarioWork * mario = (MarioWork *) npc;
            *pointX = plane == NPC_ZY ? mario->position.z : mario->position.x;
            *pointY = plane == NPC_XZ ? mario->position.z : mario->position.y;
        }
        else
        {
            *pointX = plane == NPC_ZY ? npc->position.z : npc->position.x;
            *pointY = plane == NPC_XZ ? npc->position.z : npc->position.y;
        }
    }
    else
    {
        NPCPart * part = npcGetPartById(npc, partId);
        *pointX = plane == NPC_ZY ? part->position.z : part->position.x;
        *pointY = plane == NPC_XZ ? part->position.z : part->position.y;
    }
}

s32 fn_801051FC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 mode = evtGetValue(script, args[0]);
    // Modes share the same slots. Preserve both getter calls and the extra
    // integer reads even for inputs used only as coordinates.
    const char * from = (const char *) evtGetValue(script, args[1]);
    f32 x1 = evtGetFloat(script, args[1]);
    evtGetValue(script, args[1]);
    f32 y1 = evtGetFloat(script, args[2]);
    s32 fromPart = evtGetValue(script, args[2]);
    const char * to = (const char *) evtGetValue(script, args[3]);
    f32 x2 = evtGetFloat(script, args[3]);
    evtGetValue(script, args[3]);
    f32 y2 = evtGetFloat(script, args[4]);
    s32 toPart = evtGetValue(script, args[4]);
    EvtScriptCode out = args[5];
    f32 startX = 0.0f;
    f32 startY = 0.0f;
    f32 endX = 0.0f;
    f32 endY = 0.0f;
    s32 flipped = 0;
    switch (mode)
    {
        case 0:
        case 1:
        case 2:
        case 3:
        case 6:
        case 7:
        {
            NPCEntry * npc = evtNpcNameToPtr(script, from);
            if (!strcmp(from, "target"))
            {
                if (marioCheck3d() == 1)
                    flipped = 1;
            }
            else
                flipped = npc->flippedTo3d;
            break;
        }
    }
    switch (mode)
    {
        case 0:
        case 1:
        case 2:
        case 3:
            npcPlanePosition(script, from, fromPart, NPC_XZ, &startX, &startY);
            break;
        case 6:
            npcPlanePosition(script, from, fromPart, NPC_XY, &startX, &startY);
            break;
        case 7:
            npcPlanePosition(script, from, fromPart, NPC_ZY, &startX, &startY);
            break;
        case 4:
        case 5:
            startX = x1;
            startY = y1;
            break;
        case 8:
        case 9:
            startX = x1;
            startY = y1;
            break;
    }
    switch (mode)
    {
        case 0:
        case 2:
        case 4:
        // Factoring this path into npcPlanePosition changes the US0 register allocation.
        {
            NPCEntry * npc = evtNpcNameToPtr(script, to);
            if (!toPart)
            {
                if (!strcmp(to, "target"))
                {
                    MarioWork * mario = (MarioWork *) npc;
                    endX = mario->position.x;
                    endY = mario->position.z;
                }
                else
                {
                    endX = npc->position.x;
                    endY = npc->position.z;
                }
            }
            else
            {
                NPCPart * part = npcGetPartById(npc, toPart);
                endX = part->position.x;
                endY = part->position.z;
            }
            break;
        }
        case 6:
        case 8:
            npcPlanePosition(script, to, toPart, NPC_XY, &endX, &endY);
            break;
        case 7:
        case 9:
            npcPlanePosition(script, to, toPart, NPC_ZY, &endX, &endY);
            break;
        case 1:
        case 3:
        case 5:
            endX = x2;
            endY = y2;
            break;
    }
    switch (mode)
    {
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            evtSetFloat(script, out, angleABf(startX, startY, endX, endY));
            break;
        case 2:
        case 3:
            if (!flipped)
            {
                if (endX >= startX)
                    evtSetValue(script, out, 1);
                else
                    evtSetValue(script, out, -1);
            }
            else
            {
                if (endY >= startY)
                    evtSetValue(script, out, 1);
                else
                    evtSetValue(script, out, -1);
            }
            break;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_8010573C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 x1 = evtGetFloat(script, args[0]);
    f32 z1 = evtGetFloat(script, args[1]);
    f32 x2 = evtGetFloat(script, args[2]);
    f32 z2 = evtGetFloat(script, args[3]);
    EvtScriptCode out = args[4];
    evtSetFloat(script, out, distABf(x1, z1, x2, z2));
    return EVT_RET_CONTINUE;
}

s32 func_801061c8(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    (void) evtGetValue(script, args[1]);
    if (isFirstCall)
    {
        NPCEntry * npc = evtNpcNameToPtr(script, name);
        if (npc->moveMode != NPC_MOVE_DEATH && npc->moveMode != NPC_MOVE_DEATH_3D)
            npc->moveMode = NPC_MOVE_DEATH;
        npc->flags_398 |= 0x80000000;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 func_80106260(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->flags_398 |= 0x20000;
    return EVT_RET_BLOCK_WEAK;
}

s32 func_801062b0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->flags_398 |= 0x10000;
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_80105920

// NOT_DECOMPILED evt_read_setup_file
static MiscSetupDataV6 defaultSetup = {0, 220, 300, 0, {0}, 0xffffffff, 0, 2, 0.0f};

s32 evt_npc_entry_from_template(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 instanceId = evtGetValue(script, args[0]);
    s32 templateId = evtGetValue(script, args[1]);
    f32 x = (f32) evtGetValue(script, args[2]);
    f32 y = (f32) evtGetValue(script, args[3]);
    f32 z = (f32) evtGetValue(script, args[4]);
    EvtVar nameOut = args[5];
    EvtVar idOut = args[6];

    NPCEntry * npc;
    if (isFirstCall)
    {
        Vec3 pos;
        pos = (Vec3) {x, y, z};
        MiscSetupDataV6 data;
        memcpy(&data, &defaultSetup, sizeof(data));
        if (instanceId != 0)
            data.instanceId = instanceId + 0x10000000;
        npc = npcEntryFromSetupEnemy(0, &pos, templateId, &data);
        script->tempS[0] = (s32) npc;
        script->tempS[1] = npc->onSpawnEvtId;
        script->tempS[2] = npc->id;
        if (idOut != EVT_NULLPTR)
            evtSetValue(script, idOut, npc->id);
    }
    if (evtCheckID(script->tempS[1]))
        return EVT_RET_BLOCK_WEAK;

    npc = (NPCEntry *) script->tempS[0];
    EvtEntry * entry = evtEntry(npcGetScript(npc, 1), 0, 0x20);
    entry->ownerNPC = npc;
    npc->unkEvtId = entry->id;
    npc->unknown_0x42c = 0;
    npc->unknown_0x428 = 0;
    if (nameOut != 0)
        evtSetValue(script, nameOut, (s32) npc->name);
    return EVT_RET_CONTINUE;
}

s32 fn_80105F24(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 instanceId = evtGetValue(script, args[0]);
    s32 templateId = evtGetValue(script, args[1]);
    f32 x = (f32) evtGetValue(script, args[2]);
    f32 y = (f32) evtGetValue(script, args[3]);
    f32 z = (f32) evtGetValue(script, args[4]);
    MiscSetupDataV6 * setup = (MiscSetupDataV6 *) evtGetValue(script, args[5]);

    NPCEntry * npc;
    if (isFirstCall)
    {
        Vec3 pos;
        pos = (Vec3) {x, y, z};
        MiscSetupDataV6 data;
        memset(&data, 0, sizeof(data));
        // US0 clears all 0x60 bytes before copying the caller's setup record.
        data = *setup;
        if (data.instanceId == 0 && instanceId != 0)
            data.instanceId = instanceId + 0x10000000;
        npc = npcEntryFromSetupEnemy(0, &pos, templateId, &data);
        script->tempS[0] = (s32) npc;
        script->tempS[1] = npc->onSpawnEvtId;
    }
    if (evtCheckID(script->tempS[1]))
        return EVT_RET_BLOCK_WEAK;

    npc = (NPCEntry *) script->tempS[0];
    EvtEntry * entry = evtEntry(npcGetScript(npc, 1), 0, 0x20);
    entry->ownerNPC = npc;
    npc->unkEvtId = entry->id;
    npc->unknown_0x42c = 0;
    npc->unknown_0x428 = 0;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801061A4

s32 fn_801063D4(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    s32 instanceId = evtGetValue(script, args[0]);
    s32 work = evtGetValue(script, args[1]);
    f32 x = (f32) evtGetValue(script, args[2]);
    f32 y = (f32) evtGetValue(script, args[3]);
    f32 z = (f32) evtGetValue(script, args[4]);

    if (isFirstCall)
    {
        Vec3 pos;
        pos = (Vec3) {x, y, z};
        MiscSetupDataV6 data;
        memcpy(&data, &defaultSetup, sizeof(data));
        if (instanceId != 0)
            data.instanceId = instanceId + 0x10000000;
        data.unitWork[0] = work;
        NPCEntry * npc = npcEntryFromSetupEnemy(0, &pos, 177, &data);
        npc->flag8 |= 0x10000;
        script->tempS[0] = (s32) npc;
        script->tempS[1] = npc->onSpawnEvtId;
    }
    if (evtCheckID(script->tempS[1]))
        return EVT_RET_BLOCK_WEAK;

    NPCEntry * npc = (NPCEntry *) script->tempS[0];
    EvtEntry * entry = evtEntry(npcGetScript(npc, 1), 0, 0x20);
    entry->ownerNPC = npc;
    npc->unkEvtId = entry->id;
    npc->unknown_0x42c = 0;
    npc->unknown_0x428 = 0;
    if (args[5] != 0)
        evtSetValue(script, args[5], (s32) npc->name);
    return EVT_RET_CONTINUE;
}

s32 func_80106f78(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (isFirstCall)
        return EVT_RET_BLOCK_WEAK;
    if (npc->fleep.active && npc->fleep.speed > 0.0f)
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

s32 fn_8010661C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(script, script->pCurData[0]);
    fn_801C7988(evtNpcNameToPtr(script, name));
    return EVT_RET_CONTINUE;
}

s32 func_80107044(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar out = args[1];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetFloat(script, out, fn_801C87BC(npc));
    return EVT_RET_CONTINUE;
}

s32 func_801070a4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 useZ = evtGetValue(script, args[1]);
    EvtVar out = args[2];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetFloat(script, out, fn_801C8830(npc, useZ));
    return EVT_RET_CONTINUE;
}

s32 func_8010712c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 out = args[1];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, out, (s32) npc->templateField0x5C);
    return EVT_RET_CONTINUE;
}

s32 func_80107190(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 out = args[1];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, out, (s32) npc->templateField0x60);
    return EVT_RET_CONTINUE;
}

s32 func_801071f4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 out = args[1];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 active = 0;
    if (npc->templateField0x64 != 0)
    {
        NPCEntry * other = npcIdToPtr((s32) npc->templateField0x64);
        if (other != NULL && !(other->flag10 & 0x2000000))
            active = 1;
    }
    if (active)
        evtSetValue(script, out, 1);
    else
        evtSetValue(script, out, 0);
    return EVT_RET_CONTINUE;
}

s32 fn_801068C4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    return npc->unknown_0x40c != NULL ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

s32 fn_80106918(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtScriptCode out = args[1];
    if (!strcmp(name, "target"))
    {
        if (marioGetPtr()->hitObjRide != NULL)
            evtSetValue(script, out, 1);
        else
            evtSetValue(script, out, 0);
    }
    else
    {
        NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
        if (npc == NULL)
        {
            evtSetValue(script, out, 0);
            return EVT_RET_CONTINUE;
        }
        if (npc->unknown_0x40c != NULL)
            evtSetValue(script, out, 1);
        else
            evtSetValue(script, out, 0);
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_coin_drop_count(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 count;
    s32 i;
    NPCEntry * npc;
    NPCTribe * tribe;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar result = args[1];
    npc = evtNpcNameToPtr(script, name);
    // The getter is called even though the drop calculation uses only the tribe.
    marioGetPtr();
    tribe = &npcTribes[npc->tribeId2];
    count = 0;
    if (irand(99) < tribe->coinDropChance)
    {
        count = tribe->coinDropBaseCount;
        for (i = tribe->coinDropExtraMax; i > 0; i--)
        {
            if (irand(100) < tribe->coinDropExtraChance)
                count++;
        }
    }
    evtSetValue(script, result, count);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_drop_item_type(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar result = args[1];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, result, 0);
    if (npc != NULL && npc->unknown_0x1c != 8)
        evtSetValue(script, result, npc->dropItemId);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_id_to_name(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 id = evtGetValue(script, args[0]);
    EvtVar result = args[1];
    NPCEntry * npc = npcIdToPtr(id);
    if (npc != NULL)
        evtSetValue(script, result, (s32) npc->name);
    else
        evtSetValue(script, result, 0);
    return EVT_RET_CONTINUE;
}

s32 fn_80106BD8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * owner = (NPCEntry *) script->ownerNPC;
    EvtVar out = args[0];
    if (owner != NULL)
        evtSetValue(script, out, owner->id);
    else
        evtSetValue(script, out, 0);
    return EVT_RET_CONTINUE;
}

s32 fn_80106C20(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * owner = (NPCEntry *) script->ownerNPC;
    EvtVar result = script->pCurData[0];
    if (owner != NULL)
        evtSetValue(script, result, (s32) owner->name);
    else
        evtSetValue(script, result, 0);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_80106C68
// NOT_DECOMPILED fn_80106D5C
// NOT_DECOMPILED fn_80106E3C
// NOT_DECOMPILED fn_80106F30

s32 func_801079f0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 value = evtGetFloat(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->unknown_0x5a0 = value;
    return EVT_RET_CONTINUE;
}

s32 func_80107a5c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->unknown_0x5a4 = value;
    return EVT_RET_CONTINUE;
}

s32 func_80107ac8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 value = evtGetFloat(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->unknown_0x5a8 = value;
    return EVT_RET_CONTINUE;
}

s32 func_80107b34(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->unknown_0x59c = 1;
    return EVT_RET_CONTINUE;
}

s32 func_80107b80(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->unknown_0x59c = 0;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_camid(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 cameraId = evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    npc->cameraId = cameraId;
    return EVT_RET_CONTINUE;
}

s32 fn_80107258(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtScriptCode * event = (EvtScriptCode *) evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtDeleteID(npc->unkEvtId);
    npc->unkEvtId = 0;
    npc->flags_398 &= ~1;
    if (event != NULL)
    {
        EvtEntry * entry = evtEntry(event, 0, 0);
        entry->ownerNPC = npc;
        npc->unkEvtId = entry->id;
        npc->unknown_0x38c = 3;
        npc->unknown_0x42c = 0;
        npc->unknown_0x428 = 0;
        npc->unknown_0x418 = 0;
    }
    return EVT_RET_CONTINUE;
}

s32 evt_npc_freeze_all(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    npcFreezeAll();
    return EVT_RET_CONTINUE;
}

s32 evt_npc_unfreeze_all(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    npcUnfreezeAll();
    return EVT_RET_CONTINUE;
}

s32 fn_80107364(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * maps = (const char *) evtGetValue(script, script->pCurData[0]);
    if (maps != NULL && !strstr(maps, gp->mapName))
        npcFreezeAll();
    return EVT_RET_CONTINUE;
}

s32 fn_801073B0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * maps = (const char *) evtGetValue(script, script->pCurData[0]);
    if (maps != NULL && !strstr(maps, gp->mapName))
        npcUnfreezeAll();
    return EVT_RET_CONTINUE;
}

s32 func_80107ddc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 out = args[1];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, out, (s32) npc->templateField0x64);
    return EVT_RET_CONTINUE;
}

s32 fn_80107460(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtScriptCode out = args[1];
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc != NULL)
        evtSetValue(script, out, (s32) npc->name);
    else
        evtSetValue(script, out, 0);
    return EVT_RET_CONTINUE;
}

s32 fn_801074E0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 tribeId = evtGetValue(script, args[0]);
    EvtScriptCode out = args[1];
    s32 count = 0;
    NPCWork * work = npcGetWorkPtr();
    evtSetValue(script, out, 0);
    NPCEntry * npc = work->entries;
    for (s32 i = 0; i < work->num; i++, npc++)
    {
        if (!(npc->flag8 & 1))
            continue;
        if (npc->moveMode == NPC_MOVE_DEATH_3D || npc->moveMode == NPC_MOVE_DEATH)
            continue;
        if (npc->tribeId == tribeId)
            count++;
    }
    evtSetValue(script, out, count);
    return EVT_RET_CONTINUE;
}

static inline void setAnimGroup(NPCAnim * anim, s32 group, s32 enable)
{
    if (enable)
        anim->animGroupMask |= 1 << (group - 1);
    else
        anim->animGroupMask &= ~(1 << (group - 1));
}

s32 fn_80107598(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 group = evtGetValue(script, args[1]);
    s32 enable = evtGetValue(script, args[2]);
    if (group == 0)
        return EVT_RET_CONTINUE;
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    setAnimGroup(&npc->m_Anim, group, enable);
    return EVT_RET_CONTINUE;
}

s32 fn_80107674(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    s32 group = evtGetValue(script, args[2]);
    s32 enable = evtGetValue(script, args[3]);
    if (group == 0)
        return EVT_RET_CONTINUE;
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    if (partId != -1)
    {
        NPCPart * part = npcGetPartById(npc, partId);
        if (part == NULL)
            return EVT_RET_CONTINUE;
        setAnimGroup(&part->m_Anim, group, enable);
    }
    else
    {
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
            setAnimGroup(&part->m_Anim, group, enable);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801077B4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 enabled = evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    NPCAnim * anim = &npc->m_Anim;
    if (enabled)
        fn_801C9044(npc, anim);
    else
        fn_801C8FB0(npc, anim);
    return EVT_RET_CONTINUE;
}

s32 fn_80107844(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    s32 enable = evtGetValue(script, args[2]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    NPCPart * part = npcGetPartById(npc, partId);
    if (part == NULL)
        return EVT_RET_CONTINUE;
    NPCAnim * anim = &part->m_Anim;
    if (enable)
        fn_801C9044(npc, anim);
    else
        fn_801C8FB0(npc, anim);
    return EVT_RET_CONTINUE;
}

s32 fn_80107910(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtScriptCode out = args[1];
    s32 value = evtGetValue(script, out);
    s32 amount = evtGetValue(script, args[2]);
    s32 unit;
    if (!strcmp(name, "target"))
        unit = playerAxisMovementUnit();
    else
    {
        NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
        if (npc == NULL)
            return EVT_RET_CONTINUE;
        unit = npc->axisMovementUnit;
    }
    if (unit >= 0)
        value += amount;
    else
        value -= amount;
    evtSetValue(script, out, value);
    return EVT_RET_CONTINUE;
}

s32 func_801083d8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    // The first argument is evaluated even though only the remaining values are used.
    evtGetValue(script, args[0]);
    u32 flags = (u32) args[1];
    s32 damage = evtGetValue(script, args[2]);
    marioTakeDamage(NULL, flags, damage);
    return EVT_RET_CONTINUE;
}

s32 func_80108440(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    // The first argument is evaluated even though only the remaining values are used.
    evtGetValue(script, args[0]);
    u32 flags = (u32) args[1];
    s32 damage = evtGetValue(script, args[2]);
    f32 x = evtGetFloat(script, args[3]);
    f32 y = evtGetFloat(script, args[4]);
    f32 z = evtGetFloat(script, args[5]);
    Vec3 pos = {x, y, z};
    marioTakeDamage(&pos, flags, damage);
    return EVT_RET_CONTINUE;
}

s32 npc_dimeen_l_box_deal_damage(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    // The first argument is evaluated even though only the remaining values are used.
    evtGetValue(script, args[0]);
    u32 flags = (u32) args[1];
    s32 damage = evtGetValue(script, args[2]);
    f32 x = evtGetFloat(script, args[3]);
    f32 y = evtGetFloat(script, args[4]);
    f32 z = evtGetFloat(script, args[5]);
    if (fn_80157E3C() || fn_80148B8C())
        return EVT_RET_CONTINUE;
    Vec3 pos = {x, y, z};
    marioTakeDamage(&pos, flags, damage);
    return EVT_RET_CONTINUE;
}

s32 func_801085e4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * attackerName = (const char *) evtGetValue(script, args[0]);
    const char * targetName = (const char *) evtGetValue(script, args[1]);
    s32 partId = evtGetValue(script, args[2]);
    evtGetValue(script, args[3]);
    s32 type = evtGetValue(script, args[4]);
    s32 power = evtGetValue(script, args[5]);
    u32 flags = (u32) evtGetValue(script, args[6]);
    s32 arg = evtGetValue(script, args[7]);
    NPCEntry * attacker = evtNpcNameToPtr_NoAssert(script, attackerName);
    if (attacker == NULL)
        return EVT_RET_CONTINUE;
    NPCEntry * target = evtNpcNameToPtr_NoAssert(script, targetName);
    if (target == NULL)
        return EVT_RET_CONTINUE;
    NPCPart * part = npcGetPartById(target, partId);
    if (part == NULL)
        return EVT_RET_CONTINUE;
    npcTakeDamage(attacker, part, type, power, flags, arg);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_get_active_count(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 out = args[0];
    evtSetValue(script, out, fn_801C10BC());
    return EVT_RET_CONTINUE;
}

s32 fn_80107D6C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 enabled = evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc != NULL)
    {
        if (enabled)
            fn_801C911C(&npc->m_Anim);
        else
            fn_801C91C4(&npc->m_Anim);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80107DF8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * first = (const char *) evtGetValue(script, args[1]);
    const char * second = (const char *) evtGetValue(script, args[2]);
    f32 delay = evtGetValue(script, args[3]) / 1000.0f;
    f32 firstInterval = evtGetValue(script, args[4]) / 1000.0f;
    f32 secondInterval = evtGetValue(script, args[5]) / 1000.0f;
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    fn_801C9900(&npc->moveSound, first, second, delay, firstInterval, secondInterval);
    return EVT_RET_CONTINUE;
}

s32 fn_80107F50(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * sound = (const char *) evtGetValue(script, args[1]);
    const char * landingSound = (const char *) evtGetValue(script, args[2]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    fn_801C9918(&npc->moveSound, sound, landingSound);
    return EVT_RET_CONTINUE;
}

s32 fn_80107FF0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    fn_801C98AC(npc, &npc->moveSound);
    return EVT_RET_CONTINUE;
}

s32 fn_8010804C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    u32 mask = (u32) args[1];
    if (evtGetValue(script, args[2]))
        npc->unknown_0x598 |= mask;
    else
        npc->unknown_0x598 &= ~mask;
    return EVT_RET_CONTINUE;
}

s32 fn_801080E0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    EvtScriptCode out = args[1];
    MarioWork * mp = marioGetPtr();
    evtSetValue(script, out, 0);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    if (mp == NULL)
        return EVT_RET_CONTINUE;
    if (mp->ridePart == NULL)
        return EVT_RET_CONTINUE;
    if (mp->ridePart->owner == npc)
        evtSetValue(script, out, 1);
    return EVT_RET_CONTINUE;
}

s32 fn_801081AC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    fn_801CA820(npc);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_801081F4
// NOT_DECOMPILED fn_801082E0

s32 evt_npc_set_part_attack_power(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    s32 power = evtGetValue(script, args[2]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    if (partId == -1)
    {
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
            modifyPartProperty(part, 40, power, (f32) power);
    }
    else
    {
        NPCPart * part = npcGetPartById(npc, partId);
        modifyPartProperty(part, 40, power, (f32) power);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80108ebc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCHitCallback * onHit = (NPCHitCallback *) evtGetValue(script, args[1]);
    NPCCallback * callback = (NPCCallback *) evtGetValue(script, args[2]);
    EvtScriptCode * code = (EvtScriptCode *) evtGetValue(script, args[3]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x66c = onHit;
    npc->unknown_0x670 = callback;
    npc->script11 = code;
    return EVT_RET_CONTINUE;
}

s32 func_80108f50(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCHitCallback * onHit = (NPCHitCallback *) evtGetValue(script, args[1]);
    NPCCallback * callback = (NPCCallback *) evtGetValue(script, args[2]);
    EvtScriptCode * code = (EvtScriptCode *) evtGetValue(script, args[3]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x684 = onHit;
    npc->unknown_0x688 = callback;
    npc->script12 = code;
    return EVT_RET_CONTINUE;
}

s32 func_80108fe4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCHitCallback * onHit = (NPCHitCallback *) evtGetValue(script, args[1]);
    NPCCallback * callback = (NPCCallback *) evtGetValue(script, args[2]);
    EvtScriptCode * code = (EvtScriptCode *) evtGetValue(script, args[3]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x69c = onHit;
    npc->unknown_0x6a0 = callback;
    npc->script13 = code;
    return EVT_RET_CONTINUE;
}

s32 func_80109078(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 value = evtGetFloat(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x5f4 = value;
    return EVT_RET_CONTINUE;
}

s32 func_801090f4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 x = args[1];
    s32 y = args[2];
    s32 z = args[3];
    Vec3 a, b;
    npcGetFrameBoundingBox(npc, &a, &b);
    if (x != EVT_NULLPTR)
        evtSetFloat(script, x, __fabsf(a.x - b.x));
    if (y != EVT_NULLPTR)
        evtSetFloat(script, y, __fabsf(a.y - b.y));
    if (z != EVT_NULLPTR)
        evtSetFloat(script, z, __fabsf(a.z - b.z));
    return EVT_RET_CONTINUE;
}

s32 func_801091e0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    NPCCheckFunc * value = (NPCCheckFunc *) evtGetValue(script, args[1]);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x6a4 = value;
    return EVT_RET_CONTINUE;
}

s32 func_80109250(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    NPCCheckFunc * value = (NPCCheckFunc *) evtGetValue(script, args[1]);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x6a8 = value;
    return EVT_RET_CONTINUE;
}

s32 func_801092c0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 out = args[1];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, out, 1);
    if (npc->unknown_0x6a8 != NULL)
    {
        if (npc->unknown_0x6a8(npc))
            evtSetValue(script, out, 1);
        else
            evtSetValue(script, out, 0);
    }
    return EVT_RET_CONTINUE;
}

s32 func_80109370(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    f32 value = evtGetFloat(script, args[1]);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x4bc = value;
    return EVT_RET_CONTINUE;
}

s32 fn_80108A00(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    return fn_801C8680(npc) ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

s32 func_80109434(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 partId = evtGetValue(script, args[1]);
    NPCPart * part = npcGetPartById(npc, partId);
    return fn_801C86FC(npc, part) ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

s32 fn_80108AD4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    f32 milliseconds = evtGetValue(script, args[1]);
    if (npc != NULL)
        fn_801CC0CC(npc, 0.001f * milliseconds);
    return EVT_RET_CONTINUE;
}

s32 func_80109548(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    NPCCatchFunc * value = (NPCCatchFunc *) evtGetValue(script, args[1]);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x6bc = value;
    return EVT_RET_CONTINUE;
}

s32 func_801095b8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    NPCCallback * value = (NPCCallback *) evtGetValue(script, args[1]);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x6ac = value;
    return EVT_RET_CONTINUE;
}

s32 func_80109628(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    Unk value = (Unk) evtGetValue(script, args[1]);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x6dc = value;
    return EVT_RET_CONTINUE;
}

s32 func_80109698(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    s32 type = evtGetValue(script, args[1]);
    const char * name = (const char *) evtGetValue(script, args[2]);
    u32 mask = (u32) args[3];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    switch (type)
    {
        case 0:
            if (on)
                animPoseSetMaterialFlagOn(npc->m_Anim.m_nPoseId, mask);
            else
                animPoseSetMaterialFlagOff(npc->m_Anim.m_nPoseId, mask);
            break;
        case 1:
            if (on)
                animPoseSetFlagF4On(npc->m_Anim.m_nPoseId, mask);
            else
                animPoseSetFlagF4Off(npc->m_Anim.m_nPoseId, mask);
            break;
        case 2:
            if (on)
                animPoseSetMaterialLightFlagOn(npc->m_Anim.m_nPoseId, mask);
            else
                animPoseSetMaterialLightFlagOff(npc->m_Anim.m_nPoseId, mask);
            break;
    }
    return EVT_RET_CONTINUE;
}

void func_801097b0(NPCAnim * anim, s32 type, s32 on, u32 mask)
{
    s32 poseId = anim->m_nPoseId;
    if (poseId == -1)
        return;
    switch (type)
    {
        case 0:
            if (on)
                animPoseSetMaterialFlagOn(poseId, mask);
            else
                animPoseSetMaterialFlagOff(poseId, mask);
            break;
        case 1:
            if (on)
                animPoseSetFlagF4On(poseId, mask);
            else
                animPoseSetFlagF4Off(poseId, mask);
            break;
        case 2:
            if (on)
                animPoseSetMaterialLightFlagOn(poseId, mask);
            else
                animPoseSetMaterialLightFlagOff(poseId, mask);
            break;
    }
}

s32 func_8010982c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    s32 type = evtGetValue(script, args[1]);
    const char * name = (const char *) evtGetValue(script, args[2]);
    s32 partId = evtGetValue(script, args[3]);
    u32 mask = (u32) args[4];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (npc != NULL)
    {
        if (partId == -1)
        {
            for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
            {
                func_801097b0(&part->m_Anim, type, on, mask);
            }
        }
        else
        {
            NPCPart * part = npcGetPartById(npc, partId);
            func_801097b0(&part->m_Anim, type, on, mask);
        }
    }
    return EVT_RET_CONTINUE;
}

s32 marioLuigiNpcDispCb(void * param, s32 groupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    for (s32 i = 0; i < sizeof(lbl_803DC320) / sizeof(lbl_803DC320[0]); i++)
    {
        if (groupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_803DC320[i]))
            return 1;
    }
    return 0;
}

s32 fn_80108FA0(void * param, s32 groupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    for (s32 i = 0; i < sizeof(lbl_803DC340) / sizeof(lbl_803DC340[0]); i++)
    {
        if (groupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_803DC340[i]))
            return 1;
    }
    return 0;
}

s32 peachNpcDispCb(void * param, s32 groupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    if (marioGetPtr()->dispFlags & 0x8000000)
    {
        for (s32 i = 4; i < sizeof(lbl_803DC350) / sizeof(lbl_803DC350[0]); i++)
        {
            // This display mode skips u_poni in addition to the first four names.
            if (i == 8)
                continue;
            if (groupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_803DC350[i]))
                return 1;
        }
        for (s32 i = 0; i < sizeof(lbl_803DC380) / sizeof(lbl_803DC380[0]); i++)
        {
            if (groupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_803DC380[i]))
                return 1;
        }
    }
    else
    {
        for (s32 i = 0; i < sizeof(lbl_803DC350) / sizeof(lbl_803DC350[0]); i++)
        {
            if (groupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_803DC350[i]))
                return 1;
        }
    }
    return 0;
}

s32 fn_80109130(void * param, s32 groupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    if (marioGetPtr()->dispFlags & 0x8000000)
    {
        for (s32 i = 4; i < sizeof(lbl_803DC390) / sizeof(lbl_803DC390[0]); i++)
        {
            // This display mode skips u_poni in addition to the first four names.
            if (i == 8)
                continue;
            if (groupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_803DC390[i]))
                return 1;
        }
        for (s32 i = 0; i < sizeof(lbl_803DC3B8) / sizeof(lbl_803DC3B8[0]); i++)
        {
            if (groupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_803DC3B8[i]))
                return 1;
        }
    }
    else
    {
        for (s32 i = 0; i < sizeof(lbl_803DC390) / sizeof(lbl_803DC390[0]); i++)
        {
            if (groupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_803DC390[i]))
                return 1;
        }
    }
    return 0;
}

s32 fn_80109240(void * param, s32 groupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    for (s32 i = 0; i < sizeof(lbl_803DC3C8) / sizeof(lbl_803DC3C8[0]); i++)
    {
        if (groupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_803DC3C8[i]))
            return 1;
    }
    return 0;
}

s32 fn_801092C0(void * param, s32 groupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    for (s32 i = 0; i < sizeof(lbl_803DC3E8) / sizeof(lbl_803DC3E8[0]); i++)
    {
        if (groupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_803DC3E8[i]))
            return 1;
    }
    return 0;
}

s32 oChunksNpcDispCb(void * param, s32 groupIdx, Mtx34 model)
{
    (void) model;
    NPCEntry * npc = (NPCEntry *) param;
    for (s32 i = 0; i < sizeof(lbl_803DC3F8) / sizeof(lbl_803DC3F8[0]); i++)
    {
        if (groupIdx == animPoseGetGroupIdx(npc->m_Anim.m_nPoseId, lbl_803DC3F8[i]))
            return 1;
    }
    return 0;
}

s32 evt_npc_set_disp_callback(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    AnimPoseDisplayCb * callback = (AnimPoseDisplayCb *) evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    animPoseSetDispCallback(npc->m_Anim.m_nPoseId, callback, npc);
    return EVT_RET_CONTINUE;
}

s32 func_80109e18(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 value = evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->spinCallback = (void (*)(NPCEntry *, s32)) value;
    return EVT_RET_CONTINUE;
}

s32 func_80109e94(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 rate = evtGetFloat(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    animPoseSetLocalTimeRate(npc->m_Anim.m_nPoseId, rate);
    return EVT_RET_CONTINUE;
}

s32 func_80109f18(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 partId = evtGetValue(script, args[1]);
    f32 rate = evtGetFloat(script, args[2]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    if (partId == -1)
    {
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
        {
            if (part != NULL && part->m_Anim.m_nPoseId != -1)
                animPoseSetLocalTimeRate(part->m_Anim.m_nPoseId, rate);
        }
    }
    else
    {
        NPCPart * part = npcGetPartById(npc, partId);
        if (part != NULL && part->m_Anim.m_nPoseId != -1)
            animPoseSetLocalTimeRate(part->m_Anim.m_nPoseId, rate);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_80109628(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(script, script->pCurData[0]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    fn_801CF8F8(npc);
    return EVT_RET_CONTINUE;
}

s32 func_8010a060(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 out = args[1];
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    evtSetValue(script, out, (s32) (1000.0f * npc->stunTime));
    return EVT_RET_CONTINUE;
}

s32 func_8010a0e8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->flag46C |= 0x20;
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_unk_shell_sfx(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    const char * sfx = (const char *) evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unkShellSfx = sfx;
    return EVT_RET_CONTINUE;
}

s32 fn_801097E4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    (void) script;
    npcFlag2On();
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_80109808

s32 fn_801098B8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, args[1], fn_801B15A8(npc));
    return EVT_RET_CONTINUE;
}

s32 evt_npc_try_catch_card(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, *args++);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 param = *args++;
    EvtVar out = *args;
    if (npcTryCatchCard(npc, param))
        evtSetValue(script, out, 1);
    else
        evtSetValue(script, out, 0);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_set_animpose_disp_callback(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    void * callback = (void *) evtGetValue(script, args[1]);
    void * param = (void *) evtGetValue(script, args[2]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (param == NULL)
        param = script;
    animPoseSetDispCallback2(npc->m_Anim.m_nPoseId, callback, param);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_wait_for(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 ms = evtGetValue(script, args[1]);
    if (npc == NULL)
        return EVT_RET_CONTINUE_WEAK;
    if (isFirstCall)
        script->tempF[0] = 0.001f * ms;
    script->tempF[0] -= npc->deltaSeconds;
    if (script->tempF[0] <= 0.0f)
        return EVT_RET_CONTINUE_WEAK;
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_80109B0C(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 ms = evtGetValue(script, args[1]);
    if (npc == NULL)
        return EVT_RET_CONTINUE_WEAK;
    if (isFirstCall)
        script->tempF[0] = 0.001f * ms;
    if (!(npc->flag8 & 0x40000000) && !(npc->flagC & 0x20)
        && !(npc->flag46C & 0x20000) && spmarioGetSystemLevel() == 0)
        script->tempF[0] -= npc->deltaSeconds;
    if (script->tempF[0] <= 0.0f)
        return EVT_RET_CONTINUE_WEAK;
    return EVT_RET_BLOCK_WEAK;
}

// NOT_DECOMPILED fn_80109C0C

s32 fn_80109DA8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    BOOL enable = evtGetValue(script, args[0]);
    const char * name = (const char *) evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (enable)
        npc->flagC |= 0x200;
    else
        npc->flagC &= ~0x200;
    return EVT_RET_CONTINUE;
}

s32 fn_80109E28(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    f32 distance, height;
    switch (type)
    {
        case 0:
            height = 30.0f;
            distance = 10.0f;
            break;
        case 1:
            height = 20.0f;
            distance = 15.0f;
            break;
        case 2:
            height = 20.0f;
            distance = 20.0f;
            break;
        default:
            height = 30.0f;
            distance = 25.0f;
            break;
    }
    f32 sine, cosine;
    sincosf(camGetPtr(CAM_ID_3D)->targetAngle, &sine, &cosine);
    evtSetFloat(script, args[1], distance * -sine);
    evtSetFloat(script, args[2], height);
    evtSetFloat(script, args[3], distance * -cosine);
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED evt_npc_teleport_effect

s32 func_8010aadc(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    Unk value = (Unk) evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x6b0 = value;
    return EVT_RET_CONTINUE;
}

s32 func_8010ab58(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    Unk value = (Unk) evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x6b4 = value;
    return EVT_RET_CONTINUE;
}

s32 func_8010abd4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    Unk value = (Unk) evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x6b8 = value;
    return EVT_RET_CONTINUE;
}

// NOT_DECOMPILED fn_8010A270
// NOT_DECOMPILED fn_8010AB70

s32 fn_8010B264(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar result = args[1];
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    BOOL enabled = true;
    BOOL special = false;
    evtSetValue(script, result, 0);
    if (npc != NULL && fn_801D0A68(npc, &enabled, &special))
        evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

s32 fn_8010B310(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 update = evtGetValue(script, args[1]);
    Mtx34 rotation;
    Vec3 delta;
    PSVECSubtract(&marioGetPtr()->position, &npc->position, &delta);
    PSMTXRotRad(DEG_TO_RAD(-npc->gravRotation), rotation, 'z');
    PSMTXMultVecSR(rotation, &delta, &delta);
    if (!npc->flippedTo3d)
    {
        if (delta.x < 0.0f)
            npc->axisMovementUnit = -1;
        else
            npc->axisMovementUnit = 1;
    }
    else
    {
        if (delta.z < 0.0f)
            npc->axisMovementUnit = -1;
        else
            npc->axisMovementUnit = 1;
    }
    if (update)
        fn_801C90E4(npc);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_agb_async(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar result = args[1];
    if (animGroupBaseAsync(name, 0, NULL) == 0)
    {
        evtSetValue(script, result, 0);
        return EVT_RET_CONTINUE;
    }
    evtSetValue(script, result, 1);
    return EVT_RET_CONTINUE;
}

s32 evt_npc_tribe_agb_async(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s32 templateId = evtGetValue(script, script->pCurData[0]);
    NPCTribe * tribe = npcGetTribe(npcEnemyTemplates[templateId].tribeId);
    if (tribe->animPoseName != NULL && !animGroupBaseAsync(tribe->animPoseName, 0, NULL))
        return EVT_RET_BLOCK_WEAK;
    for (s32 i = 0; i < tribe->partsCount; i++)
    {
        const char * name = tribe->partsList[i].animPoseName;
        if (name != NULL && !animGroupBaseAsync(name, 0, NULL))
            return EVT_RET_BLOCK_WEAK;
    }
    return EVT_RET_CONTINUE_WEAK;
}

s32 fn_8010B57C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    evtSetValue(script, args[0], fn_801D0B64());
    return EVT_RET_CONTINUE;
}

s32 func_8010bfa8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    s32 value = evtGetValue(script, args[1]);
    if (npc != NULL)
    {
        if (value)
            npc->unknown_0x6e4 = 1;
        else
            npc->unknown_0x6e4 = 0;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_8010B648(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    s16 killXp = (s16) npcGetKillXp((NPCEntry *) script->ownerNPC);
    s32 xp = npcHandleHitXp(marioGetPtr(), (NPCEntry *) script->ownerNPC, killXp, 0);
    if (xp != 0)
        pouchAddXp(xp);
    return EVT_RET_CONTINUE;
}

s32 fn_8010B6A8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(script, script->pCurData[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    if (npc != NULL && npc->stunTime > 0.0f)
    {
        npc->stunTime = 0.0f;
        npc->unknown_0x620 = 0;
        if (npc->stunEffect != NULL)
        {
            effSoftDelete(npc->stunEffect);
            npc->stunEffect = NULL;
        }
    }
    return EVT_RET_CONTINUE;
}

s32 fn_8010B730(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCEntry * npc = evtNpcNameToPtr(script, name);
    evtSetValue(script, args[1], npc->unknown_0x620);
    return EVT_RET_CONTINUE;
}

s32 func_8010c16c(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 value = evtGetFloat(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x650 = value;
    return EVT_RET_CONTINUE;
}

s32 func_8010c1e8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    Unk value = (Unk) evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x6cc = value;
    return EVT_RET_CONTINUE;
}

s32 func_8010c264(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCCheckFunc * value = (NPCCheckFunc *) evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x6c4 = value;
    return EVT_RET_CONTINUE;
}

s32 func_8010c2e0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    NPCCheckFunc6C8 * check = (NPCCheckFunc6C8 *) evtGetValue(script, args[1]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    npc->unknown_0x6c8 = check;
    return EVT_RET_CONTINUE;
}

s32 fn_8010B97C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    EvtVar out = args[1];
    evtSetValue(script, out, 0);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    evtSetValue(script, out, npc->unknown_0x334);
    return EVT_RET_CONTINUE;
}

s32 fn_8010BA08(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    const char * name = (const char *) evtGetValue(script, script->pCurData[0]);
    NPCEntry * npc = evtNpcNameToPtr_NoAssert(script, name);
    if (npc == NULL)
        return EVT_RET_CONTINUE;
    fn_801D0DB4(npc);
    return EVT_RET_CONTINUE;
}

}
