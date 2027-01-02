// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/boo_game.h>
#include <spm/animdrv.h>

extern "C" {

extern const f32 lbl_1_rodata_47A38[];
enum { RADIANS = 39 };

void fn_1_452D4(s32 cameraId, void * param);

void fn_1_452D4(s32 cameraId, void * param)
{
    (void) cameraId;
    BooGameEntry * entry = (BooGameEntry *) param;
    BooGameType * type = &lbl_1_data_160678[entry->type];
    f32 angle = entry->turnAngle + (entry->rotation.y + entry->unknown_0xa0);
    Mtx34 model, translation, rotX, rotY, rotZ, scale;
    PSMTXIdentity(model);
    PSMTXTrans(translation, entry->position.x, entry->position.y, entry->position.z);
    PSMTXRotRad(lbl_1_rodata_47A38[RADIANS] * entry->rotation.x, rotX, 'x');
    PSMTXRotRad(lbl_1_rodata_47A38[RADIANS] * angle, rotY, 'y');
    PSMTXRotRad(lbl_1_rodata_47A38[RADIANS] * entry->rotation.z, rotZ, 'z');
    f32 size = type->scale * entry->unknown_0xa8;
    PSMTXScale(scale, size, size, size);
    PSMTXConcat(scale, model, model);
    PSMTXConcat(rotZ, model, model);
    if (angle > lbl_1_rodata_47A38[29] && angle < lbl_1_rodata_47A38[42])
    {
        Mtx34 flip;
        PSMTXScale(flip, lbl_1_rodata_47A38[12], lbl_1_rodata_47A38[12], lbl_1_rodata_47A38[6]);
        PSMTXConcat(flip, model, model);
    }
    PSMTXConcat(rotY, model, model);
    PSMTXConcat(rotX, model, model);
    PSMTXConcat(translation, model, model);
    PSMTXCopy(model, entry->modelMatrix);
    animPoseDrawMtx(entry->animPoseId, model, 1, lbl_1_rodata_47A38[0], lbl_1_rodata_47A38[14]);
    animPoseDrawMtx(entry->animPoseId, model, 2, lbl_1_rodata_47A38[0], lbl_1_rodata_47A38[14]);
    animPoseDrawMtx(entry->animPoseId, model, 3, lbl_1_rodata_47A38[0], lbl_1_rodata_47A38[14]);
}

}
