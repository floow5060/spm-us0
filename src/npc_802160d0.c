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

BOOL fn_802160D0(NPCEntry * npc, Vec3 * delta);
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
        work->records[i].unknown_0x0 = 0;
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

// NOT_DECOMPILED fn_802160D0
// NOT_DECOMPILED fn_802168BC

}
