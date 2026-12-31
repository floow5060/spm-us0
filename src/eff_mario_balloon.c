/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <wii/mtx.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/eff/eff_mario_balloon.h>
#include <spm/guide.h>
#include <spm/mario.h>
#include <spm/mario_hit.h>
#include <spm/memory.h>
#include <spm/npcdrv.h>
#include <spm/spmario.h>

extern "C" {

#define MARIO_BALLOON_TIMER_OFF 1000 // the balloon stays until the soft delete

EffEntry * fn_800615C4();

void fn_800C9BA4(EffEntry * entry);
void fn_800C9EF0(s32 cameraId, void * param);

// The balloon above the head of Mario, the guide or an NPC
EffEntry * fn_800C9AD4(s32 direction, NPCEntry * npc)
{
    EffEntry * entry = fn_800615C4();
    entry->effName = "MarioBalloon";
    entry->count = 1;
    MarioBalloonWork * work = (MarioBalloonWork *) __memAlloc(
        HEAP_EFFECT, entry->count * sizeof(MarioBalloonWork));
    entry->userWork = work;
    entry->mainFunc = fn_800C9BA4;
    entry->flags |= 2;
    work->direction = direction;
    work->angleY = 0.0f;
    work->npc = npc;
    work->cameraId = CAM_ID_3D;
    work->scale = 0.0f;
    work->timer = MARIO_BALLOON_TIMER_OFF;
    work->alpha = 255;
    work->baseScale = 1.0f;
    if (direction == 4 || direction == 14)
        work->scale = 1.0f;
    return entry;
}

void fn_800C9BA4(EffEntry * entry)
{
    MarioBalloonWork * work = (MarioBalloonWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        work->timer = 8;
    }
    if (work->timer < MARIO_BALLOON_TIMER_OFF)
    {
        work->timer--;
        work->alpha = work->timer * 32;
        if (work->timer < 0)
        {
            effDelete(entry);
            return;
        }
    }
    else
    {
        work->scale += (1.0f - work->scale) / 3.0f;
    }

    NPCEntry * npc = work->npc;
    if (npc == NULL)
    {
        Vec3 down;
        marioGetGravUnitDown(&down);
        if (work->direction >= 10 && guideCanSearch())
        {
            GuideWork * guide = guideGetWork();
            PSVECScale(&down, &down, -(5.0f + fn_80120EEC()));
            work->position.x = guide->pos.x + down.x;
            work->position.y = guide->pos.y + down.y;
            work->position.z = guide->pos.z + down.z;
        }
        else
        {
            MarioWork * mp = marioGetPtr();
            PSVECScale(&down, &down, -(10.0f + marioGetHeight()));
            work->position.x = mp->position.x + down.x;
            work->position.y = mp->position.y + down.y;
            work->position.z = mp->position.z + down.z;
            if (mp->character == PLAYER_BOWSER && !fn_801312AC())
            {
                // Offset the balloon along the gravity-dependent horizontal axis.
                f32 distance = 15.0f;
                switch (marioGetGravity())
                {
                    case MARIO_GRAVITY_DOWN:
                    case MARIO_GRAVITY_UP:
                        work->position.x += distance *
                            -cosf(DEG_TO_RAD((mp->dispDirectionCurrent - mp->unknown_0x170)));
                        work->position.z += distance *
                            sinf(DEG_TO_RAD((mp->dispDirectionCurrent - mp->unknown_0x170)));
                        break;
                    case MARIO_GRAVITY_LEFT:
                    case MARIO_GRAVITY_RIGHT:
                        work->position.y += distance *
                            -cosf(DEG_TO_RAD((mp->dispDirectionCurrent - mp->unknown_0x170)));
                        work->position.z += distance *
                            sinf(DEG_TO_RAD((mp->dispDirectionCurrent - mp->unknown_0x170)));
                        break;
                }
            }
        }
    }
    else
    {
        Vec3 down;
        marioGetGravUnitDown(&down);
        PSVECScale(&down, &down, -(10.0f + npc->tribeScaleY));
        work->position.x = npc->position.x + down.x;
        work->position.y = npc->position.y + down.y;
        work->position.z = npc->position.z + down.z;
    }

    // These two types blink
    if ((work->direction == 4 || work->direction == 14) && gp->frameCounter % 21 < 6)
        return;
    Vec3 pos;
    pos = work->position;
    dispEntry(work->cameraId, 13, dispCalcZ(&pos), fn_800C9EF0, entry);
}

// NOT_DECOMPILED fn_800C9EF0

}