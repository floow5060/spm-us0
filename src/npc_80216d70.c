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
#include <spm/evt_npc.h>
#include <spm/spmario.h>
#include <spm/npc_802160d0.h>
#include <evt_cmd.h>

extern "C" {

void fn_80216D38(NPCEntry * npc, NPCPart * part, Vec3 * pos);
void fn_80216D3C(NPCEntry * npc);
s32 fn_80216D70(EvtEntry * script, bool isFirstCall);
s32 fn_8021B8C4(EvtEntry * script, bool isFirstCall);
f32 fn_801B1548();
BOOL fn_802174A8(NPCEntry * npc, HitCheckQuery * out, s32 param_3);
BOOL fn_80218050(NPCEntry * npc, HitCheckQuery * out, s32 param_3);
BOOL fn_80218C38(NPCEntry * npc, HitCheckQuery * out, s32 param_3);
BOOL fn_8021970C(NPCEntry * npc, HitCheckQuery * out, s32 param_3);
void fn_8021A208(NPCEntry * npc);
s32 fn_8021A3C8(NPCEntry * npc);
s32 fn_8021A4E0(NPCEntry * npc);

s32 fn_80216D70(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NpcWork21657C * work;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    work = (NpcWork21657C *) __memAlloc(HEAP_MAP, sizeof(NpcWork21657C));
    npc->unitWork[0] = (s32) work;
    memset(work, 0, sizeof(NpcWork21657C));
    work->unknown_0x20.x = npc->position.x;
    work->unknown_0x20.y = npc->position.y;
    work->unknown_0x20.z = npc->position.z;
    work->unknown_0xc = 1000;
    work->unknown_0x14.x = 22.0f;
    work->unknown_0x14.y = 22.0f;
    work->unknown_0x14.z = 22.0f;
    npc->unknown_0x69c = fn_80216D38;
    npc->unknown_0x6a0 = fn_80216D3C;
    return EVT_RET_CONTINUE;
}

// Try the four surfaces in order, starting with the direction given by gravity.
void fn_8021A208(NPCEntry * npc)
{
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    BOOL found;
    s32 i, direction;
    if (!npc->flippedTo3d)
    {
        if (work->gravRotation == 0.0f)
            direction = 0;
        else if (work->gravRotation == 180.0f)
            direction = 1;
        else if (work->gravRotation == 270.0f)
            direction = 2;
        else
            direction = 3;
    }
    else
    {
        if (work->gravRotation == 0.0f)
            direction = 0;
        else if (work->gravRotation == 180.0f)
            direction = 1;
        else if (work->gravRotation == 270.0f)
            direction = 0;
        else
            direction = 1;
    }

    HitCheckQuery query;
    for (i = 0; i < 4; i++)
    {
        found = false;
        switch (direction)
        {
            case 0:
                if (fn_802174A8(npc, &query, 0))
                {
                    work->unknown_0xc = 0;
                    found = true;
                }
                break;
            case 1:
                if (fn_80218050(npc, &query, 0))
                {
                    work->unknown_0xc = 1;
                    found = true;
                }
                break;
            case 2:
                if (fn_80218C38(npc, &query, 0))
                {
                    work->unknown_0xc = 2;
                    found = true;
                }
                break;
            case 3:
                if (fn_8021970C(npc, &query, 0))
                {
                    work->unknown_0xc = 3;
                    found = true;
                }
                break;
        }
        if (found == true)
            return;
        direction++;
        if (direction == 4)
            direction = 0;
    }
    work->unknown_0xc = 1000;
}

// Compare the player and NPC positions along the current movement axis.
s32 fn_8021A3C8(NPCEntry * npc)
{
    MarioWork * mario = marioGetPtr();
    s32 result = 0;
    switch (marioGetGravity())
    {
        case MARIO_GRAVITY_DOWN:
            if (!npc->flippedTo3d)
            {
                if (npc->position.x > mario->position.x)
                    result = 1;
            }
            else if (npc->position.z > mario->position.z)
            {
                result = 1;
            }
            break;
        case MARIO_GRAVITY_UP:
            if (!npc->flippedTo3d)
            {
                if (npc->position.x < mario->position.x)
                    result = 1;
            }
            else if (npc->position.z < mario->position.z)
            {
                result = 1;
            }
            break;
        case MARIO_GRAVITY_RIGHT:
            if (npc->position.y > mario->position.y)
                result = 1;
            break;
        case MARIO_GRAVITY_LEFT:
            if (npc->position.y < mario->position.y)
                result = 1;
            break;
    }
    return result;
}

s32 fn_8021A4E0(NPCEntry * npc)
{
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    marioGetPtr(); // the original doesn't use the result
    f32 angle = reviseAngle(work->angle + fn_801B1548());
    s32 side = fn_8021A3C8(npc);
    if (angle == 180.0f)
        return 0;
    if (angle == 0.0f)
        return 0;
    if (angle == 90.0f)
    {
        if (side == 0)
            return 1;
    }
    else if (side == 1)
        return 1;
    return 0;
}

s32 fn_8021B8A0(EvtEntry * script, bool isFirstCall);

s32 fn_8021B8A0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    work->unknown_0xc = 1000;
    npc->m_Anim.flags &= ~0x100000;
    return EVT_RET_CONTINUE;
}

