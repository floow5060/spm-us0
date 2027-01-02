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

HitObj * fn_802160D0(NPCEntry * npc, Vec3 * delta);
void fn_8021657C(NPCEntry * npc);
BOOL fn_802167EC(HitCheckQuery * query, HitObj * hit);
s32 fn_802167F0(NPCEntry * npc);
void fn_80216C1C(NPCEntry * npc);

// Splits unknown_0x38 into one step per axis and passes them on one after the other
void fn_8021657C(NPCEntry * npc)
{
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    Vec3 first, second;
    first = (Vec3) {0.0f, 0.0f, 0.0f};
    second = (Vec3) {0.0f, 0.0f, 0.0f};
    switch (work->axes)
    {
        case 0:
            first.x = work->unknown_0x38.x;
            break;
        case 1:
            first.y = work->unknown_0x38.y;
            break;
        case 2:
            first.z = work->unknown_0x38.z;
            break;
        case 3:
            first.x = work->unknown_0x38.x;
            second.y = work->unknown_0x38.y;
            break;
        case 4:
            first.z = work->unknown_0x38.z;
            second.y = work->unknown_0x38.y;
            break;
        case 5:
            first.y = work->unknown_0x38.y;
            second.x = work->unknown_0x38.x;
            break;
        case 6:
            first.y = work->unknown_0x38.y;
            second.z = work->unknown_0x38.z;
            break;
    }
    fn_802160D0(npc, &first);
    fn_802160D0(npc, &second);
}

void fn_802166A0(NPCEntry * npc);

static inline bool usesMapGravity(const char * name)
{
    if (strcmp(name, "sp4_02") == 0)
        return true;
    if (strcmp(name, "sp4_04") == 0)
        return true;
    if (strcmp(name, "sp4_06") == 0)
        return true;
    if (strcmp(name, "sp4_08") == 0)
        return true;
    return false;
}

void fn_802166A0(NPCEntry * npc)
{
    npc->gravRotation = 0.0f;
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    if (usesMapGravity(gp->mapName))
        npc->gravRotation = work->gravRotation;
    npc->flag8 |= 8;
    work->unknown_0x0 = 1;
    work->unknown_0x4 = 0;
    work->unknown_0x8 = 0;
    work->unknown_0xc = 1000;
    for (s32 i = 0; i < 5; i++)
        work->records[i].hit = NULL;
    if (work->angle == 0.0f)
    {
        work->angle = 90.0f;
        npc->axisMovementUnit = 1;
    }
    else if (work->angle == 180.0f)
    {
        work->angle = 270.0f;
        npc->axisMovementUnit = -1;
    }
}

BOOL fn_802167EC(HitCheckQuery * query, HitObj * hit)
{
    return fn_801BBC0C(query, hit);
}

// Returns 1 in ta3_01. In four maps of chapter 4, only NPCs in 3D return 1.
s32 fn_802167F0(NPCEntry * npc)
{
    const char * name = gp->mapName;
    if (strcmp(name, "ta3_01") == 0)
        return 1;
    else if (strcmp(name, "sp4_02") == 0 || strcmp(name, "sp4_04") == 0 ||
             strcmp(name, "sp4_06") == 0 || strcmp(name, "sp4_08") == 0)
        return npc->flippedTo3d == 1;
    else
        return 0;
}

void fn_80216C1C(NPCEntry * npc)
{
    npc->unitWork[4] = 0;
}

// US0 compares Y with Z on both paths when X is not selected.
static inline s32 dominantAxis(const Vec3 * dir)
{
    if (fabsf(dir->x) > fabsf(dir->y))
    {
        if (fabsf(dir->x) > fabsf(dir->z))
            return 0;
        if (fabsf(dir->y) > fabsf(dir->z))
            return 1;
        return 2;
    }
    if (fabsf(dir->y) > fabsf(dir->z))
        return 1;
    return 2;
}

static inline void checkMovementRay(NPCEntry * npc, NpcWork21657C * work, HitCheckQuery * query,
                                    Vec3 * origin, f32 distance, f32 radius, BOOL x, BOOL y, BOOL z,
                                    f32 * nearest, HitObj ** result)
{
    query->targetPos = *origin;
    query->userWork = npc;
    query->targetDistance = distance + radius;
    HitObj * hit = hitCheckVecFilter(query, fn_802167EC);
    if (hit != NULL && *nearest >= query->targetDistance)
    {
        *nearest = query->targetDistance;
        *result = hit;
        if (x)
            npc->position.x = query->hitPos.x - radius * query->targetDir.x;
        if (y)
            npc->position.y = query->hitPos.y - radius * query->targetDir.y - work->unknown_0x14.y / 2.0f;
        if (z)
            npc->position.z = query->hitPos.z - radius * query->targetDir.z;
    }
}

