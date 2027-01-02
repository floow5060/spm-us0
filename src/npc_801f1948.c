/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
#include <spm/spmario.h>
#include <spm/mario_pouch.h>
#include <spm/item_data_ids.h>
#include <spm/evt_npc.h>
#include <spm/effdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <msl/math.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <wii/gx.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <evt_cmd.h>

extern "C" {

NPCEntry * fn_801C8F5C(s32 id);
void fn_801942C8(f32 gameSpeed);
void fn_801F1948(NPCEntry * npc);
void fn_801F19E0(NPCEntry * npc);
s32 fn_801F1A3C(NPCEntry * npc);
void fn_801F1A9C(NPCEntry * npc, Vec3 * min, Vec3 * max);
s32 fn_801F1CD0(EvtEntry * script, bool isFirstCall);
s32 fn_801F1DB0(EvtEntry * script, bool isFirstCall);
s32 fn_801F20E0(EvtEntry * script, bool isFirstCall);

// Ends the scripts of the NPC, and slow motion if it is active
void fn_801F1948(NPCEntry * npc)
{
    if (npc->unitWork[5] != 0)
    {
        evtDeleteID(npc->unitWork[5]);
        npc->unitWork[5] = 0;
    }
    if (npc->unitWork[8] != 0)
    {
        evtDeleteID(npc->unitWork[8]);
        npc->unitWork[8] = 0;
    }
    if (npc->unitWork[9] != 0)
    {
        evtDeleteID(npc->unitWork[9]);
        npc->unitWork[9] = 0;
        gp->gameSpeed = 1.0f;
        if (marioGetPtr()->effectFlags & 8)
            marioEffectFlagOff(8);
    }
}

// Removes the NPC in unitWork[7], unless its own unitWork[0] is set
static inline void removeOther(NPCEntry * npc)
{
    if (npc->unitWork[7] != 0)
    {
        NPCEntry * other = fn_801C8F5C(npc->unitWork[7]);
        if (other != NULL && other->unitWork[0] == 0)
        {
            fn_801A9F04(other);
            npc->unitWork[7] = 0;
        }
    }
}

void fn_801F19E0(NPCEntry * npc)
{
    removeOther(npc);
}

s32 fn_801F1A3C(NPCEntry * npc)
{
    removeOther(npc);
    return 1;
}

// Makes the bounds of the NPC larger
void fn_801F1A9C(NPCEntry * npc, Vec3 * min, Vec3 * max)
{
    (void) npc;
    min->x -= 45.0f;
    max->x += 45.0f;
    min->y -= 15.0f;
    max->y += 35.0f;
    min->z -= 5.0f;
    max->z += 5.0f;
}

// Runs the game at half speed for unitWork[10] milliseconds. The NPC itself keeps its speed.
s32 fn_801F1CD0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    if (npc->unitWork[10] > 0)
    {
        npc->unitWork[10] -= (s32) (1000.0f * npc->deltaSeconds);
        if (npc->unitWork[10] < 0)
            npc->unitWork[10] = 0;
    }
    if (npc->unitWork[10] <= 0)
    {
        gp->gameSpeed = 1.0f;
        npc->timeScale = 1.0f;
        animPoseSetLocalTimeRate(npc->m_Anim.m_nPoseId, 1.0f);
        if (mario->effectFlags & 8)
            marioEffectFlagOff(8);
    }
    else
    {
        gp->gameSpeed = 0.5f;
        npc->timeScale = 2.0f;
        animPoseSetLocalTimeRate(npc->m_Anim.m_nPoseId, 2.0f);
        if (!(mario->effectFlags & 8))
            marioEffectFlagOn(8);
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801F1DB0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    ((NPCEntry *) script->ownerNPC)->unitWork[10] = 0;
    fn_801942C8(1.0f);
    return EVT_RET_CONTINUE;
}

// Waits until the player can be controlled
s32 fn_801F20E0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    if (marioKeyOffChk() || marioCtrlOffChk())
        return EVT_RET_BLOCK_WEAK;
    return EVT_RET_CONTINUE;
}

