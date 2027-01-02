/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/fontmgr.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/memory.h>
#include <spm/npcdrv.h>
#include <spm/npc_movement.h>
#include <spm/offscreendrv.h>
#include <spm/setup_data.h>
#include <spm/spmario.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/gx.h>

extern "C" {

bool fn_801BD0CC(MarioWork * mp, NPCEntry * npc);
s32 fn_801CEB18(NPCEntry * npc, NPCPart * part, void ** target, void ** targetPart);
BOOL fn_801CEEB0(NPCPart * part);
s32 fn_801213BC(HitObj * hit);
void fn_801C7B7C();
f32 fn_801ACF40(CamEntry * cam, f32 x, f32 z, f32 otherX, f32 otherZ);
void fn_801B2818(NPCEntry * npc, Vec3 * min, Vec3 * max);
void fn_801CA93C(NPCEntry * npc, u32 flags);
void fn_801CF904();
void fn_801CF914();
void fn_801CF924();
void fn_801CF934();
void fn_801CF944();

BOOL fn_801AFFBC(s32 mode, NPCPart * a, NPCPart * b);
void fn_801CC0D4(NPCEntry * npc, NPCPart * part, NPCAnim * anim);
const char * fn_801ADFF8(NPCEntry * npc, s32 stage);
void fn_801AE0B8();
void fn_801AFDF8(s32 mode, NPCEntry * a, NPCEntry * b, NPCPart ** hitA, NPCPart ** hitB);

BOOL fn_801298F8();
void fn_801BD944(NPCEntry * npc, MarioWork * mp);
void fn_801BDE54(NPCEntry * npc, MarioWork * mp);
void fn_801BE4D4(MarioWork * mp);
void fn_801BD748(NPCEntry * npc, MarioWork * mp);

void fn_801CA060(u8 * data);

BOOL fn_80148B8C();
bool fn_801A8904();

EffEntry * fn_800C0114(s32 type, f32 x, f32 y, f32 z, f32 scale);
s32 fn_8012AA1C();
s32 fn_80175E3C();

BOOL fn_801AF34C(NPCEntry * npc);
BOOL fn_801B11C4(NPCEntry * npc);
f32 fn_801B1548();
BOOL fn_801B15A8(NPCEntry * npc);
BOOL fn_801B165C(NPCEntry * npc);
BOOL fn_801B1728(NPCEntry * npc);
BOOL fn_801B1944(NPCEntry * npc);
EvtScriptCode * fn_801BF3D4(NPCEntry * npc);
void fn_801C7B54(NPCEntry * npc);
void fn_801C7B60(NPCEntry * npc);
NPCEntry * fn_801C8F5C(s32 id);
void fn_801C8FA4(NPCEntry * npc);
void fn_801CC0CC(NPCEntry * npc, f32 duration);
void fn_801CF8F8(NPCEntry * npc);
void fn_801D03FC(NPCEntry * npc, Vec3 * pos);
s32 fn_801D0B64();
void fn_801D0C2C();
void fn_801D0C34();
void fn_801B40D0(s32 cameraId, void * param);

void fn_801BB550(Unk param, NPCEntry * npc, NPCPart * part);
void fn_801BB74C(NPCEntry * npc, f32 angle, f32 speed, f32 param);
void fn_801BBB80(NPCEntry * npc, s32 damageType);
BOOL fn_801BBC0C(HitCheckQuery * query, HitObj * hit);
HitObj * fn_801BBDAC(NPCPart * part, f32 * x, f32 * z, f32 * reflectAngle, f32 dx, f32 dz);
void fn_801BC42C(NPCEntry * npc, NPCPart * part);
void fn_801BD64C();
void fn_801BE54C();
void fn_801BE58C();
void fn_801BE624(HitObj * hit3d, HitObj * hit2d);
BOOL fn_801BF15C(NPCEntry * npc, NPCPart * part, u32 flags);

f32 fn_801C2824(NPCEntry * npc);
f32 fn_801C2834(NPCEntry * npc);
f32 fn_801C2844(NPCEntry * npc);
s32 fn_801C2854(NPCEntry * npc);
f32 fn_801C28B0(NPCEntry * npc, s32 id);
f32 fn_801C29F4(NPCPart * part);
void fn_801C2AEC(NPCPart * part, f32 scale);
void fn_801C2B00(NPCPart * part, f32 scale);
void fn_801C2B14(NPCPart * part, f32 scale);
f32 fn_801C2B28(NPCEntry * npc);
void fn_801C79A4(NPCEntry * npc);

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB16C(NPCEntry * npc);
void fn_801CB27C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB3E0(NPCEntry * npc);
void fn_801CB408(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB580(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB6B0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB7EC(NPCEntry * npc);
void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB9C4(NPCEntry * npc);
void fn_801CBAB0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CBC34(NPCEntry * npc);
void fn_801CBC5C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CBC7C(NPCEntry * npc);
void fn_801CBE88(NPCEntry * npc);
void fn_801CBF74(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CC0A4(NPCEntry * npc);

static NPCWork work;
static NPCWork * wp = &work;

u32 npcSfxOn(NPCEntry * npc, const char * name, Vec3 * pos)
{
    u32 player = (u32) spsndSFXOn_3D(name, pos);
    if (npc->m_Anim.m_nPoseId != -1 &&
        !(animPoseGetMaterialFlag(npc->m_Anim.m_nPoseId) & 0x20000000))
        spsndSFX_flagOn(player, 0x400);
    return player;
}

bool fn_801A8904()
{
    MarioWork * mp = marioGetPtr();
    if (fn_80148B8C() == 0)
        return false;
    return mp->unknown_0x1344 < 10;
}

void npcInit()
{
    memset(wp, 0, sizeof(*wp));
    wp->num = 80;
    wp->entries = (NPCEntry *) __memAlloc(HEAP_MAIN, wp->num * sizeof(NPCEntry));
    wp->unknown_0x10 = 0;
    wp->nextTemplateNpcId = 1;
    wp->unknown_0x30 = 0;
    wp->unknown_0x34 = 0;
    wp->unknown_0xb38 = 0.6f;
    wp->flag &= ~2;
    wp->flag |= 4;
    memset(wp->unknown_0x728, 0, sizeof(wp->unknown_0x728));
}

void npcReset()
{
    memset(wp->entries, 0, wp->num * sizeof(NPCEntry));
    wp->flag = 0;
    wp->unknown_0x10 = 0;
    wp->nextTemplateNpcId = 1;
#if defined(SPM_US0)
    memset(wp->timers, 0, sizeof(wp->timers));
#else
    memset(wp->unknown_0x48, 0, sizeof(wp->unknown_0x48));
#endif
    wp->unknown_0x30 = 0;
    wp->unknown_0x34 = 0;
    wp->unknown_0xb38 = 0.3f;
    wp->flag &= ~2;
    wp->flag |= 4;
}

void npcFlag2On()
{
    wp->flag |= 2;
}

// NOT_DECOMPILED npcMain

void fn_801A9E44(NPCEntry * npc)
{
    if (npc->moveMode == NPC_MOVE_WALK && !(wp->flag & 4))
    {
        if (npc->unknown_0x38c != 1)
        {
            if (npc->templateAtkScript != NULL && npc->unknown_0x6a4 != NULL && npc->unknown_0x6a4(npc))
            {
                npc->unknown_0x388 = marioGetPtr()->unknown_0x18;
                npc->flags_398 |= 0x10000;
            }
        }
        // US0 tests the equality again before the second callback.
        else if (npc->unknown_0x38c == 1)
        {
            if (npc->unknown_0x6a8 != NULL && npc->unknown_0x6a8(npc))
                npc->flags_398 |= 0x20000;
        }
    }
}

void fn_801A9F04(NPCEntry * npc)
{
    npc->flag8 |= 0x80000000;
    if (npc->attacker18 != NULL)
    {
        npc->attacker18->attacker19 = NULL;
        npc->attacker18 = NULL;
    }
    if (npc->attacker19 != NULL)
    {
        fn_801CA820(npc->attacker19);
        fn_801A9F04(npc->attacker19);
    }
}

// NOT_DECOMPILED fn_801AA008
// NOT_DECOMPILED npcHitMain
// NOT_DECOMPILED fn_801AC1F4

f32 fn_801ACF40(CamEntry * cam, f32 x, f32 z, f32 otherX, f32 otherZ)
{
    Mtx34 translation, inverse, rotation;
    f32 angle = angleABf(cam->pos.x, cam->pos.z, cam->target.x, cam->target.z);
    Vec3 delta = {0.0f, 0.0f, 0.0f};
    delta.x = otherX - x;
    delta.z = otherZ - z;

    PSMTXRotRad(DEG_TO_RAD(reviseAngle(-angle)), inverse, 'y');
    PSMTXRotRad(DEG_TO_RAD(angle), rotation, 'y');
    PSMTXTrans(translation, delta.x, delta.y, delta.z);
    PSMTXConcat(inverse, translation, translation);

    // Retain just the separation along the camera's depth axis.
    delta.x = 0.0f;
    delta.y = 0.0f;
    delta.z = translation[2][3];
    PSMTXTrans(translation, delta.x, delta.y, delta.z);
    PSMTXConcat(rotation, translation, translation);
    delta.x = translation[0][3];
    delta.y = translation[1][3];
    delta.z = translation[2][3];
    return distABf(0.0f, 0.0f, delta.x, delta.z);
}

// NOT_DECOMPILED npcDispMain
// NOT_DECOMPILED fn_801ADFF8

static inline void advanceFlip(NPCEntry * npc, bool to3d)
{
    const char * sound;
    f32 endAngle = to3d ? 270.0f : 0.0f;

    switch (npc->unknown_0x3cc)
    {
        case 0:
            if (!to3d)
                npc->unknown_0x3d4 = 1.0f;
            if (endAngle == npc->flipAngle)
            {
                npc->unknown_0x3cc = 0;
                break;
            }
            sound = fn_801ADFF8(npc, 0);
            npc->unknown_0x3cc = 1;
            npc->unknown_0x3d0 = 0.0f;
            npc->flipStartElapsed = 0.0f;
            if (sound != NULL)
                npcSfxOn(npc, sound, &npc->position);
            npc->flipTime = 0.0f;
            npc->flipDuration = 0.66f;
            // fall through
        case 1:
            npc->flipStartElapsed += npc->deltaSeconds;
            if (npc->flipStartElapsed < 0.33f)
            {
                npc->unknown_0x3d0 = npc->flipStartElapsed / 0.33f;
                break;
            }
            npc->flipStartElapsed = 1.0f;
            npc->unknown_0x3d0 = 1.0f;
            npc->unknown_0x3cc = 2;
            sound = fn_801ADFF8(npc, 1);
            if (sound != NULL)
                npcSfxOn(npc, sound, &npc->position);
            break;

        case 2:
        {
            npc->flipTime += npc->deltaSeconds;
            if (npc->flipTime >= npc->flipDuration)
                npc->flipTime = npc->flipDuration;
            f32 angle = 450.0f * npc->flipTime / npc->flipDuration;
            npc->flipAngle = reviseAngle(to3d ? -angle : -90.0f + angle);
            if (npc->flipTime >= npc->flipDuration)
            {
                npc->flipAngle = endAngle;
                npc->unknown_0x3cc = 3;
            }
            break;
        }

        case 3:
            npc->flipTime += npc->deltaSeconds;
            if (npc->flipTime >= 0.2f + npc->flipDuration)
                npc->unknown_0x3cc = 0;
            else
                npc->unknown_0x3d4 = (npc->flipDuration - npc->flipTime) / 0.2f;
            break;
    }
}

void fn_801AE0B8()
{
    s32 i;
    NPCEntry * npc = wp->entries;
    for (i = 0; i < wp->num; i++, npc++)
    {
        if (!(npc->flag8 & 1) || (npc->flag8 & 0x40000000) || (npc->flagC & 0x20) ||
            (npc->flag46C & 0x20000) || npc->unknown_0x3cc == 10)
            continue;
        if (npc->unknown_0x3e4 & 1)
        {
            if (npc->unknown_0x3cc != 0)
                npc->unknown_0x3cc = 0;
            if (npc->flippedTo3d == 0)
                npc->flipAngle = 0.0f;
            else
                npc->flipAngle = 270.0f;
            npc->unknown_0x3d4 = 1.0f;
            continue;
        }

        if (npc->flippedTo3d == 0)
            advanceFlip(npc, false);
        else if (npc->flippedTo3d == 1)
            advanceFlip(npc, true);

        fn_801CC0D4(npc, NULL, &npc->m_Anim);
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
            fn_801CC0D4(npc, part, &part->m_Anim);
    }
}

void fn_801AE5E4();
void fn_801CD74C(NPCEntry * npc, BOOL * enabled, BOOL * special);

static inline void updateWorkTimer(s32 index, f32 delta)
{
    if (wp->unknown_0xb3c[index] > 0.0f)
    {
        wp->unknown_0xb3c[index] -= delta;
        if (wp->unknown_0xb3c[index] <= 0.0f)
            wp->unknown_0xb3c[index] = 0.0f;
    }
}

static inline void countDown(f32 & time, const f32 & delta)
{
    time -= delta;
    if (time < 0.0f)
        time = 0.0f;
}

static inline void updatePartTime(NPCPart * part, s64 now)
{
    part->deltaTicks = now - part->lastTicks;
    if (OSTicksToMilliseconds(part->deltaTicks) > 500)
        part->deltaTicks = OSMillisecondsToTicks(1000 / gp->fps);
    if (spmarioGetSystemLevel() != 0)
        part->deltaTicks = 0;
    if (part->flag2c & 0x2000000)
        part->activeTicks += part->deltaTicks;
    else
        part->activeTicks = 0;

    part->elapsedTicks += part->deltaTicks;
    part->lastTicks = now;
    part->elapsedSeconds = OSTicksToMicroseconds(part->elapsedTicks) / 1000000.0f;
    part->activeSeconds = OSTicksToMicroseconds(part->activeTicks) / 1000000.0f;
    part->deltaSeconds = OSTicksToMicroseconds(part->deltaTicks) / 1000000.0f;
    part->lastSeconds = OSTicksToMicroseconds(part->lastTicks) / 1000000.0f;
}

void fn_801AE5E4()
{
    s32 i;
    NPCEntry * npc;
    f32 delta = 0.000001f * OSTicksToMicroseconds(gp->unknown_0x108);
    updateWorkTimer(0, delta);
    updateWorkTimer(1, delta);
    updateWorkTimer(2, delta);

    s64 now = gp->time;
    npc = wp->entries;
    for (i = 0; i < wp->num; i++, npc++)
    {
        NPCPart * part;
        BOOL running;
        if (!(npc->flag8 & 1))
            continue;
        if ((npc->flag8 & 0x40000000) || (npc->flag46C & 0x20000) || (npc->flagC & 0x20))
        {
            npc->deltaTicks = 0;
            npc->deltaSeconds = 0.0f;
            continue;
        }
        npc->flag10 &= ~0x800000;
        npc->deltaTicks = now - npc->hitTime;
        if (OSTicksToMilliseconds(npc->deltaTicks) > 1.1f * (1000 / gp->fps))
            npc->deltaTicks = OSMillisecondsToTicks(1000 / gp->fps);

        switch (spmarioGetSystemLevel())
        {
            case 0:
                running = true;
                if (npc->flag10 & 0x20000)
                {
                    npc->flag10 &= ~0x20000;
                    if (npc->unkEvtId && evtGetPtrID(npc->unkEvtId) &&
                        evtGetPtrID(npc->unkEvtId)->type == 0)
                        evtGetPtrID(npc->unkEvtId)->type = 0xff;
                }
                break;
            case 1:
                running = false;
                if (npc->unkEvtId && evtGetPtrID(npc->unkEvtId) &&
                    evtGetPtrID(npc->unkEvtId)->type == 0)
                    running = true;
                if (npc->flagC & 0x400000)
                    running = true;
                break;
            default:
                running = false;
                break;
        }

        CamEntry * cam = camGetPtr(CAM_ID_3D);
        if (distABf(cam->target.x, cam->target.y, npc->position.x, npc->position.y) > 1000.0f &&
            npc->moveMode != NPC_MOVE_DEATH && npc->moveMode != NPC_MOVE_DEATH_3D &&
            npc->moveMode != NPC_MOVE_THROWN && npc->moveMode != NPC_MOVE_STAY_NO_DAMAGE &&
            !(npc->flag8 & 0x10000))
        {
            running = false;
            npc->flag10 |= 0x800000;
        }
        if (npc->moveMode != NPC_MOVE_DEATH && npc->moveMode != NPC_MOVE_DEATH_3D &&
            npc->moveMode != NPC_MOVE_THROWN && npc->moveMode != NPC_MOVE_STAY_NO_DAMAGE &&
            !(npc->flag8 & 0x80000000) &&
            (npc->unknown_0x654 & 2) && !(npc->flagC & 0x800000))
            running = false;
        if (npc->flag46C & 0x80000000)
            running = false;
        if (wp->flag & 1)
            running = false;
        if (!running)
            npc->deltaTicks = 0;
        else
            npc->deltaTicks = (s64) (npc->deltaTicks * npc->timeScale);

        BOOL enabled, special;
        if (npc->flag8 & 8)
        {
            if ((npc->flag10 & 3) && npc->moveMode == NPC_MOVE_SPIN && npc->unknown_0x314 == 5)
                enabled = false;
            else
                enabled = true;
        }
        else
            enabled = npc->moveMode == NPC_MOVE_THROWN;
        special = false;
        fn_801CD74C(npc, &enabled, &special);
        if (enabled)
            npc->unknown_0x418 += npc->deltaTicks;
        else
            npc->unknown_0x418 = 0;
        if ((npc->flag46C & 0x20) && special)
            npc->unknown_0x418 = 0;

        npc->elapsedTicks += npc->deltaTicks;
        npc->hitTime = now;
        npc->moveElapsed = OSTicksToMicroseconds(npc->elapsedTicks) / 1000000.0f;
        npc->unknown_0x420 = OSTicksToMicroseconds(npc->unknown_0x418) / 1000000.0f;
        npc->deltaSeconds = OSTicksToMicroseconds(npc->deltaTicks) / 1000000.0f;
        npc->lastSeconds = OSTicksToMicroseconds(npc->hitTime) / 1000000.0f;

        if (npc->unknown_0x578 > 0.0f)
            countDown(npc->unknown_0x578, npc->deltaSeconds);
        if (npc->unknown_0x308 > 0.0f)
        {
            npc->unknown_0x308 -= npc->deltaSeconds;
            if (npc->unknown_0x308 <= 0.0f)
                npc->unknown_0x308 = 0.0f;
        }
        if (npc->unknown_0x300 && npc->deltaSeconds > 0.0f)
            npc->unknown_0x300--;
        countDown(npc->unknown_0x638, npc->deltaSeconds);
        countDown(npc->unknown_0x630, npc->deltaSeconds);
        countDown(npc->unknown_0x634, npc->deltaSeconds);
        countDown(npc->fireImmunityTime, npc->deltaSeconds);
        for (s32 j = 0; j < 4; j++)
        {
            npc->timerElapsed[j] += npc->deltaSeconds;
            if (npc->timerElapsed[j] > npc->timerDuration[j])
                npc->timerElapsed[j] = npc->timerDuration[j];
        }

        part = npc->parts;
        // US0 checks the head before entering the part loop.
        if (part != NULL)
        {
            for (; part != NULL; part = part->nextPart)
            {
                if (part->flag2c & 0x1000000)
                    updatePartTime(part, now);
            }
        }
        if (npc->unknown_0x6f8 > 0.0f)
            countDown(npc->unknown_0x6f8, npc->deltaSeconds);
        if (npc->unknown_0x6fc > 0.0f)
        {
            npc->unknown_0x6fc -= npc->deltaSeconds;
            if (npc->unknown_0x6fc <= 0.0f)
            {
                npc->unknown_0x6fc = 0.0f;
                npc->unknown_0x700 = 0.0f;
                npc->unknown_0x704 = 0;
            }
        }
        else
        {
            npc->unknown_0x700 += npc->deltaSeconds;
            if (npc->unknown_0x700 >= 0.25f)
                npc->unknown_0x704 = 0;
        }
    }
}

// NOT_DECOMPILED fn_801AEFE4
// NOT_DECOMPILED fn_801AF0F4
// NOT_DECOMPILED fn_801AF23C

#define ONLY_BUTTON(buttons, mask) (((buttons) & (mask)) && !((buttons) & ~(mask)))

BOOL fn_801AF34C(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    BOOL reversed = (mario->statusFlags & 0x10) != 0;
    u32 buttons = mario->buttonsPressed;
    if (!camCheck3d(mario->camId))
    {
        buttons = mario->buttonsDelayed;
        if (!reversed)
        {
            if (ONLY_BUTTON(buttons, 2))
                return true;
        }
        else if (ONLY_BUTTON(buttons, 1))
            return true;
    }
    else if (npc != NULL)
    {
        f32 camera = camGetPtr(mario->camId)->targetAngle;
        f32 angle = angleABf(mario->position.x, mario->position.z,
                             npc->position.x, npc->position.z);
        angle = reviseAngle(angle - camera);
        if (!reversed)
        {
            if (angle < 45.0f || angle > 315.0f)
            {
                if (ONLY_BUTTON(buttons, 2))
                    return true;
            }
            else if (angle < 135.0f)
            {
                if (ONLY_BUTTON(buttons, 4))
                    return true;
            }
            else if (angle < 225.0f)
            {
                if (ONLY_BUTTON(buttons, 1))
                    return true;
            }
            else if (angle <= 315.0f && ONLY_BUTTON(buttons, 8))
                return true;
        }
        else
        {
            if (angle < 45.0f || angle > 315.0f)
            {
                if (ONLY_BUTTON(buttons, 1))
                    return true;
            }
            else if (angle < 135.0f)
            {
                if (ONLY_BUTTON(buttons, 8))
                    return true;
            }
            else if (angle < 225.0f)
            {
                if (ONLY_BUTTON(buttons, 2))
                    return true;
            }
            else if (angle <= 315.0f && ONLY_BUTTON(buttons, 4))
                return true;
        }
    }
    return false;
}

#undef ONLY_BUTTON

// NOT_DECOMPILED fn_801AF568

void fn_801AFDF8(s32 mode, NPCEntry * a, NPCEntry * b, NPCPart ** hitA, NPCPart ** hitB)
{
    BOOL checkDepth = true;
    Vec3 minA, maxA, minB, maxB;

    if (hitA != NULL)
        *hitA = NULL;
    if (hitB != NULL)
        *hitB = NULL;
    if (!wp->perspective)
        checkDepth = false;

    npcGetFrameBoundingBox(a, &minA, &maxA);
    npcGetFrameBoundingBox(b, &minB, &maxB);
    if (minA.x > maxB.x)
        return;
    if (minB.x > maxA.x)
        return;
    if (minA.y > maxB.y)
        return;
    if (minB.y > maxA.y)
        return;
    if (checkDepth)
    {
        if (minA.z > maxB.z)
            return;
        if (minB.z > maxA.z)
            return;
    }

    NPCPart * partA;
    NPCPart * partB;
    s32 bestA = -1;
    s32 bestB = -1;
    for (partA = a->parts; partA != NULL; partA = partA->nextPart)
    {
        if (partA->minimum_damage <= bestA || (partA->flag2c & 1))
            continue;
        if (mode == 0 && (partA->flag2c & 2))
            continue;
        if (mode == 1 && (partA->flag2c & 4))
            continue;
        for (partB = b->parts; partB != NULL; partB = partB->nextPart)
        {
            if (partB->minimum_damage <= bestB)
                continue;
            if (fn_801AFFBC(mode, partA, partB))
            {
                if (hitA != NULL)
                    *hitA = partA;
                if (hitB != NULL)
                    *hitB = partB;
                if (bestA < partA->minimum_damage)
                    bestA = partA->minimum_damage;
                if (bestB < partB->minimum_damage)
                    bestB = partB->minimum_damage;
            }
        }
    }
}

// NOT_DECOMPILED fn_801AFFBC
// NOT_DECOMPILED fn_801B0ACC

static inline void checkAttackTarget(NPCEntry * npc, MarioWork * mario, MarioWork ** target,
                                     f32 * maxDistance)
{
    if (mario->ridePart != NULL && mario->ridePart->owner == npc && !(npc->flag8 & 0x400))
        return;
    if (!(npc->flag8 & 0x100))
    {
        if (!npc->flippedTo3d)
        {
            if (marioCheck3d())
                return;
        }
        else if (!marioCheck3d())
            return;
    }
    f32 dx = (f32) fabs(mario->position.x - npc->position.x);
    f32 dy = (f32) fabs(mario->position.y - npc->position.y);
    f32 dz = (f32) fabs(mario->position.z - npc->position.z);
    f32 distance;
    if (0.0f != npc->gravRotation)
    {
        Mtx34 rotation;
        Vec3 range;
        PSMTXRotRad(DEG_TO_RAD(npc->gravRotation), rotation, 'z');
        PSMTXMultVecSR(rotation, &npc->unknown_0x550, &range);
        range.x = fabsf(range.x);
        range.y = fabsf(range.y);
        range.z = fabsf(range.z);
        if (dx > range.x || dy > range.y)
            return;
        if (!marioCheck3d())
            distance = sqrtf(dx * dx + dy * dy);
        else
        {
            if (dz > range.z)
                return;
            distance = sqrtf(dx * dx + dy * dy + dz * dz);
        }
    }
    else
    {
        if (dx > npc->unknown_0x550.x || dy > npc->unknown_0x550.y)
            return;
        if (!marioCheck3d())
            distance = sqrtf(dx * dx + dy * dy);
        else
        {
            if (dz > npc->unknown_0x550.z)
                return;
            distance = sqrtf(dx * dx + dy * dy + dz * dz);
        }
    }
    if (distance >= *maxDistance)
        return;
    *target = mario;
    *maxDistance = distance;
}

BOOL fn_801B11C4(NPCEntry * npc)
{
    if (npc->templateAtkScript == NULL)
        return false;
    MarioWork * mario = marioGetPtr();
    if (mario == NULL)
        return false;
    if (!(mario->flags & 1))
        return false;
    if (!(npc->flagC & 0x2000) && fn_8012AA1C())
        return false;
    if (!(npc->flag8 & 0x200) && mario->invincibilityTimer)
        return false;
    if (npc->flag46C & 0x40000)
        return false;
    if (mario->flags & 0x2000000)
        return false;
    if (fn_80175E3C())
        return false;
    if (npc->gravRotation != fn_801B1548())
        return false;
    if (npc->moveMode != NPC_MOVE_WALK)
        return false;
    if (npc->unknown_0x38c == 0 || npc->unknown_0x38c == 2)
    {
        MarioWork * target = NULL;
        f32 maxDistance = 1000.0f;
        checkAttackTarget(npc, mario, &target, &maxDistance);
        if (target != NULL)
            return true;
    }
    return false;
}

f32 fn_801B1548()
{
    switch (marioGetGravity())
    {
        case MARIO_GRAVITY_LEFT:
            return 270.0f;
        case MARIO_GRAVITY_RIGHT:
            return 90.0f;
        case MARIO_GRAVITY_UP:
            return 180.0f;
        default:
            return 0.0f;
    }
}

BOOL fn_801B15A8(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    f32 angle = !npc->flippedTo3d ?
        angleABf(npc->position.x, npc->position.y, mario->position.x, mario->position.y) :
        angleABf(npc->position.z, npc->position.y, mario->position.z, mario->position.y);
    f32 difference = fabsf(compAngle(90.0f + npc->gravRotation, angle));
    BOOL behind = false;
    if (npc->axisMovementUnit == 1)
    {
        if (90.0f < difference)
            behind = true;
    }
    else if (90.0f >= difference)
        behind = true;
    return behind;
}

BOOL fn_801B165C(NPCEntry * npc)
{
    if (fn_801B15A8(npc))
        return false;
    return fn_801B11C4(npc);
}

BOOL fn_801B1728(NPCEntry * npc)
{
    if (npc->templateMiscScript == NULL)
        return false;
    MarioWork * mario = marioGetPtr();
    if (!(npc->flagC & 0x2000) && fn_8012AA1C())
        return true;
    if (mario->flags & 0x2000000)
        return true;
    if (fn_80175E3C())
        return true;
    if (npc->flag46C & 0x40000)
        return true;
    if (npc->gravRotation != fn_801B1548())
        return true;
    if (!(npc->flag8 & 0x100))
    {
        if (!npc->flippedTo3d)
        {
            if (marioCheck3d())
                return true;
        }
        else if (!marioCheck3d())
            return true;
    }
    if (npc->flag8 & 0x1000)
        return false;
    if (mario->ridePart != NULL && !(npc->flag8 & 0x400) && mario->ridePart->owner == npc)
        return true;
    f32 dx = (f32) fabs(mario->position.x - npc->position.x);
    f32 dy = (f32) fabs(mario->position.y - npc->position.y);
    f32 dz = (f32) fabs(mario->position.z - npc->position.z);
    // The original checks for exceeding each boundary, including the 3D-only Z test.
    if (((npc->flag8 & 0x200) || !mario->invincibilityTimer) &&
        !(dx > npc->unknown_0x55c.x) && !(dy > npc->unknown_0x55c.y) &&
        (!marioCheck3d() || !(dz > npc->unknown_0x55c.z)))
        return false;
    return true;
}

BOOL fn_801B1944(NPCEntry * npc)
{
    if (fn_801B15A8(npc))
        return true;
    return fn_801B1728(npc);
}

// NOT_DECOMPILED fn_801B1A10

void fn_801B2358(NPCHit * hit)
{
    NPCEntry * target = hit->target;
    NPCEntry * attacker = hit->attacker;
    s32 oldType = target->attackedDamageType;
    NPCEntry * oldAttacker = target->attacker;
    s32 old340 = target->unknown_0x340;
    s32 oldPartId = target->hitPartId;
    s32 oldPower = target->hitPower;
    u32 oldFlags = target->hitFlags;

    target->attackedDamageType = hit->damageType;
    target->attacker = hit->attacker;
    target->unknown_0x340 = hit->unknown_0x10;
    target->hitPartId = hit->partId;
    target->hitPower = hit->power;
    target->hitFlags = 0;
    target->unknown_0x300 = 4;
    if (hit->damageType == 4 && attacker != NULL)
    {
        for (s32 i = 0; i < 4; i++)
        {
            if (attacker->hitNpcIds[i] == 0 || attacker->hitNpcIds[i] == target->id)
            {
                attacker->hitNpcIds[i] = target->id;
                break;
            }
        }
    }

    NPCPart * part = npcGetPartById(target, target->hitPartId);
    s32 result = npcTakeDamage(attacker, part, target->attackedDamageType, target->hitPower,
                               target->hitFlags | hit->flags, 0);
    if (result == 3 || result == 1)
    {
        target->attackedDamageType = oldType;
        target->attacker = oldAttacker;
        target->unknown_0x340 = old340;
        target->hitPartId = oldPartId;
        target->hitPower = oldPower;
        target->hitFlags = oldFlags;
        return;
    }

    target->unknown_0x3bc = hit->unknown_0x24;
    target->unknown_0x3c0 = hit->unknown_0x14;
    target->moveSpeed = hit->unknown_0x20;
    target->hitTime = gp->time;
    target->unknown_0x418 = 0;
    target->moveAngle = target->unknown_0x3c0;
    if (target->attackedDamageType == 19)
        target->attacker19 = target->attacker;
    if (target->attackedDamageType == 18)
        target->attacker18 = target->attacker;
    if (target->attackedDamageType == 18 || target->attackedDamageType == 19)
    {
        target->unknown_0x3bc = 0.0f;
        target->moveSpeed = 0.0f;
    }
    marioGetPtr();
}

// NOT_DECOMPILED npcDispSub

void fn_801B2818(NPCEntry * npc, Vec3 * min, Vec3 * max)
{
    (void) npc;
    min->x -= 5.0f;
    max->x += 5.0f;
    min->y -= 5.0f;
    max->y += 5.0f;
    min->z -= 5.0f;
    max->z += 5.0f;
}

// NOT_DECOMPILED mtx_setup
// NOT_DECOMPILED fn_801B34CC

void npcDisp(s32 cameraId, NPCEntry * npc)
{
    npcDispSub(cameraId, npc, NULL, &npc->m_Anim, npc->axisMovementUnit,
               &npc->position, &npc->position, 0);
}

void npcPartDisp(s32 cameraId, NPCPart * part)
{
    npcDispSub(cameraId, part->owner, part, &part->m_Anim, part->axisMovementUnit,
               &part->position, &part->owner->position, 0);
}

void npcDisp_xlu(s32 cameraId, NPCEntry * npc)
{
    npcDispSub(cameraId, npc, NULL, &npc->m_Anim, npc->axisMovementUnit,
               &npc->position, &npc->position, 1);
}

void npcPartDisp_xlu(s32 cameraId, NPCPart * part)
{
    npcDispSub(cameraId, part->owner, part, &part->m_Anim, part->axisMovementUnit,
               &part->position, &part->owner->position, 1);
}

void fn_801CB580(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB6B0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CBF74(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB27C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CBAB0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB3E0(NPCEntry * npc);
void fn_801CB7EC(NPCEntry * npc);
void fn_801CBC34(NPCEntry * npc);
void fn_801CBC7C(NPCEntry * npc);
void fn_801CC0A4(NPCEntry * npc);
void fn_801CBC5C(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB408(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_801CB9C4(NPCEntry * npc);
void fn_801CBE88(NPCEntry * npc);
void fn_801CB16C(NPCEntry * npc);
void fn_801B40D0(s32 cameraId, void * param)
{
    NPCAfterimage * image = (NPCAfterimage *) param;
    camGetPtr(cameraId);
    GXColor color;
    if (image->colorCallback == NULL)
    {
        color.r = image->color.r;
        color.g = image->color.g;
        color.b = image->color.b;
        color.a = image->color.a;
        color.a = (u8) (128.0f - 128.0f * image->elapsed / image->duration);
    }
    else
    {
        image->colorCallback(image, &color);
    }
    animPoseSetMaterialEvtColor(image->poseId, color);
    animPoseSetMaterialFlagOn(image->poseId, 0x2000);
    animPoseDrawMtx(image->poseId, image->transform, 1, 0.0f, 2.0f);
    animPoseDrawMtx(image->poseId, image->transform, 2, 0.0f, 2.0f);
    animPoseDrawMtx(image->poseId, image->transform, 3, 0.0f, 2.0f);
}

// NOT_DECOMPILED fn_801B41CC

void fn_801B41CC(s32 cameraId, NPCEntry * npc, NPCAnim * anim);

static inline void beginBoundingBox()
{
    sysWaitDrawSync();
    GXClearBoundingBox();
}

static inline void endBoundingBox(NPCEntry * npc)
{
    u16 bottom, right, top, left;
    sysWaitDrawSync();
    GXReadBoundingBox(&left, &top, &right, &bottom);
    offscreenAddBoundingBox(npc->offscreenId, left, top, right, bottom);
}

void npcDisp_general(s32 cameraId, void * param)
{
    NPCEntry * npc = (NPCEntry *) param;
    NPCAnim * anim = &npc->m_Anim;
    if (cameraId == CAM_ID_1)
    {
        if (npc->offscreenId == -1)
            return;
        beginBoundingBox();
    }
    fn_801B41CC(cameraId, npc, anim);
    if (cameraId == CAM_ID_1)
        endBoundingBox(npc);
}

void npcPartDisp_general(s32 cameraId, NPCPart * part)
{
    NPCEntry * npc = part->owner;
    NPCAnim * anim = &part->m_Anim;
    if (cameraId == CAM_ID_1)
    {
        if (npc->offscreenId == -1)
            return;
        beginBoundingBox();
    }
    fn_801B41CC(cameraId, npc, anim);
    if (cameraId == CAM_ID_1)
        endBoundingBox(npc);
}

// NOT_DECOMPILED npcHitboxDisp

void npcDisp_offscreen(s32 cameraId, NPCEntry * npc)
{
    if (npc->offscreenId == -1)
        return;
    beginBoundingBox();
    npcDisp(cameraId, npc);
    endBoundingBox(npc);
}

void npcDisp_offscreen_xlu(s32 cameraId, NPCEntry * npc)
{
    if (npc->offscreenId == -1)
        return;
    beginBoundingBox();
    npcDisp_xlu(cameraId, npc);
    endBoundingBox(npc);
}

// NOT_DECOMPILED npcEntry

NPCEntry * npcIdToPtr(s32 id)
{
    NPCEntry * npc = wp->entries;
    for (s32 i = 0; i < wp->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && npc->id == id)
            return npc;
    }
    return NULL;
}

// NOT_DECOMPILED npcNameToPtr

NPCEntry * npcNameToPtr_NoAssert(const char * instanceName)
{
    s32 count;
    NPCEntry * npc = wp->entries;
    count = wp->num;
    for (s32 i = 0; i < count; i++, npc++)
    {
        if ((npc->flag8 & 1) && strcmp(npc->name, instanceName) == 0)
            return npc;
    }
    return NULL;
}

// NOT_DECOMPILED npcDelete
// NOT_DECOMPILED fn_801B6384
// NOT_DECOMPILED fn_801B69D8
// NOT_DECOMPILED fn_801B701C
// NOT_DECOMPILED fn_801B7454
// NOT_DECOMPILED fn_801B90A4

s32 fn_801B34CC(NPCEntry * npc, NPCPart * part, NPCAnim * anim, s32 direction,
                Vec3 * pos, Vec3 * origin, s32 param);

static inline void updatePartTransformPos(NPCPart * part, Vec3 * pos)
{
    NPCEntry * owner = part->owner;
    NPCAnim * anim = &part->m_Anim;
    s32 direction;
    if (part->flag2c & 0x200000)
        direction = owner->axisMovementUnit;
    else
        direction = part->axisMovementUnit;
    if (part->flag2c & 0x1000000)
        fn_801B34CC(owner, part, anim, direction, &part->position, &owner->position, 0);
    else
        fn_801B34CC(owner, part, anim, direction, &owner->position, &owner->position, 0);
    *pos = anim->transformPos;
}

static inline void getContactPos(NPCPart * part, Vec3 * pos)
{
    Vec3 contact = part->position;
    updatePartTransformPos(part, &contact);
    pos->x = contact.x;
    pos->y = contact.y;
    pos->z = contact.z;
}

void fn_801B3F84(NPCPart * part, Vec3 * pos)
{
    getContactPos(part, pos);
}

// Only the position is identified on the alternate contact path.
typedef struct
{
/* 0x00 */ u8 unknown_0x00[0x14];
/* 0x14 */ Vec3 position;
} NPCContactSource;

BOOL fn_801C1FD0(u32 index, NPCContactSource * source, NPCPart * part);
s32 fn_801BA67C(MarioWork * mp, NPCContactSource * source, NPCEntry * npc, Unk arg3,
                Unk * arg4, u32 * flags, s32 * arg6);

s32 fn_801BA67C(MarioWork * mp, NPCContactSource * source, NPCEntry * npc, Unk arg3,
                Unk * arg4, u32 * flags, s32 * arg6)
{
    (void) arg3;
    (void) arg4;
    *flags = 0;
    *arg6 = 0;
    switch (npc->moveMode)
    {
        case NPC_MOVE_STAY_NO_DAMAGE:
            if ((s32) npc->hp <= 0)
                return 0;
            break;
        case NPC_MOVE_WALK:
        case NPC_MOVE_SPIN:
            break;
        default:
            return 0;
    }

    s32 id = 0;
    s32 best = -1;
    NPCPart * part;
    BOOL below;
    for (part = npc->parts; part; part = part->nextPart)
    {
        if (part->flag2c & 1)
            continue;
        if (!source)
        {
            if (!(part->unknown_0x34 & (0x10000000u << mp->unknown_0x18)))
                continue;
        }
        else if (!fn_801C1FD0(mp->unknown_0x18, source, part))
            continue;

        BOOL lower = true;
        if (!source)
        {
            Vec3 pos;
            getContactPos(part, &pos);
            if (mp->position.y + fn_80130E40() >= pos.y)
                lower = false;
        }
        else
        {
            Vec3 pos;
            getContactPos(part, &pos);
            if (20.0f + source->position.y >= pos.y)
                lower = false;
        }
        if (mp->invincibilityTimer > 0.0f && (part->hitFlags & 0x100) &&
            !(mp->flags & 0x40000000))
            continue;
        if (part->minimum_damage > best)
        {
            id = part->id;
            best = part->minimum_damage;
            below = lower;
        }
    }
    if (!id)
        return 0;
    part = npcGetPartById(npc, id);
    if (!(part->hitFlags & 0x1000))
        return 0;
    marioCalcDamageToEnemy(3, npc->tribeId2);
    *flags |= 0x2000000;
    return below ? id : 0;
}

// NOT_DECOMPILED fn_801BA9BC

void fn_801BB550(Unk param, NPCEntry * npc, NPCPart * part)
{
    (void) param;
    MarioWork * mario = marioGetPtr();
    for (s32 i = 0; i < 4; i++)
        npc->hitNpcIds[i] = 0;
    npc->previousMoveMode = npc->moveMode;
    npc->moveMode = NPC_MOVE_GRABBED;
    npc->grabPosition = npc->position;
    npc->grabbedPartId = part->id;
    npc->flags_398 |= 8;
    npc->flag10 &= ~0x300000;
    npc->flag46C &= ~0x300;
    if (!marioCheck3d() || (npc->flag8 & 0x80000))
    {
        npc->unknown_0x4ac = 0;
        if (mario->position.x > npc->position.x)
            npc->spinRate = (f32) npc->axisMovementUnit;
        else
            npc->spinRate = -1.0f * npc->axisMovementUnit;
    }
    else
    {
        npc->unknown_0x4ac = 1;
        if (mario->position.z > npc->position.z)
            npc->spinRate = (f32) npc->axisMovementUnit;
        else
            npc->spinRate = -1.0f * npc->axisMovementUnit;
    }
    npc->flag46C &= ~0x10000;
    switch (marioGetGravity())
    {
        case MARIO_GRAVITY_LEFT:
            npc->gravRotation = 270.0f;
            break;
        case MARIO_GRAVITY_RIGHT:
            npc->gravRotation = 90.0f;
            break;
        case MARIO_GRAVITY_UP:
            npc->gravRotation = 180.0f;
            break;
        default:
            npc->gravRotation = 0.0f;
            break;
    }
}

static inline f32 nearestAxisAngle(Vec3 * pos)
{
    f32 angle = fn_80053BB0(pos);
    if (fabsf(compAngle(angle, 90.0f)) < 45.0f)
        return 90.0f;
    if (fabsf(compAngle(angle, 270.0f)) < 45.0f)
        return 270.0f;
    if (fabsf(compAngle(angle, 180.0f)) < 45.0f)
        return 180.0f;
    return 0.0f;
}

void fn_801BB74C(NPCEntry * npc, f32 angle, f32 speed, f32 param)
{
    MarioWork * mario = marioGetPtr();
    npc->flag46C &= ~0x40;
    npc->flag46C |= 0x200;
    npc->moveMode = NPC_MOVE_THROWN;
    npc->flags_398 |= 0x10;
    npc->moveAngle = angle;
    npc->hitTime = gp->time;
    npc->unknown_0x418 = 0;
    npc->moveSpeed = speed;
    param *= 1.5f;
    npc->unknown_0x3bc = param;
    npc->unknown_0x33c = 0;
    if (compAngle(camGetPtr(mario->camId)->targetAngle, angle) >= 0.0f)
        npc->spinRate = 1.0f;
    else
        npc->spinRate = -1.0f;
    npc->unknown_0x3c8 = nearestAxisAngle(&npc->position);
    npc->spinRate *= npc->axisMovementUnit;
    if (!marioCheck3d() || (npc->flag8 & 0x80000))
        npc->unknown_0x4ac = 0;
    else
        npc->unknown_0x4ac = 1;
    npc->unknown_0x598 = 0xffffff;
}

void npcDropFromCatch(Unk arg)
{
    // US0 callers pass zero or the player field at 0x18. The callee ignores it.
    (void) arg;
    MarioWork * mario = marioGetPtr();
    NPCEntry * npc = mario->caught.npc;
    if (npc == NULL)
        return;
    npc->flag46C &= ~0x44;
    npc->unknown_0x3bc = 0.0f;
    npc->moveSpeed = 0.0f;
    npc->unknown_0x418 = 0;
    npc->unknown_0x420 = 0.0f;
    mario->caught.npc = NULL;
    npc->flags_398 &= ~8;

    Vec3 pos, direction, hitPos, offset;
    f32 distance;
    PSVECScale(&mario->gravUnitUp, &offset, 0.5f * fn_80130E40());
    PSVECAdd(&mario->position, &offset, &pos);
    direction = mario->gravUnitUp;
    f32 npcHeight = npc->tribeScaleY * npc->m_Anim.scale.y;
    distance = 0.5f * marioGetHeight() + npcHeight;
    if (fn_80132584(&pos, &direction, &hitPos, NULL, &distance))
        npc->flag10 |= 0x8000;
    if (npc->templateOnHitScript != NULL)
    {
        bool in3d;
        if (npc->flag8 & 0x80000)
        {
            if (marioCheck3d())
                in3d = true;
            else
                in3d = false;
        }
        else
            in3d = npc->flippedTo3d != 0;
        NPCPart * part = npcGetMainPart(npc, in3d);
        npcTakeDamage(NULL, part, 37, 0, 0, 0);
    }
    npc->unknown_0x3c8 = nearestAxisAngle(&npc->position);
    if (npc->flag8 & 0x400000)
    {
        npc->moveMode = NPC_MOVE_WALK;
        fn_801C9044(npc, &npc->m_Anim);
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
            fn_801C9044(npc, &part->m_Anim);
        npc->flag46C &= ~0x200;
        npc->flag46C |= 0x100;
        npc->flags_398 |= 1;
    }
}

void fn_801BBB80(NPCEntry * npc, s32 damageType)
{
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    if (!npc->flippedTo3d && cam->projectionType == GX_ORTHOGRAPHIC)
    {
        npc->moveMode = NPC_MOVE_DEATH_3D;
        npc->attackedDamageType = damageType;
        npc->flags_398 = 0x80000000;
    }
    else
    {
        npc->moveMode = NPC_MOVE_DEATH;
        npc->flags_398 |= 0x80000000;
    }
    npc->flagC |= 0x1000000;
}

BOOL fn_801BBC0C(HitCheckQuery * query, HitObj * hit)
{
    NPCEntry * npc = (NPCEntry *) query->userWork;
    u32 attr = hit->attr;
    if (npc == NULL)
        return false;
    BOOL in3d;
    if (npc->flag8 & 0x100000)
    {
        if (!camCheck3d(marioGetPtr()->camId))
            in3d = false;
        else
            in3d = true;
    }
    else if (!npc->flippedTo3d)
    {
        in3d = false;
        if (npc->flag8 & 0x2000000)
            in3d = true;
    }
    else
        in3d = true;
    if (!in3d)
    {
        if (attr & 0x20000000)
            return false;
    }
    else if (attr & 0x40000000)
        return false;
    if ((npc->flag8 & 0x1000000) && (attr & 0x80))
        return false;
    if (attr & 0x200)
        return false;
    if ((npc->flag46C & 0x10000) && (attr & 0x4000000))
        return false;
    if (attr & 0x10000000)
        return false;
    if (attr & 0x80000)
        return false;
    if (!(attr & 0x80000000))
        return true;
    if (npc->flag8 & 0x4000000)
        return false;
    if (fabsf(npc->position.x - hit->processedPosition.x) > 100.0f)
        return false;
    if (fabsf(npc->position.y - hit->processedPosition.y) > 200.0f)
        return false;
    return true;
}

// NOT_DECOMPILED fn_801BBDAC

void fn_801BC42C(NPCEntry * npc, NPCPart * part)
{
    (void) npc;
    part->ownerPosLastAnimChange.x = part->position.x;
    part->ownerPosLastAnimChange.z = part->position.z;
    f32 dx = part->moveDelta.x;
    f32 dz = part->moveDelta.z;
    if (part->flag2c & 0x4000000)
    {
        part->position.x += dx;
        part->position.z += dz;
    }
    else
    {
        f32 x = part->position.x;
        f32 z = part->position.z;
        part->moveHit = fn_801BBDAC(part, &x, &z, &part->reflectAngle, dx, dz);
        if (part->moveHit != NULL)
            fn_801BBDAC(part, &part->position.x, &part->position.z, &part->reflectAngle,
                        x - part->position.x, z - part->position.z);
        else
        {
            part->position.x = x;
            part->position.z = z;
        }
    }
    part->moveDelta.x = 0.0f;
    part->moveDelta.z = 0.0f;
}

void fn_801BC504(NPCEntry * npc);
void fn_801CC1FC(NPCEntry * npc);
void fn_801CD3A8(NPCEntry * npc);
void fn_801CFDE0(NPCEntry * npc, Vec3 * end, Vec3 * start);

static inline Vec3 adjustedHitDelta(Vec3 * end, Vec3 * start)
{
    Vec3 delta = {end->x - start->x, end->y - start->y, end->z - start->z};
    return delta;
}

void fn_801BC504(NPCEntry * npc)
{
    Vec3 delta;
    Vec3 pos;
    Vec3 zero = {0};
    delta = npc->hitDelta;
    npc->hitDelta = zero;
    if (npc->flag8 & 0x40000000)
        return;
    if (npc->flagC & 0x20)
        return;
    if (npc->flag46C & 0x20000)
        return;
    if (npc->flag46C & 4)
        return;

    projectHorizontalDelta(npc, &delta);

    if (npc->flag8 & 4)
    {
        npc->position.x += delta.x;
        npc->position.y += delta.y;
        npc->position.z += delta.z;
    }
    else
    {
        pos = npc->position;
        if (fn_801CDA0C(npc, &pos, delta, &npc->moveAngle, npc->gravRotation))
        {
            fn_801CDA0C(npc, &npc->position, adjustedHitDelta(&pos, &npc->position),
                        &npc->moveAngle, npc->gravRotation);
        }
        else
            npc->position = pos;
    }
}

NPCEntry * fn_801BC75C(s32 id, HitObj * hit);

// Checks only the first active spinning NPC that touches the given collision object.
NPCEntry * fn_801BC75C(s32 id, HitObj * hit)
{
    NPCEntry * npc = wp->entries;
    for (s32 i = 0; i < wp->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && npc->moveMode == NPC_MOVE_SPIN && npc->unknown_0x408 == hit)
        {
            if (npc->unknown_0x30c == 0)
            {
                MarioWork * mp = (MarioWork *) npc->unknown_0x310;
                if (id == (s32) mp->unknown_0x18)
                    return npc;
            }
            else if (npc->unknown_0x30c == 1 && id == 0)
                return npc;
            return NULL;
        }
    }
    return NULL;
}
// NOT_DECOMPILED fn_801BC7EC
// NOT_DECOMPILED fn_801BCDA0

bool fn_801BD0CC(MarioWork * mp, NPCEntry * npc)
{
    (void) mp;
    if (npc->flag8 & 0x80000)
        return marioCheck3d() != 0;
    return npc->flippedTo3d != 0;
}

// NOT_DECOMPILED npcEntryFromTemplate

bool npcAreOnSpawnEvtsDone()
{
    NPCEntry * npc = wp->entries;
    for (s32 i = 0; i < wp->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && npc->onSpawnEvtId != 0)
        {
            if (evtCheckID(npc->onSpawnEvtId))
                return false;
            npc->onSpawnEvtId = 0;
        }
    }
    return true;
}

void fn_801BD64C()
{
    NPCEntry * npc = wp->entries;
    for (s32 i = 0; i < wp->num; i++, npc++)
    {
        if (!(npc->flag8 & 1) || evtCheckID(npc->unkEvtId))
            continue;
        EvtEntry * event = NULL;
        if (npc->templateInitScript != NULL)
        {
            event = evtEntry(npc->templateInitScript, 0, 0);
            npc->flag10 |= 0x2000000;
        }
        else if (npc->templateMoveScript != NULL)
        {
            event = evtEntry(npc->templateMoveScript, 0, 0);
            npc->flag10 &= ~0x2000000;
        }
        if (event != NULL)
        {
            event->ownerNPC = npc;
            npc->unkEvtId = event->id;
            npc->moveMode = NPC_MOVE_WALK;
            npc->unknown_0x38c = 0;
        }
    }
}

static inline BOOL npcIn3d(NPCEntry * npc)
{
    if (npc->flag8 & 0x80000)
    {
        if (marioCheck3d())
            return true;
        return false;
    }
    return npc->flippedTo3d != 0;
}

void fn_801BD748(NPCEntry * npc, MarioWork * mp)
{
    if (npc->flag8 & 0x40000000)
        return;
    if (npc->flagC & 0x20)
        return;
    if (npc->flag46C & 0x20000)
        return;
    if (npc->flag8 & 0x20000)
        return;
    if (mp->flags & MARIO_FLAG_BG_MODE)
        return;
    if (npc->moveMode == NPC_MOVE_GRABBED)
        return;
    if (npc->moveMode == NPC_MOVE_THROWN)
        return;
    if (npc->moveMode == NPC_MOVE_STAY_NO_DAMAGE && npc->lastAttackedDamageType == 6 &&
        (s32) npc->hp > 0)
        return;
    // US0 checks the full thrown/death range again after the damage test.
    if (npc->moveMode == NPC_MOVE_THROWN || npc->moveMode == NPC_MOVE_DEATH ||
        npc->moveMode == NPC_MOVE_DEATH_3D)
        return;

    if (!(npc->flag8 & 0x400000))
    {
        if (fn_801298F8())
            return;
        if (!(mp->invincibilityTimer > 0.0f) || (mp->flags & 0x40000000))
        {
            if (npc->flag10 & 0x4000000)
            {
                if (npc->flag10 & 3)
                    return;
            }
            else
            {
                if (npc->moveMode == NPC_MOVE_STAY_NO_DAMAGE && (s32) npc->hp <= 0)
                    return;
                if (npc->moveMode == NPC_MOVE_STAY_NO_DAMAGE && npc->unknown_0x1c == 37)
                    return;
                if (npc->flag10 & 3)
                    return;
                if (npc->unknown_0x578 > 0.0f)
                    return;
            }
        }
    }

    if (!(npc->flag8 & 0x80000))
    {
        if (npcIn3d(npc) == 0 && marioCheck3d())
            return;
        if (npcIn3d(npc) == 1 && !marioCheck3d())
            return;
    }
    if (npc->flag8 & 0x400000)
        fn_801BD944(npc, mp);
    else
        fn_801BDE54(npc, mp);
}

// NOT_DECOMPILED fn_801BD944
// NOT_DECOMPILED fn_801BDE54

void fn_801BE4D4(MarioWork * mp)
{
    NPCEntry * npc = wp->entries;
    for (s32 i = 0; i < wp->num; i++, npc++)
    {
        if (npc->flag8 & 1)
            fn_801BD748(npc, mp);
    }
}

void fn_801BE54C()
{
    NPCEntry * npc = wp->entries;
    for (s32 i = 0; i < wp->num; i++, npc++)
    {
        if (npc->flag8 & 1)
            npc->unknown_0x58c = 0;
    }
}

void fn_801BE58C()
{
    NPCEntry * npc = wp->entries;
    for (s32 i = 0; i < wp->num; i++, npc++)
    {
        if (!(npc->flag8 & 1))
            continue;
        if (npc->unknown_0x58c)
        {
            if (npc->unknown_0x588 > 0.5f)
            {
                npc->unknown_0x588 -= 0.5f * npc->deltaSeconds;
                if (npc->unknown_0x588 < 0.5f)
                    npc->unknown_0x588 = 0.5f;
            }
        }
        else if (npc->unknown_0x588 < 1.0f)
        {
            npc->unknown_0x588 += npc->deltaSeconds;
            if (npc->unknown_0x588 > 1.0f)
                npc->unknown_0x588 = 1.0f;
        }
    }
}

void fn_801BE624(HitObj * hit3d, HitObj * hit2d)
{
    const char * name3d = hitGetName(hit3d);
    const char * name2d = hitGetName(hit2d);
    NPCEntry * npc = wp->entries;
    const char * name;
    for (s32 i = 0; i < wp->num; i++, npc++)
    {
        if (!(npc->flag8 & 1) || npc->unknown_0x40c == NULL)
            continue;
        name = hitGetName(npc->unknown_0x40c);
        if (name == NULL)
            continue;
        BOOL match = false;
        if (marioCheck3d() && name3d != NULL && strcmp(name, name3d) == 0)
            match = true;
        if (!marioCheck3d() && name2d != NULL && strcmp(name, name2d) == 0)
            match = true;
        if (match)
            npc->flag10 |= 0x100;
    }
}

// NOT_DECOMPILED npcEntryFromSetupEnemy

s32 npcGetNextTemplateNpcId()
{
    return wp->nextTemplateNpcId;
}

const char * fn_801BEB94(NPCTribeAnimDef * defs, s32 id);

// Unlike npcSearchAnimDefs, this lookup returns the terminator's name on a miss.
const char * fn_801BEB94(NPCTribeAnimDef * defs, s32 id)
{
    if (defs == NULL)
        return NULL;
    for (; defs->id != -1; defs++)
    {
        if (defs->id == id)
            break;
    }
    return defs->animName;
}

const char * npcSearchAnimDefs(NPCTribeAnimDef * defs, s32 id)
{
    if (defs == NULL)
        return NULL;
    for (; defs->id != -1; defs++)
    {
        if (defs->id == id)
            return defs->animName;
    }
    return NULL;
}

void npcSetStayPose(const char * name)
{
    NPCEntry * npc = npcNameToPtr_NoAssert(name);
    if (npc == NULL)
        return;
    NPCPart * part = npc->parts;
    if (!(npc->m_Anim.flags & 0x20000000))
        npcSetAnim(npc, 0, false);
    for (; part != NULL; part = part->nextPart)
        func_801c018c(part, 0, false);
}

void npcSetTalkPose(const char * name)
{
    NPCEntry * npc = npcNameToPtr_NoAssert(name);
    if (npc == NULL)
        return;
    NPCPart * part = npc->parts;
    if (!(npc->m_Anim.flags & 0x20000000))
        npcSetAnim(npc, 3, false);
    for (; part != NULL; part = part->nextPart)
        func_801c018c(part, 3, false);
}

s32 npcSetAnimSub(NPCEntry * npc, NPCAnim * anim, s32 id, s32 forceReset, u32 group)
{
    u32 mask;
    s32 result = 0;
    if (anim != NULL)
    {
        if (anim->m_nPoseId != -1)
            result = _npcSetAnim(npc, anim, id, forceReset);
        mask = anim->animGroupMask;
    }
    else
        mask = group;
    if (mask == 0)
        return result;

    NPCAnim * other = &npc->m_Anim;
    if (other->m_nPoseId != -1 && other != anim && (other->animGroupMask & mask))
        _npcSetAnim(npc, other, id, forceReset);
    for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
    {
        other = &part->m_Anim;
        if (other->m_nPoseId != -1 && other != anim && (other->animGroupMask & mask))
            _npcSetAnim(npc, other, id, forceReset);
    }
    return result;
}

// NOT_DECOMPILED _npcSetAnim

s32 npcSetAnim(NPCEntry * npc, s32 id, s32 forceReset)
{
    return npcSetAnimSub(npc, &npc->m_Anim, id, forceReset, 0);
}

s32 func_801c018c(NPCPart * part, s32 id, s32 forceReset)
{
    return npcSetAnimSub(part->owner, &part->m_Anim, id, forceReset, 0);
}

s32 func_801c01a8(NPCPart * part, s32 id, s32 forceReset)
{
    return _npcSetAnim(part->owner, &part->m_Anim, id, forceReset);
}

s32 func_801c01c0(NPCEntry * npc, s32 id, s32 forceReset, u32 mask)
{
    return npcSetAnimSub(npc, NULL, id, forceReset, mask);
}

BOOL fn_801BF15C(NPCEntry * npc, NPCPart * part, u32 flags)
{
    NPCAnim * anim = &npc->m_Anim;
    if (part != NULL)
        anim = &part->m_Anim;
    f32 loops = 1.0f;
    if (flags & 2)
        loops = (f32) (s32) (0.99f + animPoseGetLoopTimes(anim->m_nPoseId));
    if (animPoseGetLoopTimes(anim->m_nPoseId) < loops)
        return false;
    return true;
}

// NOT_DECOMPILED fn_801BF204

void npcGetDefense(NPCDefense * defs, s32 type, s32 * defenseOut, u32 * flagsOut)
{
    *defenseOut = 0;
    *flagsOut = 0;
    if (defs == NULL)
    {
        SPM_ASSERT_(11837, 0, "設定されていない防御力を参照しました\n");
        return;
    }
    s32 end = 0;
    if (type >= 41)
        end = 41;
    while (defs->type != end)
    {
        if (defs->type == type)
            break;
        defs++;
    }
    *defenseOut = defs->defense;
    *flagsOut = defs->flags;
}

EvtScriptCode * npcGetScript(NPCEntry * npc, s32 scriptId)
{
    switch (scriptId)
    {
        case 1:
            return npc->templateMoveScript;
        case 2:
            return npc->templateOnHitScript;
        case 3:
            return npc->templateKouraKickScript;
        case 4:
            return npc->templatePickupScript;
        case 5:
            return npc->templateThrowScript;
        case -1:
            return npc->templateAtkScript;
        case -2:
            return npc->templateMiscScript;
        case 16:
            return npc->script16;
        case 11:
            return npc->script11;
        case 12:
            return npc->script12;
        case 13:
            return npc->script13;
        case 6:
        case 7:
            return npc->templateDeathScript;
    }
    return NULL;
}

EvtScriptCode * fn_801BF3D4(NPCEntry * npc)
{
    return npc->templateOnHitScript;
}

// NOT_DECOMPILED npcReadSetupFile

void npcUpdateSetupFile0To1(Unk * file)
{
    SetupFileV0 * oldFile = (SetupFileV0 *) file;
    SetupFileV1 * newFile = (SetupFileV1 *) file;
    SetupEnemyV0 enemies[100];
    for (s32 i = 0; i < 100; i++)
        enemies[i] = oldFile->enemies[i];
    for (s32 i = 0; i < 100; i++)
        memset(&newFile->enemies[i], 0, sizeof(SetupEnemyV1));
    for (s32 i = 0; i < 100; i++)
    {
        newFile->enemies[i].pos = enemies[i].pos;
        newFile->enemies[i].type = enemies[i].type;
        newFile->enemies[i].instanceId = 0;
        newFile->enemies[i].unknown_0x14 = 220;
        newFile->enemies[i].unknown_0x18 = 0;
    }
    newFile->version = 1;
}

void npcUpdateSetupFile1To2(Unk * file)
{
    SetupFileV1 * oldFile = (SetupFileV1 *) file;
    SetupFileV2 * newFile = (SetupFileV2 *) file;
    SetupEnemyV1 enemies[100];
    for (s32 i = 0; i < 100; i++)
        enemies[i] = oldFile->enemies[i];
    for (s32 i = 0; i < 100; i++)
        memset(&newFile->enemies[i], 0, sizeof(SetupEnemyV2));
    for (s32 i = 0; i < 100; i++)
    {
        newFile->enemies[i].pos = enemies[i].pos;
        newFile->enemies[i].type = enemies[i].type;
        newFile->enemies[i].misc.instanceId = enemies[i].instanceId;
        newFile->enemies[i].misc.unknown_0x04 = enemies[i].unknown_0x14;
        newFile->enemies[i].misc.unknown_0x08 = enemies[i].unknown_0x18;
        for (s32 j = 0; j < 16; j++)
            newFile->enemies[i].misc.unitWork[j] = 0;
        newFile->enemies[i].misc.unknown_0x4c = (Unk) -1;
    }
    newFile->version = 2;
}

void npcUpdateSetupFile2To3(Unk * file)
{
    SetupFileV2 * oldFile = (SetupFileV2 *) file;
    SetupFileV3 * newFile = (SetupFileV3 *) file;
    SetupEnemyV2 enemies[100];
    for (s32 i = 0; i < 100; i++)
        enemies[i] = oldFile->enemies[i];
    for (s32 i = 0; i < 100; i++)
        memset(&newFile->enemies[i], 0, sizeof(SetupEnemyV3));
    for (s32 i = 0; i < 100; i++)
    {
        newFile->enemies[i].pos = enemies[i].pos;
        newFile->enemies[i].type = enemies[i].type;
        newFile->enemies[i].misc.instanceId = enemies[i].misc.instanceId;
        newFile->enemies[i].misc.unknown_0x04 = enemies[i].misc.unknown_0x04;
        newFile->enemies[i].misc.unknown_0x08 = enemies[i].misc.unknown_0x08;
        for (s32 j = 0; j < 16; j++)
            newFile->enemies[i].misc.unitWork[j] = enemies[i].misc.unitWork[j];
        newFile->enemies[i].misc.unknown_0x4c = enemies[i].misc.unknown_0x4c;
        newFile->enemies[i].misc.unknown_0x50 = 0;
    }
    newFile->version = 3;
}

void npcUpdateSetupFile3To4(Unk * file)
{
    SetupFileV3 * oldFile = (SetupFileV3 *) file;
    SetupFileV4 * newFile = (SetupFileV4 *) file;
    SetupEnemyV3 enemies[100];
    for (s32 i = 0; i < 100; i++)
        enemies[i] = oldFile->enemies[i];
    for (s32 i = 0; i < 100; i++)
        memset(&newFile->enemies[i], 0, sizeof(SetupEnemyV4));
    for (s32 i = 0; i < 100; i++)
    {
        newFile->enemies[i].pos = enemies[i].pos;
        newFile->enemies[i].type = enemies[i].type;
        newFile->enemies[i].misc.instanceId = enemies[i].misc.instanceId;
        newFile->enemies[i].misc.unknown_0x04 = enemies[i].misc.unknown_0x04;
        newFile->enemies[i].misc.unknown_0x08 = enemies[i].misc.unknown_0x08;
        for (s32 j = 0; j < 16; j++)
            newFile->enemies[i].misc.unitWork[j] = enemies[i].misc.unitWork[j];
        newFile->enemies[i].misc.unknown_0x4c = enemies[i].misc.unknown_0x4c;
        newFile->enemies[i].misc.unknown_0x50 = enemies[i].misc.unknown_0x50;
        newFile->enemies[i].misc.unknown_0x54 = 2;
    }
    newFile->version = 4;
}

void npcUpdateSetupFile4To5(Unk * file)
{
    SetupFileV4 * oldFile = (SetupFileV4 *) file;
    SetupFileV5 * newFile = (SetupFileV5 *) file;
    SetupEnemyV4 enemies[100];
    for (s32 i = 0; i < 100; i++)
        enemies[i] = oldFile->enemies[i];
    for (s32 i = 0; i < 100; i++)
        memset(&newFile->enemies[i], 0, sizeof(SetupEnemyV5));
    for (s32 i = 0; i < 100; i++)
    {
        newFile->enemies[i].pos = enemies[i].pos;
        newFile->enemies[i].type = enemies[i].type;
        newFile->enemies[i].misc.instanceId = enemies[i].misc.instanceId;
        newFile->enemies[i].misc.unknown_0x04 = enemies[i].misc.unknown_0x04;
        newFile->enemies[i].misc.unknown_0x08 = enemies[i].misc.unknown_0x08;
        for (s32 j = 0; j < 16; j++)
            newFile->enemies[i].misc.unitWork[j] = enemies[i].misc.unitWork[j];
        newFile->enemies[i].misc.unknown_0x4c = enemies[i].misc.unknown_0x4c;
        newFile->enemies[i].misc.unknown_0x50 = enemies[i].misc.unknown_0x50;
        newFile->enemies[i].misc.unknown_0x54 = enemies[i].misc.unknown_0x54;
        newFile->enemies[i].misc.gravityRotation = 0.0f;
    }
    newFile->version = 5;
}

void npcUpdateSetupFile5To6(Unk * file)
{
    SetupFileV5 * oldFile = (SetupFileV5 *) file;
    SetupFileV6 * newFile = (SetupFileV6 *) file;
    SetupEnemyV5 enemies[100];
    for (s32 i = 0; i < 100; i++)
        enemies[i] = oldFile->enemies[i];
    for (s32 i = 0; i < 100; i++)
        memset(&newFile->enemies[i], 0, sizeof(SetupEnemyV6));
    for (s32 i = 0; i < 100; i++)
    {
        newFile->enemies[i].pos = enemies[i].pos;
        newFile->enemies[i].type = enemies[i].type;
        newFile->enemies[i].misc.instanceId = enemies[i].misc.instanceId;
        newFile->enemies[i].misc.unknown_0x04 = enemies[i].misc.unknown_0x04;
        newFile->enemies[i].misc.unknown_0x0c = enemies[i].misc.unknown_0x08;
        for (s32 j = 0; j < 16; j++)
            newFile->enemies[i].misc.unitWork[j] = enemies[i].misc.unitWork[j];
        newFile->enemies[i].misc.unknown_0x50 = enemies[i].misc.unknown_0x4c;
        newFile->enemies[i].misc.unknown_0x54 = enemies[i].misc.unknown_0x50;
        newFile->enemies[i].misc.unknown_0x58 = enemies[i].misc.unknown_0x54;
        newFile->enemies[i].misc.gravityRotation = enemies[i].misc.gravityRotation;
        newFile->enemies[i].misc.unknown_0x08 = 300;
    }
    newFile->version = 6;
}

void npcUpdateSetupFile(void * file)
{
    SetupFileV6 * setup = (SetupFileV6 *) file;
    if (setup->version == 6)
        return;

    while (setup->version < 6)
    {
        void (*updates[])(Unk *) = {
            npcUpdateSetupFile0To1, npcUpdateSetupFile1To2, npcUpdateSetupFile2To3,
            npcUpdateSetupFile3To4, npcUpdateSetupFile4To5, npcUpdateSetupFile5To6, NULL
        };
        updates[setup->version]((Unk *) file);
    }
}

NPCEntry * npcGetEntries()
{
    return wp->entries;
}

s32 npcGetMaxEntries()
{
    return wp->num;
}

s32 fn_801C10BC()
{
    return wp->unknown_0x34;
}

// NOT_DECOMPILED npcAddPart

void fn_801C1330(NPCEntry * npc, s32 id)
{
    if (npc->parts == NULL)
        return;

    NPCPart * part = npcGetPartById(npc, id);
    if (part != NULL)
    {
        NPCPart * prev = part->prevPart;
        NPCPart * next = part->nextPart;
        if (prev != NULL)
            prev->nextPart = next;
        else
            npc->parts = next;
        if (next != NULL)
            next->prevPart = prev;

        if (part->m_Anim.m_nPoseId != -1)
        {
            animPoseRelease(part->m_Anim.m_nPoseId);
            part->m_Anim.m_nPoseId = -1;
        }
        __memFree(HEAP_MAP, part);
    }
}

NPCPart * npcGetPartById(NPCEntry * npc, s32 id)
{
    for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
    {
        if (part->id == id)
            return part;
    }
    return NULL;
}

// US0 keeps the main-part lookup out of line in both damage paths.
#pragma dont_inline on
NPCPart * npcGetMainPart(NPCEntry * npc, bool in3d)
{
    NPCPart * part = npc->parts;
    u32 mask;
    if (!in3d)
        mask = 2;
    else
        mask = 4;
    for (; part != NULL; part = part->nextPart)
    {
        if (!(part->flag2c & 1) && (part->flag2c & 0x100000) && !(part->flag2c & mask))
            return part;
    }
    return NULL;
}
#pragma dont_inline reset

void fn_801C144C(NPCEntry * npc, s32 param)
{
    for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
    {
        if (part->flag2c & 1)
            continue;
        if (!param)
        {
            part->ownerPosLastAnimChange.x = part->position.x;
            part->ownerPosLastAnimChange.y = part->position.y;
            part->ownerPosLastAnimChange.z = part->position.z;
        }
        if (part->updateFunc != NULL)
            part->updateFunc(part, (Unk) param);
    }
}

void fn_801C14D8(NPCPart * part, Unk updateArg)
{
    (void) updateArg;
    s32 unit = part->axisMovementUnit;
    if (part->flag2c & 0x200000)
        unit = part->owner->axisMovementUnit;
    part->position.x = part->owner->position.x;
    part->position.y = part->owner->position.y;
    part->position.z = part->owner->position.z;
    part->position.x += part->positionDelta.x * unit;
    part->position.y += part->positionDelta.y;
    part->position.z += part->positionDelta.z;
}

// NOT_DECOMPILED fn_801C1558
// NOT_DECOMPILED fn_801C1FD0

EvtScriptCode * fn_801C257C(NPCEntry * npc, EvtScriptCode * data)
{
    EvtScriptCode * prev = npc->templateField0x58;
    npc->templateField0x58 = data;
    return prev;
}

// NOT_DECOMPILED fn_801C258C

void func_801c3694(const char * name, const char * offscreen)
{
    NPCEntry * npc = npcNameToPtr_NoAssert(name);
    s32 id = offscreenNameToId(offscreen);
    if (npc != NULL)
        npc->offscreenId = id;
}

// NOT_DECOMPILED fn_801C26A0

void func_801c37e4(const char * offscreen)
{
    s32 id = offscreenNameToId(offscreen);
    s32 i;
    NPCEntry * npc = wp->entries;
    for (i = 0; i < wp->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && !(npc->m_Anim.flags & 0x80))
            npc->offscreenId = id;
    }
}

void func_801c3848(const char * offscreen)
{
    offscreenNameToId(offscreen);
    s32 i;
    NPCEntry * npc = wp->entries;
    for (i = 0; i < wp->num; i++, npc++)
    {
        if (npc->flag8 & 1)
            npc->offscreenId = -1;
    }
}

f32 fn_801C2824(NPCEntry * npc)
{
    return npc->tribeScaleX * npc->m_Anim.scale.x;
}

f32 fn_801C2834(NPCEntry * npc)
{
    return npc->tribeScaleY * npc->m_Anim.scale.y;
}

f32 fn_801C2844(NPCEntry * npc)
{
    return npc->tribeScaleZ * npc->m_Anim.scale.z;
}

s32 fn_801C2854(NPCEntry * npc)
{
    f32 rotation = npc->gravRotation;
    if (rotation == 0.0f)
        return MARIO_GRAVITY_DOWN;
    if (rotation == 180.0f)
        return MARIO_GRAVITY_UP;
    if (rotation == 90.0f)
        return MARIO_GRAVITY_RIGHT;
    if (rotation == 270.0f)
        return MARIO_GRAVITY_LEFT;
    return MARIO_GRAVITY_DOWN;
}

f32 fn_801C28B0(NPCEntry * npc, s32 id)
{
    NPCPart * part = npcGetPartById(npc, id);
    return part->hitboxScale.x * part->m_Anim.scale.x;
}

// NOT_DECOMPILED fn_801C28E8

f32 fn_801C29F4(NPCPart * part)
{
    return part->hitboxScale.x * part->m_Anim.scale.x;
}

// NOT_DECOMPILED fn_801C2A04

void fn_801C2AEC(NPCPart * part, f32 scale)
{
    part->hitboxScale.x = scale;
    part->owner->unknown_0x5f8 = 0;
}

void fn_801C2B00(NPCPart * part, f32 scale)
{
    part->hitboxScale.y = scale;
    part->owner->unknown_0x5f8 = 0;
}

void fn_801C2B14(NPCPart * part, f32 scale)
{
    part->hitboxScale.z = scale;
    part->owner->unknown_0x5f8 = 0;
}

f32 fn_801C2B28(NPCEntry * npc)
{
    return npc->unknown_0x4bc * npc->m_Anim.scale.y;
}

// NOT_DECOMPILED fn_801C2B38

NPCPart * fn_801C2B44(MarioWork * mp, s32 param2, s32 param3);
NPCPart * fn_801C2C34(MarioWork * mp, NPCEntry * npc, s32 param3, s32 param4);
NPCPart * fn_801C2D14(MarioWork * mp, NPCPart * part, s32 param3, s32 param4);
BOOL fn_801C3524(BOOL in3d, MarioWork * mp, Vec3 * pos, NPCPart * part, Vec3 * out);
void fn_801C390C(BOOL in3d, MarioWork * mp, Vec3 * pos, NPCPart * part, Vec3 * out);

NPCPart * fn_801C2B44(MarioWork * mp, s32 param2, s32 param3)
{
    NPCEntry * npc;
    s32 i;
    f32 highest = -10000.0f;
    NPCPart * result = NULL;
    if (mp->flags & 0x2000000)
        return NULL;

    npc = wp->entries;
    for (i = 0; i < wp->num; i++, npc++)
    {
        if (npc->flag8 & 1)
        {
            NPCPart * part = fn_801C2C34(mp, npc, param2, param3);
            if (part != NULL)
            {
                Vec3 pos;
                fn_801C390C(marioCheck3d(), mp, &mp->position, part, &pos);
                if (result == NULL || pos.y > highest)
                {
                    result = part;
                    highest = pos.y;
                }
            }
        }
    }
    return result;
}

NPCPart * fn_801C2C34(MarioWork * mp, NPCEntry * npc, s32 param3, s32 param4)
{
    NPCPart * part;
    NPCPart * result;
    s32 best = -1;
    result = NULL;
    if (!(npc->flag8 & 0x400000) && npc->moveMode != NPC_MOVE_WALK)
        return NULL;
    if (!(npc->flag8 & 0x80000))
    {
        if (!marioCheck3d())
        {
            if (npc->flippedTo3d != 0)
                return NULL;
        }
        else if (npc->flippedTo3d != 1)
            return NULL;
    }
    for (part = npc->parts; part != NULL; part = part->nextPart)
    {
        if (part->minimum_damage > best && fn_801C2D14(mp, part, param3, param4))
        {
            best = part->minimum_damage;
            result = part;
        }
    }
    return result;
}

// NOT_DECOMPILED fn_801C2D14
// NOT_DECOMPILED fn_801C3524

void fn_801C390C(BOOL in3d, MarioWork * mp, Vec3 * pos, NPCPart * part, Vec3 * out)
{
    Vec3 right, left, center;
    Vec3 probe;
    probe = *pos;
    if (fn_801C3524(in3d, mp, &probe, part, &center))
    {
        *out = center;
        return;
    }
    probe = *pos;
    probe.x -= 0.1f * fn_80130D24();
    if (fn_801C3524(in3d, mp, &probe, part, &left))
    {
        *out = left;
        return;
    }
    probe = *pos;
    probe.x += 0.1f * fn_80130D24();
    if (fn_801C3524(in3d, mp, &probe, part, &right))
        *out = right;
    else
        *out = *pos;
}

// NOT_DECOMPILED npcGetFrameBoundingBox
// NOT_DECOMPILED fn_801C40C0
// NOT_DECOMPILED npcTakeDamage

s32 fn_801C6E0C(bool in3d, NPCEntry * npc, s32 damageType, s32 power, u32 flags, s32 arg)
{
    NPCPart * part = npcGetMainPart(npc, in3d);
    return npcTakeDamage(NULL, part, damageType, power, flags, arg);
}

void fn_801C6E84(NPCEntry * npc)
{
    npc->flag46C |= 4;
}

void fn_801C6E94(NPCEntry * npc)
{
    npc->flag46C &= ~4;
}

// NOT_DECOMPILED fn_801C6EA4

#if defined(SPM_US0)
void npcTimerDisp(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    s32 i;
    bool started = false;
    for (i = 0; i < NPC_TIMER_MAX; i++)
    {
        NPCTimer * timer = &wp->timers[i];
        if (!(timer->flags & 1))
            continue;

        Mtx34 transform, scale, rotation;
        Vec3 offset;
        PSMTXScale(scale, timer->scale.x, timer->scale.y, timer->scale.z);
        if (timer->unknown_0x50 >= 0)
            PSMTXRotRad(DEG_TO_RAD(-camGetPtr(marioGetPtr()->camId)->targetAngle), rotation, 'y');
        else
            PSMTXRotRad(0.0f, rotation, 'y');

        offset = (Vec3) {0.0f, 0.0f, 10.0f};
        PSMTXMultVec(rotation, &offset, &offset);
        PSMTXTrans(transform, timer->position.x + offset.x,
                   timer->position.y + 30.0f * timer->elapsedMs / 800.0f,
                   timer->position.z + offset.z);
        PSMTXConcat(transform, scale, transform);
        PSMTXConcat(transform, rotation, transform);

        if (!started)
        {
            FontDrawStart();
            started = true;
        }
        FontDrawColor(timer->color);
        FontDrawStringCenterMtx(transform, timer->text);
    }
}
#endif

EffEntry * fn_800D19C4(s32 type, s32 xp, s32 multiplier, f32 x, f32 y, f32 z);
s32 npcHandleHitXp(MarioWork * mp, NPCEntry * npc, s32 baseXp, s32 combo);

s32 npcHandleHitXp(MarioWork * mp, NPCEntry * npc, s32 baseXp, s32 combo)
{
    s32 xp;
    s32 multiplier = 1;
    switch (combo)
    {
        case 0: xp = baseXp; break;
        case 1: xp = 100; break;
        case 2: xp = 200; break;
        case 3: xp = 400; break;
        case 4: xp = 800; break;
        case 5: xp = 1000; break;
        case 6: xp = 2000; break;
        case 7: xp = 4000; break;
        case 8: xp = 8000; break;
        default: xp = -1; break;
    }
    if (xp >= 0 && xp < baseXp)
        xp = baseXp;
    if (mp->statusFlags & 0xc00)
        multiplier = 3;

    f32 height = npc->tribeScaleY * npc->m_Anim.scale.y;
    Vec3 pos = {npc->position.x, npc->position.y, npc->position.z};
    pos.y += 10.0f + height;
    if (xp == 0)
        return 0;
    fn_800D19C4(1, xp, multiplier, pos.x, pos.y, pos.z);
    return xp * multiplier;
}

#if defined(SPM_US0)
// US0 reads the clock rate once per active timer. The SDK conversions here
// still generate repeated reads in the comparison build.
void npcTimerMain()
{
    for (s32 i = 0; i < NPC_TIMER_MAX; i++)
    {
        NPCTimer * timer = &wp->timers[i];
        if (!(timer->flags & 1))
            continue;

        timer->delta = gp->time - timer->lastTime;
        if (OSTicksToMilliseconds(timer->delta) > 500)
            timer->delta = OSMillisecondsToTicks(1000 / gp->fps);

        if (OSTicksToMicroseconds(timer->elapsed) / 1000.0f >= 800.0f)
        {
            timer->flags &= ~1;
            continue;
        }

        timer->elapsed += timer->delta;
        f32 ms = OSTicksToMicroseconds(timer->elapsed) / 1000.0f;
        if (ms > 800.0f)
            ms = 800.0f;
        timer->elapsedMs = ms;
        timer->lastTime = gp->time;
    }
    dispEntry(CAM_ID_3D, 10, 0.0f, npcTimerDisp, NULL);
}
#endif

// NOT_DECOMPILED fn_801C743C

void fn_801C7444(NPCEntry * npc)
{
    if (npc->moveMode == NPC_MOVE_GRABBED && (npc->flag46C & 0x40))
    {
        f32 step = 2.5f * (360.0f * npc->spinRate) * npc->deltaSeconds;
        if (180.0f != npc->spinAngle)
        {
            if (fabsf(compAngle(npc->spinAngle, 180.0f)) <= fabsf(step))
                npc->spinAngle = 180.0f;
            else
                npc->spinAngle = reviseAngle(npc->spinAngle + step);
            if (180.0f == npc->spinAngle && npc->spinCallback != NULL)
                npc->spinCallback(npc, 1);
        }
        else if (npc->spinCallback != NULL)
            npc->spinCallback(npc, 2);
    }
    else if (npc->moveMode == NPC_MOVE_THROWN)
    {
        npc->spinAngle = reviseAngle(1440.0f * npc->deltaSeconds * npc->spinRate + npc->spinAngle);
    }
    else if (npc->moveMode == NPC_MOVE_STAY_NO_DAMAGE &&
             npc->lastAttackedDamageType == 6 && (s32) npc->hp > 0)
    {
        npc->spinAngle = reviseAngle(1440.0f * npc->deltaSeconds * npc->spinRate + npc->spinAngle);
    }
    else
    {
        npc->spinAngle = 0.0f;
    }
}

static inline void applyFleepDamage(NPCEntry * npc)
{
    marioGetPtr();
    bool in3d;
    if (npc->flag8 & 0x80000)
    {
        if (marioCheck3d())
            in3d = true;
        else
            in3d = false;
    }
    else
        in3d = npc->flippedTo3d != 0;
    NPCPart * part = npcGetMainPart(npc, in3d);
    npcTakeDamage(NULL, part, 44, 0, 0x10, 0);
}

static inline void finishFleepTurn(NPCEntry * npc, NPCFleepState * state, f32 step)
{
    f64 angle = fabs(compAngle(180.0f, state->angle));
    f32 difference = (f32) angle;
    if (difference < step || difference < 1.0f)
    {
        state->angle = 0.0f;
        state->speed = 0.0f;
        npc->axisMovementUnit *= -1;
        npc->m_Anim.unknown_0xc4 = npc->axisMovementUnit;
        if (npc->axisMovementUnit > 0)
            npc->m_Anim.unknown_0xc0 = 180.0f;
        else
            npc->m_Anim.unknown_0xc0 = 0.0f;
    }
}

void fn_801C75B8(NPCEntry * npc)
{
    NPCFleepState * state = &npc->fleep;
    if (npc->moveMode == NPC_MOVE_DEATH || npc->moveMode == NPC_MOVE_DEATH_3D)
        memset(state, 0, sizeof(*state));
    if (state->stunTime > 0.0f)
    {
        if (state->active)
        {
            state->recoveryTime = 0.0f;
            if (state->speed <= 0.0f)
            {
                state->recoveryTime = 0.0f;
                state->speed = 60.0f;
                applyFleepDamage(npc);
            }
        }
        else
        {
            state->active = 1;
            state->speed = 60.0f;
            state->elapsed = 0.0f;
            state->recoveryTime = 0.0f;
            applyFleepDamage(npc);
        }
    }
    if (!state->active)
    {
        state->angle = 0.0f;
        return;
    }
    state->elapsed += npc->deltaSeconds;
    state->recoveryTime += npc->deltaSeconds;
    if (state->stunTime > 0.0f)
        state->speed = 1080.0f;
    else if (state->speed > 180.0f)
    {
        state->speed -= 8.0f;
        if (state->speed < 180.0f)
            state->speed = 180.0f;
    }
    f32 step = state->speed * npc->deltaSeconds;
    if (state->recoveryTime >= 2.2f)
    {
        state->angle = reviseAngle(state->angle + step);
        switch (npc->tribeId)
        {
            case NPC_KING_CROACUS:
            case NPC_CROACUS_SEGMENT_PINK:
            case NPC_CROACUS_SEGMENT_ORANGE:
            case NPC_CROACUS_SEGMENT_BLUE:
            {
                f64 angle = fabs(compAngle(0.0f, state->angle));
                f32 difference = (f32) angle;
                if (difference < step || difference < 1.0f)
                {
                    state->angle = 0.0f;
                    state->speed = 0.0f;
                }
                break;
            }
            default:
                finishFleepTurn(npc, state, step);
                break;
        }
    }
    else if (state->speed * (2.2f - state->recoveryTime) >= 180.0f)
        state->angle = reviseAngle(state->angle + step);
    else
    {
        state->angle = reviseAngle(state->angle + step);
        finishFleepTurn(npc, state, step);
    }
    if (state->stunTime > 0.0f)
    {
        state->stunTime -= npc->deltaSeconds;
        if (state->stunTime < 0.0f)
            state->stunTime = 0.0f;
    }
}

void npcFleeped(NPCEntry * npc)
{
    if (npc->moveMode == NPC_MOVE_DEATH)
        return;
    if (npc->moveMode == NPC_MOVE_DEATH_3D)
        return;
    npc->fleep.stunTime = 0.5f;
    if (npc->flag8 & 0x40000)
        npc->flagC |= 0x40000;
}

void fn_801C7988(NPCEntry * npc)
{
    npc->fleep.active = 0;
    npc->fleep.speed = 0.0f;
    npc->fleep.elapsed = 0.0f;
    npc->fleep.recoveryTime = 0.0f;
}

void fn_801C79A4(NPCEntry * npc)
{
    if (npc->moveMode != NPC_MOVE_SPIN)
        npc->spinMoveAngle = 0.0f;
    else if (npc->unknown_0x314 == 5)
        npc->spinMoveAngle = reviseAngle(npc->spinMoveAngle + 2.0f * (2160.0f * npc->deltaSeconds));
    else
        npc->spinMoveAngle = reviseAngle(npc->spinMoveAngle + 2160.0f * npc->deltaSeconds);

    if (npc->moveMode == NPC_MOVE_SPIN && npc->unknown_0x314 == 5 && npc->moveSpeed > 100.0f)
    {
        npc->spinEffectTime += npc->deltaSeconds;
        if (npc->spinEffectTime >= 0.016f)
        {
            npc->spinEffectTime -= 0.016f;
            HitCheckQuery query;
            Vec3 pos = npc->position;
            Vec3 down = {0.0f, -1.0f, 0.0f};
            pos.y += 5.0f;
            query.targetDistance = 10.0f;
            query.targetPos = pos;
            query.targetDir = down;
            query.userWork = npc;
            if (hitCheckVecFilter(&query, npc->hitFilter) && (gp->frameCounter & 1))
                fn_800C0114(0, npc->position.x, query.hitPos.y, npc->position.z, 1.0f);
        }
    }
    if (npc->flag10 & 2)
        npc->unknown_0x4d0 = 180.0f;
    else
        npc->unknown_0x4d0 = 0.0f;
}

void fn_801C7B54(NPCEntry * npc)
{
    npc->unknown_0x498 = 1.0f;
}

void fn_801C7B60(NPCEntry * npc)
{
    npc->unknown_0x418 = npc->deltaTicks;
    npc->unknown_0x420 = npc->deltaSeconds;
}

static inline void checkMapBounds(NPCEntry * npc, f32 margin, BOOL * outside)
{
    Vec3 max, min;
    hitGetMapEntryBbox(0, &min, &max);
    if (npc->position.x < min.x - margin)
        *outside = true;
    if (npc->position.x > margin + max.x)
        *outside = true;
    if (npc->position.y > margin + max.y)
        *outside = true;
    if (npc->position.y < min.y - margin)
        *outside = true;
    if (npc->position.z < min.z - margin)
        *outside = true;
    if (npc->position.z > margin + max.z)
        *outside = true;
}

static inline void restoreNpcPosition(NPCEntry * npc)
{
    npc->position = npc->unknown_0x2e0;
    npc->unknown_0x418 = npc->deltaTicks;
    npc->unknown_0x420 = npc->deltaSeconds;
}

static inline void restartNpcScript(NPCEntry * npc)
{
    evtDeleteID(npc->unkEvtId);
    EvtEntry * event = evtEntry(npc->templateInitScript, 0, 0);
    event->ownerNPC = npc;
    npc->unkEvtId = event->id;
    npc->unknown_0x38c = 0;
    npc->elapsedTicks = 0;
    npc->flag10 |= 0x2000000;
}

static inline f32 playerDistance(const Vec3 * pos, s32 useZ)
{
    f32 distance = 1000.0f;
    MarioWork * mp = marioGetPtr();
    if (mp == NULL)
        return distance;
    if (!(mp->flags & 1))
        return distance;
    if (!useZ)
    {
        double dx = fabs(mp->position.x - pos->x);
        distance = (f32) dx;
    }
    else
        distance = distABf(mp->position.x, mp->position.z, pos->x, pos->z);
    return distance;
}

void fn_801C7B7C()
{
    s32 i;
    NPCEntry * npc = wp->entries;
    for (i = 0; i < wp->num; i++, npc++)
    {
        if (!(npc->flag8 & 1) || (npc->flag8 & 0x40000000) || (npc->flagC & 0x20) ||
            (npc->flag46C & 0x20000))
            continue;

        if (npc->moveMode == NPC_MOVE_DEATH || npc->moveMode == NPC_MOVE_DEATH_3D)
        {
            f32 height = npc->tribeScaleY * npc->m_Anim.scale.y;
            if (npc->position.y < -(100.0f + height))
            {
                fn_801CA820(npc);
                fn_801A9F04(npc);
                continue;
            }
            if (npc->unknown_0x654 & 2)
            {
                fn_801CA820(npc);
                fn_801A9F04(npc);
                continue;
            }
            BOOL outside = false;
            checkMapBounds(npc, 200.0f, &outside);
            if (outside)
            {
                fn_801CA820(npc);
                fn_801A9F04(npc);
            }
            continue;
        }

        BOOL reset = false;
        BOOL outside = false;
        if (npc->unknown_0x40c != NULL)
        {
            if (fn_801213BC(npc->unknown_0x40c) == 2)
                reset = true;
        }
        else if (!(npc->flagC & 0x100))
            checkMapBounds(npc, 1000.0f, &reset);
        if (wp->flag & 0x10)
            checkMapBounds(npc, 1000.0f, &outside);

        if (!(npc->flag8 & 0x400000) && (reset || outside))
        {
            npc->position.y = -1000.0f;
            if (npc->flag8 & 0x200000)
            {
                switch (npc->unknown_0x705)
                {
                    case 1:
                        restoreNpcPosition(npc);
                        break;
                    default:
                        restoreNpcPosition(npc);
                        restartNpcScript(npc);
                        break;
                }
            }
            else
            {
                fn_801CA820(npc);
                fn_801A9F04(npc);
            }
            continue;
        }

        if (npc->flag10 & 0x2000000)
            continue;
        if (npc->unknown_0x654 & 1)
            continue;
        if (playerDistance(&npc->position, false) < 300.0f)
            continue;
        if (npc->flag8 & 0x200000)
        {
            if (playerDistance(&npc->unknown_0x2e0, false) >= 300.0f)
            {
                npc->position = npc->unknown_0x2e0;
                restartNpcScript(npc);
            }
        }
        else if (!(npc->flagC & 0x4000) && !(wp->flag & 8) && npc->moveMode == NPC_MOVE_SPIN)
        {
            f32 distance;
            if (camGetPtr(CAM_ID_3D)->projectionType == GX_ORTHOGRAPHIC)
                distance = playerDistance(&npc->position, false);
            else
                distance = playerDistance(&npc->position, true);
            if (!(distance < 500.0f))
            {
                fn_801CA820(npc);
                fn_801A9F04(npc);
            }
        }
    }
}

BOOL npcCheckFlipFinished(NPCEntry * npc)
{
    if (npc->flippedTo3d == 0 && npc->flipAngle != 0.0f)
        return false;
    if (npc->flippedTo3d == 1 && npc->flipAngle != 270.0f)
        return false;
    if (npc->unknown_0x3cc != 0)
        return false;
    return true;
}

s32 fn_801C8680(NPCEntry * npc)
{
    if (npc->m_Anim.flags & 0x1000000)
        return 1;
    if (!(npc->m_Anim.flags & 0x20))
        return 1;
    if (npc->axisMovementUnit > 0)
    {
        if (180.0f != npc->m_Anim.unknown_0xc0)
            return 0;
    }
    else if (0.0f != npc->m_Anim.unknown_0xc0)
        return 0;
    if (npc->m_Anim.unknown_0xc4 != npc->axisMovementUnit)
        return 0;
    return 1;
}

s32 fn_801C86FC(NPCEntry * npc, NPCPart * part)
{
    if (part->m_Anim.flags & 0x1000000)
        return 1;
    if (!(part->m_Anim.flags & 0x20))
        return 1;
    s32 unit, current;
    f32 angle;
    if (part->flag2c & 0x200000)
    {
        unit = npc->axisMovementUnit;
        angle = npc->m_Anim.unknown_0xc0;
        current = npc->m_Anim.unknown_0xc4;
    }
    else
    {
        unit = part->axisMovementUnit;
        angle = part->m_Anim.unknown_0xc0;
        current = part->m_Anim.unknown_0xc4;
    }
    if (unit > 0)
    {
        if (180.0f != angle)
            return 0;
    }
    else if (0.0f != angle)
        return 0;
    if (current != unit)
        return 0;
    return 1;
}

void npcFinishFlipInstant(NPCEntry * npc)
{
    if (npc->flippedTo3d == 0)
        npc->flipAngle = 0.0f;
    else
        npc->flipAngle = 270.0f;
    npc->unknown_0x3cc = 0;
}

f32 fn_801C87BC(NPCEntry * npc)
{
    return playerDistance(&npc->position, false);
}

f32 fn_801C8830(NPCEntry * npc, s32 useZ)
{
    return playerDistance(&npc->position, useZ);
}

NPCTribe * npcGetTribe(s32 tribeId)
{
    return &npcTribes[tribeId];
}

NPCWork * npcGetWorkPtr()
{
    return wp;
}

// NOT_DECOMPILED fn_801C88F0

NPCEntry * fn_801C8F5C(s32 id)
{
    NPCEntry * npc = wp->entries;
    for (s32 i = 0; i < wp->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && npc->id == id)
            return npc;
    }
    return NULL;
}

void fn_801C8FA4(NPCEntry * npc)
{
    npc->unknown_0x59c = 0;
}

void fn_801C8FB0(NPCEntry * npc, NPCAnim * anim)
{
    if (anim == NULL)
        return;
    if (anim->m_nPoseId != -1)
    {
        anim->flags |= 0x10000000;
        if (!anim->animGroupMask)
            return;
    }
    NPCAnim * other = &npc->m_Anim;
    if (other != NULL && (other->animGroupMask & anim->animGroupMask))
        other->flags |= 0x10000000;
    for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
    {
        other = &part->m_Anim;
        if (other != NULL && other != anim && (other->animGroupMask & anim->animGroupMask))
            other->flags |= 0x10000000;
    }
}

void fn_801C9044(NPCEntry * npc, NPCAnim * anim)
{
    if (anim == NULL)
        return;
    if (anim->m_nPoseId != -1)
    {
        anim->flags &= ~0x10000000;
        if (!anim->animGroupMask)
            return;
    }
    NPCAnim * other = &npc->m_Anim;
    if (other->m_nPoseId != -1 && (other->animGroupMask & anim->animGroupMask))
        other->flags &= ~0x10000000;
    for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
    {
        other = &part->m_Anim;
        if (other->m_nPoseId != -1 && other != anim && (other->animGroupMask & anim->animGroupMask))
            other->flags &= ~0x10000000;
    }
}

void fn_801C90E4(NPCEntry * npc)
{
    npc->m_Anim.unknown_0xc4 = npc->axisMovementUnit;
    if (npc->axisMovementUnit > 0)
        npc->m_Anim.unknown_0xc0 = 180.0f;
    else
        npc->m_Anim.unknown_0xc0 = 0.0f;
}

void fn_801C910C(NPCAnim * anim)
{
    memset(anim->afterimages, 0, sizeof(anim->afterimages));
}

void fn_801C911C(NPCAnim * anim)
{
    s32 i;
    anim->afterimageInterval = 0.1f;
    anim->afterimagesEnabled = 1;
    anim->afterimageDuration = 2.0f * anim->afterimageInterval;
    NPCAfterimage * image = anim->afterimages;
    for (i = 0; i < 3; i++, image++)
    {
        if ((image->flags & 1) && image->poseId != -1)
        {
            animPoseRelease(image->poseId);
            image->poseId = -1;
        }
    }
    memset(anim->afterimages, 0, sizeof(anim->afterimages));
}

void fn_801C91C4(NPCAnim * anim)
{
    for (s32 i = 0; i < 3; i++)
        anim->afterimages[i].flags |= 2;
}

void fn_801C91EC(NPCAnim * anim)
{
    anim->afterimagesEnabled = 0;
    NPCAfterimage * image = anim->afterimages;
    for (s32 i = 0; i < 3; i++, image++)
    {
        if (image->flags & 1)
        {
            image->flags &= ~1;
            animPoseRelease(image->poseId);
        }
    }
}

void fn_801C9254(NPCEntry * npc, NPCAnim * anim)
{
    s32 i;
    NPCAfterimage * image;
    bool active = false;
    if (!anim->afterimagesEnabled)
        return;

    anim->afterimageTimer += npc->deltaSeconds;
    if (anim->afterimageTimer >= anim->afterimageInterval)
    {
        anim->afterimageTimer -= anim->afterimageInterval;
        image = anim->afterimages;
        for (i = 0; i < 3; i++, image++)
        {
            if (!(image->flags & 3))
                break;
        }
        if (i >= 3)
        {
            anim->afterimageTimer = anim->afterimageInterval;
        }
        else
        {
            AnimPose * pose = animPoseGetAnimPosePtr(anim->m_nPoseId);
            image->flags |= 1;
            image->elapsed = 0.0f;
            image->duration = anim->afterimageDuration;
            image->color.r = anim->color.r;
            image->color.g = anim->color.g;
            image->color.b = anim->color.b;
            image->color.a = anim->color.a;
            PSMTXCopy(anim->transform, image->transform);
            image->poseId = animPoseEntry(anim->animPoseName, 0);
            animPoseSetDispCallback(image->poseId, pose->dispCallback, pose->dispParam);
            // The pose API accepts a numeric animation index in place of a name.
            animPoseSetAnim(image->poseId, (const char *) pose->curAnimIndex, true);
            animPoseSetLocalTime(image->poseId, pose->frmCounter);
            pose->lastAnimFrame0 = -1;
            animPoseMain(image->poseId);
            image->colorCallback = anim->afterimageColorCallback;
            if (anim->afterimageCallback != NULL)
                anim->afterimageCallback(anim, image);
        }
    }

    image = anim->afterimages;
    for (i = 0; i < 3; i++, image++)
    {
        if (!(image->flags & 1))
            continue;
        image->elapsed += npc->deltaSeconds;
        if (image->elapsed >= image->duration)
        {
            image->flags &= ~1;
            animPoseRelease(image->poseId);
            continue;
        }

        Vec3 pos;
        pos.x = image->transform[0][3];
        pos.y = image->transform[1][3];
        pos.z = image->transform[2][3];
        f32 angle = DEG_TO_RAD(-camGetPtr(npc->cameraId)->targetAngle);
        pos.x -= 1000.0f * (image->elapsed * sinf(angle));
        pos.z -= 1000.0f * (image->elapsed * cosf(angle));
        dispEntry(npc->cameraId, 10, dispCalcZ(&pos), fn_801B40D0, image);
        active = true;
    }
    if (!active)
    {
        for (i = 0; i < 3; i++)
        {
            if (!(anim->afterimages[i].flags & 2))
                break;
        }
        if (i >= 3)
            anim->afterimagesEnabled = 0;
    }
}

void fn_801C9540(NPCEntry * npc, NPCMoveSound * sound, u8 mode)
{
    (void) npc;
    sound->mode = mode;
    sound->state = 0;
    sound->elapsed = 0.0f;
    sound->player = (u32) -1;
}

void fn_801C9560(NPCEntry * npc, NPCMoveSound * sound, Vec3 * pos)
{
    if (!sound->mode)
        return;

    sound->elapsed += npc->deltaSeconds;
    switch (sound->mode)
    {
        case 1:
        case 2:
            switch (sound->state)
            {
                case 0:
                    if (sound->elapsed >= sound->delay)
                    {
                        sound->elapsed -= sound->delay;
                        sound->player = npcSfxOn(npc, sound->firstSound, pos);
                        sound->state = 1;
                    }
                    break;
                case 1:
                    if (sound->elapsed >= sound->secondInterval)
                    {
                        sound->elapsed -= sound->secondInterval;
                        if (sound->mode == 1)
                            sound->player = npcSfxOn(npc, sound->firstSound, pos);
                        else
                            sound->player = npcSfxOn(npc, sound->secondSound, pos);
                        sound->state = 2;
                    }
                    break;
                case 2:
                    if (sound->elapsed >= sound->firstInterval)
                    {
                        sound->elapsed -= sound->firstInterval;
                        sound->player = npcSfxOn(npc, sound->firstSound, pos);
                        sound->state = 1;
                    }
                    break;
            }
            break;

        case 3:
            if (sound->state == 0)
            {
                if (sound->elapsed >= sound->delay)
                {
                    sound->state = 3;
                    sound->player = npcSfxOn(npc, sound->firstSound, pos);
                }
            }
            else
            {
                if (npc->flag46C & 0x80000000)
                {
                    if (sound->player != (u32) -1)
                    {
                        spsndSFXOff((s32) sound->player);
                        sound->player = (u32) -1;
                    }
                }
                else if (sound->player == (u32) -1)
                {
                    sound->player = npcSfxOn(npc, sound->firstSound, pos);
                }
                spsndSetSfxPlayerPos(sound->player, pos);
            }
            break;

        case 4:
            if (sound->state == 0)
            {
                sound->state = 3;
                sound->player = npcSfxOn(npc, sound->sound, pos);
            }
            break;
    }
}

void fn_801C98AC(NPCEntry * npc, NPCMoveSound * sound)
{
    (void) npc;
    sound->mode = 0;
    sound->elapsed = 0.0f;
    if (sound->player != (u32) -1)
        spsndSFXOff((s32) sound->player);
    sound->player = (u32) -1;
}

void fn_801C9900(NPCMoveSound * sound, const char * first, const char * second, f32 delay,
                 f32 firstInterval, f32 secondInterval)
{
    sound->firstSound = first;
    sound->secondSound = second;
    sound->delay = delay;
    sound->firstInterval = firstInterval;
    sound->secondInterval = secondInterval;
}

void fn_801C9918(NPCMoveSound * state, const char * sound, const char * landingSound)
{
    state->sound = sound;
    state->landingSound = landingSound;
}

// NOT_DECOMPILED fn_801C9924

void fn_801CA060(u8 * data)
{
    memset(data, 0, sizeof(wp->unknown_0x728));
}

// NOT_DECOMPILED fn_801CA06C

void fn_801CA820(NPCEntry * npc)
{
    if (npc->unknown_0x6ac != NULL)
        npc->unknown_0x6ac(npc);
}

// NOT_DECOMPILED fn_801CA838

void fn_801CA884(NPCEntry * npc, s32 to3d, f32 remaining, f32 duration);
void fn_801CA884(NPCEntry * npc, s32 to3d, f32 remaining, f32 duration)
{
    if (npc->flag8 & 0x80000)
        return;

    npc->unknown_0x3cc = 10;
    if (remaining <= 0.0f)
    {
        npc->unknown_0x3cc = 0;
        npc->flippedTo3d = to3d;
        npc->unknown_0x4ac = to3d;
        if (to3d == 0)
            npc->flipAngle = 0.0f;
        else
            npc->flipAngle = 270.0f;
    }
    else if (to3d == 0)
        npc->flipAngle = reviseAngle(270.0f + 450.0f * remaining / duration);
    else
        npc->flipAngle = reviseAngle(-(450.0f * remaining / duration));
}

void fn_801CA93C(NPCEntry * npc, u32 flags)
{
    if (npc->script16 != NULL)
    {
        npc->flags_398 |= 0x40;
        npc->unknown_0x35c |= flags | 1;
    }
}

// NOT_DECOMPILED fn_801CA968

s32 npcGetKillXp(NPCEntry * npc)
{
    return npcGetTribe(npc->tribeId)->killXp;
}

s32 fn_801CA9D0(NPCEntry * npc);
s32 fn_801CA9D0(NPCEntry * npc)
{
    return npcGetTribe(npc->tribeId)->hitXp;
}

// NOT_DECOMPILED npcDamageMario

EffEntry * fn_800CA15C(s32 count, f32 x, f32 y, f32 z, s32 delay, s32 start);
void fn_80148BD8(Vec3 * pos);
s32 fn_8016AFD0();

static inline void showContactEffect(MarioWork * mario, Vec3 * pos)
{
    fn_800CA15C(0, (pos->x + mario->position.x) / 2.0f, (pos->y + mario->position.y) / 2.0f,
                (pos->z + mario->position.z) / 2.0f, 0, 0);
}

// The part's own position is staged before the transform. US0 copies
// the updated position into the caller's vector one component at a time.
static inline void peachContact(MarioWork * mario, Vec3 * pos)
{
    if (mario->character == PLAYER_PEACH && pos != NULL)
    {
        fn_80148BD8(pos);
        mario->unknown_0x1344++;
    }
}

void fn_801CAEE0(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    MarioWork * mario = marioGetPtr();
    if (pos != NULL)
    {
        Vec3 effectPos;
        getContactPos(part, &effectPos);
        showContactEffect(mario, &effectPos);
        npc->hitTimer668 = 0.3f;
        PSVECSubtract(pos, &mario->position, &npc->hitDirection65c);
        npc->hitDirection65c.y = 0.0f;
        if (PSVecMag(&npc->hitDirection65c) <= 0.0f)
        {
            PSVECSubtract(&npc->unknown_0x2bc, &npc->position, &npc->hitDirection65c);
            if (PSVecMag(&npc->hitDirection65c) <= 0.0f)
            {
                Vec3 fallback = {1.0f, 0.0f, 0.0f};
                npc->hitDirection65c = fallback;
            }
        }
        if (!camCheck3d(mario->camId))
        {
            npc->hitDirection65c.z = 0.0f;
            if (PSVecMag(&npc->hitDirection65c) <= 0.0f)
            {
                Vec3 fallback = {1.0f, 0.0f, 0.0f};
                npc->hitDirection65c = fallback;
            }
        }
        PSVECNormalize(&npc->hitDirection65c, &npc->hitDirection65c);
    }
    else
    {
        Vec3 zero = {0};
        npc->hitDirection65c = zero;
    }
    npcTakeDamage(NULL, part, 28, 0, 0, 0);
    peachContact(mario, pos);
}

static inline void addHitDelta(NPCEntry * npc, Vec3 * delta)
{
    npc->hitDelta.x += delta->x;
    npc->hitDelta.y += delta->y;
    npc->hitDelta.z += delta->z;
}

void fn_801CB16C(NPCEntry * npc)
{
    Vec3 delta = {0};
    // US0 tests the other timer here while advancing the 0x668 timer.
    f32 previous = npc->hitTimer680;
    npc->hitTimer668 -= npc->deltaSeconds;
    if (npc->hitTimer668 <= 0.0f)
        npc->hitTimer668 = 0.0f;
    delta = npc->hitDirection65c;
    PSVECScale(&delta, &delta, 60.0f * npc->deltaSeconds);
    if (npc->moveMode == NPC_MOVE_STAY_NO_DAMAGE && npc->unknown_0x1c == 28 && previous < 0.3f)
    {
        if (npc->unknown_0x40c == NULL)
            npc->hitTimer668 = 0.3f;
        else
            npc->hitTimer668 = 0.0f;
    }
    addHitDelta(npc, &delta);
}

void fn_801CB27C(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    MarioWork * mario = marioGetPtr();
    if (pos != NULL)
    {
        Vec3 effectPos;
        getContactPos(part, &effectPos);
        showContactEffect(mario, &effectPos);
        npc->hitTimer668 = 0.3f;
    }
    npcTakeDamage(NULL, part, 28, 0, 0, 0);
    peachContact(mario, pos);
}

void fn_801CB3E0(NPCEntry * npc)
{
    npc->hitTimer668 -= npc->deltaSeconds;
    if (npc->hitTimer668 <= 0.0f)
        npc->hitTimer668 = 0.0f;
}

void fn_801CB408(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    MarioWork * mario = marioGetPtr();
    if (npc->moveMode != NPC_MOVE_SPIN)
    {
        fn_801CAEE0(npc, part, pos);
        return;
    }
    Vec3 effectPos;
    getContactPos(part, &effectPos);
    showContactEffect(mario, &effectPos);
    npc->hitTimer668 = 0.3f;
    npc->moveAngle = reviseAngle(180.0f + npc->moveAngle);
    peachContact(mario, pos);
}

// NOT_DECOMPILED fn_801CB57C

void fn_801CB580(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    MarioWork * mario = marioGetPtr();
    if (pos != NULL)
    {
        Vec3 effectPos;
        getContactPos(part, &effectPos);
        showContactEffect(mario, &effectPos);
        npc->hitTimer668 = 0.25f;
    }
}

void fn_801CB6B0(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    MarioWork * mario = marioGetPtr();
    if (pos != NULL)
    {
        Vec3 effectPos;
        getContactPos(part, &effectPos);
        showContactEffect(mario, &effectPos);
        npc->hitTimer668 = 0.25f;
        npc->flags_398 |= 0x100;
    }
}

void fn_801CB7EC(NPCEntry * npc)
{
    npc->hitTimer668 -= npc->deltaSeconds;
    if (npc->hitTimer668 <= 0.0f)
        npc->hitTimer668 = 0.0f;
}

void fn_801CB814(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    MarioWork * mario = marioGetPtr();
    if (pos != NULL)
    {
        npc->hitTimer680 = 0.35f;
        PSVECSubtract(pos, &mario->position, &npc->hitDirection674);
        npc->hitDirection674.y = 0.0f;
        if (PSVecMag(&npc->hitDirection674) <= 0.0f)
        {
            PSVECSubtract(&npc->unknown_0x2bc, &npc->position, &npc->hitDirection674);
            if (PSVecMag(&npc->hitDirection674) <= 0.0f)
            {
                Vec3 fallback = {1.0f, 0.0f, 0.0f};
                npc->hitDirection674 = fallback;
            }
        }
        if (!camCheck3d(mario->camId))
        {
            npc->hitDirection674.z = 0.0f;
            if (PSVecMag(&npc->hitDirection674) <= 0.0f)
            {
                Vec3 fallback = {1.0f, 0.0f, 0.0f};
                npc->hitDirection674 = fallback;
            }
        }
        PSVECNormalize(&npc->hitDirection674, &npc->hitDirection674);
        if (fn_8016AFD0())
            npcTakeDamage(NULL, part, 29, marioCalcDamageToEnemy(18, npc->tribeId2), 0, 0);
        else
            npcTakeDamage(NULL, part, 29, 0, 0, 0);
    }
}

static inline f32 hitDistance(f32 t)
{
    f32 remaining = 1.0f - t;
    return 75.0f - remaining * remaining * 75.0f;
}

void fn_801CB9C4(NPCEntry * npc)
{
    Vec3 delta = {0};
    f32 previous = npc->hitTimer680;
    npc->hitTimer680 -= npc->deltaSeconds;
    if (npc->hitTimer680 <= 0.0f)
        npc->hitTimer680 = 0.0f;
    f32 start = (0.35f - previous) / 0.35f;
    f32 end = (0.35f - npc->hitTimer680) / 0.35f;
    delta = npc->hitDirection674;
    PSVECScale(&delta, &delta, hitDistance(end) - hitDistance(start));
    addHitDelta(npc, &delta);
}

void fn_801CBAB0(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    MarioWork * mario = marioGetPtr();
    if (pos != NULL)
    {
        Vec3 effectPos;
        getContactPos(part, &effectPos);
        showContactEffect(mario, &effectPos);
        npc->hitTimer680 = 0.35f;
        if (fn_8016AFD0())
            npcTakeDamage(NULL, part, 29, marioCalcDamageToEnemy(20, npc->tribeId2), 0, 0);
        else
            npcTakeDamage(NULL, part, 29, 0, 0, 0);
    }
}

void fn_801CBC34(NPCEntry * npc)
{
    npc->hitTimer680 -= npc->deltaSeconds;
    if (npc->hitTimer680 <= 0.0f)
        npc->hitTimer680 = 0.0f;
}

void fn_801CBC5C(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    (void) part;
    if (pos != NULL)
    {
        npc->hitTimer680 = 0.35f;
        npc->flags_398 |= 0x200;
    }
}

void fn_801CBC7C(NPCEntry * npc)
{
    npc->hitTimer680 -= npc->deltaSeconds;
    if (npc->hitTimer680 <= 0.0f)
        npc->hitTimer680 = 0.0f;
}

void fn_801CBCA4(NPCEntry * npc, NPCPart * part, Vec3 * pos);

void fn_801CBCA4(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    MarioWork * mario = marioGetPtr();
    if (pos != NULL)
    {
        // Refresh the part transform even though this response uses the supplied position.
        Vec3 contact;
        getContactPos(part, &contact);
        npc->hitTimer698 = 0.35f;
        PSVECSubtract(pos, &mario->position, &npc->hitDirection68c);
        npc->hitDirection68c.y = 0.0f;
        if (PSVecMag(&npc->hitDirection68c) <= 0.0f)
        {
            PSVECSubtract(&npc->unknown_0x2bc, &npc->position, &npc->hitDirection68c);
            if (PSVecMag(&npc->hitDirection68c) <= 0.0f)
            {
                Vec3 fallback = {1.0f, 0.0f, 0.0f};
                npc->hitDirection68c = fallback;
            }
        }
        if (!camCheck3d(mario->camId))
        {
            npc->hitDirection68c.z = 0.0f;
            if (PSVecMag(&npc->hitDirection68c) <= 0.0f)
            {
                Vec3 fallback = {1.0f, 0.0f, 0.0f};
                npc->hitDirection68c = fallback;
            }
        }
        PSVECNormalize(&npc->hitDirection68c, &npc->hitDirection68c);
    }
}

void fn_801CBE88(NPCEntry * npc)
{
    Vec3 delta = {0};
    f32 previous = npc->hitTimer698;
    npc->hitTimer698 -= npc->deltaSeconds;
    if (npc->hitTimer698 <= 0.0f)
        npc->hitTimer698 = 0.0f;
    f32 start = (0.35f - previous) / 0.35f;
    f32 end = (0.35f - npc->hitTimer698) / 0.35f;
    delta = npc->hitDirection68c;
    PSVECScale(&delta, &delta, hitDistance(end) - hitDistance(start));
    addHitDelta(npc, &delta);
}

void fn_801CBF74(NPCEntry * npc, NPCPart * part, Vec3 * pos)
{
    MarioWork * mario = marioGetPtr();
    if (pos != NULL)
    {
        Vec3 effectPos;
        getContactPos(part, &effectPos);
        showContactEffect(mario, &effectPos);
        npc->hitTimer698 = 0.35f;
    }
}

void fn_801CC0A4(NPCEntry * npc)
{
    npc->hitTimer698 -= npc->deltaSeconds;
    if (npc->hitTimer698 <= 0.0f)
        npc->hitTimer698 = 0.0f;
}

void fn_801CC0CC(NPCEntry * npc, f32 duration)
{
    npc->unknown_0x614 = duration;
}

void fn_801CC0D4(NPCEntry * npc, NPCPart * part, NPCAnim * anim)
{
    if (npc->unknown_0x614 <= 0.0f)
        return;
    s32 direction = npc->axisMovementUnit;
    if (part && !(part->flag2c & 0x200000))
        direction = part->axisMovementUnit;
    f32 step = 180.0f / npc->unknown_0x614;
    step *= npc->deltaSeconds;
    if (anim->flags & 0x20)
    {
        if (anim->unknown_0xc4 != direction)
            anim->unknown_0xc4 = direction;
        if (anim->unknown_0xc4 > 0)
        {
            if (180.0f != anim->unknown_0xc0)
            {
                if (fabsf(compAngle(anim->unknown_0xc0, 180.0f)) <= step)
                    anim->unknown_0xc0 = 180.0f;
                else
                    anim->unknown_0xc0 = reviseAngle(anim->unknown_0xc0 + step);
            }
        }
        else if (0.0f != anim->unknown_0xc0)
        {
            if (fabsf(compAngle(anim->unknown_0xc0, 0.0f)) <= step)
                anim->unknown_0xc0 = 0.0f;
            else
                anim->unknown_0xc0 = reviseAngle(anim->unknown_0xc0 - step);
        }
    }
}

void fn_801CC1FC(NPCEntry * npc)
{
    Vec3 delta, pos;
    delta = npc->moveDelta;
    npc->unknown_0x2c8 = npc->unknown_0x2bc;
    npc->unknown_0x2bc = npc->position;
    if (npc->flag46C & 4)
        return;

    projectHorizontalDelta(npc, &delta);

    f32 angle = npc->moveAngle;
    if (npc->flag8 & 4)
        PSVECAdd(&npc->position, &delta, &npc->position);
    else
    {
        pos = npc->position;
        npc->unknown_0x408 = fn_801CDA0C(npc, &pos, delta, &npc->moveAngle, npc->gravRotation);
        if (npc->unknown_0x408)
        {
            PSVECSubtract(&pos, &npc->position, &delta);
            fn_801CDA0C(npc, &npc->position, delta, &npc->moveAngle, npc->gravRotation);
        }
        else
            npc->position = pos;
    }
    if (npc->moveMode == NPC_MOVE_SPIN)
        npc->moveAngle = angle;
}

// NOT_DECOMPILED fn_801CC424

static inline void addBobDelta(NPCEntry * npc, Vec3 current, Vec3 delta, f32 rotationAngle)
{
    Mtx34 trans, rotation;
    if (0.0f != rotationAngle)
    {
        PSMTXRotRad(DEG_TO_RAD(reviseAngle(rotationAngle)), rotation, 'z');
        PSMTXTrans(trans, delta.x, delta.y, delta.z);
        PSMTXConcat(rotation, trans, trans);
        delta.x = trans[0][3];
        delta.y = trans[1][3];
        delta.z = trans[2][3];
    }
    PSVECAdd(&current, &delta, &npc->moveDelta);
}

static inline void updateBob(NPCEntry * npc)
{
    Vec3 shift;
    Vec3 zero = {0};
    shift = zero;
    f32 period = npc->unknown_0x5a4 / 1000.0f;
    f32 before = npc->unknown_0x5a0 * sinf(DEG_TO_RAD(360.0f * npc->unknown_0x5a8 / period));
    npc->unknown_0x5a8 += npc->deltaSeconds;
    if (npc->unknown_0x5a8 > period)
        npc->unknown_0x5a8 -= period;
    f32 after = npc->unknown_0x5a0 * sinf(DEG_TO_RAD(360.0f * npc->unknown_0x5a8 / period));
    shift.y = after - before;
    addBobDelta(npc, npc->moveDelta, shift, npc->gravRotation);
}

void fn_801CD3A8(NPCEntry * npc)
{
    Vec3 start = npc->position;
    if (npc->deltaSeconds <= 0.0f)
        return;

    npc->unknown_0x6d4(npc);
    if (npc->unknown_0x59c)
        updateBob(npc);
    npc->unknown_0x6d8(npc);
    npc->unknown_0x2d4 = npc->position;
    if (npc->hitTimer680 && npc->unknown_0x688)
        npc->unknown_0x688(npc);
    if (npc->hitTimer668 && npc->unknown_0x670)
        npc->unknown_0x670(npc);
    if (npc->hitTimer698 && npc->unknown_0x6a0)
        npc->unknown_0x6a0(npc);

    if (npc->shakeFrames && (--npc->shakeFrames & 1))
    {
        f32 amount = 5.0f * ((npc->shakeFrames / 4) / 8.0f);
        if (npc->shakeFrames & 2)
        {
            if (!marioCheck3d())
                npc->hitDelta.x += amount;
            else
                npc->hitDelta.z += amount;
        }
        else
        {
            if (!marioCheck3d())
                npc->hitDelta.x -= amount;
            else
                npc->hitDelta.z -= amount;
        }
    }
    fn_801BC504(npc);
    Vec3 end = npc->position;
    fn_801CFDE0(npc, &end, &start);
    Vec3 zero = {0};
    npc->moveDelta = zero;
}

BOOL fn_8021BA5C(NPCEntry * npc);
void fn_801CD74C(NPCEntry * npc, BOOL * enabled, BOOL * special)
{
    if (npc->moveMode != NPC_MOVE_STAY_NO_DAMAGE)
        return;

    u32 normalMask = 0;
    u32 normalFlag = 0;
    u32 alternateMask = 0;
    u32 alternateFlag = 0;
    u32 normal = 0;
    u32 alternate = 0;
    u32 overrideMask = 0;
    BOOL handled = false;
    BOOL useOverride = false;
    switch (npc->unknown_0x620)
    {
        case 47:
            normalFlag = 2;
            normalMask = 1;
            alternateFlag = 8;
            normal = npc->tribeField0x54 & 3;
            alternate = npc->tribeField0x54 & 0xc;
            alternateMask = 4;
            handled = true;
            switch (npc->tribeId)
            {
                case 163:
                case 164:
                case 165:
                case 166:
                case 167:
                    if (!fn_8021BA5C(npc))
                    {
                        *enabled = false;
                        *special = false;
                        return;
                    }
                    break;
            }
            break;
        case 45:
            normalFlag = 0x20;
            normalMask = 0x10;
            alternateFlag = 0x80;
            normal = npc->tribeField0x54 & 0x30;
            alternate = npc->tribeField0x54 & 0xc0;
            alternateMask = 0x40;
            handled = true;
            break;
        case 42:
            normalFlag = 0x200;
            normalMask = 0x100;
            alternateFlag = 0x800;
            normal = npc->tribeField0x54 & 0x300;
            alternate = npc->tribeField0x54 & 0x1c00;
            alternateMask = 0x400;
            overrideMask = 0x1000;
            handled = true;
            break;
        case 43:
            alternateFlag = 0x10000;
            alternateMask = 0x8000;
            normalFlag = 0x4000;
            normal = npc->tribeField0x54 & 0x6000;
            alternate = npc->tribeField0x54 & 0x18000;
            normalMask = 0x2000;
            handled = true;
            break;
    }
    if (handled)
    {
        BOOL result;
        if (npc->flag46C & 0x20)
        {
            if (alternate & overrideMask)
            {
                result = true;
                useOverride = true;
            }
            else if (alternate & alternateFlag)
            {
                if (npc->flag8 & 8)
                    result = true;
                else
                    result = false;
            }
            else if (alternate & alternateMask)
                result = true;
            else
                result = false;
        }
        else if (normal & normalFlag)
        {
            if (npc->flag8 & 8)
                result = true;
            else
                result = false;
        }
        else
            result = (normal & normalMask) != 0;
        *enabled = result;
        *special = useOverride;
    }
}

BOOL fn_801CD940(HitCheckQuery * query, HitObj * hit);

BOOL fn_801CD940(HitCheckQuery * query, HitObj * hit)
{
    NPCEntry * npc = (NPCEntry *) query->userWork;
    u32 attr = hit->attr;
    if (!npc)
        return false;
    BOOL is3d;
    if (npc->flag8 & 0x100000)
    {
        if (!camCheck3d(marioGetPtr()->camId))
            is3d = false;
        else
            is3d = true;
    }
    else if (!npc->flippedTo3d)
    {
        is3d = false;
        if (npc->flag8 & 0x2000000)
            is3d = true;
    }
    else
        is3d = true;
    if (!is3d)
    {
        if (attr & 0x20000000)
            return false;
    }
    else if (attr & 0x40000000)
        return false;
    if (!(attr & 0x200))
        return false;
    return true;
}

// NOT_DECOMPILED fn_801CDA0C

s32 fn_801CEB18(NPCEntry * npc, NPCPart * part, void ** target, void ** targetPart)
{
    if (npc->unknown_0x6bc)
        return npc->unknown_0x6bc(npc, part, target, targetPart);
    *target = npc;
    *targetPart = part;
    return 2;
}

// NOT_DECOMPILED fn_801CEB3C
// NOT_DECOMPILED fn_801CEB4C

BOOL fn_801CEEB0(NPCPart * part)
{
    return !(part->flag2c & 0x2000);
}

// NOT_DECOMPILED fn_801CEEC4
// NOT_DECOMPILED fn_801CEEE0

void fn_801CF8F8(NPCEntry * npc)
{
    npc->shakeFrames = 32;
}

void fn_801CF904()
{
    wp->unknown_0x38 = 1;
}

void fn_801CF914()
{
    wp->unknown_0x3c = 1;
}

void fn_801CF924()
{
    wp->unknown_0x40 = 1;
}

void fn_801CF934()
{
    wp->unknown_0x44 = 1;
}

void fn_801CF944()
{
    wp->unknown_0x38 = 0;
    wp->unknown_0x3c = 0;
    wp->unknown_0x40 = 0;
    wp->unknown_0x44 = 0;
}

// NOT_DECOMPILED fn_801CF96C
// NOT_DECOMPILED fn_801CFAE0
// NOT_DECOMPILED fn_801CFC84
// NOT_DECOMPILED fn_801CFDE0

void fn_801D03FC(NPCEntry * npc, Vec3 * pos)
{
    Vec3 start = npc->position;
    npc->position.x = pos->x;
    npc->position.y = pos->y;
    npc->position.z = pos->z;
    fn_801CFDE0(npc, &npc->position, &start);
}

// NOT_DECOMPILED npcTryCatchCard
// NOT_DECOMPILED fn_801D05DC
// NOT_DECOMPILED fn_801D0888

BOOL fn_801D0A68(NPCEntry * npc, BOOL * enabled, BOOL * special);

BOOL fn_801D0A68(NPCEntry * npc, BOOL * enabled, BOOL * special)
{
    *special = false;
    if ((npc->flag8 & 8) && npc->moveMode != NPC_MOVE_GRABBED && npc->moveMode != NPC_MOVE_BARRY)
        *enabled = true;
    else if (!(npc->flag8 & 8) &&
             (npc->moveMode == NPC_MOVE_THROWN || npc->moveMode == NPC_MOVE_STAY_NO_DAMAGE))
    {
        if (!(npc->flagC & 0x200000) || npc->moveMode == NPC_MOVE_THROWN)
            *enabled = true;
        else
            *enabled = false;
    }
    else
        *enabled = false;
    fn_801CD74C(npc, enabled, special);
    if (npc->moveMode == NPC_MOVE_STAY_NO_DAMAGE && (npc->hitFlags & 0x400000))
    {
        *enabled = false;
        *special = false;
    }
    return *enabled;
}

s32 fn_801D0B64()
{
    NPCEntry * npc = wp->entries;
    s32 count = 0;
    for (s32 i = 0; i < wp->num; i++, npc++)
    {
        if (!(npc->flag8 & 1))
            count++;
    }
    return count;
}

void npcFreezeAll()
{
    NPCWork * workPtr = wp;
    NPCEntry * npc = workPtr->entries;
    for (s32 i = 0; i < workPtr->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && !(npc->flag8 & 0x400000))
            npc->flag46C |= 0x80000000;
    }
}

void npcUnfreezeAll()
{
    NPCWork * workPtr = wp;
    NPCEntry * npc = workPtr->entries;
    for (s32 i = 0; i < workPtr->num; i++, npc++)
    {
        if ((npc->flag8 & 1) && !(npc->flag8 & 0x400000))
            npc->flag46C &= ~0x80000000;
    }
}

void fn_801D0C2C()
{
    fn_801D0C3C(-1);
}

void fn_801D0C34()
{
    fn_801D0CF8(-1);
}

void fn_801D0C3C(s32 tribeId)
{
    s32 i;
    NPCEntry * npc = wp->entries;
    for (i = 0; i < wp->num; i++, npc++)
    {
        if (!(npc->flag8 & 1))
            continue;
        if (tribeId != -1 && npc->tribeId2 != tribeId)
            continue;

        if (npc->m_Anim.m_nPoseId != -1)
            func_80043b90(npc->m_Anim.m_nPoseId);
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
        {
            if (part->m_Anim.m_nPoseId != -1)
                func_80043b90(part->m_Anim.m_nPoseId);
        }
    }
}

void fn_801D0CF8(s32 tribeId)
{
    s32 i;
    NPCEntry * npc = wp->entries;
    for (i = 0; i < wp->num; i++, npc++)
    {
        if (!(npc->flag8 & 1))
            continue;
        if (tribeId != -1 && npc->tribeId2 != tribeId)
            continue;

        if (npc->m_Anim.m_nPoseId != -1)
            func_80043ca4(npc->m_Anim.m_nPoseId);
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
        {
            if (part->m_Anim.m_nPoseId != -1)
                func_80043ca4(part->m_Anim.m_nPoseId);
        }
    }
}

void fn_801D0DB4(NPCEntry * npc)
{
    if (npc != NULL)
    {
        if (npc->m_Anim.m_nPoseId != -1)
            func_80043ca4(npc->m_Anim.m_nPoseId);
        for (NPCPart * part = npc->parts; part != NULL; part = part->nextPart)
        {
            if (part->m_Anim.m_nPoseId != -1)
                func_80043ca4(part->m_Anim.m_nPoseId);
        }
    }
}

}