HitObj * fn_802160D0(NPCEntry * npc, Vec3 * delta)
{
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    HitCheckQuery query;
    Vec3 first, middle, last;
    HitObj * result = NULL;
    f32 distance = PSVecMag(delta);
    if (distance == 0.0f)
        return NULL;

    first = middle = last = npc->position;
    PSVECNormalize(delta, &query.targetDir);
    BOOL x, y, z;
    x = y = z = false;
    switch (dominantAxis(&query.targetDir))
    {
        case 0:
            x = true;
            break;
        case 1:
            y = true;
            break;
        case 2:
            z = true;
            break;
    }

    // dominantAxis always selects exactly one of the three axes.
    f32 nearest, radius;
    if (x)
    {
        first.y += 1.0f;
        middle.y += work->unknown_0x14.y / 2.0f;
        last.y += work->unknown_0x14.y - 1.0f;
        radius = work->unknown_0x14.x / 2.0f;
    }
    else if (z)
    {
        first.y += 1.0f;
        middle.y += work->unknown_0x14.y / 2.0f;
        last.y += work->unknown_0x14.y - 1.0f;
        radius = work->unknown_0x14.z / 2.0f;
    }
    else if (y)
    {
        first.y += work->unknown_0x14.y / 2.0f;
        middle.y += work->unknown_0x14.y / 2.0f;
        last.y += work->unknown_0x14.y / 2.0f;
        if (!npc->flippedTo3d)
        {
            first.x += 1.0f - work->unknown_0x14.x / 2.0f;
            last.x += work->unknown_0x14.x / 2.0f - 1.0f;
            radius = work->unknown_0x14.y / 2.0f;
        }
        else
        {
            first.z += 1.0f - work->unknown_0x14.z / 2.0f;
            last.z += work->unknown_0x14.z / 2.0f - 1.0f;
            radius = work->unknown_0x14.y / 2.0f;
        }
    }

    nearest = distance + radius;
    checkMovementRay(npc, work, &query, &first, distance, radius, x, y, z, &nearest, &result);
    checkMovementRay(npc, work, &query, &middle, distance, radius, x, y, z, &nearest, &result);
    checkMovementRay(npc, work, &query, &last, distance, radius, x, y, z, &nearest, &result);
    if (result == NULL)
        PSVECAdd(&npc->position, delta, &npc->position);
    return result;
}

BOOL fn_8021A59C(NPCEntry * npc);
void fn_802168BC(NPCPart * part, Unk updateArg);

static inline void limitStep(f32 * value)
{
    if (*value > 4.0f)
        *value = 4.0f;
    if (*value < -4.0f)
        *value = -4.0f;
}

void fn_802168BC(NPCPart * part, Unk updateArg)
{
    Vec3 step;
    NpcWork21657C * work;
    NPCEntry * npc = part->owner;
    work = (NpcWork21657C *) npc->unitWork[0];
    if (work == NULL)
        return;

    switch (work->unknown_0x0)
    {
        case 0:
        {
            NpcWork21657CRecord * surface = &work->records[0];
            if (npc->unitWork[3] != 0)
            {
                surface->hit = NULL;
                surface->previousHit = NULL;
            }
            work->surfaceDelta = (Vec3) {0.0f, 0.0f, 0.0f};
            // US0 tests both pointers before reading the surface position.
            if (surface->previousHit != NULL && surface->previousHit == surface->hit &&
                surface->hit != NULL)
                PSVECSubtract(&surface->hit->processedPosition, &surface->previousPosition, &work->surfaceDelta);
            surface->previousHit = surface->hit;
            if (surface->hit != NULL)
                surface->previousPosition = surface->hit->processedPosition;
            fn_802160D0(npc, &work->surfaceDelta);

            work->unknown_0x6c.x = 0.0f;
            work->unknown_0x6c.y = 0.0f;
            work->unknown_0x6c.z = 0.0f;
            if (npc->unitWork[4] != 0 && fn_8021A59C(npc) != 1)
            {
                if (!npc->flippedTo3d)
                {
                    step.x = npc->deltaSeconds * (work->speed * (f32) sin(DEG_TO_RAD(work->angle)));
                    step.y = npc->deltaSeconds * (work->speed * -(f32) cos(DEG_TO_RAD(work->angle)));
                    step.z = 0.0f;
                }
                else
                {
                    step.x = 0.0f;
                    step.y = npc->deltaSeconds * (work->speed * -(f32) cos(DEG_TO_RAD(work->angle)));
                    step.z = npc->deltaSeconds * (work->speed * (f32) sin(DEG_TO_RAD(work->angle)));
                    if (work->gravRotation == 90.0f || work->gravRotation == 270.0f)
                    {
                        Mtx34 rotation;
                        PSMTXRotRad(DEG_TO_RAD(work->gravRotation), rotation, 'z');
                        PSMTXMultVecSR(rotation, &step, &step);
                    }
                }
                limitStep(&step.x);
                limitStep(&step.y);
                limitStep(&step.z);
                work->movementHit = fn_802160D0(npc, &step);
                work->unknown_0x20 = npc->position;
            }
            break;
        }
        case 1:
            if (npc->unitWork[4] != 0)
            {
                npc->flag8 |= 8;
                if (!(npc->flag46C & 1) &&
                    (npc->unknown_0x408 != NULL || npc->unknown_0x410 != 0 || npc->unknown_0x40c != NULL))
                {
                    npc->flag8 &= ~8;
                    work->unknown_0x0 = 0;
                    work->unknown_0x4 = 0;
                }
            }
            break;
    }
    fn_801C14D8(part, updateArg);
}

}