// Turns the model so that it stands on a surface with the given angle
static inline void setModelAngle(NPCEntry * npc, NpcWork21657C * work, f32 angle)
{
    if (!npc->flippedTo3d)
    {
        npc->m_Anim.unknown_0xcc = 3;
        npc->m_Anim.rotation.z = reviseAngle(angle);
    }
    else
    {
        npc->m_Anim.unknown_0xcc = 2;
        npc->m_Anim.rotation.z = work->gravRotation;
        npc->m_Anim.rotation.x = reviseAngle(-angle);
    }
}

static inline void faceSurface(NPCEntry * npc, NpcWork21657C * work)
{
    switch (work->unknown_0xc)
    {
        case 0:
            setModelAngle(npc, work, 0.0f);
            break;
        case 1:
            setModelAngle(npc, work, 180.0f);
            break;
        case 2:
            setModelAngle(npc, work, 270.0f);
            break;
        case 3:
            setModelAngle(npc, work, 90.0f);
            break;
        case 4:
        case 1000:
            break;
        default:
            break;
    }
}

s32 fn_8021B8C4(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    if (npc->lastAttackedDamageType == 37)
    {
        npc->gravRotation = fn_801B1548();
        npc->unitWork[6] = 1;
        return EVT_RET_CONTINUE;
    }
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    faceSurface(npc, work);
    return EVT_RET_CONTINUE;
}

BOOL fn_8021BA5C(NPCEntry * npc);

BOOL fn_8021BA5C(NPCEntry * npc)
{
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    if (work == NULL)
        return true;
    return work->records[0].hit == NULL;
}

static inline void setSurfaceDirection(NPCEntry * npc, NpcWork21657C * work, bool reverse)
{
    switch (work->unknown_0xc)
    {
        case 1000:
            work->angle = 270.0f;
            work->unknown_0x0 = 1;
            work->unknown_0x4 = 0;
            break;
        case 0:
            setModelAngle(npc, (NpcWork21657C *) npc->unitWork[0], 0.0f);
            work->angle = reverse ? 270.0f : 90.0f;
            work->unknown_0x0 = 0;
            work->unknown_0x4 = 0;
            break;
        case 1:
            setModelAngle(npc, (NpcWork21657C *) npc->unitWork[0], 180.0f);
            work->angle = reverse ? 90.0f : 270.0f;
            if (!reverse)
                work->unknown_0x0 = 0;
            work->unknown_0x4 = 100;
            break;
        case 2:
            setModelAngle(npc, (NpcWork21657C *) npc->unitWork[0], 270.0f);
            work->angle = reverse ? 0.0f : 180.0f;
            work->unknown_0x0 = 0;
            work->unknown_0x4 = 200;
            break;
        case 3:
            setModelAngle(npc, (NpcWork21657C *) npc->unitWork[0], 90.0f);
            work->angle = reverse ? 180.0f : 0.0f;
            work->unknown_0x0 = 0;
            work->unknown_0x4 = 300;
            break;
    }
}

