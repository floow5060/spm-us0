// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <msl/math.h>
#include <spm/itemdrv.h>
#include <spm/mapdrv.h>
#include <spm/mario.h>
#include <wii/mtx.h>

extern "C" {

extern const char lbl_1_rodata_11118[];
extern const f32 lbl_1_rodata_1112C[];
enum { KINOKO = 5, HIMO_02 = 12 };
enum { OFFSET, DIVISOR, MAX_X, MIN_X, ONE };

s32 fn_1_A7EC(EvtEntry * script, bool isFirstCall);

s32 fn_1_A7EC(EvtEntry * script, bool isFirstCall)
{
    MarioWork * mario = marioGetPtr();
    MapObj * rope = mapGetMapObj(lbl_1_rodata_11118);
    ItemEntry * item = itemNameToPtr(lbl_1_rodata_11118 + KINOKO);
    if (!item)
        return EVT_RET_CONTINUE;

    Vec3 min, max;
    if (isFirstCall)
    {
        script->tempF[0] = item->position.x;
        PSMTXMultVec(rope->modelWorldMtx, &rope->joint->bboxMin, &min);
        PSMTXMultVec(rope->modelWorldMtx, &rope->joint->bboxMax, &max);
        script->tempF[1] = fabsf(max.x - min.x);
    }

    f32 width = script->tempF[1];
    item->position.x += (lbl_1_rodata_1112C[OFFSET] + mario->position.x - item->position.x) / lbl_1_rodata_1112C[DIVISOR];
    if (item->position.x > lbl_1_rodata_1112C[MAX_X])
        item->position.x = lbl_1_rodata_1112C[MAX_X];
    if (item->position.x < lbl_1_rodata_1112C[MIN_X])
        item->position.x = lbl_1_rodata_1112C[MIN_X];

    PSMTXMultVec(rope->modelWorldMtx, &rope->joint->bboxMax, &max);
    mapObjScale(lbl_1_rodata_11118, fabsf(max.x - item->position.x) / width, lbl_1_rodata_1112C[ONE], lbl_1_rodata_1112C[ONE]);
    mapObjScale(lbl_1_rodata_11118 + HIMO_02, fabsf(max.x - item->position.x) / width, lbl_1_rodata_1112C[ONE], lbl_1_rodata_1112C[ONE]);
    return EVT_RET_BLOCK_WEAK;
}

}
