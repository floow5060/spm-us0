// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <msl/string.h>
#include <spm/hitdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>

extern "C" {

extern const char lbl_1_rodata_1CBDC[];

enum
{
    A2D_SUI = 6, A3D_SUI = 14
};

s32 fn_1_13810(EvtEntry * script, bool isFirstCall);

s32 fn_1_13810(EvtEntry * script, bool isFirstCall)
{
    const char * animation = (const char *) evtGetValue(script, script->pCurData[0]);
    MarioWork * mario = marioGetPtr();
    Vec3 pos;
    if (isFirstCall)
    {
        hitObjGetPos(lbl_1_rodata_1CBDC + A2D_SUI, &pos);
        script->tempF[0] = pos.y;
    }
    hitObjGetPos(lbl_1_rodata_1CBDC + A2D_SUI, &pos);
    mario->unknown_0x134.y = 0.0f;
    if (mario->hitObjRide &&
        (strcmp(lbl_1_rodata_1CBDC + A2D_SUI, hitGetName(mario->hitObjRide)) == 0 ||
         strcmp(lbl_1_rodata_1CBDC + A3D_SUI, hitGetName(mario->hitObjRide)) == 0))
    {
        mario->unknown_0x134.y = pos.y - script->tempF[0];
    }
    script->tempF[0] = pos.y;
    f32 remaining;
    s32 finished;
    mapCheckAnimation(animation, &finished, &remaining);
    return finished ? EVT_RET_CONTINUE : EVT_RET_BLOCK_WEAK;
}

}