s32 fn_80216E0C(EvtEntry * script, bool isFirstCall);

s32 fn_80216E0C(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NpcWork21657C * work;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    work = (NpcWork21657C *) npc->unitWork[0];
    if (work->unknown_0xc != 1000U)
    {
        faceSurface(npc, work);
        return EVT_RET_CONTINUE;
    }

    work->gravRotation = npc->gravRotation;
    npc->gravRotation = 0.0f;
    npc->m_Anim.flags |= 0x100000;
    if (work->gravRotation == 90.0f)
    {
        npc->position.x -= work->unknown_0x14.x / 2.0f;
        npc->position.y -= work->unknown_0x14.y / 2.0f;
    }
    else if (work->gravRotation == 180.0f)
        npc->position.y -= work->unknown_0x14.y;
    else if (work->gravRotation == 270.0f)
    {
        npc->position.x += work->unknown_0x14.x / 2.0f;
        npc->position.y -= work->unknown_0x14.y / 2.0f;
    }
    npc->elapsedTicks = 0;
    npc->moveElapsed = 0.0f;
    npc->flag8 &= ~8;
    npc->m_Anim.pivotPoint.x = 0.0f;
    npc->m_Anim.pivotPoint.y = work->unknown_0x14.x / 2.0f;
    npc->m_Anim.pivotPoint.z = 0.0f;
    work->unknown_0x0 = 0;
    work->unknown_0x4 = 0;
    work->unknown_0x8 = 0;
    work->timeRate = 0.0f;
    work->unknown_0x80 = 1;
    work->movementHit = NULL;
    switch (npc->unitWork[1])
    {
        case 0:
            work->timeRate = 1.5f;
            break;
        case 1:
            work->timeRate = 0.75f;
            break;
        case 2:
            work->timeRate = 1.5f;
            break;
        case 3:
            work->timeRate = 3.0f;
            break;
    }
    work->speed = work->unknown_0x64 = work->timeRate * 40.0f;
    animPoseSetLocalTimeRate(npc->m_Anim.m_nPoseId, work->timeRate);
    fn_8021A208(npc);
    if (npc->axisMovementUnit == -1)
        setSurfaceDirection(npc, work, true);
    else
        setSurfaceDirection(npc, work, false);
    return EVT_RET_CONTINUE;
}


static inline BOOL usesVerticalAxis(NPCEntry * npc, NpcWork21657C * work)
{
    if (npc->flippedTo3d == 1 && (work->gravRotation == 90.0f || work->gravRotation == 270.0f))
        return false;
    return true;
}

static inline void setRayOrigin(HitCheckQuery * query, Vec3 * pos, NpcWork21657C * work, BOOL vertical)
{
    query->targetPos = *pos;
    if (!vertical)
        query->targetPos.x -= work->unknown_0x14.y / 2.0f;
}

// Only shorter rays update the output. The work record keeps the last non-null hit.
static inline HitObj * checkSurface(HitCheckQuery * query, f32 distance, HitCheckQuery * out, BOOL * found)
{
    HitObj * hit = hitCheckVecFilter(query, fn_802167EC);
    if (hit != NULL && distance > query->targetDistance)
    {
        *found = true;
        *out = *query;
    }
    return hit;
}

static inline void saveSurfaceHit(NpcWork21657C * work, HitObj * first, HitObj * second, HitObj * third)
{
    if (first != NULL)
        work->surfaceHit = first;
    if (second != NULL)
        work->surfaceHit = second;
    if (third != NULL)
        work->surfaceHit = third;
}