EffEntry * fn_8009C548(s32 type, f32 x, f32 y, f32 z);
void fn_8009C894(EffEntry * entry, s32 evtId, const char * name);
void fn_8009C8A0(EffEntry * entry, s32 value);
EffEntry * fn_8009D274(s32 type, f32 x, f32 y, f32 z);
void fn_8009D3C8(EffEntry * entry, s32 evtId, const char * name);
void fn_80142864();
s32 fn_801F1F54(EvtEntry * script, bool isFirstCall);
s32 fn_801F2120(EvtEntry * script, bool isFirstCall);
s32 fn_801F24F4(EvtEntry * script, bool isFirstCall);
void fn_801F25A0(NPCEntry * npc);
void fn_801F25E4(NPCEntry * npc);
s32 fn_801F2678(EvtEntry * script, bool isFirstCall);
s32 fn_801F26DC(EvtEntry * script, bool isFirstCall);
void fn_801F28E8(NPCEntry * npc);

static inline void initChildSetup(MiscSetupDataV6 * setup, NPCEntry * npc, u32 value)
{
    memset(setup, 0, sizeof(*setup));
    setup->unknown_0x04 = 4000;
    setup->unknown_0x08 = 4000;
    setup->unknown_0x50 = (Unk) npc->axisMovementUnit;
    setup->unknown_0x54 = (Unk) npc->flippedTo3d;
    setup->unknown_0x58 = value;
    setup->gravityRotation = npc->gravRotation;
}

static inline s32 startChildScript(EvtEntry * script, EvtScriptCode result)
{
    NPCEntry * child = (NPCEntry *) script->tempS[0];
    if (script->tempS[1] != 0)
    {
        if (evtCheckID(script->tempS[1]))
            return EVT_RET_BLOCK_WEAK;
        script->tempS[1] = 0;
    }
    if (script->tempS[1] == 0)
    {
        EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
        entry->ownerNPC = child;
        child->unkEvtId = entry->id;
        child->elapsedTicks = 0;
        evtSetValue(script, result, child->id);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

// Creates an NPC between this one and the player, a bit closer to the player
s32 fn_801F1F54(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode result = args[0];
    if (isFirstCall)
    {
        // evtNpcNameToPtr returns MarioWork for "target"
        MarioWork * mario = (MarioWork *) evtNpcNameToPtr(script, "target");
        Vec3 pos;
        pos.x = 0.4f * npc->position.x + 0.6f * mario->position.x;
        pos.y = 0.4f * npc->position.y + 0.6f * mario->position.y;
        pos.z = 0.4f * npc->position.z + 0.6f * mario->position.z;
        MiscSetupDataV6 setup;
        initChildSetup(&setup, npc, 0xffffff);
        NPCEntry * child = npcEntryFromSetupEnemy(0, &pos, 198, &setup);
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
    }
    return startChildScript(script, result);
}

// Creates an NPC 100 units above this one
s32 fn_801F2120(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EvtScriptCode result = args[0];
    if (isFirstCall)
    {
        evtNpcNameToPtr(script, "target"); // the original doesn't use the result
        Vec3 pos;
        pos.x = npc->position.x;
        pos.y = npc->position.y;
        pos.z = npc->position.z;
        pos.y += 100.0f;
        MiscSetupDataV6 setup;
        initChildSetup(&setup, npc, 0xffffff);
        NPCEntry * child = npcEntryFromSetupEnemy(0, &pos, 197, &setup);
        script->tempS[0] = (s32) child;
        script->tempS[1] = child->onSpawnEvtId;
        spsndSFXOn_3D("SFX_BS_ZIGEN_MINIANKOKU_MAKE1", &pos);
    }
    return startChildScript(script, result);
}

// Creates the "jigen_time" effect and attaches it to the NPC
s32 fn_801F24F4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 type = evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    EffEntry * effect = fn_8009D274(type, x, y, z);
    fn_8009D3C8(effect, -1, npc->name);
    return EVT_RET_CONTINUE;
}

void fn_801F25A0(NPCEntry * npc)
{
    if (npc->unitWork[5] != 0)
    {
        effDelete((EffEntry *) npc->unitWork[5]);
        npc->unitWork[5] = 0;
    }
}

// Starts to swallow the player and takes away their controls
void fn_801F25E4(NPCEntry * npc)
{
    marioGetPtr(); // the original doesn't use the result
    if (npc->unitWork[0] != 0 && npc->unitWork[4] == 0)
    {
        npc->unitWork[4] = 1;
        marioKeyOff();
        marioCtrlOff();
        npc->unknown_0x6e4 = 1;
        camGetPtr(CAM_ID_2D)->flag |= 0x4000;
        fn_80142864();
        marioChgPose("D_5");
        spsndSFXOn_3D("SFX_BS_ZIGEN_MINIANKOKU_SWALLOW1", &npc->position);
    }
}

// Creates the "jigen_darkness_target" effect and attaches it to the NPC
s32 fn_801F2678(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 1);
    Vec3 pos;
    fn_801B3F84(part, &pos);
    EffEntry * effect = fn_8009C548(0, pos.x, pos.y, pos.z);
    npc->unitWork[5] = (s32) effect;
    fn_8009C894(effect, -1, npc->name);
    return EVT_RET_CONTINUE;
}

