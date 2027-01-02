// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/falling.h>
#include <spm/system.h>
#include <spm/animdrv.h>

extern "C" {

void fn_1_4EE00(s32 cameraId, void * param);

void fn_1_4EE00(s32 cameraId, void * param)
{
    (void) cameraId;
    FallingObject * object = (FallingObject *) param;
    if (lbl_1_bss_E7C == NULL)
        return;

    FallingDef * def = &lbl_1_data_161A28[object->type];
    Mtx34 translation, model, rotation, toOrigin, fromOrigin;
    PSMTXTrans(translation, object->position.x, object->position.y, object->position.z);
    PSMTXTrans(toOrigin, -object->pivot.x, -object->pivot.y, -object->pivot.z);
    PSMTXTrans(fromOrigin, object->pivot.x, object->pivot.y, object->pivot.z);
    PSMTXRotRad(lbl_1_rodata_484C8[RADIANS] * object->angle, rotation, 'z');
    PSMTXIdentity(model);
    PSMTXConcat(toOrigin, model, model);
    PSMTXConcat(rotation, model, model);
    PSMTXConcat(fromOrigin, model, model);
    PSMTXConcat(translation, model, model);
    animPoseDrawMtx(object->poseId, model, 1, lbl_1_rodata_484C8[ZERO], lbl_1_rodata_484C8[MODEL_SCALE] * def->scale);
    animPoseDrawMtx(object->poseId, model, 2, lbl_1_rodata_484C8[ZERO], lbl_1_rodata_484C8[MODEL_SCALE] * def->scale);
    animPoseDrawMtx(object->poseId, model, 3, lbl_1_rodata_484C8[ZERO], lbl_1_rodata_484C8[MODEL_SCALE] * def->scale);
}

}