BOOL fn_802174A8(NPCEntry * npc, HitCheckQuery * out, s32 fromCenter)
{
    HitCheckQuery query;
    Vec3 pos = npc->position;
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    BOOL vertical = usesVerticalAxis(npc, work);
    work->surfaceHit = NULL;
    f32 distance = 6.0f;

    setRayOrigin(&query, &pos, work, vertical);
    if (vertical)
        query.targetPos.y += 1.0f;
    else
        query.targetPos.x += 1.0f;
    if (fromCenter == 1)
    {
        setRayOrigin(&query, &pos, work, vertical);
        if (vertical)
            query.targetPos.y += work->unknown_0x14.y / 2.0f;
        else
            query.targetPos.x += work->unknown_0x14.y / 2.0f;
        distance = work->unknown_0x14.y / 2.0f + 2.0f;
    }
    query.targetDistance = distance;
    if (vertical)
        query.targetDir = (Vec3) {0.0f, -1.0f, 0.0f};
    else
        query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
    query.userWork = npc;
    BOOL found = false;
    HitObj * center = checkSurface(&query, distance, out, &found);

    setRayOrigin(&query, &pos, work, vertical);
    if (!npc->flippedTo3d)
        query.targetPos.x -= work->unknown_0x14.x / 2.0f;
    else
        query.targetPos.z -= work->unknown_0x14.x / 2.0f;
    if (vertical)
        query.targetPos.y += 1.0f;
    else
        query.targetPos.x += 1.0f;
    if (fromCenter == 1)
    {
        setRayOrigin(&query, &pos, work, vertical);
        if (!npc->flippedTo3d)
            query.targetPos.x -= work->unknown_0x14.x / 2.0f - 1.0f;
        else
            query.targetPos.z -= work->unknown_0x14.x / 2.0f - 1.0f;
        if (vertical)
            query.targetPos.y += work->unknown_0x14.y / 2.0f;
        else
            query.targetPos.x += work->unknown_0x14.y / 2.0f;
    }
    query.targetDistance = distance;
    HitObj * left = checkSurface(&query, distance, out, &found);

    setRayOrigin(&query, &pos, work, vertical);
    if (!npc->flippedTo3d)
        query.targetPos.x += work->unknown_0x14.x / 2.0f;
    else
        query.targetPos.z += work->unknown_0x14.x / 2.0f;
    if (vertical)
        query.targetPos.y += 1.0f;
    else
        query.targetPos.x += 1.0f;
    if (fromCenter == 1)
    {
        setRayOrigin(&query, &pos, work, vertical);
        if (!npc->flippedTo3d)
            query.targetPos.x += work->unknown_0x14.x / 2.0f - 1.0f;
        else
            query.targetPos.z += work->unknown_0x14.x / 2.0f - 1.0f;
        if (vertical)
            query.targetPos.y += work->unknown_0x14.y / 2.0f;
        else
            query.targetPos.x += work->unknown_0x14.y / 2.0f;
    }
    query.targetDistance = distance;
    HitObj * right = checkSurface(&query, distance, out, &found);

    if (found)
    {
        if (fromCenter == 1)
        {
            if (vertical)
                out->targetPos.y -= work->unknown_0x14.y / 2.0f;
            else
                out->targetPos.x -= work->unknown_0x14.y / 2.0f;
        }
        saveSurfaceHit(work, center, left, right);
        return true;
    }
    return false;
}


s32 fn_80217BC8(NPCEntry * npc, HitCheckQuery * out);

s32 fn_80217BC8(NPCEntry * npc, HitCheckQuery * out)
{
    HitCheckQuery query;
    Vec3 pos = npc->position;
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    BOOL vertical = usesVerticalAxis(npc, work);
    if (!npc->flippedTo3d)
        work->axes = 5;
    else
        work->axes = 6;

    f32 distance = work->unknown_0x14.x / 2.0f + 5.0f;
    setRayOrigin(&query, &pos, work, vertical);
    if (vertical)
        query.targetPos.y -= 5.0f;
    else
        query.targetPos.x -= 5.0f;
    query.userWork = npc;

    HitObj * hit;
    s32 result;
    if (npc->axisMovementUnit == 1)
    {
        query.targetDistance = distance;
        if (!npc->flippedTo3d)
            query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
        else
            query.targetDir = (Vec3) {0.0f, 0.0f, -1.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            result = 1;
            goto found;
        }

        query.targetDistance = distance;
        if (!npc->flippedTo3d)
            query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
        else
            query.targetDir = (Vec3) {0.0f, 0.0f, 1.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            result = 2;
            goto found;
        }
    }
    else
    {
        query.targetDistance = distance;
        if (!npc->flippedTo3d)
            query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
        else
            query.targetDir = (Vec3) {0.0f, 0.0f, 1.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            result = 2;
            goto found;
        }

        query.targetDistance = distance;
        if (!npc->flippedTo3d)
            query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
        else
            query.targetDir = (Vec3) {0.0f, 0.0f, -1.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            result = 1;
            goto found;
        }
    }
    return 0;

found:
    query.hitPos.x -= 0.5f * work->unknown_0x14.x * query.targetDir.x;
    query.hitPos.z -= 0.5f * work->unknown_0x14.x * query.targetDir.z;
    *out = query;
    work->hit = hit;
    return result;
}