s32 fn_801F26DC(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 value = evtGetValue(script, args[0]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    fn_8009C8A0((EffEntry *) npc->unitWork[5], value);
    return EVT_RET_CONTINUE;
}

void fn_801F28E8(NPCEntry * npc)
{
    if (npc->unitWork[2] != 0)
    {
        effDelete((EffEntry *) npc->unitWork[2]);
        npc->unitWork[2] = 0;
    }
    if (npc->unitWork[3] != -1)
    {
        spsndSFXOff(npc->unitWork[3]);
        npc->unitWork[3] = -1;
    }
}

EffEntry * fn_8009AFBC(s32 type, f32 x, f32 y, f32 z);
EffEntry * fn_800950D8(s32 type, f32 x, f32 y, f32 z);
void fn_80095674(EffEntry * entry, bool stop, bool hide, bool hideTimers, bool clearColour);
void fn_8014AA24(Vec3 * direction, f32 speed);
void fn_801F2948(NPCEntry * npc);
s32 fn_801F29C4(EvtEntry * script, bool isFirstCall);
s32 fn_801F2A38(EvtEntry * script, bool isFirstCall);
s32 fn_801F2B00(EvtEntry * script, bool isFirstCall);
s32 fn_801F2BA0(EvtEntry * script, bool isFirstCall);
s32 fn_801F2BCC(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags);
s32 fn_801F2E10(EvtEntry * script, bool isFirstCall);
s32 fn_801F2EB4(EvtEntry * script, bool isFirstCall);

// Starts to swallow the player and takes away their controls
void fn_801F2948(NPCEntry * npc)
{
    marioGetPtr(); // the original doesn't use the result
    if (npc->unitWork[0] == 0)
    {
        npc->unitWork[0] = 1;
        marioKeyOff();
        marioCtrlOff();
        camGetPtr(CAM_ID_2D)->flag |= 0x4000;
        npc->unknown_0x6e4 = 1;
        fn_80142864();
        marioChgPose("D_5");
    }
}

// Creates the "jigen_darkness" effect of the hole and starts its sound
s32 fn_801F29C4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NPCPart * part = npcGetPartById(npc, 1);
    Vec3 pos;
    fn_801B3F84(part, &pos);
    npc->unitWork[2] = (s32) fn_8009AFBC(0, pos.x, pos.y, pos.z);
    npc->unitWork[3] = (s32) npcSfxOn(npc, "SFX_BS_ZIGEN_HOLE1", &pos);
    return EVT_RET_CONTINUE;
}

