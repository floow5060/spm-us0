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
        case 1000:
            break;
        default:
            break;
    }
    return EVT_RET_CONTINUE;
}

BOOL fn_8021BA5C(NPCEntry * npc);

BOOL fn_8021BA5C(NPCEntry * npc)
{
    NpcWork21657C * work = (NpcWork21657C *) npc->unitWork[0];
    if (work == NULL)
        return true;
    return work->records[0].unknown_0x0 == 0;
}

// NOT_DECOMPILED fn_80216E0C
// NOT_DECOMPILED fn_802174A8
// NOT_DECOMPILED fn_80217BC8
// NOT_DECOMPILED fn_80218050
// NOT_DECOMPILED fn_80218790
// NOT_DECOMPILED fn_80218C38
// NOT_DECOMPILED fn_8021925C
// NOT_DECOMPILED fn_8021970C
// NOT_DECOMPILED fn_80219D58
// NOT_DECOMPILED fn_8021A59C

}