BOOL fn_80218050(NPCEntry * npc, HitCheckQuery * out, s32 fromCenter)
{
    HitCheckQuery query;
    Vec3 pos = npc->position;
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    BOOL vertical = usesVerticalAxis(npc, work);
    work->surfaceHit = NULL;
    f32 distance = 6.0f;

    setRayOrigin(&query, &pos, work, vertical);
    if (vertical)
        query.targetPos.y += work->unknown_0x14.y - 1.0f;
    else
        query.targetPos.x += work->unknown_0x14.y - 1.0f;
    if (fromCenter)
    {
        setRayOrigin(&query, &pos, work, vertical);
        distance = work->unknown_0x14.y / 2.0f + 2.0f;
        if (vertical)
            query.targetPos.y += work->unknown_0x14.y / 2.0f;
        else
            query.targetPos.x += work->unknown_0x14.y / 2.0f;
    }
    query.targetDistance = distance;
    if (vertical)
        query.targetDir = (Vec3) {0.0f, 1.0f, 0.0f};
    else
        query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
    query.userWork = npc;
    BOOL found = false;
    HitObj * center = checkSurface(&query, distance, out, &found);

    setRayOrigin(&query, &pos, work, vertical);
    if (!npc->flippedTo3d)
        query.targetPos.x -= work->unknown_0x14.x / 2.0f;
    else
        query.targetPos.z -= work->unknown_0x14.x / 2.0f;
    if (vertical)
        query.targetPos.y += work->unknown_0x14.y - 1.0f;
    else
        query.targetPos.x += work->unknown_0x14.y - 1.0f;
    if (fromCenter)
    {
        setRayOrigin(&query, &pos, work, vertical);
        if (!npc->flippedTo3d)
            query.targetPos.x -= work->unknown_0x14.x / 2.0f - 1.0f;
        else
            query.targetPos.z -= work->unknown_0x14.x / 2.0f - 1.0f;
        if (vertical)
            query.targetPos.y += work->unknown_0x14.y / 2.0f;
        else
            query.targetPos.x += work->unknown_0x14.y / 2.0f;
    }
    query.targetDistance = distance;
    HitObj * left = checkSurface(&query, distance, out, &found);

    setRayOrigin(&query, &pos, work, vertical);
    if (!npc->flippedTo3d)
        query.targetPos.x += work->unknown_0x14.x / 2.0f;
    else
        query.targetPos.z += work->unknown_0x14.x / 2.0f;
    if (vertical)
        query.targetPos.y += work->unknown_0x14.y - 1.0f;
    else
        query.targetPos.x += work->unknown_0x14.y - 1.0f;
    if (fromCenter)
    {
        setRayOrigin(&query, &pos, work, vertical);
        if (!npc->flippedTo3d)
            query.targetPos.x += work->unknown_0x14.x / 2.0f - 1.0f;
        else
            query.targetPos.z += work->unknown_0x14.x / 2.0f - 1.0f;
        if (vertical)
            query.targetPos.y += work->unknown_0x14.y / 2.0f;
        else
            query.targetPos.x += work->unknown_0x14.y / 2.0f;
    }
    query.targetDistance = distance;
    HitObj * right = checkSurface(&query, distance, out, &found);

    if (found)
    {
        if (fromCenter)
        {
            if (vertical)
                out->targetPos.y -= work->unknown_0x14.y / 2.0f;
            else
                out->targetPos.x -= work->unknown_0x14.y / 2.0f;
        }
        saveSurfaceHit(work, center, left, right);
        return true;
    }
    return false;
}


