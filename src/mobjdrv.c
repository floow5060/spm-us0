/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Lookup, deletion, event and transform routines adapted from
    doldecomp/ttyd src/driver/mobjdrv.c (NWPlayer123, MIT). See LICENSE-ttyd.txt.
    US0 has three collision joints and passes a different event type.
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/hitdrv.h>
#include <spm/map_bbox.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/mobjdrv.h>
#include <spm/offscreendrv.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/gx.h>
#include <wii/mtx.h>

extern "C" {

DispEntry * fn_8005B40C();
void fn_8002DD78(MobjEntry * entry);
void fn_8002DEA8();
void fn_8002E15C();
void fn_8002E3AC(CameraId cameraId, s32 param);
void fn_800296A4(s32 cameraId, MobjEntry * entry);
void fn_8002D8A0(s32 cameraId, MobjEntry * entry, GXColor color, u8 alpha, u8 mask, u8 outline);

static MobjWork work;
static MobjWork * wp = &work;

// NOT_DECOMPILED fn_800296A4

static inline void buildDrawMatrix(MobjEntry * entry, Mtx34 model)
{
    Mtx34 scale, rotation;
    PSMTXTrans(model, entry->pos.x, entry->pos.y, entry->pos.z);
    if (entry->rotation.z)
    {
        PSMTXRotRad(DEG_TO_RAD(entry->rotation.z), rotation, 'z');
        PSMTXConcat(model, rotation, model);
    }
    if (entry->rotation.y)
    {
        PSMTXRotRad(DEG_TO_RAD(entry->rotation.y), rotation, 'y');
        PSMTXConcat(model, rotation, model);
    }
    if (entry->rotation.x)
    {
        PSMTXRotRad(DEG_TO_RAD(entry->rotation.x), rotation, 'x');
        PSMTXConcat(model, rotation, model);
    }
    PSMTXScale(scale, entry->scale.x, entry->scale.y, entry->scale.z);
    PSMTXConcat(model, scale, model);
}

void fn_80029B18(s32 cameraId, void * param)
{
    MobjEntry * entry = (MobjEntry *) param;
    GXColor color = animPoseGetMaterialEvtColor(entry->animPoseId);
    color.a = entry->objAlpha;
    animPoseSetMaterialAnmColor(entry->animPoseId, entry->cullObjAlpha, entry->cullColMaskAlpha,
                                entry->cullOutlineAlpha, 0);
    animPoseSetMaterialEvtColor(entry->animPoseId, color);
    animPoseSetMaterialFlagOn(entry->animPoseId, 0x2000);

    Mtx34 model;
    buildDrawMatrix(entry, model);
    animPoseDrawMtx(entry->animPoseId, model, 1, 0.0f, 10.0f);
    animPoseDrawMtx(entry->animPoseId, model, 2, 0.0f, 10.0f);
    animPoseDrawMtx(entry->animPoseId, model, 3, 0.0f, 10.0f);

    animPoseSetMaterialAnmColor(entry->animPoseId, 255, 0, 0, 0);
    animPoseSetMaterialEvtColor(entry->animPoseId, (GXColor) {255, 255, 255, 255});
    animPoseSetMaterialFlagOff(entry->animPoseId, 0x2000);
    if (entry->cullOutlineAlpha != 0)
        fn_800296A4(cameraId, entry);
}

void fn_80029D34(s32 cameraId, void * param)
{
    MobjEntry * entry = (MobjEntry *) param;
    (void) cameraId;
    animPoseSetMaterialAnmColor(entry->animPoseId, entry->cullObjAlpha, entry->cullColMaskAlpha,
                                entry->cullOutlineAlpha, 0);
    animPoseSetMaterialEvtColor(entry->animPoseId, (GXColor) {255, 255, 255, 255});
    animPoseSetMaterialFlagOff(entry->animPoseId, 0x2000);

    DispEntry * display = fn_8005B40C();
    Mtx34 model;
    buildDrawMatrix(entry, model);
    switch ((u8) display->renderMode)
    {
        case 4:
            animPoseDrawMtx(entry->animPoseId, model, 1, 0.0f, 10.0f);
            break;
        case 7:
            animPoseDrawMtx(entry->animPoseId, model, 2, 0.0f, 10.0f);
            break;
        case 10:
        default:
            animPoseDrawMtx(entry->animPoseId, model, 3, 0.0f, 10.0f);
            break;
    }
    animPoseSetMaterialAnmColor(entry->animPoseId, 255, 0, 0, 0);
}

void fn_80029F20(s32 cameraId, void * param)
{
    MobjEntry * entry = (MobjEntry *) param;
    GXColor color = animPoseGetMaterialEvtColor(entry->animPoseId);
    color.a = entry->objAlpha;
    u8 alpha = entry->cullObjAlpha;
    u8 mask = entry->cullColMaskAlpha;
    u8 outline = entry->cullOutlineAlpha;
    fn_8002D8A0(cameraId, entry, color, alpha, mask, outline);
}

void fn_80029FA0(s32 cameraId, void * param)
{
    MobjEntry * entry = (MobjEntry *) param;
    GXColor color = animPoseGetMaterialEvtColor(entry->animPoseId);
    u8 alpha = entry->cullObjAlpha;
    u8 mask = entry->cullColMaskAlpha;
    u8 outline = entry->cullOutlineAlpha;
    switch (fn_8005B40C()->renderMode)
    {
        case 4:
            fn_8002D8A0(cameraId, entry, color, alpha, mask, outline);
            break;
    }
}

// US0 calls the two full pose callbacks out of line during bounding-box measurement.
#pragma dont_inline on

void fn_8002A034(s32 cameraId, void * param)
{
    MobjEntry * entry = (MobjEntry *) param;
    if (entry->offscreenId == -1)
        return;

    u16 left, top, right, bottom;
    sysWaitDrawSync();
    GXClearBoundingBox();
    fn_80029B18(cameraId, entry);
    sysWaitDrawSync();
    GXReadBoundingBox(&left, &top, &right, &bottom);
    offscreenAddBoundingBox(entry->offscreenId, left, top, right, bottom);
}

void fn_8002A0B8(s32 cameraId, void * param)
{
    MobjEntry * entry = (MobjEntry *) param;
    if (entry->offscreenId == -1)
        return;

    u16 left, top, right, bottom;
    sysWaitDrawSync();
    GXClearBoundingBox();
    fn_80029D34(cameraId, entry);
    sysWaitDrawSync();
    GXReadBoundingBox(&left, &top, &right, &bottom);
    offscreenAddBoundingBox(entry->offscreenId, left, top, right, bottom);
}

#pragma dont_inline reset

void fn_8002A13C(s32 cameraId, void * param)
{
    MobjEntry * entry = (MobjEntry *) param;
    if (entry->offscreenId == -1)
        return;

    u16 left, top, right, bottom;
    sysWaitDrawSync();
    GXClearBoundingBox();
    fn_80029F20(cameraId, entry);
    sysWaitDrawSync();
    GXReadBoundingBox(&left, &top, &right, &bottom);
    offscreenAddBoundingBox(entry->offscreenId, left, top, right, bottom);
}

void fn_8002A200(s32 cameraId, void * param)
{
    MobjEntry * entry = (MobjEntry *) param;
    if (entry->offscreenId == -1)
        return;

    u16 left, top, right, bottom;
    sysWaitDrawSync();
    GXClearBoundingBox();
    fn_80029FA0(cameraId, entry);
    sysWaitDrawSync();
    GXReadBoundingBox(&left, &top, &right, &bottom);
    offscreenAddBoundingBox(entry->offscreenId, left, top, right, bottom);
}

void mobjInit()
{
    wp->entryCountMax = 256;
    wp->entries = (MobjEntry *) __memAlloc(HEAP_MAIN, sizeof(MobjEntry) * wp->entryCountMax);
    wp->columnCount = 0;
    wp->otherEntries = (MobjOtherEntry *) __memAlloc(HEAP_MAIN,
                                                    sizeof(MobjOtherEntry) * wp->entryCountMax);
    wp->unkFlag = true;
}

void mobjReset()
{
    memset(wp->entries, 0, sizeof(MobjEntry) * wp->entryCountMax);
    wp->columnCount = 0;
    wp->unkFlag = true;
}

// NOT_DECOMPILED mobjHitEntry
// NOT_DECOMPILED mobjEntry

void mobjDelete(const char * instanceName)
{
    s32 i;
    s32 count = wp->entryCountMax;
    MobjEntry * entry = wp->entries;
    for (i = 0; i < count; i++, entry++)
    {
        if ((entry->flag0 & 1) && strcmp(entry->instanceName, instanceName) == 0)
        {
            for (i = 0; i < 3; i++)
            {
                if (entry->joints[i].hitObj != NULL)
                {
                    marioResetHitObj(entry->joints[i].name);
                    hitDelete(entry->joints[i].name);
                    entry->joints[i].hitObj = NULL;
                }
            }
            animPoseRelease(entry->animPoseId);
            entry->flag0 &= ~1;
            break;
        }
    }
}

// NOT_DECOMPILED mobjSetPosition
// NOT_DECOMPILED fn_8002B710
// NOT_DECOMPILED mobjNameToPtr

MobjEntry * mobjNameToPtrNoAssert(const char * instanceName)
{
    s32 i;
    s32 count = wp->entryCountMax;
    MobjEntry * entry = wp->entries;
    for (i = 0; i < count; i++, entry++)
    {
        if ((entry->flag0 & 1) && strcmp(entry->instanceName, instanceName) == 0)
            break;
    }
    if (i >= count)
        return NULL;
    return entry;
}

EvtEntry * mobjRunEvent(MobjEntry * entry, EvtScriptCode * script)
{
    if (script == NULL)
        return NULL;
    if (evtCheckID(entry->evtId))
        return NULL;

    entry->evtId = 0;
    EvtEntry * event = evtEntryType(script, 30, 0, 0);
    event->ownerMOBJ = entry;
    entry->evtId = event->id;
    return event;
}

// NOT_DECOMPILED mobjCalcMtx

void mobjCalcMtx2(MobjEntry * entry)
{
    Mtx34 model, rotZ, rotY, rotX, scale, trans;
    Vec3 position;
    PSVECAdd(&entry->pos, &entry->translation, &position);
    PSMTXTrans(trans, position.x, position.y, position.z);
    PSMTXScale(scale, entry->objSize.x, entry->objSize.y, entry->objSize.z);
    PSMTXRotRad(DEG_TO_RAD(entry->rotation.x), rotX, 'x');
    PSMTXRotRad(DEG_TO_RAD(entry->rotation.y), rotY, 'y');
    PSMTXRotRad(DEG_TO_RAD(entry->rotation.z), rotZ, 'z');
    PSMTXConcat(trans, rotZ, trans);
    PSMTXConcat(trans, rotY, trans);
    PSMTXConcat(trans, rotX, trans);
    PSMTXConcat(trans, scale, model);

    for (s32 i = 0; i < 3; i++)
    {
        if (entry->joints[i].hitObj != NULL)
            hitReCalcMatrix(entry->joints[i].hitObj, model);
    }
}

BOOL fn_8002CDF0(HitCheckQuery * query, HitObj * hit)
{
    u32 attr = hit->attr;
    if (camCheck3d(CAM_ID_3D))
    {
        if (attr & 0x40000000)
            return false;
    }
    else if (attr & 0x20000000)
        return false;
    if (!(attr & 0x80000000))
        return true;
    if (hit->owner.mobj->flag0 & 0x100)
        return false;
    return !(fabsf(query->targetPos.x - hit->processedPosition.x) > 100.0f);
}

// NOT_DECOMPILED fn_8002CEB0
// NOT_DECOMPILED fn_8002D1A4

void mobjHitOn(const char * name)
{
    MobjEntry * entry = mobjNameToPtrNoAssert(name);
    if (entry == NULL)
        return;
    for (s32 i = 0; i < 3; i++)
    {
        HitObj * hit = entry->joints[i].hitObj;
        if (hit != NULL)
            hit->flags &= ~1;
    }
}

void mobjHitOff(const char * name)
{
    MobjEntry * entry = mobjNameToPtrNoAssert(name);
    if (entry == NULL)
        return;
    for (s32 i = 0; i < 3; i++)
    {
        HitObj * hit = entry->joints[i].hitObj;
        if (hit != NULL)
            hit->flags |= 1;
    }
}

void fn_8002D604(const char * name, u32 mask)
{
    MobjEntry * entry = mobjNameToPtrNoAssert(name);
    if (entry == NULL)
        return;
    for (s32 i = 0; i < 3; i++)
    {
        HitObj * hit = entry->joints[i].hitObj;
        if (hit != NULL)
            hitGrpAttrOn(false, hitGetName(hit), mask);
    }
}

void fn_8002D6BC(const char * name, u32 mask)
{
    MobjEntry * entry = mobjNameToPtrNoAssert(name);
    if (entry == NULL)
        return;
    for (s32 i = 0; i < 3; i++)
    {
        HitObj * hit = entry->joints[i].hitObj;
        if (hit != NULL)
            hitGrpAttrOff(false, hitGetName(hit), mask);
    }
}

MobjEntry * fn_8002D774()
{
    return wp->entries;
}

s32 fn_8002D780()
{
    return wp->entryCountMax;
}

void fn_8002D78C(const char * name)
{
    MobjEntry * entry = wp->entries;
    s32 id = offscreenNameToId(name);
    for (s32 i = 0; i < wp->entryCountMax; i++, entry++)
    {
        if ((entry->flag0 & 1) && !(entry->flag4 & 2))
            entry->offscreenId = id;
    }
}

// NOT_DECOMPILED fn_8002D7F8
// NOT_DECOMPILED fn_8002D8A0
static const Vec3 faceOffsets[] =
{
    {12.5f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -12.5f},
    {0.0f, 0.0f, 12.5f}, {0.0f, 25.0f, 0.0f}, {-12.5f, 0.0f, 0.0f}
};

void fn_8002DD78(MobjEntry * entry)
{
    entry->flag0 |= 0x8000;
    s32 i;
    for (i = 0; i < 6; i++)
    {
        entry->faceFlags |= 1 << i;
        PSVECAdd(&entry->pos, &faceOffsets[i], &entry->faceCenters[i]);
    }

    // The original checks the flags on entry, then compares only X and Y.
    MobjEntry * other = wp->entries;
    for (i = 0; i < wp->entryCountMax; i++, other++)
    {
        if ((entry->flag0 & 1) && (entry->flag0 & 0x8000) && other != entry &&
            other->pos.x == entry->pos.x && other->pos.y == entry->pos.y)
        {
            entry->columnId = other->columnId;
            break;
        }
    }
    if (i >= wp->entryCountMax)
    {
        entry->faceFlags |= 0x1000;
        wp->columnCount++;
        entry->columnId = wp->columnCount;
    }
    fn_8002DEA8();
}

static s32 oppositeFace[] = {5, 4, 3, 2, 1, 0};

void fn_8002DEA8()
{
    MobjEntry * entry;
    s32 i, j, face;
    MobjEntry * other;
    entry = wp->entries;
    for (s32 index = 0; index < wp->entryCountMax; index++, entry++)
    {
        if ((entry->flag0 & 1) && (entry->flag0 & 0x8000))
        {
            entry->faceFlags |= 0x3f;
            entry->groupIndex = (u16) index;
        }
    }
    for (i = 0, entry = wp->entries; i < wp->entryCountMax; i++, entry++)
    {
        if (!(entry->flag0 & 1) || !(entry->flag0 & 0x8000) || (entry->flag0 & 0x100))
            continue;
        for (j = 0, other = wp->entries; j < wp->entryCountMax; j++, other++)
        {
            if (entry == other || !(other->flag0 & 1) || !(other->flag0 & 0x8000) ||
                (other->flag0 & 0x100))
                continue;
            for (face = 0; face < 6; face++)
            {
                if (memcmp_as4(&entry->faceCenters[face],
                               &other->faceCenters[oppositeFace[face]], sizeof(Vec3)) == 0)
                {
                    s32 opposite = oppositeFace[face];
                    entry->faceFlags &= ~(1 << face);
                    other->faceFlags &= ~(1 << opposite);
                    other->groupIndex = entry->groupIndex;
                }
            }
        }
    }

    for (i = 0, entry = wp->entries; i < wp->entryCountMax; i++, entry++)
    {
        if (!(entry->flag0 & 1) || !(entry->flag0 & 0x8000))
            continue;
        if (!(entry->faceFlags & 2))
            entry->flag0 |= 2;
        else
            entry->flag0 &= ~2;
        if (!(entry->faceFlags & 0x3f))
        {
            entry->joints[0].hitObj->flags |= 1;
            entry->joints[1].hitObj->flags |= 1;
        }
        else
        {
            entry->joints[0].hitObj->flags &= ~1;
            entry->joints[1].hitObj->flags &= ~1;
        }
    }

    for (i = 0, entry = wp->entries; i < wp->entryCountMax; i++, entry++)
    {
        if (!(entry->flag0 & 1) || !(entry->flag0 & 0x8000))
            continue;
        for (j = 0, other = wp->entries; j < i; j++, other++)
        {
            if ((other->flag0 & 1) && (other->flag0 & 0x8000) &&
                entry->columnId == other->columnId)
                break;
        }
        if (j >= i)
            entry->faceFlags |= 0x1000;
        else
            entry->faceFlags &= ~0x1000;
    }
    fn_8002E15C();
}

void fn_8002E15C()
{
    Vec3 min, max;
    s32 i;
    MobjEntry * entry;
    for (i = 0, entry = wp->entries; i < wp->entryCountMax; i++, entry++)
    {
        if (!(entry->flag0 & 1) || !(entry->flag0 & 0x8000))
            continue;

        min = (Vec3) {10000.0f, 10000.0f, 10000.0f};
        max = (Vec3) {-10000.0f, -10000.0f, -10000.0f};
        MobjEntry * other = wp->entries;
        for (s32 j = 0; j < wp->entryCountMax; j++, other++)
        {
            if (!(other->flag0 & 1) || !(other->flag0 & 0x8000) || other->groupIndex != i)
                continue;
            if (min.x > other->pos.x)
                min.x = other->pos.x;
            if (min.y > other->pos.y)
                min.y = other->pos.y;
            if (min.z > other->pos.z)
                min.z = other->pos.z;
            if (max.x < other->pos.x)
                max.x = other->pos.x;
            if (max.y < other->pos.y)
                max.y = other->pos.y;
            if (max.z < other->pos.z)
                max.z = other->pos.z;
        }

        s32 index = 2 * i;
        wp->groupBounds[index] = min;
        wp->groupBounds[index + 1] = max;
        wp->groupBounds[index].x -= 12.5f;
        wp->groupBounds[index + 1].x += 12.5f;
        wp->groupBounds[index + 1].y += 25.0f;
        wp->groupBounds[index].z -= 12.5f;
        wp->groupBounds[index + 1].z += 12.5f;
    }
}

void fn_8002E3AC(CameraId cameraId, s32 param)
{
    CamEntry * cam = camGetPtr(cameraId);
    s32 index = (param >> 8) * 2;
    Vec3 * groupBounds = wp->groupBounds;
    Vec3 * min = &groupBounds[index];
    Vec3 * max = &groupBounds[index + 1];
    GXSetNumChans(1);
    setBoundsMaterial((u8) param);
    GXLoadPosMtxImm(cam->viewMtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    setBoundsVertices();
    drawBounds(min, max);
}


void fn_8002E824(MobjEntry * entry)
{
    entry->flag0 |= 0x20000;
    entry->flag0 &= ~0x20;
}

void mobjDropFromCatch(MobjEntry * entry)
{
    entry->flag0 &= ~0x20000;
    entry->flag0 |= 0x20;
}

void fn_8002E84C(MobjEntry * entry)
{
    entry->flag0 &= ~0x20000;
    entry->flag0 |= 0x20;
    entry->flag0 |= 0x40000;
}

MobjEntry * fn_8002E864()
{
    MobjEntry * entry = wp->entries;
    for (s32 i = 0; i < wp->entryCountMax; i++, entry++)
    {
        if ((entry->flag0 & 1) && (entry->flag0 & 0x40000))
            return entry;
    }
    return NULL;
}

f32 fn_8002E8A0(MobjEntry * entry)
{
    AnimPoseData * data = animPoseGetAnimBaseDataPtr(entry->animPoseId);
    return 10.0f * (entry->scale.x * fabsf(data->bboxMax[0] - data->bboxMin[0]));
}

f32 fn_8002E8F0(MobjEntry * entry)
{
    AnimPoseData * data = animPoseGetAnimBaseDataPtr(entry->animPoseId);
    return 10.0f * (entry->scale.x * fabsf(data->bboxMax[1]));
}

// NOT_DECOMPILED fn_8002E938

void fn_8002E9F0(MobjEntry * entry, s32 value)
{
    if (entry == NULL)
        return;
    if (!(entry->flag0 & 1))
        return;
    if (entry->flag0 & 8)
        return;
    entry->flag0 |= 8;
    entry->unknown_0x250 = value;
}

const char * mobjGetModelName(MobjEntry * mobj)
{
    return animPoseGetAnimBaseDataPtr(mobj->animPoseId)->modelName;
}

// NOT_DECOMPILED fn_8002EA44

void fn_8002EC64()
{
    wp->unkFlag = true;
}

void fn_8002EC74()
{
    wp->unkFlag = false;
}

}
