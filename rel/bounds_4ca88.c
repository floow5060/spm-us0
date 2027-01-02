// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/falling.h>
#include <spm/animdrv.h>
#include <spm/system.h>

extern "C" {

void fn_1_4CA88(s32 cameraId, void * param);

void fn_1_4CA88(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    if (lbl_1_bss_E7C == NULL)
        return;

    FallingPlayer * player = &lbl_1_bss_E7C->player;
    if (player->state == 6)
        return;

    f32 angle = reviseAngle(player->unknown_0x2D8 + (player->angle + player->unknown_0x2EC));
    Mtx34 translation, tilt, rotation, model, scale;
    PSMTXIdentity(model);
    PSMTXTrans(translation, player->position.x, player->position.y, player->position.z);
    PSMTXRotRad(lbl_1_rodata_484C8[RADIANS] * lbl_1_bss_E7C->platformAngle, tilt, 'z');
    PSMTXRotRad(lbl_1_rodata_484C8[RADIANS] * angle, rotation, 'y');
    if (player->state == 4)
    {
        PSMTXConcat(tilt, model, model);
    }
    else
    {
        if (angle > lbl_1_rodata_484C8[1] && angle < lbl_1_rodata_484C8[56])
        {
            PSMTXScale(scale, lbl_1_rodata_484C8[2], lbl_1_rodata_484C8[2], lbl_1_rodata_484C8[4]);
            PSMTXConcat(scale, model, model);
        }
        PSMTXConcat(rotation, model, model);
    }
    PSMTXConcat(translation, model, model);
    animPoseDrawMtx(player->poseId, model, 1, lbl_1_rodata_484C8[ZERO], lbl_1_rodata_484C8[MODEL_SCALE]);
    animPoseDrawMtx(player->poseId, model, 2, lbl_1_rodata_484C8[ZERO], lbl_1_rodata_484C8[MODEL_SCALE]);
    animPoseDrawMtx(player->poseId, model, 3, lbl_1_rodata_484C8[ZERO], lbl_1_rodata_484C8[MODEL_SCALE]);
}

}