s32 fn_80218790(NPCEntry * npc, HitCheckQuery * out);

s32 fn_80218790(NPCEntry * npc, HitCheckQuery * out)
{
    HitCheckQuery query;
    Vec3 pos = npc->position;
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    BOOL vertical = usesVerticalAxis(npc, work);
    if (!npc->flippedTo3d)
        work->axes = 5;
    else
        work->axes = 6;

    f32 distance = work->unknown_0x14.x / 2.0f + 5.0f;
    setRayOrigin(&query, &pos, work, vertical);
    if (vertical)
        query.targetPos.y += 5.0f + work->unknown_0x14.y;
    else
        query.targetPos.x += 5.0f + work->unknown_0x14.y;
    query.userWork = npc;

    HitObj * hit;
    s32 result;
    if (npc->axisMovementUnit == 1)
    {
        query.targetDistance = distance;
        if (!npc->flippedTo3d)
            query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
        else
            query.targetDir = (Vec3) {0.0f, 0.0f, 1.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            result = 2;
            goto found;
        }

        query.targetDistance = distance;
        if (!npc->flippedTo3d)
            query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
        else
            query.targetDir = (Vec3) {0.0f, 0.0f, -1.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            result = 1;
            goto found;
        }
    }
    else
    {
        query.targetDistance = distance;
        if (!npc->flippedTo3d)
            query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
        else
            query.targetDir = (Vec3) {0.0f, 0.0f, -1.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            result = 1;
            goto found;
        }

        query.targetDistance = distance;
        if (!npc->flippedTo3d)
            query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
        else
            query.targetDir = (Vec3) {0.0f, 0.0f, 1.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            result = 2;
            goto found;
        }
    }
    return 0;

found:
    query.hitPos.x -= 0.5f * work->unknown_0x14.x * query.targetDir.x;
    query.hitPos.z -= 0.5f * work->unknown_0x14.x * query.targetDir.z;
    query.hitPos.y -= work->unknown_0x14.y;
    *out = query;
    work->hit = hit;
    return result;
}


BOOL fn_80218C38(NPCEntry * npc, HitCheckQuery * out, s32 fromCenter)
{
    HitCheckQuery query;
    Vec3 pos = npc->position;
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    BOOL vertical = usesVerticalAxis(npc, work);
    work->surfaceHit = NULL;
    f32 distance = 7.0f;
    if (fromCenter)
        distance = work->unknown_0x14.x / 2.0f + 2.0f;
    BOOL found = false;

    query.targetPos = pos;
    if (vertical)
        query.targetPos.y += 1.0f;
    else
        query.targetPos.x += 1.0f;
    if (!fromCenter)
    {
        if (!npc->flippedTo3d)
            query.targetPos.x -= work->unknown_0x14.x / 2.0f - 2.0f;
        else
            query.targetPos.z -= work->unknown_0x14.x / 2.0f - 2.0f;
    }
    query.targetDistance = distance;
    if (!npc->flippedTo3d)
        query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
    else
        query.targetDir = (Vec3) {0.0f, 0.0f, -1.0f};
    query.userWork = npc;
    HitObj * low = checkSurface(&query, distance, out, &found);

    query.targetPos = pos;
    if (vertical)
        query.targetPos.y += work->unknown_0x14.y / 2.0f;
    else
        query.targetPos.x += work->unknown_0x14.y / 2.0f;
    if (!fromCenter)
    {
        if (!npc->flippedTo3d)
            query.targetPos.x -= work->unknown_0x14.x / 2.0f - 2.0f;
        else
            query.targetPos.z -= work->unknown_0x14.x / 2.0f - 2.0f;
    }
    query.targetDistance = distance;
    if (!npc->flippedTo3d)
        query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
    else
        query.targetDir = (Vec3) {0.0f, 0.0f, -1.0f};
    HitObj * middle = checkSurface(&query, distance, out, &found);

    query.targetPos = pos;
    query.targetPos.y += work->unknown_0x14.y - 1.0f;
    if (!fromCenter)
    {
        if (!npc->flippedTo3d)
            query.targetPos.x -= work->unknown_0x14.x / 2.0f - 2.0f;
        else
            query.targetPos.z -= work->unknown_0x14.x / 2.0f - 2.0f;
    }
    query.targetDistance = distance;
    if (!npc->flippedTo3d)
        query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
    else
        query.targetDir = (Vec3) {0.0f, 0.0f, -1.0f};
    HitObj * high = checkSurface(&query, distance, out, &found);

    if (found)
    {
        saveSurfaceHit(work, low, middle, high);
        return true;
    }
    return false;
}