// Ends the effect of the hole. Unless the mode is 0, an effect of type 1 takes its place.
s32 fn_801F2A38(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    s32 mode = evtGetValue(script, args[0]);
    NPCPart * part = npcGetPartById(npc, 1);
    Vec3 pos;
    fn_801B3F84(part, &pos);
    switch (mode)
    {
        case 1:
            if (npc->unitWork[2] != 0)
            {
                effSoftDelete((EffEntry *) npc->unitWork[2]);
                npc->unitWork[2] = 0;
            }
            fn_8009AFBC(1, pos.x, pos.y, pos.z);
            break;
        default:
            if (npc->unitWork[2] != 0)
            {
                effSoftDelete((EffEntry *) npc->unitWork[2]);
                if (mode != 0)
                    fn_8009AFBC(1, pos.x, pos.y, pos.z);
                npc->unitWork[2] = 0;
            }
            break;
    }
    return EVT_RET_CONTINUE;
}

// Pulls the player towards the NPC
s32 fn_801F2B00(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    f32 speed = evtGetFloat(script, args[0]);
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    MarioWork * mario = marioGetPtr();
    NPCPart * part = npcGetPartById(npc, 1);
    Vec3 pos, dir;
    fn_801B3F84(part, &pos);
    PSVECSubtract(&pos, &mario->position, &dir);
    PSVECNormalize(&dir, &dir);
    fn_8014AA24(&dir, 100.0f * speed);
    return EVT_RET_CONTINUE;
}

// Stops pulling the player
s32 fn_801F2BA0(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    fn_8014AA24(NULL, 0.0f);
    return EVT_RET_CONTINUE;
}

// Counts the hits on part 2 while its work[5] is set
s32 fn_801F2BCC(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) damageType;
    (void) power;
    (void) flags;
    NPCPart * target = npcGetPartById(part->owner, 2);
    if (target->work[5])
    {
        if (part->id != 2)
            return 4;
        switch (originalDamageType)
        {
            case 6:
            case 37:
                return 4;
            default:
                part->work[0] = 1;
                part->work[3]++;
                return 1;
        }
    }
    return 4;
}

// Creates the "jigen_darkness" effect with a name
s32 fn_801F2E10(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 x = evtGetFloat(script, args[1]);
    f32 y = evtGetFloat(script, args[2]);
    f32 z = evtGetFloat(script, args[3]);
    effSetName(fn_8009AFBC(0, x, y, z), name);
    return EVT_RET_CONTINUE;
}

// Creates a Pure Heart with a name at the position in GW(0) and GW(1)
s32 fn_801F2EB4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    s32 type = evtGetValue(script, args[1]);
    f32 x = evtGetFloat(NULL, GW(0));
    f32 y = evtGetFloat(NULL, GW(1));
    EffEntry * effect = fn_800950D8(type, x, y, 100.0f);
    fn_80095674(effect, false, false, true, false);
    effSetName(effect, name);
    return EVT_RET_CONTINUE;
}

extern EvtScriptCode lbl_8042ECF8[];

void fn_800954D8(EffEntry * entry, f32 x, f32 y, f32 z);
void fn_800954EC(EffEntry * entry, f32 * x, f32 * y, f32 * z);
s32 fn_801F228C(EvtEntry * script, bool isFirstCall);
s32 fn_801F2C6C(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags);
s32 fn_801F2F78(EvtEntry * script, bool isFirstCall);

// Returns the point 320 units in front of the NPC
static inline void setPointInFront(EvtEntry * script, NPCEntry * npc, EvtScriptCode varX,
                                   EvtScriptCode varY, EvtScriptCode varZ)
{
    if (!npc->flippedTo3d)
    {
        evtSetFloat(script, varX, npc->position.x + 320.0f * npc->axisMovementUnit);
        evtSetFloat(script, varZ, npc->position.z);
    }
    else
    {
        evtSetFloat(script, varX, npc->position.x);
        evtSetFloat(script, varZ, npc->position.z + 320.0f * npc->axisMovementUnit);
    }
    evtSetFloat(script, varY, npc->position.y);
}

