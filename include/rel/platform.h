#pragma once

#include <common.h>
#include <evt_cmd.h>
#include <msl/string.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/hitdrv.h>
#include <spm/mario.h>
#include <spm/mario_fairy.h>
#include <spm/mot_fairy_enemy.h>

// Each map script uses its own entry point for this operation.
static inline s32 moveBombWithPlatform(EvtEntry * script)
{
    EvtScriptCode * args = script->pCurData;
    const char * name3d, * name2d;
    name2d = (const char *) evtGetValue(script, args[0]);
    name3d = (const char *) evtGetValue(script, args[1]);
    f32 dx = evtGetFloat(script, args[2]);
    // The event supplies a full displacement, but Boomer only follows horizontal motion.
    evtGetFloat(script, args[3]);
    f32 dz = evtGetFloat(script, args[4]);
    BombWork * bomb = (BombWork *) fn_80130404(0);
    if (!bomb)
        return EVT_RET_CONTINUE;
    if (!bomb->hit)
        return EVT_RET_CONTINUE;
    if (strcmp(name2d, hitGetName(bomb->hit)) && strcmp(name3d, hitGetName(bomb->hit)))
        return EVT_RET_CONTINUE;
    bomb->position.x += dx;
    bomb->position.z += dz;
    return EVT_RET_CONTINUE;
}
