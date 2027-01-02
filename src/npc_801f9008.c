// This unit is not linked into the final DOL.

#include <common.h>
#include <msl/math.h>
#include <spm/npcdrv.h>

extern "C" {

f32 fn_801C28B0(NPCEntry * npc, s32 id);
f32 fn_801C28E8(NPCEntry * npc, s32 id);
void fn_801F9008(NPCPart * part, Unk updateArg);

static inline void advanceAxis(f32 * position, s32 target, f32 step)
{
    if ((f32) fabs(target - *position) <= step)
        *position = (f32) target;
    else if (target > *position)
        *position += step;
    else
        *position -= step;
}

// Follow the preceding part, alternating axes at the stored waypoints.
void fn_801F9008(NPCPart * part, Unk updateArg)
{
    (void) updateArg;
    NPCEntry * npc = part->owner;
    NPCPart * prev = part->prevPart;
    s32 id = part->id;
    if (npc->unitWork[0] == 0)
        return;

    f32 spacing, step, distance;
    step = npc->moveSpeed * npc->deltaSeconds;
    if (step <= 0.001f)
        return;

    Vec3 diff;
    diff.y = prev->position.y - part->position.y;
    if (fabs(diff.y) > 0.5f * fn_801C28E8(part->owner, id))
    {
        if (diff.y > 0.0f)
            part->position.y = prev->position.y - 0.5f * fn_801C28E8(part->owner, id);
        else
            part->position.y = prev->position.y + 0.5f * fn_801C28E8(part->owner, id);
    }
    else if (fabs(diff.y) < step)
        part->position.y = prev->position.y;
    else if (diff.y > 0.0f)
        part->position.y += step;
    else
        part->position.y -= step;

    diff.x = prev->position.x - part->position.x;
    diff.z = prev->position.z - part->position.z;
    distance = sqrtf(diff.x * diff.x + diff.z * diff.z);
    spacing = (fn_801C28B0(part->owner, id) + fn_801C28B0(prev->owner, id)) / 2.0f;
    while (distance > spacing)
    {
        if ((s32) part->position.x == part->work[1])
            part->work[0] = 1;
        else if ((s32) part->position.z == part->work[2])
            part->work[0] = 0;
        if (part->work[0] == 0)
            advanceAxis(&part->position.x, part->work[1], step);
        else
            advanceAxis(&part->position.z, part->work[2], step);

        if ((s32) part->position.x == part->work[1] && (s32) part->position.z == part->work[2])
        {
            part->work[1] = (s32) prev->position.x;
            part->work[2] = (s32) prev->position.z;
            diff.x = (f32) fabs(prev->position.x - part->position.x);
            diff.z = (f32) fabs(prev->position.z - part->position.z);
            if ((s32) diff.z == 0)
                part->work[0] = 0;
            else if ((s32) diff.x == 0)
                part->work[0] = 1;
        }
        diff.x = prev->position.x - part->position.x;
        diff.z = prev->position.z - part->position.z;
        distance = sqrtf(diff.x * diff.x + diff.z * diff.z);
    }

    if (part->work[0] == 0)
        part->m_Anim.rotation.y = 0.0f;
    else
        part->m_Anim.rotation.y = 270.0f;
}

}