// Project toward the player. In 2D the game drops depth after normalization.
s32 fn_801F228C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode varX = args[0];
    EvtScriptCode varY = args[1];
    EvtScriptCode varZ = args[2];
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    Vec3 dir;
    PSVECSubtract(&marioGetPtr()->position, &npc->position, &dir);
    if (PSVecMag(&dir) == 0.0f)
    {
        setPointInFront(script, npc, varX, varY, varZ);
        return EVT_RET_CONTINUE;
    }
    PSVECNormalize(&dir, &dir);
    if (!npc->flippedTo3d)
        dir.z = 0.0f;
    if (PSVecMag(&dir) == 0.0f)
    {
        setPointInFront(script, npc, varX, varY, varZ);
        return EVT_RET_CONTINUE;
    }
    PSVECScale(&dir, &dir, 320.0f);
    evtSetFloat(script, varX, npc->position.x + dir.x);
    evtSetFloat(script, varY, npc->position.y + dir.y);
    evtSetFloat(script, varZ, npc->position.z + dir.z);
    return EVT_RET_CONTINUE;
}

// Creates an NPC when a part is hit while unitWork[4] is set, and restarts the script in unitWork[5]
s32 fn_801F2C6C(NPCEntry * attacker, NPCPart * part, s32 originalDamageType, s32 damageType,
                s32 power, u32 flags)
{
    (void) attacker;
    (void) originalDamageType;
    (void) damageType;
    (void) power;
    (void) flags;
    NPCEntry * owner = part->owner;
    if (part->id == 2)
        return 4;
    if (owner->unitWork[4] == 0)
        return 4;
    if ((s32) owner->hp <= 0)
    {
        owner->unitWork[4] = 0;
        return 4;
    }
    if (owner->unknown_0x620 != 0 && owner->stunTime > 0.0f)
    {
        owner->unitWork[4] = 0;
        return 4;
    }

    Vec3 pos;
    pos.x = owner->position.x;
    pos.y = owner->position.y;
    pos.z = owner->position.z;
    MiscSetupDataV6 setup;
    initChildSetup(&setup, owner, 0);
    NPCEntry * child = npcEntryFromSetupEnemy(0, &pos, 201, &setup);
    child->flippedTo3d = owner->flippedTo3d;
    child->axisMovementUnit = owner->axisMovementUnit;
    fn_801C90E4(child);
    EvtEntry * entry = evtEntry(npcGetScript(child, 1), 0, 0x20);
    entry->ownerNPC = child;
    child->unkEvtId = entry->id;
    child->elapsedTicks = 0;

    part->hitFlags |= 0x80000000;
    if (owner->unitWork[5] != 0)
        evtDeleteID(owner->unitWork[5]);
    entry = evtEntry(lbl_8042ECF8, 0, 0x20);
    owner->unitWork[5] = entry->id;
    entry->ownerNPC = owner;
    return 2;
}

// Lets a Pure Heart circle around the point in GW(0) and GW(1). Never ends by itself.
s32 fn_801F2F78(EvtEntry * script, bool isFirstCall)
{
    EvtScriptCode * args = script->pCurData;
    const char * name = (const char *) evtGetValue(script, args[0]);
    f32 angle = evtGetFloat(script, args[1]);
    f32 * startX = &script->tempF[2];
    f32 * startY = &script->tempF[3];
    f32 * startZ = &script->tempF[4];
    EffEntry * effect = effNameToPtr(name);
    if (isFirstCall)
    {
        script->tempF[0] = angle;
        script->tempF[1] = 0.0f;
        fn_800954EC(effect, startX, startY, startZ);
    }
    f32 x = evtGetFloat(NULL, GW(0));
    f32 y = evtGetFloat(NULL, GW(1));
    f32 sine, cosine;
    sincosf(script->tempF[0], &sine, &cosine);
    x += 60.0f * sine;
    y += 60.0f * cosine;
    // Moves from the start position onto the circle first
    if (script->tempF[1] < 1.0f)
    {
        x = *startX + script->tempF[1] * (x - *startX);
        y = *startY + script->tempF[1] * (y - *startY);
        script->tempF[1] += 0.03f;
    }
    fn_800954D8(effect, x, y, *startZ);
    script->tempF[0] = reviseAngle(script->tempF[0] - 1.0f);
    return EVT_RET_BLOCK_WEAK;
}

