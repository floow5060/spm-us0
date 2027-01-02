/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/npcdrv.h>
#include <spm/system.h>
#include <wii/mtx.h>
#include <evt_cmd.h>

extern "C" {

s32 fn_80175E3C();
void fn_801E32C8(NPCEntry * npc, s32 mode);
s32 fn_801E32F0(EvtEntry * script, bool isFirstCall);

void fn_801E32C8(NPCEntry * npc, s32 mode)
{
    switch (mode)
    {
        case 2:
            // Mode 2 keeps the current velocity.
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            npc->unitWork[1] = 0;
            npc->unitWork[2] = 0;
            npc->unitWork[3] = 0;
            break;
    }
}

static inline void normalize(const Vec3 * src, Vec3 * dst)
{
    if (PSVecMag(src) == 0.0f)
        *dst = (Vec3) {0};
    else
        PSVECNormalize(src, dst);
}

s32 fn_801E32F0(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    NPCEntry * npc = (NPCEntry *) script->ownerNPC;
    // US0 evaluates the argument but uses the mode already in unitWork[7].
    evtGetValue(script, script->pCurData[0]);
    MarioWork * mario = marioGetPtr();
    // The distance and flag checks use a second lookup in US0.
    MarioWork * player = marioGetPtr();
    Vec3 target, direction, acceleration, heading;
    f32 & speedX = npc->unitWorkF[1];
    f32 & speedY = npc->unitWorkF[2];
    f32 & speedZ = npc->unitWorkF[3];
    Vec3 velocity;
    velocity = (Vec3) {speedX, speedY, speedZ};
    f32 speed = PSVecMag(&velocity);
    Vec3 velocityDir, current, desired, distance;

    PSVECSubtract(&player->position, &npc->position, &distance);
    distance.y = 0.0f;
    if (!marioCheck3d())
        distance.z = 0.0f;
    if (npc->unitWork[7] == 3)
    {
        if (PSVecMag(&distance) > 150.0f)
            npc->unitWork[7] = 1;
    }
    else if (npc->unitWork[7] == 4)
    {
        if (PSVecMag(&distance) > 150.0f)
            npc->unitWork[7] = 2;
    }

    s32 mode = npc->unitWork[7];
    if (mode == 0 && (fn_80175E3C() || (player->flags & MARIO_FLAG_BG_MODE)))
        mode = npc->position.x < mario->position.x ? 2 : 1;
    switch (mode)
    {
        case 0:
            target = mario->position;
            target.y -= 20.0f;
            break;
        case 1:
            target = mario->position;
            target.x -= 140.0f;
            target.y += 150.0f;
            break;
        case 2:
            target = mario->position;
            target.x += 140.0f;
            target.y += 150.0f;
            break;
        case 3:
            target = mario->position;
            target.x -= 200.0f;
            target.y = npc->position.y - 10.0f;
            break;
        case 4:
            target = mario->position;
            target.x = 200.0f; // Absolute X here, unlike the offset in mode 3.
            target.y = npc->position.y - 10.0f;
            break;
        default:
            target = mario->position;
            target.x += 1000.0f;
            target.y = 400.0f;
            break;
    }
    npc->unitWork[7] = mode;
    PSVECSubtract(&target, &npc->position, &target);
    normalize(&target, &direction);
    heading = direction;
    normalize(&velocity, &velocityDir);
    current = velocityDir;
    PSVECScale(&current, &current, speed);
    desired = direction;
    PSVECScale(&desired, &desired, 350.0f);
    PSVECSubtract(&desired, &current, &acceleration);
    normalize(&acceleration, &acceleration);
    if (PSVecMag(&acceleration) == 0.0f)
        acceleration = direction;
    PSVECScale(&acceleration, &acceleration, 350.0f * npc->deltaSeconds);
    PSVECAdd(&velocity, &acceleration, &velocity);
    if (PSVecMag(&velocity) > 300.0f)
    {
        normalize(&velocity, &velocity);
        PSVECScale(&velocity, &velocity, 300.0f);
    }
    speedX = velocity.x;
    speedY = velocity.y;
    speedZ = velocity.z;
    npc->moveDelta.x += speedX * npc->deltaSeconds;
    npc->moveDelta.y += speedY * npc->deltaSeconds;
    npc->moveDelta.z += speedZ * npc->deltaSeconds;

    if (mode != 5)
    {
        Vec3 min, max;
        hitGetMapEntryBbox(0, &min, &max);
        if (npc->position.x + npc->moveDelta.x - npc->tribeScaleX / 2.0f < min.x &&
            npc->position.x - npc->tribeScaleX / 2.0f >= min.x)
            npc->moveDelta.x = 0.0f;
        else if (npc->position.x + npc->moveDelta.x + npc->tribeScaleX / 2.0f > max.x &&
                 npc->position.x + npc->tribeScaleX / 2.0f <= max.x)
            npc->moveDelta.x = 0.0f;
        if (npc->position.y + npc->moveDelta.y < min.y && npc->position.y >= min.y)
            npc->moveDelta.y = 0.0f;
        else if (npc->position.y + npc->moveDelta.y + npc->tribeScaleY > max.y &&
                 npc->position.y + npc->tribeScaleY <= max.y)
            npc->moveDelta.y = 0.0f;
        if (npc->position.z + npc->moveDelta.z - npc->tribeScaleZ / 2.0f < min.z &&
            npc->position.z - npc->tribeScaleZ / 2.0f >= min.z)
            npc->moveDelta.z = 0.0f;
        else if (npc->position.z + npc->moveDelta.z + npc->tribeScaleZ / 2.0f > max.z &&
                 npc->position.z + npc->tribeScaleZ / 2.0f <= max.z)
            npc->moveDelta.z = 0.0f;
        if (npc->moveDelta.x == 0.0f)
        {
            npc->unitWork[12] = 1;
            speedX = -speedX;
        }
    }

    f32 angle = npc->unitWorkF[10];
    f32 turn;
    f32 step = 270.0f * npc->deltaSeconds;
    f32 next = reviseAngle(-(90.0f + angleABf(0.0f, 0.0f, heading.x, heading.z)));
    turn = next - angle;
    if (fabsf(turn) > step)
    {
        if (turn > 0.0f)
            next = reviseAngle(angle + step);
        else
            next = reviseAngle(angle - step);
    }
    npc->unitWorkF[10] = next;
    if (npc->unitWork[7] != 5)
    {
        if ((fabsf(turn) > 90.0f && npc->unitWork[9] == 0) || npc->unitWork[12])
        {
            npc->unitWork[12] = 0;
            npc->unitWork[8]--;
            npc->unitWork[9] = 1;
            if (npc->unitWork[8] <= 0)
            {
                npc->unitWork[8] = irand(2) + 3;
                npc->unitWork[7] = 0;
            }
            else
            {
                switch (npc->unitWork[7])
                {
                    case 1:
                    case 3:
                        npc->unitWork[7] = 2;
                        break;
                    case 2:
                    case 4:
                        npc->unitWork[7] = 1;
                        break;
                    case 0:
                        if (turn >= 0.0f)
                            npc->unitWork[7] = 2;
                        else
                            npc->unitWork[7] = 1;
                        break;
                }
            }
        }
        else if (fabsf(turn) <= 45.0f && npc->unitWork[9] == 1)
            npc->unitWork[9] = 0;
    }
    return EVT_RET_CONTINUE;
}

}
