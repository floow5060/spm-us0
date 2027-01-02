// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mario.h>
#include <spm/evt_door.h>

extern "C" {

extern const char lbl_1_rodata_3F2BC[];
extern const f32 lbl_1_rodata_3F2D8[];

extern MapDoorDesc lbl_1_data_132090[2];

enum { MIN_X, MIN_START_Y };

static inline void redirectDoor()
{
    lbl_1_data_132090[1].destMapName = lbl_1_rodata_3F2BC; // ls3_03
    lbl_1_data_132090[1].destDoorName = lbl_1_rodata_3F2BC + 7; // doa1_l
}

s32 fn_1_329B8(EvtEntry * script, bool isFirstCall);

s32 fn_1_329B8(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    MarioWork * mario = marioGetPtr();
    if (evtGetValue(script, script->pCurData[0]))
    {
        redirectDoor();
        return EVT_RET_CONTINUE;
    }

    if (mario->position.x > lbl_1_rodata_3F2D8[MIN_X] && mario->olderPosition.y > mario->position.y &&
        mario->airStartPos.y > lbl_1_rodata_3F2D8[MIN_START_Y])
    {
        redirectDoor();
        evtSetValue(NULL, GSWF(1316), 1);
        return EVT_RET_CONTINUE;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
