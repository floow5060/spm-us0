#include <spm/eff_billboard.h>

extern "C" {

EffEntry * fn_8025240C(s32 type, f32 x, f32 y, f32 z, f32 scale);
void fn_802524E4(EffEntry * entry);
void fn_80252590(s32 cameraId, void * param);

EffEntry * fn_8025240C(s32 type, f32 x, f32 y, f32 z, f32 scale)
{
    EffEntry * entry = fn_800615C4();
    return createBillboard(entry, "item_delete", fn_802524E4, type, x, y, z, scale);
}

void fn_802524E4(EffEntry * entry)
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
    dispEntry(CAM_ID_3D, 13, dispCalcZ(&pos), fn_80252590, entry);
}

void fn_80252590(s32 cameraId, void * param)
{
    drawBillboard(cameraId, (EffEntry *) param);
}

}