s32 fn_8021925C(NPCEntry * npc, HitCheckQuery * out);

s32 fn_8021925C(NPCEntry * npc, HitCheckQuery * out)
{
    HitCheckQuery query;
    Vec3 pos = npc->position;
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    BOOL vertical = usesVerticalAxis(npc, work);
    if (!npc->flippedTo3d)
        work->axes = 3;
    else
        work->axes = 4;

    f32 distance = work->unknown_0x14.y / 2.0f + 5.0f;
    query.targetPos = pos;
    if (!npc->flippedTo3d)
        query.targetPos.x -= work->unknown_0x14.x / 2.0f + 5.0f;
    else
        query.targetPos.z -= work->unknown_0x14.x / 2.0f + 5.0f;
    if (vertical)
        query.targetPos.y += work->unknown_0x14.y / 2.0f;
    else
        query.targetPos.x += work->unknown_0x14.y / 2.0f;
    query.userWork = npc;

    HitObj * hit;
    s32 result;
    if (npc->axisMovementUnit == 1)
    {
        query.targetDistance = distance;
        if (vertical)
            query.targetDir = (Vec3) {0.0f, 1.0f, 0.0f};
        else
            query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            query.hitPos.y -= work->unknown_0x14.y;
            result = 1;
            goto found;
        }

        query.targetDistance = distance;
        if (vertical)
            query.targetDir = (Vec3) {0.0f, -1.0f, 0.0f};
        else
            query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            query.hitPos.y -= work->unknown_0x14.y;
            result = 2;
            goto found;
        }
    }
    else
    {
        query.targetDistance = distance;
        if (vertical)
            query.targetDir = (Vec3) {0.0f, -1.0f, 0.0f};
        else
            query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            result = 2;
            goto found;
        }

        query.targetDistance = distance;
        if (vertical)
            query.targetDir = (Vec3) {0.0f, 1.0f, 0.0f};
        else
            query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            result = 1;
            goto found;
        }
    }
    return 0;

found:
    if (!npc->flippedTo3d)
        query.hitPos.x += work->unknown_0x14.x / 2.0f;
    else
        query.hitPos.z += work->unknown_0x14.x / 2.0f;
    *out = query;
    work->hit = hit;
    return result;
}