void fn_801F30D0(void * data);
void fn_8012C21C();
s32 fn_801F3208(EvtEntry * script, bool isFirstCall);
void fn_801F3344(NPCEntry * npc, NPCPart * part, s32 type, Vec3 * pos, s32 arg5);
s32 fn_801F3464(NPCEntry * npc, NPCPart * part, void ** target, void ** targetPart);

static inline void setNpcDispCallback(const char * name, void * callback)
{
    NPCEntry * npc = npcNameToPtr_NoAssert(name);
    if (npc != NULL && npc->m_Anim.m_nPoseId != -1)
        animPoseSetDispCallback2(npc->m_Anim.m_nPoseId, callback, NULL);
}

// Turns the drawing effect of fn_801F30D0 on or off for the player and the other three characters
s32 fn_801F3208(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    s32 on = evtGetValue(script, args[0]);
    MarioWork * mario = marioGetPtr();
    void * callback = on ? (void *) fn_801F30D0 : NULL;
    animPoseSetDispCallback2(mario->animPoseIds[fn_80125BBC()], callback, NULL);
    if (on)
        mario->dispFlags |= 0x10000;
    else
    {
        mario->dispFlags &= ~0x10000;
        fn_8012C21C();
    }
    setNpcDispCallback("peach", callback);
    setNpcDispCallback("koopa", callback);
    setNpcDispCallback("luigi", callback);
    return EVT_RET_CONTINUE;
}

// Plays the sound of a hit. Part 2 is the shield.
void fn_801F3344(NPCEntry * npc, NPCPart * part, s32 type, Vec3 * pos, s32 arg5)
{
    if (part->id == 2)
    {
        npcSfxOn(npc, "SFX_BS_ZIGEN_SHIELD1", pos);
    }
    else
    {
        switch (type)
        {
            case 4:
                npcSfxOn(npc, "SFX_BS_ZIGEN_DAMAGE1", pos);
                break;
            case 5:
                if (pouchCheckPixlSelected(ITEM_ID_FAIRY_PIKKYORO_A))
                    spsndSFXOn_3D("SFX_P_PIKYO_ENEMY_HUMU1", pos);
                else if (arg5 == 2)
                    npcSfxOn(npc, "SFX_E_SMASH_KOURA1", pos);
                else
                    npcSfxOn(npc, "SFX_BS_ZIGEN_DAMAGE1", pos);
                break;
            default:
                if (npc->hitPower > 0)
                    npcSfxOn(npc, "SFX_BS_ZIGEN_DAMAGE1", pos);
                break;
        }
    }
}

// When the shield is active, count the contact as a hit on part 2.
s32 fn_801F3464(NPCEntry * npc, NPCPart * part, void ** target, void ** targetPart)
{
    *target = npc;
    *targetPart = part;
    NPCPart * shield = npcGetPartById(npc, 2);
    if (npc->moveMode != NPC_MOVE_WALK)
        return 2;
    if (shield != NULL && shield->work[5] && part->id == 2)
    {
        part->work[0] = 1;
        part->work[3]++;
        return -1;
    }
    return 2;
}

EffEntry * fn_800BA62C(s32 type);
void fn_800BA74C(EffEntry * entry, s32 evtId, const char * name);
s32 fn_801F1AF8(EvtEntry * script, bool isFirstCall);

