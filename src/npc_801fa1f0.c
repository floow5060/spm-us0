/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/string.h>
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
#include <evt_cmd.h>

extern "C" {

#define POSITION_COUNT 680

typedef struct
{
/* 0x0000 */ s32 firstPart;
/* 0x0004 */ s32 endPart;
/* 0x0008 */ s32 unknown_0x8;
/* 0x000C */ s32 unknown_0xc; // starts at 30
/* 0x0010 */ Vec3 positions[POSITION_COUNT];
/* 0x1FF0 */ f32 unknown_0x1ff0[POSITION_COUNT];
/* 0x2A90 */ f32 unknown_0x2a90[POSITION_COUNT];
/* 0x3530 */ f32 unknown_0x3530;
/* 0x3534 */ f32 unknown_0x3534;
/* 0x3538 */ s32 unknown_0x3538;
/* 0x353C */ s32 unknown_0x353c;
/* 0x3540 */ s32 unknown_0x3540;
/* 0x3544 */ s32 partOffsets[17];
/* 0x3588 */ u8 unknown_0x3588[0x3654 - 0x3588];
/* 0x3654 */ f32 speed;
/* 0x3658 */ f32 targetSpeed;
/* 0x365C */ f32 unknown_0x365c;
/* 0x3660 */ f32 unknown_0x3660;
/* 0x3664 */ f32 angle;
/* 0x3668 */ f32 displayAngle; // follows angle by 5 degrees per call
/* 0x366C */ f32 angleXY;
/* 0x3670 */ f32 angleZ;
/* 0x3674 */ f32 phase; // in degrees
/* 0x3678 */ f32 minX;
/* 0x367C */ f32 maxX;
/* 0x3680 */ f32 maxY;
/* 0x3684 */ f32 minY;
/* 0x3688 */ f32 minZ;
/* 0x368C */ f32 maxZ;
/* 0x3690 */ Vec3 lastPosition;
/* 0x369C */ Vec3 reference;
/* 0x36A8 */ Vec3 base;
/* 0x36B4 */ Vec3 offset;
/* 0x36C0 */ f32 unknown_0x36c0;
/* 0x36C4 */ f32 unknown_0x36c4;
/* 0x36C8 */ s32 unknown_0x36c8;
/* 0x36CC */ f32 unknown_0x36cc;
/* 0x36D0 */ s32 unknown_0x36d0;
/* 0x36D4 */ u8 unknown_0x36d4[0x36D8 - 0x36D4];
/* 0x36D8 */ s32 unknown_0x36d8;
/* 0x36DC */ s32 unknown_0x36dc;
/* 0x36E0 */ u8 alpha;
/* 0x36E1 */ u8 unknown_0x36e1[0x36E4 - 0x36E1];
/* 0x36E4 */ f32 alphaF;
/* 0x36E8 */ f32 unknown_0x36e8;
/* 0x36EC */ f32 unknown_0x36ec;
} NpcWork1FB908;
SIZE_ASSERT(NpcWork1FB908, 0x36F0)
OFFSET_ASSERT(NpcWork1FB908, speed, 0x3654)
OFFSET_ASSERT(NpcWork1FB908, angleXY, 0x366C)
OFFSET_ASSERT(NpcWork1FB908, lastPosition, 0x3690)
OFFSET_ASSERT(NpcWork1FB908, reference, 0x369C)
OFFSET_ASSERT(NpcWork1FB908, alphaF, 0x36E4)

EffEntry * fn_800C7B40(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_801FA1F0(NPCEntry * npc);

void fn_801FA1F0(NPCEntry * npc)
{
    NpcWork1FB908 * work = (NpcWork1FB908 *) npc->unitWork[2];
    for (s32 i = work->firstPart + 1; i < work->endPart; i++)
    {
        if (work->partOffsets[i] != 0)
        {
            NPCPart * part = npcGetPartById(npc, i);
            fn_800C7B40(0, part->position.x, 5.0f + part->position.y, part->position.z - 1.0f, 0.7f);
        }
    }
    if (npc->unitWork[3] != 0)
    {
        evtDeleteID(npc->unitWork[3]);
        npc->unitWork[3] = 0;
    }
    if (npc->unitWork[4] != 0)
    {
        evtDeleteID(npc->unitWork[4]);
        npc->unitWork[4] = 0;
    }
}

void fn_801FA2F0(NPCEntry * npc);
void fn_801FA30C(NPCEntry * npc, NPCPart * part);
void fn_801FB040(NPCPart * part);
s32 fn_801FB3B0(EvtEntry * script, bool isFirstCall);
BOOL fn_801FB49C(NpcWork1FB908 * work, NPCEntry * npc);
void fn_801FB590(s32 mode, NPCEntry * npc, Vec3 * pos, f32 phase, f32 angle);

void fn_801FA2F0(NPCEntry * npc)
{
    NpcWork1FB908 * work = (NpcWork1FB908 *) npc->unitWork[2];
    npc->flag8 &= ~0x800;
    work->unknown_0x36d8 = 0;
}

void fn_801FA30C(NPCEntry * npc, NPCPart * part)
{
    ((NpcWork1FB908 *) npc->unitWork[2])->unknown_0x36d0 = 1;
    npcDamageMario(npc, part, &part->position, 0, part->attackPower, 0);
}

void fn_801FB040(NPCPart * part)
{
    NPCEntry * npc = part->owner;
    NpcWork1FB908 * work = (NpcWork1FB908 *) npc->unitWork[2];
    if (work != NULL && npc->unitWork[1] != 1)
    {
        if (work->unknown_0x36d8 != 0)
        {
            work->base.x = npc->position.x;
            work->base.y = npc->position.y;
            work->base.z = npc->position.z;
        }
        PSVECAdd(&work->base, &work->offset, &npc->position);
        work->unknown_0x36e8 += 1.0f;
    }
}

// Pulls the player along if they hold the NPC more than 80 units away from its center
s32 fn_801FB3B0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    MarioWork * mario = marioGetPtr();
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (mario->caught.npc == npc && mario->catchType == 1)
    {
        Vec3 delta;
        PSVECSubtract(&npc->position, &npc->unknown_0x2e0, &delta);
        f32 distance = PSVecMag(&delta);
        if (distance > 80.0f)
        {
            distance -= 80.0f;
            f32 limit = 300.0f * npc->deltaSeconds;
            if (distance > limit)
                distance = limit;
            PSVECNormalize(&delta, &delta);
            PSVECScale(&delta, &delta, distance);
            mario->unknown_0x134.x += -delta.x;
            mario->unknown_0x134.z += -delta.z;
        }
    }
    return EVT_RET_CONTINUE;
}

// Returns whether the NPC is outside its area. In 2D, the depth is ignored.
BOOL fn_801FB49C(NpcWork1FB908 * work, NPCEntry * npc)
{
    Vec3 pos;
    pos.x = npc->position.x;
    pos.y = npc->position.y;
    pos.z = npc->position.z;
    if (!npc->flippedTo3d)
    {
        if (pos.x < work->minX)
            return true;
        if (pos.x > work->maxX)
            return true;
        if (pos.y > work->maxY)
            return true;
        return pos.y < work->minY;
    }
    if (pos.x < work->minX)
        return true;
    if (pos.x > work->maxX)
        return true;
    if (pos.y > work->maxY)
        return true;
    if (pos.y < work->minY)
        return true;
    if (pos.z < work->minZ)
        return true;
    return pos.z > work->maxZ;
}

// Moves a point back and forth in a sine wave: along x in mode 0, otherwise across the angle
void fn_801FB590(s32 mode, NPCEntry * npc, Vec3 * pos, f32 phase, f32 angle)
{
    if (mode == 0)
    {
        pos->x += 3.0f * sinf(DEG_TO_RAD(phase));
    }
    else
    {
        Mtx34 rot, trans, mtx;
        f32 shift;
        angle = reviseAngle(angle - 270.0f);
        if (!npc->flippedTo3d)
        {
            PSMTXRotRad(DEG_TO_RAD(angle), rot, 'z');
            shift = 5.0f * sinf(DEG_TO_RAD(phase));
        }
        else
        {
            PSMTXRotRad(DEG_TO_RAD(angle), rot, 'x');
            shift = 5.0f * sinf(DEG_TO_RAD((180.0f + phase)));
        }
        PSMTXIdentity(mtx);
        PSMTXTrans(trans, 0.0f, shift, 0.0f);
        PSMTXConcat(trans, mtx, mtx);
        PSMTXConcat(rot, mtx, mtx);
        f32 dx = mtx[0][3];
        f32 dy = mtx[1][3];
        f32 dz = mtx[2][3];
        pos->x += dx;
        pos->y += dy;
        pos->z += dz;
    }
}

BOOL fn_801B11C4(NPCEntry * npc);
BOOL fn_801B1728(NPCEntry * npc);
BOOL fn_801BD0CC(MarioWork * mario, NPCEntry * npc);
s32 fn_801E2C64(NPCEntry * npc, s32 mode, NPCPart * part, u32 status);
s32 fn_801FC774(EvtEntry * script, bool isFirstCall);
BOOL fn_801FC7CC(NPCEntry * npc);
BOOL fn_801FCB74(NPCEntry * npc);
BOOL fn_801FCBB8(NPCEntry * npc);
s32 fn_801FCE38(EvtEntry * script, bool isFirstCall);
s32 fn_801FD328(EvtEntry * script, bool isFirstCall);
s32 fn_801FD340(EvtEntry * script, bool isFirstCall);
s32 fn_801FD360(EvtEntry * script, bool isFirstCall);
s32 fn_801FD38C(EvtEntry * script, bool isFirstCall);
void fn_801FD3A4(NPCEntry * npc);

s32 fn_801FC774(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1FB908 * work = (NpcWork1FB908 *) npc->unitWork[2];
    work->unknown_0x3534 = work->unknown_0x3540;
    work->unknown_0x3530 = 1.0f;
    work->unknown_0x3538 = 0;
    work->unknown_0x353c = 8;
    return EVT_RET_CONTINUE;
}

// fn_801B11C4, but false without fn_801FC7CC
BOOL fn_801FCB74(NPCEntry * npc)
{
    return !fn_801FC7CC(npc) ? false : fn_801B11C4(npc);
}

// fn_801B1728, but also true without fn_801FC7CC
BOOL fn_801FCBB8(NPCEntry * npc)
{
    return !fn_801FC7CC(npc) ? true : fn_801B1728(npc);
}

// Waits for the time in the work or until unitWork[1] is 2
s32 fn_801FCE38(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1FB908 * work = (NpcWork1FB908 *) npc->unitWork[2];
    if (isFirstCall)
    {
        work->unknown_0x36d0 = 0;
        npc->duration45c = work->unknown_0x36cc;
        npc->elapsed44c = 0.0f;
    }
    if (npc->unitWork[1] == 2)
    {
        npc->duration45c = 0.0f;
        npc->elapsed44c = 0.0f;
        return EVT_RET_CONTINUE;
    }
    else if (npc->duration45c <= npc->elapsed44c)
    {
        work->unknown_0x36cc = 3.0f;
        npc->duration45c = 10.0f;
        npc->elapsed44c = 0.0f;
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_801FD328(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    ((NpcWork1FB908 *) npc->unitWork[2])->unknown_0x36c8 = 1;
    return EVT_RET_CONTINUE;
}

s32 fn_801FD340(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1FB908 * work = (NpcWork1FB908 *) npc->unitWork[2];
    work->unknown_0x36ec = 0.0f;
    work->unknown_0x36d8 = 1;
    return EVT_RET_CONTINUE;
}

s32 fn_801FD360(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1FB908 * work = (NpcWork1FB908 *) npc->unitWork[2];
    work->unknown_0x8 = 0;
    if (npc->unitWork[5] != 0)
        work->unknown_0x8 = 1;
    return EVT_RET_CONTINUE;
}

s32 fn_801FD38C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    ((NpcWork1FB908 *) npc->unitWork[2])->unknown_0x8 = 0;
    return EVT_RET_CONTINUE;
}

void fn_801FD3A4(NPCEntry * npc)
{
    npc->flag8 &= ~0x800;
}

// NOT_DECOMPILED fn_801FA690
// NOT_DECOMPILED fn_801FB0C4

// NOT_DECOMPILED fn_801FBFC0

// NOT_DECOMPILED fn_801FC3CC

// NOT_DECOMPILED fn_801FC7CC
// NOT_DECOMPILED fn_801FCBFC
// NOT_DECOMPILED fn_801FCEBC

s32 fn_801E2D1C(Vec3 * a, Vec3 * b, f32 * out1, f32 * out2);
void fn_801FBFC0(Vec3 * direction, Vec3 * target, Vec3 * out, f32 maxAngle);
f32 fn_801FC244(NPCEntry * npc);
s32 fn_801FC634(EvtEntry * script, bool isFirstCall);
s32 fn_801FBDC8(EvtEntry * script, bool isFirstCall);

void fn_801FB6EC(NPCEntry * npc);
// NOT_DECOMPILED fn_801FB6EC

f32 fn_801FC244(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    NpcWork1FB908 * work = (NpcWork1FB908 *) npc->unitWork[2];
    Vec3 direction = {0.0f, 0.0f, 0.0f};
    if (npc->deltaSeconds <= 0.0f)
        return work->angleXY;

    Vec3 target;
    target.x = mario->position.x;
    target.y = mario->position.y;
    target.z = mario->position.z;
    target.y += 20.0f;
    PSVECSubtract(&target, &npc->position, &target);
    target.z = 0.0f;
    if (PSVecMag(&target) <= 0.0f)
        return work->angleXY;
    PSVECNormalize(&target, &target);

    direction.x = 10.0f * sinf(DEG_TO_RAD(work->angleXY));
    direction.y = 10.0f * -cosf(DEG_TO_RAD(work->angleXY));
    if (PSVecMag(&direction) <= 0.0f)
        return angleABf(npc->position.x, npc->position.y, mario->position.x, mario->position.y);
    PSVECNormalize(&direction, &direction);

    Vec3 out;
    fn_801FBFC0(&direction, &target, &out, 90.0f * npc->deltaSeconds);
    return angleABf(0.0f, 0.0f, out.x, out.y);
}

static inline void turnTowardMario(NPCEntry * npc, NpcWork1FB908 * work, MarioWork * mario)
{
    fn_801E2D1C(&npc->position, &mario->position, &work->angleZ, &work->angleXY);
    npc->duration45c = 1.5f;
    npc->elapsed44c = 0.0f;
}

s32 fn_801FC634(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1FB908 * work = (NpcWork1FB908 *) npc->unitWork[2];
    MarioWork * mario = marioGetPtr();
    if (isFirstCall)
    {
        work->unknown_0x8 = 1;
        npc->duration45c = 0.1f;
        npc->elapsed44c = 0.0f;
        work->targetSpeed = work->unknown_0x3660;
    }
    work->speed += 0.1f;
    if (work->speed >= work->targetSpeed)
        work->speed = work->targetSpeed;
    if (!npc->flippedTo3d)
    {
        work->angleXY = fn_801FC244(npc);
    }
    else if (npc->duration45c <= npc->elapsed44c)
    {
        turnTowardMario(npc, work, mario);
    }
    else if (npc->unknown_0x408 != NULL || npc->unknown_0x410 != 0 || npc->unknown_0x40c != NULL)
    {
        turnTowardMario(npc, work, mario);
    }
    fn_801FB6EC(npc);
    return EVT_RET_BLOCK_WEAK;
}

s32 fn_801FBDC8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1FB908 * work = (NpcWork1FB908 *) npc->unitWork[2];
    s32 i;
    for (i = 0; i < POSITION_COUNT; i++)
    {
        work->positions[i].x = npc->position.x;
        work->positions[i].y = npc->position.y;
        work->positions[i].z = npc->position.z;
        work->unknown_0x1ff0[i] = 0.0f;
        work->unknown_0x2a90[i] = 0.0f;
    }
    for (i = 2; i < 17; i++)
    {
        NPCPart * part = npcGetPartById(npc, i);
        part->position.x = npc->position.x;
        part->position.y = npc->position.y;
        part->position.z = npc->position.z;
        part->hitFlags &= ~0x80000000;
        part->flag2c &= ~6;
        part->m_Anim.flags &= ~0x80;
    }
    work->unknown_0x3534 = work->unknown_0x3540;
    work->unknown_0x3530 = 30.0f;
    work->unknown_0x3538 = 0;
    work->unknown_0x353c = 4;
    return EVT_RET_CONTINUE;
}

BOOL fn_80067810(f32 x, f32 y, f32 z);
void fn_801FA32C(NPCPart * part, Unk updateArg);

// Lets the parts 2 to 16 follow the path of the NPC. The path is saved in ring buffers.
void fn_801FA32C(NPCPart * part, Unk updateArg)
{
    NPCEntry * npc = part->owner;
    NpcWork1FB908 * work = (NpcWork1FB908 *) npc->unitWork[2];
    if (work == NULL)
        return;

    if (work->unknown_0x353c != 0)
    {
        work->unknown_0x3540 =
            (s32) intplGetValue(INTPL_MODE_LINEAR, work->unknown_0x3534, work->unknown_0x3530,
                          work->unknown_0x3538, work->unknown_0x353c);
        work->unknown_0x3538++;
        if (work->unknown_0x3538 > work->unknown_0x353c)
            work->unknown_0x353c = 0;
    }
    fn_801C14D8(part, updateArg);
    if (work->unknown_0x8 != 0)
    {
        s32 head = work->unknown_0xc;
        work->positions[head].x = npc->position.x;
        work->positions[head].y = npc->position.y;
        work->positions[head].z = npc->position.z;
        work->unknown_0x2a90[head] = work->phase;
        if (!npc->flippedTo3d)
            work->unknown_0x1ff0[head] = npc->m_Anim.rotation.z;
        else
            work->unknown_0x1ff0[head] = npc->m_Anim.rotation.x;
    }

    for (s32 i = 2; i < 17; i++)
    {
        NPCPart * follower = npcGetPartById(npc, i);
        work->partOffsets[i] = (i - 1) * work->unknown_0x3540;
        s32 index = work->unknown_0xc + work->partOffsets[i];
        if (index < 0)
            index += POSITION_COUNT;
        if (index >= POSITION_COUNT)
            index -= POSITION_COUNT;

        if (!npc->flippedTo3d)
            follower->m_Anim.rotation.z = work->unknown_0x1ff0[index];
        else
            follower->m_Anim.rotation.x = work->unknown_0x1ff0[index];
        follower->position.x = work->positions[index].x;
        follower->position.y = work->positions[index].y;
        follower->position.z = work->positions[index].z;
        if (!npc->flippedTo3d)
        {
            follower->position.x +=
                5.0f * sinf(DEG_TO_RAD(reviseAngle(work->displayAngle - 180.0f)));
            follower->position.y +=
                5.0f * -cosf(DEG_TO_RAD(reviseAngle(work->displayAngle - 180.0f)));
        }
        else
        {
            follower->position.z -=
                5.0f * sinf(DEG_TO_RAD(reviseAngle(work->displayAngle - 180.0f)));
            follower->position.y +=
                5.0f * -cosf(DEG_TO_RAD(reviseAngle(work->displayAngle - 180.0f)));
        }
        if (!npc->flippedTo3d)
            follower->position.z -= 0.2f * i + 0.5f;
        else
            follower->position.x += 0.2f * i;
        fn_801FB590(1, npc, &follower->position, work->unknown_0x2a90[index],
                    work->unknown_0x1ff0[index]);
    }

    if (work->unknown_0x8 != 0)
    {
        work->unknown_0xc--;
        if (work->unknown_0xc < 0)
            work->unknown_0xc = POSITION_COUNT - 1;
    }
}
void fn_801FA690(NPCPart * part, bool isFirstCall);
s32 fn_801FB0C8(EvtEntry * script, bool isFirstCall);

s32 fn_801FB0C8(EvtEntry * script, bool isFirstCall)
{
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1FB908 * work = (NpcWork1FB908 *) npc->unitWork[2];
    NPCPart * part = npcGetPartById(npc, work->firstPart);
    switch (npc->unitWork[1])
    {
        case 1:
            fn_801FA32C(part, isFirstCall);
            break;
        case 2:
            fn_801FA690(part, isFirstCall);
            break;
        case 3:
            fn_801FA690(part, isFirstCall);
            break;
    }

    if (npc->unitWork[1] == 3)
    {
        BOOL first = fn_80067810(npc->position.x, npc->position.y, npc->position.z);
        BOOL second = fn_80067810(npc->unknown_0x2e0.x, npc->unknown_0x2e0.y, npc->unknown_0x2e0.z);
        if (first && second)
            work->unknown_0x36dc = 1;
        else
            work->unknown_0x36dc = 0;
        if (work->unknown_0x36dc == 0)
        {
            work->alphaF -= 2.0f;
            if (work->alphaF < 0.0f)
                work->alphaF = 0.0f;
        }
        else
        {
            work->alphaF += 2.0f;
            if (work->alphaF > 255.0f)
                work->alphaF = 255.0f;
        }
        if (work->unknown_0x36d8 != 0)
            work->alphaF = 255.0f;
        work->alpha = (u8) work->alphaF;
        npc->m_Anim.color.a = work->alpha;
        if (work->alpha != 255)
            part->flag2c |= 6;
        else
            part->flag2c &= ~6;
    }

    if (script->lw[0] == 0)
    {
        work->displayAngle = work->angle;
        script->lw[0] = 1;
    }
    f32 difference = compAngle(work->angle, work->displayAngle);
    if (difference > 0.0f)
    {
        work->displayAngle -= 5.0f;
        if (compAngle(work->angle, work->displayAngle) < 0.0f)
            work->displayAngle = work->angle;
    }
    else if (difference < 0.0f)
    {
        work->displayAngle += 5.0f;
        if (compAngle(work->angle, work->displayAngle) >= 0.0f)
            work->displayAngle = work->angle;
    }

    npc->m_Anim.unknown_0x4c.x = 0.0f;
    npc->m_Anim.unknown_0x4c.y = -10.0f;
    npc->m_Anim.unknown_0x4c.z = 0.0f;
    npc->m_Anim.pivotPoint.y = 0.0f;
    f32 rotation = reviseAngle(180.0f + work->displayAngle);
    if (work->unknown_0x8 != 0)
    {
        if (npc->unitWork[1] == 1)
            work->phase = reviseAngle(1.33f + work->phase);
        else
            work->phase = reviseAngle(4.0f + work->phase);
    }
    fn_801FB590(0, npc, &npc->m_Anim.unknown_0x4c, work->phase, 0.0f);
    if (!npc->flippedTo3d)
    {
        npc->m_Anim.rotation.x = 0.0f;
        npc->m_Anim.rotation.z = rotation;
    }
    else
    {
        npc->m_Anim.rotation.x = rotation;
        npc->m_Anim.rotation.z = 0.0f;
    }
    return EVT_RET_CONTINUE;
}

s32 fn_801FB908(EvtEntry * script, bool isFirstCall);

s32 fn_801FB908(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork1FB908 * work = (NpcWork1FB908 *) __memAlloc(HEAP_MAP, sizeof(NpcWork1FB908));
    npc->unitWork[2] = (s32) work;
    memset(work, 0, sizeof(*work));
    work->unknown_0xc = 30;
    s32 i;
    for (i = 0; i < POSITION_COUNT; i++)
    {
        work->positions[i].x = npc->position.x;
        work->positions[i].y = npc->position.y;
        work->positions[i].z = npc->position.z;
    }
    work->unknown_0x3534 = 0.0f;
    work->unknown_0x3530 = 0.0f;
    work->unknown_0x3538 = 0;
    work->unknown_0x353c = 0;
    work->unknown_0x3540 = 30;
    for (i = 1; i < 17; i++)
    {
        npcGetPartById(npc, i); // the original doesn't use the result
        work->partOffsets[i] = i * 30;
    }

    work->minX = npc->position.x - 200.0f;
    work->maxX = 200.0f + npc->position.x;
    work->maxY = 100.0f + npc->position.y;
    work->minY = npc->position.y - 100.0f;
    work->minZ = npc->position.z - 100.0f;
    work->maxZ = 100.0f + npc->position.z;
    work->angle = 0.0f;
    work->phase = 0.0f;
    work->angleXY = irand(359);
    work->angleZ = irand(359);
    work->lastPosition.x = npc->position.x;
    work->lastPosition.y = npc->position.y;
    work->lastPosition.z = npc->position.z;
    work->reference.x = npc->unknown_0x2e0.x;
    work->reference.y = npc->unknown_0x2e0.y;
    work->reference.z = npc->unknown_0x2e0.z;
    work->alpha = 255;
    work->alphaF = 255.0f;
    work->unknown_0x36c0 = 150.0f;

    if (npc->unitWork[1] == 1)
    {
        work->firstPart = 1;
        work->endPart = 17;
    }
    else
    {
        work->firstPart = 1;
        work->endPart = 9;
    }

    // Moves the NPC away from its start position, in the direction given by unitWork[0]
    if (npc->unitWork[1] != 1)
    {
        work->unknown_0x36e8 = 0.0f;
        work->unknown_0x36ec = 0.0f;
        work->unknown_0x36cc = 1.0f;
        work->unknown_0x36c4 = 60.0f;
        switch (npc->unitWork[0])
        {
            case 0:
                work->reference.y += work->unknown_0x36c4;
                npc->position.y += work->unknown_0x36c4;
                break;
            case 1:
                work->reference.y -= work->unknown_0x36c4;
                npc->position.y -= work->unknown_0x36c4;
                break;
            case 2:
                if (!npc->flippedTo3d)
                {
                    work->reference.x += work->unknown_0x36c4;
                    npc->position.x += work->unknown_0x36c4;
                }
                else
                {
                    work->reference.z += work->unknown_0x36c4;
                    npc->position.z += work->unknown_0x36c4;
                }
                break;
            case 3:
                if (!npc->flippedTo3d)
                {
                    work->reference.x -= work->unknown_0x36c4;
                    npc->position.x -= work->unknown_0x36c4;
                }
                else
                {
                    work->reference.z -= work->unknown_0x36c4;
                    npc->position.z -= work->unknown_0x36c4;
                }
                break;
        }
    }

    switch (npc->unitWork[1])
    {
        case 1:
            work->unknown_0x365c = 15.0f;
            work->unknown_0x3660 = 35.0f;
            break;
        case 2:
            work->unknown_0x365c = 30.0f;
            work->unknown_0x3660 = 50.0f;
            break;
        case 3:
            work->unknown_0x365c = 25.0f;
            work->unknown_0x3660 = 25.0f;
            break;
    }
    work->speed = work->targetSpeed = work->unknown_0x365c;
    work->offset = (Vec3) {0.0f, 0.0f, 0.0f};
    work->base.x = npc->position.x;
    work->base.y = npc->position.y;
    work->base.z = npc->position.z;
    for (i = work->firstPart + 1; i < work->endPart; i++)
        npcGetPartById(npc, i)->flag2c |= 0x1000000;
    return EVT_RET_CONTINUE;
}

}