BOOL fn_8021970C(NPCEntry * npc, HitCheckQuery * out, s32 fromCenter)
{
    HitCheckQuery query;
    Vec3 pos = npc->position;
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    BOOL vertical = usesVerticalAxis(npc, work);
    work->surfaceHit = NULL;
    f32 distance = 7.0f;
    if (fromCenter)
        distance = work->unknown_0x14.x / 2.0f + 2.0f;
    BOOL found = false;

    query.targetPos = pos;
    if (vertical)
        query.targetPos.y += 1.0f;
    else
        query.targetPos.x += 1.0f;
    if (!fromCenter)
    {
        if (!npc->flippedTo3d)
            query.targetPos.x += work->unknown_0x14.x / 2.0f - 2.0f;
        else
            query.targetPos.z += work->unknown_0x14.x / 2.0f - 2.0f;
    }
    query.targetDistance = distance;
    if (!npc->flippedTo3d)
        query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
    else
        query.targetDir = (Vec3) {0.0f, 0.0f, 1.0f};
    query.userWork = npc;
    HitObj * low = checkSurface(&query, distance, out, &found);

    query.targetPos = pos;
    if (vertical)
        query.targetPos.y += work->unknown_0x14.y / 2.0f;
    else
        query.targetPos.x += work->unknown_0x14.y / 2.0f;
    if (!fromCenter)
    {
        if (!npc->flippedTo3d)
            query.targetPos.x += work->unknown_0x14.x / 2.0f - 2.0f;
        else
            query.targetPos.z += work->unknown_0x14.x / 2.0f - 2.0f;
    }
    query.targetDistance = distance;
    if (!npc->flippedTo3d)
        query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
    else
        query.targetDir = (Vec3) {0.0f, 0.0f, 1.0f};
    HitObj * middle = checkSurface(&query, distance, out, &found);

    query.targetPos = pos;
    if (vertical)
        query.targetPos.y += work->unknown_0x14.y - 1.0f;
    else
        query.targetPos.x += work->unknown_0x14.y - 1.0f;
    if (!fromCenter)
    {
        if (!npc->flippedTo3d)
            query.targetPos.x += work->unknown_0x14.x / 2.0f - 2.0f;
        else
            query.targetPos.z += work->unknown_0x14.x / 2.0f - 2.0f;
    }
    query.targetDistance = distance;
    if (!npc->flippedTo3d)
        query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
    else
        query.targetDir = (Vec3) {0.0f, 0.0f, 1.0f};
    HitObj * high = checkSurface(&query, distance, out, &found);

    if (found)
    {
        saveSurfaceHit(work, low, middle, high);
        return true;
    }
    return false;
}


s32 fn_80219D58(NPCEntry * npc, HitCheckQuery * out);

s32 fn_80219D58(NPCEntry * npc, HitCheckQuery * out)
{
    HitCheckQuery query;
    Vec3 pos = npc->position;
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    BOOL vertical = usesVerticalAxis(npc, work);
    if (!npc->flippedTo3d)
        work->axes = 3;
    else
        work->axes = 4;

    f32 distance = work->unknown_0x14.y / 2.0f + 5.0f;
    query.targetPos = pos;
    if (!npc->flippedTo3d)
        query.targetPos.x += work->unknown_0x14.x / 2.0f + 5.0f;
    else
        query.targetPos.z += work->unknown_0x14.x / 2.0f + 5.0f;
    if (vertical)
        query.targetPos.y += work->unknown_0x14.y / 2.0f;
    else
        query.targetPos.x += work->unknown_0x14.y / 2.0f;
    query.userWork = npc;

    HitObj * hit;
    s32 result;
    if (npc->axisMovementUnit == 1)
    {
        query.targetDistance = distance;
        if (vertical)
            query.targetDir = (Vec3) {0.0f, -1.0f, 0.0f};
        else
            query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            result = 2;
            goto found;
        }

        query.targetDistance = distance;
        if (vertical)
            query.targetDir = (Vec3) {0.0f, 1.0f, 0.0f};
        else
            query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            query.hitPos.y -= work->unknown_0x14.y;
            result = 1;
            goto found;
        }
    }
    else
    {
        query.targetDistance = distance;
        if (vertical)
            query.targetDir = (Vec3) {0.0f, 1.0f, 0.0f};
        else
            query.targetDir = (Vec3) {1.0f, 0.0f, 0.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            query.hitPos.y -= work->unknown_0x14.y;
            result = 1;
            goto found;
        }

        query.targetDistance = distance;
        if (vertical)
            query.targetDir = (Vec3) {0.0f, -1.0f, 0.0f};
        else
            query.targetDir = (Vec3) {-1.0f, 0.0f, 0.0f};
        hit = hitCheckVecFilter(&query, fn_802167EC);
        if (hit != NULL)
        {
            result = 2;
            goto found;
        }
    }
    return 0;

found:
    if (!npc->flippedTo3d)
        query.hitPos.x -= work->unknown_0x14.x / 2.0f;
    else
        query.hitPos.z -= work->unknown_0x14.x / 2.0f;
    *out = query;
    work->hit = hit;
    return result;
}

// NOT_DECOMPILED fn_8021A59C

}