s32 fn_801F1AF8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    // The shield script requires part 2. US0 checks it only at the final colour writes.
    NPCPart * shield = npcGetPartById(npc, 2);
    switch (shield->work[0])
    {
        case 1:
            shield->work[0] = 2;
            script->tempF[0] = 0.0f;
            script->tempF[1] = 0.1f;
            fn_800BA74C(fn_800BA62C(0), -1, npc->name);
            // fall through
        case 2:
            script->tempF[0] += npc->deltaSeconds;
            if (script->tempF[0] >= script->tempF[1])
            {
                shield->work[1] = 255;
                shield->work[0] = 3;
                script->tempF[0] = 0.0f;
                script->tempF[1] = 0.5f;
            }
            else
            {
                shield->work[1] = (u8) (255.0f * script->tempF[0] / script->tempF[1]);
            }
            break;
        case 3:
            shield->work[1] = 255;
            script->tempF[0] += npc->deltaSeconds;
            if (script->tempF[0] >= script->tempF[1])
            {
                shield->work[0] = 4;
                script->tempF[0] = 0.0f;
                script->tempF[1] = 0.75f;
            }
            break;
        case 4:
            script->tempF[0] += npc->deltaSeconds;
            if (script->tempF[0] >= script->tempF[1])
            {
                shield->work[1] = 0;
                shield->work[0] = 0;
            }
            else
            {
                shield->work[1] = (u8) (255.0f * (script->tempF[1] - script->tempF[0]) / script->tempF[1]);
            }
            break;
        default:
            if (shield != NULL)
            {
                shield->work[1] = 0;
                shield->m_Anim.color.a = 0;
            }
            return EVT_RET_CONTINUE;
    }
    if (shield != NULL)
        shield->m_Anim.color.a = (u8) shield->work[1];
    return EVT_RET_BLOCK_WEAK;
}
void fn_801EDC78(Vec3 * out);
s32 fn_801F1DE4(EvtEntry * script, bool isFirstCall);

s32 fn_801F1DE4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    EvtScriptCode x = args[0];
    EvtScriptCode y = args[1];
    EvtScriptCode z = args[2];
    Vec3 pos = {0.0f, 0.0f, 0.0f};
    switch (irand(20))
    {
        case 0:
            evtSetFloat(script, x, 200.0f);
            evtSetFloat(script, y, 0.0f);
            evtSetFloat(script, z, 0.0f);
            return EVT_RET_CONTINUE;
        case 1:
            evtSetFloat(script, x, -200.0f);
            evtSetFloat(script, y, 0.0f);
            evtSetFloat(script, z, 0.0f);
            return EVT_RET_CONTINUE;
        case 2:
            evtSetFloat(script, x, 70.0f);
            evtSetFloat(script, y, 0.0f);
            evtSetFloat(script, z, 0.0f);
            return EVT_RET_CONTINUE;
    }
    fn_801EDC78(&pos);
    evtSetFloat(script, x, pos.x);
    evtSetFloat(script, y, pos.y);
    evtSetFloat(script, z, pos.z);
    return EVT_RET_CONTINUE;
}
// NOT_DECOMPILED fn_801F2724

// Pose draw callback parameters, also used in fn_801D85C8.
typedef struct
{
/* 0x00 */ u32 unknown_0x00[4];
/* 0x10 */ s32 stage;
/* 0x14 */ s32 texMap;
/* 0x18 */ s32 texCoord;
/* 0x1C */ u32 unknown_0x1c;
} NpcDrawParams;
SIZE_ASSERT(NpcDrawParams, 0x20)

static inline GXColor pulseColor()
{
    s32 frame = (s32) (gp->frameCounter % 128);
    u8 intensity;
    if (frame < 64)
        intensity = (u8) (frame * 128 / 64);
    else
        intensity = (u8) ((128 - frame) * 128 / 64);
    GXColor color = {0, 0, 0, 255};
    color.r = intensity;
    color.g = intensity;
    color.b = intensity;
    return color;
}

void fn_801F30D0(void * data)
{
    NpcDrawParams * draw = (NpcDrawParams *) data;
    GXTevStageID stage = (GXTevStageID) draw->stage;
    s32 texMap = draw->texMap;
    s32 texCoord = draw->texCoord;
    u32 value = draw->unknown_0x1c;
    GXSetTevKColor(GX_KCOLOR1, pulseColor());
    GXSetTevOrder(stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
    GXSetTevColorIn(stage, GX_CC_KONST, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
    GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevKColorSel(stage, GX_TEV_KCSEL_K1);
    draw->stage = stage + 1;
    draw->texMap = texMap;
    draw->texCoord = texCoord;
    draw->unknown_0x1c = value;
}

}
