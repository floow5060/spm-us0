#include <spm/eff_billboard.h>

extern "C" {

EffEntry * fn_80252654(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_8025272C(EffEntry * entry);
void fn_802527D8(s32 cameraId, void * param);

EffEntry * fn_80252654(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    return createBillboard(entry, "search_cancel", fn_8025272C, type, x, y, z, scale);
}

void fn_8025272C(EffEntry * entry)
{
    BillboardWork * work = (BillboardWork *) entry->userWork;
    if (entry->flags & EFF_FLAG_SOFT_DELETED)
    {
        entry->flags &= ~EFF_FLAG_SOFT_DELETED;
        effDelete(entry);
        return;
    }
    if (work->frame > work->duration)
    {
        effDelete(entry);
        return;
    }
    work->frame++;
    Vec3 pos;
    pos = (Vec3) {work->position.x, work->position.y, work->position.z};
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_802527D8, entry);
}

void fn_802527D8(s32 cameraId, void * param)
{
    drawBillboard(cameraId, (EffEntry *) param);
}

}
