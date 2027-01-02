// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mobjdrv.h>

extern "C" {

extern const char lbl_1_rodata_C4BC[];
void fn_1_7D68(const char * name, Vec3 * minOut, Vec3 * maxOut);

enum
{
    BOX = 7, BLOCK = 11
};

s32 fn_1_7F20(EvtEntry * script, bool isFirstCall);

s32 fn_1_7F20(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    (void) isFirstCall;
    MobjEntry * box = mobjNameToPtrNoAssert(lbl_1_rodata_C4BC + BOX);
    MobjEntry * block = mobjNameToPtrNoAssert(lbl_1_rodata_C4BC + BLOCK);
    if (!box || !block)
        return EVT_RET_CONTINUE;

    Vec3 boxMin, boxMax, blockMin, blockMax;
    fn_1_7D68(lbl_1_rodata_C4BC + BOX, &boxMin, &boxMax);
    fn_1_7D68(lbl_1_rodata_C4BC + BLOCK, &blockMin, &blockMax);
    if (boxMin.x <= blockMin.x && boxMin.z <= blockMin.z &&
        boxMax.x >= blockMax.x && boxMax.y >= blockMax.y && boxMax.z >= blockMax.z)
    {
        block->pos = (Vec3) {260.0f, 0.0f, 0.0f};
        block->flag0 |= 4;
    }
    return EVT_RET_BLOCK_WEAK;
}

}
