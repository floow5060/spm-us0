/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Joint traversal adapted from doldecomp/ttyd (see LICENSE-ttyd.txt).
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/lightdrv.h>
#include <spm/map_bbox.h>
#include <spm/mapdrv.h>
#include <spm/memory.h>
#include <spm/offscreendrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/gx/GXAttr.h>
#include <wii/gx/GXDisplayList.h>
#include <wii/gx/GXFrameBuf.h>
#include <wii/gx/GXPixel.h>
#include <wii/gx/GXTransform.h>
#include <wii/mtx.h>
#include <wii/os/OSCache.h>
#include <wii/os/OSError.h>
#include <wii/os/OSTime.h>

extern "C" {

s32 fn_800839D0();
void fn_80090504(const char * name, Vec3 * minOut, Vec3 * maxOut);

typedef struct
{
    char name[32];
    char mapName[8];
    s32 type;
} MapError;
SIZE_ASSERT(MapError, 0x2c)

void fn_800844C0();
void fn_8008B75C(MapObj * obj, MapMesh * mesh);

static MapWork work;
static MapWork * wp = &work;
static MapError errors[32];
static s32 hasError;
static s32 errorIndex;

void mapErrorEntry(s32 type, const char * elementName)
{
    errors[errorIndex].type = type;
    strncpy(errors[errorIndex].name, elementName, 31);
    strncpy(errors[errorIndex].mapName, gp->mapName, 7);
    hasError = 1;
    errorIndex = (errorIndex + 1) % 32;
}

void fn_8007EBAC(f32 value, f32 origin, u8 * a, u8 * b, u8 * c);
void fn_8007ED0C(f32 value, f32 origin, u8 * a, u8 * b, u8 * c);
void fn_8007EED8(f32 value, f32 origin, u8 * a, u8 * b, u8 * c);

// The US0 camera path calls both direction routines out of line.
#pragma dont_inline on
void fn_8007EBAC(f32 value, f32 origin, u8 * a, u8 * b, u8 * c)
{
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    if (cam->viewMtx[2][0] <= 0.0f)
        fn_8007ED0C(value, origin, a, b, c);
    else
        fn_8007EED8(value, origin, a, b, c);
    *a = (u8) (255.0f * cam->unknown_0xec + *a * cam->unknown_0xe8);
    *b = (u8) (*b * cam->unknown_0xe8);
    *c = (u8) (*c * cam->unknown_0xe8);
}

#pragma dont_inline reset

// Both view directions use the same five thresholds, reflected about the origin.
static inline void mapBlendWeights(f32 value, f32 origin, u8 * a, u8 * b, u8 * c, BOOL reverse)
{
    f32 last, fourth, third, second, first;
    first = lbl_803C9AE0.thresholds[0];
    second = lbl_803C9AE0.thresholds[1];
    third = lbl_803C9AE0.thresholds[2];
    fourth = lbl_803C9AE0.thresholds[3];
    last = lbl_803C9AE0.thresholds[4];
    f32 mid = first + (second - first) / 2.0f;

    if (reverse ? origin - first > value : origin + first < value)
    {
        *a = 0;
        *b = 0;
        *c = 255;
    }
    else if (reverse ? origin - mid > value : origin + mid < value)
    {
        f32 distance = reverse ? origin - mid - value : value - (origin + mid);
        distance /= (first - mid);
        *c = (u8) (255.0f * distance);
        *b = 255;
        *a = (u8) (255 - *c);
    }
    else if (reverse ? origin - second > value : origin + second < value)
    {
        f32 distance = reverse ? origin - second - value : value - (origin + second);
        *a = 255;
        distance /= (mid - second);
        *b = (u8) (255.0f * distance);
        *c = 0;
    }
    else if (reverse ? origin - third > value : origin + third < value)
    {
        *a = 255;
        *b = 0;
        *c = 0;
    }
    else if (reverse ? origin - fourth > value : origin + fourth < value)
    {
        f32 distance = reverse ? value - (origin - third) : origin + third - value;
        *a = 255;
        distance /= (third - fourth);
        *b = (u8) (255.0f * distance);
        *c = 0;
    }
    else if (reverse ? origin - last > value : origin + last < value)
    {
        f32 distance = reverse ? value - (origin - fourth) : origin + fourth - value;
        distance /= (fourth - last);
        *a = (u8) (255.0f - 255.0f * distance);
        *b = 255;
        *c = 0;
        if (*a < 64)
            *a = 64;
    }
    else
    {
        *a = 0;
        *b = 255;
        *c = 0;
        if (*a < 64)
            *a = 64;
    }
}

void fn_8007ED0C(f32 value, f32 origin, u8 * a, u8 * b, u8 * c)
{
    mapBlendWeights(value, origin, a, b, c, false);
}

void fn_8007EED8(f32 value, f32 origin, u8 * a, u8 * b, u8 * c)
{
    mapBlendWeights(value, origin, a, b, c, true);
}

void mapDispOff()
{
    wp->dispOff = 1;
}

void mapDispOn()
{
    wp->dispOff = 0;
}

MapWorkGroup * mapGetWork()
{
    return &wp->groups[wp->activeGroup];
}

void mapGetJointsSub(MapFileJoint * joint, s32 * countOut)
{
    (*countOut)++;
    if (joint->firstChild != NULL)
        mapGetJointsSub(joint->firstChild, countOut);
    if (joint->nextSibling != NULL)
        mapGetJointsSub(joint->nextSibling, countOut);
}

s32 mapGetJoints(MapFileJoint * joint)
{
    s32 count = 0;
    if (joint != NULL)
    {
        count = 1;
        if (joint->firstChild != NULL)
            mapGetJointsSub(joint->firstChild, &count);
    }
    return count;
}

static inline void includePosition(Vec3 * minOut, Vec3 * maxOut, const Vec3 * pos)
{
    if (minOut->x > pos->x)
        minOut->x = pos->x;
    if (minOut->y > pos->y)
        minOut->y = pos->y;
    if (minOut->z > pos->z)
        minOut->z = pos->z;
    if (maxOut->x < pos->x)
        maxOut->x = pos->x;
    if (maxOut->y < pos->y)
        maxOut->y = pos->y;
    if (maxOut->z < pos->z)
        maxOut->z = pos->z;
}

void mapGetBoundingBox(s32 mapEntryIdx, Vec3 * minOut, Vec3 * maxOut)
{
    MapWorkGroup * group = mapGetWork();
    *minOut = (Vec3) {0.0f, 0.0f, 0.0f};
    *maxOut = (Vec3) {0.0f, 0.0f, 0.0f};
    MapObj * obj = group->entries[mapEntryIdx].mapObjs;
    for (s32 i = 0; i < group->entries[mapEntryIdx].mapObjCount; i++, obj++)
    {
        if (obj->joint == NULL || obj->joint->partTableCount == 0)
            continue;
        Vec3 pos;
        PSMTXMultVec(obj->modelWorldMtx, &obj->joint->bboxMin, &pos);
        includePosition(minOut, maxOut, &pos);
        PSMTXMultVec(obj->modelWorldMtx, &obj->joint->bboxMax, &pos);
        includePosition(minOut, maxOut, &pos);
    }
}

void mapInit()
{
    s32 j, i;
    memset(wp, 0, sizeof(*wp));
    for (i = 0; i < 2; i++)
    {
        MapWorkGroup * group = &wp->groups[i];
        for (j = 0; j < 2; j++)
        {
            Vec3 min = {-1000.0f, -1000.0f, -1000.0f};
            Vec3 max = {1000.0f, 1000.0f, 1000.0f};
            for (s32 k = 0; k < 2; k++)
            {
                group->entries[j].bboxCorners[k][0] = (Vec3) {max.x, max.y, max.z};
                group->entries[j].bboxCorners[k][1] = (Vec3) {min.x, max.y, max.z};
                group->entries[j].bboxCorners[k][2] = (Vec3) {max.x, min.y, max.z};
                group->entries[j].bboxCorners[k][3] = (Vec3) {max.x, max.y, min.z};
                group->entries[j].bboxCorners[k][4] = (Vec3) {min.x, min.y, max.z};
                group->entries[j].bboxCorners[k][5] = (Vec3) {max.x, min.y, min.z};
                group->entries[j].bboxCorners[k][6] = (Vec3) {min.x, max.y, min.z};
                group->entries[j].bboxCorners[k][7] = (Vec3) {min.x, min.y, min.z};
            }
        }
    }
}


void mapReset()
{
    MapEntry * entry;
    MapWorkGroup * group;
    group = &wp->groups[wp->activeGroup];
    entry = group->entries;
    wp->unknown_0x6a4 = 0;
    for (s32 i = 0; i < group->entries[0].mapCount; entry++, i++)
    {
        if (entry->mapObjs != NULL)
        {
            __memFree(HEAP_MAP, entry->mapObjs);
            entry->mapObjCount = 0;
            entry->mapObjs = NULL;
        }
        if (entry->animData != NULL)
        {
            __memFree(HEAP_MAP, entry->animData);
            entry->animCount = 0;
            entry->animData = NULL;
        }
        if (entry->dl_buf != NULL)
        {
            __memFree(HEAP_MAP, entry->dl_buf);
            entry->dl_buf = NULL;
            entry->dl_size = 0;
        }
    }
    wp->dispOff = 0;
}

void fn_8007FABC(MapObj * obj, TPLHeader * tpl, MapTextureTable * table);

static inline s32 findMapTexture(MapTextureTable * table, const char * name)
{
    for (s32 i = 0; i < table->count; i++)
    {
        if (strcmp(table->names[i], name) == 0)
            return i;
    }
    return -1;
}

// Connects the textures used by a joint and its children to the images of the map's TPL file.
// A texture that is missing from the name table uses the first image.
void fn_8007FABC(MapObj * obj, TPLHeader * tpl, MapTextureTable * table)
{
    for (s32 i = 0; i < obj->joint->partTableCount; i++)
    {
        s32 j;
        MapMaterial * material = obj->joint->partTable[i].material;
        for (j = 0; j < material->textureCount; j++)
        {
            MapSampler * sampler = material->samplers[j];
            s32 id = findMapTexture(table, sampler->texture->name);
            if (id == -1)
                id = 0;
            ImageTableEntry * entry = TPLGet(tpl, (u32) id);
            sampler->texture->data = entry->image->data;
            sampler->texture->width = entry->image->width;
            sampler->texture->height = entry->image->height;

            // The map format numbers the image formats differently from TPL files.
            switch (entry->image->format)
            {
                case IMG_FMT_RGB565:
                    sampler->texture->format = 0;
                    break;
                case IMG_FMT_RGB5A3:
                    sampler->texture->format = 1;
                    break;
                case IMG_FMT_RGBA32:
                    sampler->texture->format = 2;
                    break;
                case IMG_FMT_CMPR:
                    sampler->texture->format = 3;
                    break;
                case IMG_FMT_I4:
                    sampler->texture->format = 4;
                    break;
                case IMG_FMT_I8:
                    sampler->texture->format = 5;
                    break;
                case IMG_FMT_IA4:
                    sampler->texture->format = 6;
                    break;
                case IMG_FMT_IA8:
                    sampler->texture->format = 7;
                    break;
                case IMG_FMT_C4:
                    sampler->texture->format = 8;
                    break;
                case IMG_FMT_C8:
                    sampler->texture->format = 9;
                    break;
                case IMG_FMT_C14X2:
                    sampler->texture->format = 10;
                    break;
            }
        }
    }
    if (obj->firstChild != NULL)
        fn_8007FABC(obj->firstChild, tpl, table);
    if (obj->nextSibling != NULL)
        fn_8007FABC(obj->nextSibling, tpl, table);
}

// Takes the first free MapObj. mapLoad allocates one for every joint in the map, so US0 does not
// check whether the table is full.
MapObj * _mapEnt(MapFileJoint * joint, MapObj * parent, Mtx34 mtx, s32 mapEntryId)
{
    MapWorkGroup * group = mapGetWork();
    MapObj * obj = group->entries[mapEntryId].mapObjs;
    for (s32 i = 0; i < group->entries[mapEntryId].mapObjCount; i++, obj++)
    {
        if (obj->joint == NULL)
            break;
    }
    obj->flag0 = 0;
    obj->joint = joint;
    obj->mapEntryId = (s16) mapEntryId;

    Mtx34 translation, scale, rotX, rotY, rotZ;
    PSMTXTrans(translation, joint->translation.x, joint->translation.y, joint->translation.z);
    PSMTXScale(scale, joint->scale.x, joint->scale.y, joint->scale.z);
    PSMTXRotRad(DEG_TO_RAD(joint->rotation.x), rotX, 'x');
    PSMTXRotRad(DEG_TO_RAD(joint->rotation.y), rotY, 'y');
    PSMTXRotRad(DEG_TO_RAD(joint->rotation.z), rotZ, 'z');
    PSMTXConcat(translation, rotZ, translation);
    PSMTXConcat(translation, rotY, translation);
    PSMTXConcat(translation, rotX, translation);
    PSMTXConcat(translation, scale, obj->localMtx);
    PSMTXConcat(mtx, obj->localMtx, obj->modelWorldMtx);
    PSMTXIdentity(obj->runtimeWorldMtx);

    obj->flag0 |= 0x100;
    obj->unknown_0x9 = 5;
    obj->offscreenId = -1;
    obj->parent = parent;
    obj->nextSibling = NULL;
    obj->firstChild = NULL;

    if (joint->drawMode != NULL)
    {
        if (joint->drawMode->flags & 1)
            obj->flag0 |= 8;
        switch (joint->drawMode->unknown_0x0)
        {
            case 0:
            {
                // Uses the highest mode found in the joint's materials and their samplers.
                s32 i, j, mode2, mode1;
                mode2 = 0;
                mode1 = 0;
                for (i = 0; i < obj->joint->partTableCount; i++)
                {
                    if (obj->joint->partTable[i].material->mode == 2)
                        mode2++;
                    else if (obj->joint->partTable[i].material->mode == 1)
                        mode1++;
                    for (j = 0; j < 8; j++)
                    {
                        MapSampler * sampler = obj->joint->partTable[i].material->samplers[j];
                        if (sampler == NULL)
                            break;
                        if (sampler->mode == 2)
                            mode2++;
                        else if (sampler->mode == 1)
                            mode1++;
                    }
                }
                if (mode2 != 0)
                    obj->blendMode = 10;
                else if (mode1 != 0)
                    obj->blendMode = 7;
                else
                    obj->blendMode = 4;
                break;
            }
            case 1:
            {
                u8 mode = 4;
                if (obj->flag0 & 8)
                    mode = 0;
                obj->blendMode = mode;
                break;
            }
            case 2:
            {
                u8 mode = 7;
                if (obj->flag0 & 8)
                    mode = 1;
                obj->blendMode = mode;
                break;
            }
            case 3:
            {
                u8 mode = 10;
                if (obj->flag0 & 8)
                    mode = 2;
                obj->blendMode = mode;
                break;
            }
        }

        if (joint->drawMode->flags & 2)
        {
            obj->flag0 |= 0x10;
            if (joint->drawMode->flags & 0x10)
                obj->flag0 |= 0x800;
            switch (joint->drawMode->unknown_0x0)
            {
                case 0:
                    obj->blendMode = 10;
                    break;
                case 1:
                    obj->blendMode = 4;
                    break;
                case 2:
                    obj->blendMode = 7;
                    break;
                case 3:
                default:
                    obj->blendMode = 10;
                    break;
            }
        }
        if (obj->flag0 & 0x10)
        {
            if (parent != NULL && ((parent->flag0 & 0x10) || (parent->flag0 & 0x20)))
                obj->flag0 &= ~0x10;
        }
        else
        {
            if (parent != NULL && ((parent->flag0 & 0x10) || (parent->flag0 & 0x20)))
            {
                obj->flag0 |= 0x20;
                if (parent->flag0 & 0x800)
                    obj->flag0 |= 0x800;
            }
        }
        if (joint->drawMode->flags & 4)
            obj->flag0 |= 4;
    }
    else
        OSPanic(__FILE__, 799, "ジョイントのデータの指定におかしなものがある\n");

    if (joint->partTableCount != 0)
    {
        PSVECAdd(&joint->bboxMin, &joint->bboxMax, &obj->translation);
        PSVECScale(&obj->translation, &obj->translation, 0.5f);
    }
    else
    {
        obj->translation.x = joint->translation.x;
        obj->translation.y = joint->translation.y;
        obj->translation.z = joint->translation.z;
    }
    if (joint->partTableCount != 0)
    {
        Vec3 center, corner;
        PSMTXMultVec(obj->modelWorldMtx, &obj->translation, &center);
        PSMTXMultVec(obj->modelWorldMtx, &joint->bboxMax, &corner);
        if (PSVECSquareDistance(&center, &corner) < 20000.0f)
            obj->flag0 |= 2;
    }

    obj->colour = (GXColor) {255, 255, 255, 255};
    obj->secondColour = (GXColor) {255, 255, 255, 255};
    obj->drawLists = 255;
    obj->unknown_0x19 = 0;
    obj->boundsAlpha = 0;
    obj->unknown_0x1b = 255;
    obj->flag4 |= 0x20;
    return obj;
}

MapObj * mapEntrySub(MapFileJoint * joint, MapObj * parent, Mtx34 mtx, BOOL isRoot, s32 mapEntryId)
{
    MapObj * obj = _mapEnt(joint, parent, mtx, mapEntryId);
    if (joint->firstChild != NULL)
    {
        MapObj * child = mapEntrySub(joint->firstChild, obj, obj->modelWorldMtx, false,
                                      mapEntryId);
        obj->firstChild = child;
    }
    if (!isRoot && joint->nextSibling != NULL)
        obj->nextSibling = mapEntrySub(joint->nextSibling, parent, mtx, false, mapEntryId);
    return obj;
}

s32 fn_8003761C();
void fn_800807D8(s32 mapEntryIdx);

static const GXCullMode cullModes[] = {GX_CULL_FRONT, GX_CULL_BACK, GX_CULL_ALL, GX_CULL_NONE};

enum { MAP_DL_SCRATCH_SIZE = 0x10000 };

void fn_8008A1B4(MapObj * obj, MapMaterial * material);
void fn_80080550(s32 mapEntryIdx);

// Records the material setup of each map object in display lists. The first pass only measures them,
// so that the second can store them in one buffer of the right size.
void fn_80080550(s32 mapEntryIdx)
{
    void * scratch;
    s32 i, j, pass;
    u32 total;
    u8 * cursor;
    MapObj * mp;

    MapWorkGroup * group = mapGetWork();
    scratch = __memAlloc(HEAP_MAP, MAP_DL_SCRATCH_SIZE);
    __mapdrv_make_dl = true;
    total = 0;
    for (pass = 0; pass < 2; pass++)
    {
        mp = group->entries[mapEntryIdx].mapObjs;
        // US0 only clears the lists of the first object.
        for (i = 0; i < 8; i++)
        {
            mp->dl_buf[i] = NULL;
            mp->dl_size[i] = 0;
        }
        for (i = 0; i < group->entries[mapEntryIdx].mapObjCount; i++, mp++)
        {
            if (mp->joint->partTableCount < 1 || mp->joint->partTableCount > 8)
                continue;
            if ((mp->joint->drawMode->flags & 8) || mp->joint->drawMode->lightMask != 0)
                continue;
            if (fn_8003761C() && (mp->flag0 & 4))
                continue;

            for (j = 0; j < mp->joint->partTableCount; j++)
            {
                MapMaterial * material = mp->joint->partTable[j].material;
                memset(scratch, 0, MAP_DL_SCRATCH_SIZE);
                DCInvalidateRange(scratch, MAP_DL_SCRATCH_SIZE);
                GXBeginDisplayList(scratch, MAP_DL_SCRATCH_SIZE);
                fn_8008A1B4(mp, material);
                GXSetCullMode(cullModes[mp->joint->drawMode->cullMode]);
                mp->dl_size[j] = GXEndDisplayList();
                SPM_ASSERT_(1044, mp->dl_size[j], "バッファオーバーフロー")
                if (pass == 0)
                {
                    total += mp->dl_size[j];
                }
                else
                {
                    mp->dl_buf[j] = cursor;
                    cursor += mp->dl_size[j];
                    u32 used = (u32) cursor - (u32) group->entries[mapEntryIdx].dl_buf;
                    if (used > group->entries[mapEntryIdx].dl_size)
                        __assert2(__FILE__, 1053,
                                  "(((u32)buf_ptr - (u32)group_p->kind[ kind_idx ].dl_buf) <= "
                                  "group_p->kind[ kind_idx ].dl_size)",
                                  "あれ？ %d %d", used, group->entries[mapEntryIdx].dl_size);
                    memcpy(mp->dl_buf[j], scratch, mp->dl_size[j]);
                    DCFlushRange(mp->dl_buf[j], mp->dl_size[j]);
                }
            }
        }

        if (pass == 0)
        {
            group->entries[mapEntryIdx].dl_size = total;
            if (total != 0)
            {
                group->entries[mapEntryIdx].dl_buf = __memAlloc(HEAP_MAP, total);
                cursor = (u8 *) group->entries[mapEntryIdx].dl_buf;
            }
            else
            {
                group->entries[mapEntryIdx].dl_buf = NULL;
                break;
            }
        }
    }
    __memFree(HEAP_MAP, scratch);
    __mapdrv_make_dl = false;
}

void fn_800807D8(s32 mapEntryIdx)
{
    MapWorkGroup * group = mapGetWork();
    MapObj * obj = group->entries[mapEntryIdx].mapObjs;
    for (s32 i = 0; i < group->entries[mapEntryIdx].mapObjCount; i++, obj++)
    {
        MapFileJoint * joint = obj->joint;
        if (joint->partTableCount < 1 || joint->partTableCount > 8)
            continue;
        if ((joint->drawMode->flags & 8) || joint->drawMode->lightMask != 0)
            continue;
        if (fn_8003761C() && (obj->flag0 & 4))
            continue;
        obj->flag0 |= 0x80;
    }
}

static inline MapAnimObj * findActiveAnimation(const char * animName)
{
    s32 count;
    s32 mapCount;
    MapEntry * entry;
    s32 j;
    s32 i;
    MapAnimObj * anim;

    entry = wp->groups[wp->activeGroup].entries;
    mapCount = entry->mapCount;
    for (i = 0; i < mapCount; entry++, i++)
    {
        anim = entry->animData;
        count = entry->animCount;
        for (j = 0; j < count; j++, anim++)
        {
            if ((anim->flags & 1) && strcmp(anim->fileData->name, animName) == 0)
                return anim;
        }
    }
    return NULL;
}

MapAnimObj * mapSearchAnmObj(const char * animName)
{
    return findActiveAnimation(animName);
}

void mapCheckAnimation(const char * animName, s32 * finishedOut, f32 * timeRemainingOut)
{
    MapAnimObj * anim = findActiveAnimation(animName);
    *finishedOut = 0;
    *timeRemainingOut = 0.0f;
    if (anim != NULL)
    {
        if (anim->flags & 2)
            *finishedOut = 1;
        *timeRemainingOut = 1000.0f * (anim->fileData->duration - anim->timePlayed) /
                            gp->fps / anim->playRate;
    }
    else
        *finishedOut = 1;
}

static inline OSTime mapAnimationTime(u16 flags)
{
    if (flags & 0x100)
        return gp->unknown_0x118[0];
    if (flags & 0x200)
        return gp->unknown_0x118[1];
    if (flags & 0x400)
        return gp->unknown_0x118[2];
    if (flags & 0x800)
        return gp->unknown_0x118[3];
    return gp->time;
}

void mapPlayAnimationLv(const char * animName, s32 mode, s32 level)
{
    s32 mapCount;
    s32 count;
    MapEntry * entry;
    s32 j;
    s32 i;
    BOOL found;
    MapAnimObj * anim = NULL;

    found = false;
    entry = wp->groups[wp->activeGroup].entries;
    mapCount = entry->mapCount;
    for (i = 0; i < mapCount; entry++, i++)
    {
        anim = entry->animData;
        count = entry->animCount;
        for (j = 0; j < count; j++, anim++)
        {
            if (strcmp(anim->fileData->name, animName) == 0)
            {
                found = true;
                break;
            }
        }
        if (found)
            break;
    }
    if (found)
    {
        anim->flags = 0;
        switch (level)
        {
            case 0:
                break;
            case 1:
                anim->flags |= 0x100;
                break;
            case 2:
                anim->flags |= 0x200;
                break;
            case 3:
                anim->flags |= 0x400;
                break;
            case 4:
                anim->flags |= 0x800;
                break;
        }
        OSTime time = mapAnimationTime(anim->flags);
        anim->startMs = (u64) OSTicksToMilliseconds(time);
        anim->timePlayed = 0.0f;
        anim->playRate = 1.0f;
        anim->flags |= 1;
        if (mode == 1)
            anim->flags |= 4;
        if (mode == 2)
            anim->startMs -= (u64) (1000.0f * anim->fileData->duration / gp->fps);
        if (mode >= 10)
            anim->flags |= 8;
    }
}
// NOT_DECOMPILED fn_80080CE4

void mapDeleteAnimation(const char * animName)
{
    MapAnimObj * anim = findActiveAnimation(animName);
    if (anim != NULL)
        anim->flags |= 2;
}

void mapPauseAnimation(const char * animName)
{
    MapAnimObj * anim = findActiveAnimation(animName);
    if (anim != NULL)
        anim->flags |= 0x10;
}

void mapReStartAnimation(const char * animName)
{
    MapAnimObj * anim = findActiveAnimation(animName);
    if (anim != NULL)
        anim->flags |= 0x20;
}

void mapPauseAnimationAll()
{
    MapWorkGroup * group = mapGetWork();
    MapEntry * entry = group->entries;
    for (s32 i = 0; i < group->entries[0].mapCount; i++, entry++)
    {
        MapAnimObj * anim = entry->animData;
        for (s32 j = 0; j < entry->animCount; j++, anim++)
            anim->flags |= 0x10;
    }
}

void mapReStartAnimationAll()
{
    MapWorkGroup * group = mapGetWork();
    MapEntry * entry = group->entries;
    for (s32 i = 0; i < group->entries[0].mapCount; i++, entry++)
    {
        MapAnimObj * anim = entry->animData;
        for (s32 j = 0; j < entry->animCount; j++, anim++)
            anim->flags |= 0x20;
    }
}

void mapSetPlayRate(const char * animName, f32 playRate)
{
    MapAnimObj * anim = findActiveAnimation(animName);
    if (anim != NULL)
        anim->playRate = playRate;
}

void mapSetPlayProgress(const char * animName, f32 playProgress)
{
    MapAnimObj * anim = findActiveAnimation(animName);
    if (anim != NULL)
    {
        anim->timePlayed = anim->fileData->duration * playProgress;
        anim->flags &= ~2;
        anim->flags |= 0x10;
    }
}

f32 mapGetPlayDuration(const char * animName)
{
    s32 mapCount;
    s32 count;
    MapFileAnimData * data;
    MapEntry * entry;
    s32 j;
    s32 i;
    MapAnimObj * anim;

    MapWorkGroup * group = mapGetWork();
    mapCount = group->entries[0].mapCount;
    entry = group->entries;
    for (i = 0; i < mapCount; entry++, i++)
    {
        anim = entry->animData;
        count = entry->animCount;
        for (j = 0; j < count; j++, anim++)
        {
            data = anim->fileData;
            if (strcmp(data->name, animName) == 0)
                return 1000.0f * data->duration / 60.0f;
        }
    }
    return 0.0f;
}

// NOT_DECOMPILED fn_80081548
// NOT_DECOMPILED mapLoad

s32 fn_800839D0()
{
    return mapGetWork()->entries[1].mapCount;
}

// Partial animation layouts from the US0 frame strides and channel accesses.
// The remaining mesh frame data and light fields are unresolved.
typedef struct
{
    f32 value;
    f32 tangentIn;
    f32 tangentOut;
    u8 unknown_0xc[4];
    u32 hold;
} MapKeyChannel;
SIZE_ASSERT(MapKeyChannel, 0x14)

typedef struct
{
    f32 time;
    MapKeyChannel channels[5];
} MapKey5;
SIZE_ASSERT(MapKey5, 0x68)

typedef struct
{
    f32 time;
    MapKeyChannel channels[9];
} MapKey9;
SIZE_ASSERT(MapKey9, 0xb8)

typedef struct
{
    f32 time;
    MapKeyChannel channels[9];
    u8 unknown_0xb8[0x1a8 - 0xb8];
} MapMeshKey;
SIZE_ASSERT(MapMeshKey, 0x1a8)

typedef struct
{
    MapFileMeshTrack header;
    MapMeshKey frames[1];
} MapMeshAnimation;
OFFSET_ASSERT(MapMeshAnimation, frames, 0x5c)

typedef struct
{
    const char * name;
    s32 textureIndex;
    f32 centerS, centerT;
    s32 frameCount;
    MapKey5 frames[1];
} MapTextureTrack;
OFFSET_ASSERT(MapTextureTrack, frames, 0x14)

typedef struct
{
    const char * name;
    s32 frameCount;
    MapKey9 frames[1];
} MapLightTransformTrack;
OFFSET_ASSERT(MapLightTransformTrack, frames, 8)

typedef struct
{
    const char * name;
    s32 frameCount;
    MapKey5 frames[1];
} MapLightColourTrack;
OFFSET_ASSERT(MapLightColourTrack, frames, 8)

struct MapTextureTracks
{
    s32 count;
    MapTextureTrack * tracks[1];
};
OFFSET_ASSERT(MapTextureTracks, tracks, 4)

struct MapLightTransformTracks
{
    s32 count;
    MapLightTransformTrack * tracks[1];
};
OFFSET_ASSERT(MapLightTransformTracks, tracks, 4)

struct MapLightColourTracks
{
    s32 count;
    MapLightColourTrack * tracks[1];
};
OFFSET_ASSERT(MapLightColourTracks, tracks, 4)

void fn_80083DE0(MapMaterial * material, MapAnimObj * obj, MapTextureTrack * track);
void fn_80083FC4(MapLight * light, MapAnimObj * obj, MapLightTransformTrack * track);
void fn_800841A0(MapLight * light, MapAnimObj * obj, MapLightColourTrack * track);

// Cubic Hermite interpolation with tangents scaled by the key interval.
// A zero interval uses the original epsilon only for the division.
static inline f32 interpolateChannel(f32 left, f32 tangentOut, f32 right, f32 tangentIn,
                                     f32 duration, f32 elapsed)
{
    f32 t = elapsed / (!duration ? 0.00000001f : duration);
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    f32 h00 = 1.0f + (2.0f * t3 - 3.0f * t2);
    f32 h10 = duration * (t + (t3 - 2.0f * t2));
    f32 h01 = -2.0f * t3 + 3.0f * t2;
    f32 h11 = duration * (t3 - t2);
    return left * h00 + tangentOut * h10 + right * h01 + tangentIn * h11;
}

void mapCalcAnimMatrix(Mtx34 dest, Mtx34 parentMtx, MapAnimObj * obj, MapFileMeshTrack * mesh)
{
    MapMeshAnimation * track = (MapMeshAnimation *) mesh;
    // The full key has room for 21 channel records, consistent with the US0 stack frame.
    // Only the first nine values (translation, rotation and scale) are evaluated here.
    f32 values[(sizeof(MapMeshKey) - sizeof(f32)) / sizeof(MapKeyChannel)];
    Mtx34 trans, scale, rotX, rotY, rotZ, matrix;
    f32 time = obj->timePlayed;
    if (obj->flags & 8)
        time = track->frames[mesh->frameCount - 1U].time - time;
    for (s32 i = 1; i < mesh->frameCount; i++)
    {
        MapMeshKey * left = &track->frames[i - 1U];
        MapMeshKey * right = &track->frames[i];
        f32 sampleTime;
        if (time <= right->time)
            sampleTime = time;
        else if (i == mesh->frameCount - 1)
            sampleTime = right->time;
        else
            continue;

        for (s32 j = 0; j < 9; j++)
        {
            if (left->channels[j].hold)
                values[j] = left->channels[j].value;
            else
                values[j] =
                    interpolateChannel(left->channels[j].value, left->channels[j].tangentOut,
                                       right->channels[j].value, right->channels[j].tangentIn,
                                       right->time - left->time, sampleTime - left->time);
        }
        f32 x = values[0] - mesh->translation.x;
        f32 y = values[1] - mesh->translation.y;
        f32 z = values[2] - mesh->translation.z;
        f32 rx = values[3] - mesh->rotation.x;
        f32 ry = values[4] - mesh->rotation.y;
        f32 rz = values[5] - mesh->rotation.z;
        f32 sx = values[6] / mesh->scale.x;
        f32 sy = values[7] / mesh->scale.y;
        f32 sz = values[8] / mesh->scale.z;

        if (x || y || z)
            PSMTXTrans(trans, x, y, z);
        if (rx)
            PSMTXRotRad(DEG_TO_RAD(rx), rotX, 'x');
        if (ry)
            PSMTXRotRad(DEG_TO_RAD(ry), rotY, 'y');
        if (rz)
            PSMTXRotRad(DEG_TO_RAD(rz), rotZ, 'z');
        PSMTXScale(scale, sx, sy, sz);
        PSMTXIdentity(matrix);
        if (x || y || z)
            PSMTXConcat(matrix, trans, matrix);
        if (rz)
            PSMTXConcat(matrix, rotZ, matrix);
        if (ry)
            PSMTXConcat(matrix, rotY, matrix);
        if (rx)
            PSMTXConcat(matrix, rotX, matrix);
        if (sx || sy || sz)
            PSMTXConcat(matrix, scale, matrix);
        PSMTXConcat(parentMtx, matrix, dest);
        break;
    }
}

void fn_80083DE0(MapMaterial * material, MapAnimObj * obj, MapTextureTrack * track)
{
    f32 time = obj->timePlayed;
    if (obj->flags & 8)
        time = track->frames[track->frameCount - 1U].time - time;
    for (s32 i = 1; i < track->frameCount; i++)
    {
        MapKey5 * left = &track->frames[i - 1U];
        MapKey5 * right = &track->frames[i];
        f32 sampleTime;
        if (time <= right->time)
            sampleTime = time;
        else if (i == track->frameCount - 1)
            sampleTime = right->time;
        else
            continue;

        for (s32 j = 0; j < 5; j++)
        {
            if (left->channels[j].hold)
                material->transforms[track->textureIndex].channels[j] = left->channels[j].value;
            else
                material->transforms[track->textureIndex].channels[j] =
                    interpolateChannel(left->channels[j].value, left->channels[j].tangentOut,
                                       right->channels[j].value, right->channels[j].tangentIn,
                                       right->time - left->time, sampleTime - left->time);
        }
        material->transforms[track->textureIndex].centerS = track->centerS;
        material->transforms[track->textureIndex].centerT = track->centerT;
        break;
    }
}

void fn_80083FC4(MapLight * light, MapAnimObj * obj, MapLightTransformTrack * track)
{
    f32 values[9];
    f32 time = obj->timePlayed;
    if (obj->flags & 8)
        time = track->frames[track->frameCount - 1U].time - time;
    for (s32 i = 1; i < track->frameCount; i++)
    {
        MapKey9 * left = &track->frames[i - 1U];
        MapKey9 * right = &track->frames[i];
        f32 sampleTime;
        if (time <= right->time)
            sampleTime = time;
        else if (i == track->frameCount - 1)
            sampleTime = right->time;
        else
            continue;

        for (s32 j = 0; j < 9; j++)
        {
            if (left->channels[j].hold)
                values[j] = left->channels[j].value;
            else
                values[j] =
                    interpolateChannel(left->channels[j].value, left->channels[j].tangentOut,
                                       right->channels[j].value, right->channels[j].tangentIn,
                                       right->time - left->time, sampleTime - left->time);
        }
        light->position.x = 10.0f * values[0];
        light->position.y = 10.0f * values[1];
        light->position.z = 10.0f * values[2];
        light->unknown_0x30.x = values[3];
        light->unknown_0x30.y = values[4];
        light->unknown_0x30.z = values[5];
        break;
    }
}

void fn_800841A0(MapLight * light, MapAnimObj * obj, MapLightColourTrack * track)
{
    f32 values[5];
    f32 time = obj->timePlayed;
    if (obj->flags & 8)
        time = track->frames[track->frameCount - 1U].time - time;
    for (s32 i = 1; i < track->frameCount; i++)
    {
        MapKey5 * left = &track->frames[i - 1U];
        MapKey5 * right = &track->frames[i];
        f32 sampleTime;
        if (time <= right->time)
            sampleTime = time;
        else if (i == track->frameCount - 1)
            sampleTime = right->time;
        else
            continue;

        for (s32 j = 0; j < 5; j++)
        {
            if (left->channels[j].hold)
                values[j] = left->channels[j].value;
            else
                values[j] =
                    interpolateChannel(left->channels[j].value, left->channels[j].tangentOut,
                                       right->channels[j].value, right->channels[j].tangentIn,
                                       right->time - left->time, sampleTime - left->time);
        }
        light->colour.r = (u8) (255.0f * values[0]);
        light->colour.g = (u8) (255.0f * values[1]);
        light->colour.b = (u8) (255.0f * values[2]);
        light->colour.a = 255;
        light->unknown_0x4c = values[4];
        light->unknown_0x50 = values[3];
        break;
    }
}

void mapReCalcMatrix(MapObj * obj, Mtx34 parentMtx, BOOL force)
{
    bool update = false;
    if (obj->flag0 & 0x100)
        update = true;
    if (force)
        update = true;
    if (update)
    {
        if (obj->flag0 & 0x200)
            PSMTXConcat(parentMtx, obj->animatedMtx, obj->modelWorldMtx);
        else
            PSMTXConcat(parentMtx, obj->localMtx, obj->modelWorldMtx);
        if (obj->flag0 & 0x200000)
            PSMTXConcat(obj->modelWorldMtx, obj->runtimeWorldMtx, obj->modelWorldMtx);
        obj->flag0 &= ~0x100;
        if (obj->firstChild != NULL)
            mapReCalcMatrix(obj->firstChild, obj->modelWorldMtx, true);
        if (obj->nextSibling != NULL)
            mapReCalcMatrix(obj->nextSibling, parentMtx, force);
    }
    else
    {
        if (obj->firstChild != NULL)
            mapReCalcMatrix(obj->firstChild, obj->modelWorldMtx, force);
        if (obj->nextSibling != NULL)
            mapReCalcMatrix(obj->nextSibling, parentMtx, force);
    }
}

void fn_800844C0()
{
    MapEntry * entries = wp->groups[wp->activeGroup].entries;
    MapEntry * entry = entries;
    for (s32 i = 0; i < entries->mapCount; i++, entry++)
    {
        MapAnimObj * anim = entry->animData;
        BOOL updateMatrix = false;
        for (s32 j = 0; j < entry->animCount; j++, anim++)
        {
            MapFileMeshTracks * meshes = anim->fileData->meshTracks;
            MapTextureTracks * textures = anim->fileData->materialTrack;
            MapLightTransformTracks * transforms = anim->fileData->lightTransforms;
            MapLightColourTracks * colours = anim->fileData->lightColours;
            if (!(anim->flags & 1) || (anim->flags & 2))
                continue;

            OSTime time = mapAnimationTime(anim->flags);

            if (!(anim->flags & 0x10))
            {
                f32 frame = gp->fps * (f32) ((u64) OSTicksToMilliseconds(time) - anim->startMs)
                            / 1000.0f;
                if (frame < anim->timePlayed)
                    anim->timePlayed -= anim->timePlayed - frame;
                else
                    anim->timePlayed += anim->playRate * (frame - anim->timePlayed);
                anim->startMs = (u64) OSTicksToMilliseconds(time);
                anim->startMs -= (u64) (1000.0f * anim->timePlayed / gp->fps);
            }
            else if (anim->flags & 0x20)
            {
                anim->startMs = (u64) OSTicksToMilliseconds(time);
                anim->startMs -= (u64) (1000.0f * anim->timePlayed / gp->fps);
                anim->flags &= ~0x30;
            }

            if (anim->timePlayed >= anim->fileData->duration)
            {
                if (anim->flags & 4)
                {
                    f32 frame = anim->timePlayed;
                    while (frame > anim->fileData->duration)
                        frame -= anim->fileData->duration;
                    anim->timePlayed = frame;
                    anim->startMs = (u64) OSTicksToMilliseconds(time);
                    anim->startMs -= (u64) (1000.0f * anim->timePlayed / gp->fps);
                }
                else
                {
                    anim->timePlayed = anim->fileData->duration;
                    anim->flags |= 2;
                }
            }

            if (meshes != NULL)
            {
                for (s32 k = 0; k < meshes->count; k++)
                {
                    MapObj * obj = anim->meshObjects[k];
                    if (obj != NULL)
                    {
                        mapCalcAnimMatrix(obj->animatedMtx, obj->localMtx, anim, meshes->tracks[k]);
                        obj->flag0 |= 0x300;
                        updateMatrix = true;
                    }
                }
            }
            if (textures != NULL)
            {
                for (s32 k = 0; k < textures->count; k++)
                {
                    if (anim->materials[k][0] != NULL)
                        fn_80083DE0(anim->materials[k][0], anim, textures->tracks[k]);
                    if (anim->materials[k][1] != NULL)
                        fn_80083DE0(anim->materials[k][1], anim, textures->tracks[k]);
                    if (anim->materials[k][2] != NULL)
                        fn_80083DE0(anim->materials[k][2], anim, textures->tracks[k]);
                }
            }
            if (transforms != NULL)
            {
                for (s32 k = 0; k < transforms->count; k++)
                {
                    MapLight * light = lightNameToPtr(transforms->tracks[k]->name);
                    if (light != NULL)
                        fn_80083FC4(light, anim, transforms->tracks[k]);
                }
            }
            if (colours != NULL)
            {
                for (s32 k = 0; k < colours->count; k++)
                {
                    MapLight * light = lightNameToPtr(colours->tracks[k]->name);
                    if (light != NULL)
                        fn_800841A0(light, anim, colours->tracks[k]);
                }
            }
        }
        if (updateMatrix)
        {
            Mtx34 scale;
            PSMTXScale(scale, 10.0f, 10.0f, 10.0f);
            mapReCalcMatrix(entry->rootMapObj, scale, false);
        }
    }
}

// NOT_DECOMPILED _mapDispMapObj

void _mapDispMapGrp(s32 cameraId, MapObj * obj)
{
    _mapDispMapObj(cameraId, obj);
    if (obj->firstChild != NULL)
        _mapDispMapGrp(cameraId, obj->firstChild);
    if ((obj->flag0 & 0x20) && obj->nextSibling != NULL)
        _mapDispMapGrp(cameraId, obj->nextSibling);
}

void mapDispMapObj(s32 cameraId, void * param)
{
    _mapDispMapObj(cameraId, (MapObj *) param);
}

void mapDispMapGrp(s32 cameraId, void * param)
{
    _mapDispMapGrp(cameraId, (MapObj *) param);
}

void mapDispMapObj_off(s32 cameraId, void * param)
{
    MapObj * obj = (MapObj *) param;
    if (obj->offscreenId == -1)
        return;

    u16 left, top, right, bottom;
    sysWaitDrawSync();
    GXClearBoundingBox();
    _mapDispMapObj(cameraId, obj);
    sysWaitDrawSync();
    GXReadBoundingBox(&left, &top, &right, &bottom);
    offscreenAddBoundingBox(obj->offscreenId, left, top, right, bottom);
}

void mapDispMapGrp_off(s32 cameraId, void * param)
{
    MapObj * obj = (MapObj *) param;
    if (obj->offscreenId == -1)
        return;

    u16 left, top, right, bottom;
    sysWaitDrawSync();
    GXClearBoundingBox();
    _mapDispMapGrp(cameraId, obj);
    sysWaitDrawSync();
    GXReadBoundingBox(&left, &top, &right, &bottom);
    offscreenAddBoundingBox(obj->offscreenId, left, top, right, bottom);
}

void _mapDispMapObj_NoMaterial(s32 cameraId, MapObj * obj)
{
    Mtx34 model, normal;
    CamEntry * cam = camGetPtr(cameraId);
    PSMTXConcat(cam->viewMtx, obj->modelWorldMtx, model);
    GXLoadPosMtxImm(model, GX_PNMTX0);
    PSMTXInvXpose(model, normal);
    GXLoadNrmMtxImm(normal, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetCullMode(GX_CULL_ALL);
    GXSetNumChans(1);
    GXSetChanMatColor(GX_COLOR0A0, (GXColor) {0, 0, 0, 0});
    GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL,
                  GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);

    for (s32 i = 0; i < obj->joint->partTableCount; i++)
        mapSetPolygon(obj, obj->joint->partTable[i].mesh);
}

void _mapDispMapGrp_NoMaterial(s32 cameraId, MapObj * obj)
{
    _mapDispMapObj_NoMaterial(cameraId, obj);
    if (obj->firstChild != NULL)
        _mapDispMapGrp_NoMaterial(cameraId, obj->firstChild);
    if ((obj->flag0 & 0x20) && obj->nextSibling != NULL)
        _mapDispMapGrp_NoMaterial(cameraId, obj->nextSibling);
}

void mapDispMapObj_bbox(s32 cameraId, void * param)
{
    MapObj * obj = (MapObj *) param;
    sysWaitDrawSync();
    GXClearBoundingBox();
    _mapDispMapObj_NoMaterial(cameraId, obj);
    sysWaitDrawSync();
    GXReadBoundingBox(&obj->gxBboxLeft, &obj->gxBboxTop, &obj->gxBboxRight, &obj->gxBboxBottom);
}

void mapDispMapGrp_bbox(s32 cameraId, void * param)
{
    MapObj * obj = (MapObj *) param;
    sysWaitDrawSync();
    GXClearBoundingBox();
    _mapDispMapGrp_NoMaterial(cameraId, obj);
    sysWaitDrawSync();
    GXReadBoundingBox(&obj->gxBboxLeft, &obj->gxBboxTop, &obj->gxBboxRight, &obj->gxBboxBottom);
}

// NOT_DECOMPILED fn_800863E8
static inline MapLight * mapLightAt(MapObj * obj, s32 index)
{
    MapEntry * entry = &mapGetWork()->entries[obj->mapEntryId];
    return lightNameToPtr(entry->lightTable->entries[index]->name);
}

s32 mapSetLight(MapObj * obj, MapLight ** lights)
{
    Vec3 pos;
    s32 count = 0;
    MapLight ** next;
    s32 i;
    PSMTXMultVec(obj->modelWorldMtx, &obj->translation, &pos);
    // With flag 8, fill unused slots after processing the explicit light mask.
    if (obj->joint->drawMode->flags & 8)
    {
        if (obj->joint->drawMode->lightMask == 0)
            count = fn_8007E774(&pos, lights, 8, 0);
        else
        {
            next = lights;
            for (i = 0; i < 32; i++)
            {
                if (obj->joint->drawMode->lightMask & (1U << i))
                {
                    MapLight * light = mapLightAt(obj, i);
                    if (!(light->flags & 0x8000))
                    {
                        *next++ = light;
                        if (++count >= 8)
                            break;
                    }
                }
            }
            if (count < 8)
                count += fn_8007E774(&pos, lights + count, 8 - count, 0);
        }
    }
    else if (obj->joint->drawMode->lightMask != 0)
    {
        for (i = 0; i < 32; i++)
        {
            if (obj->joint->drawMode->lightMask & (1U << i))
            {
                MapLight * light = mapLightAt(obj, i);
                if (!(light->flags & 0x8000))
                {
                    *lights++ = light;
                    if (++count >= 8)
                        break;
                }
            }
        }
    }
    else
        count = 0;
    return count;
}

// NOT_DECOMPILED fn_80086DDC
static inline void multiplyMapColour(GXColor * result, const GXColor * factor)
{
    result->r = (u8) (result->r * factor->r / 255);
    result->g = (u8) (result->g * factor->g / 255);
    result->b = (u8) (result->b * factor->b / 255);
    result->a = (u8) (result->a * factor->a / 255);
}

void mapSetMaterialLastStageBlend(u32 flag0, u32 flag4, GXColor colour, GXColor secondColour,
                                  u8 alpha, u8 secondAlpha, u8 param9)
{
    (void) param9;
    MapEntry * entry = &mapGetWork()->entries[0];
    GXColor blend = {255, 255, 255, 255};
    if (flag0 & 0x2000)
        multiplyMapColour(&blend, &colour);
    if ((entry->flags & 2) && !(flag0 & 0x20000000))
        multiplyMapColour(&blend, &entry->blend1);
    if ((entry->flags & 4) && !(flag0 & 0x40000000))
        multiplyMapColour(&blend, &entry->blend2);
    if (flag4 & 0x1000)
        multiplyMapColour(&blend, &secondColour);

    blend.a = (u8) (blend.a * alpha / 255);
    GXSetTevKColor(GX_KCOLOR0, blend);
    GXColor tev = {lbl_803C9AE0.tevR, lbl_803C9AE0.tevG, lbl_803C9AE0.tevB, secondAlpha};
    GXSetTevColor(GX_TEVREG0, tev);
    if ((entry->flags & 8) && !(flag0 & 0x10000000))
        GXSetTevColor(GX_TEVREG0, entry->colour);
}
static GXFogType fogTypes[2][5] =
{
    {GX_FOG_PERSP_LIN, GX_FOG_PERSP_EXP, GX_FOG_PERSP_EXP2,
     GX_FOG_PERSP_REVEXP, GX_FOG_PERSP_REVEXP2},
    {GX_FOG_ORTHO_LIN, GX_FOG_ORTHO_EXP, GX_FOG_ORTHO_EXP2,
     GX_FOG_ORTHO_REVEXP, GX_FOG_ORTHO_REVEXP2}
};

static inline void blendMapFog(CamEntry * cam, MapEntry * entry, GXColor * colour,
                               f32 * start, f32 * end)
{
    MapFileFog * a = &entry->fogDefs[0];
    MapFileFog * b = &entry->fogDefs[1];
    if (a->enabled && !b->enabled)
    {
        *start = a->startZ * (1.0f - cam->unknown_0xec) + cam->far * cam->unknown_0xec;
        *end = a->endZ * (1.0f - cam->unknown_0xec) + cam->far * cam->unknown_0xec;
        colour->r = a->colour.r;
        colour->g = a->colour.g;
        colour->b = a->colour.b;
        colour->a = a->colour.a;
    }
    else if (!a->enabled && b->enabled)
    {
        *start = cam->far * (1.0f - cam->unknown_0xec) + b->startZ * cam->unknown_0xec;
        *end = cam->far * (1.0f - cam->unknown_0xec) + b->endZ * cam->unknown_0xec;
        colour->r = b->colour.r;
        colour->g = b->colour.g;
        colour->b = b->colour.b;
        colour->a = b->colour.a;
    }

    else
    {
        f32 t = cam->unknown_0xec;
        *start = a->startZ * (1.0f - t) + b->startZ * t;
        *end = a->endZ * (1.0f - t) + b->endZ * t;
        // GX fog consumes only RGB. US0 leaves alpha untouched in this branch.
        colour->r = (u8) (a->colour.r * (1.0f - t) + b->colour.r * t);
        colour->g = (u8) (a->colour.g * (1.0f - t) + b->colour.g * t);
        colour->b = (u8) (a->colour.b * (1.0f - t) + b->colour.b * t);
    }
}

void mapSetMaterialFog()
{
    CamEntry * cam = camGetCurPtr();
    BOOL ortho = cam->projectionType == GX_ORTHOGRAPHIC;
    MapEntry * entry = &mapGetWork()->entries[0];
    GXColor colour;
    f32 start, end;
    if (!(entry->flags & 1))
    {
        GXSetFog(GX_FOG_NONE, (GXColor) {255, 255, 255, 255}, 0.0f, 0.0f, 0.0f, 0.0f);
        return;
    }
    blendMapFog(cam, entry, &colour, &start, &end);
    GXSetFog(fogTypes[ortho][entry->fogDefs[0].type], colour, start, end, cam->near, cam->far);
}

void mapSetMaterialFogMapObj(MapObj * obj)
{
    CamEntry * cam = camGetCurPtr();
    BOOL ortho = cam->projectionType == GX_ORTHOGRAPHIC;
    MapEntry * entry = &mapGetWork()->entries[0];
    GXColor colour;
    f32 start, end;
    if (!(entry->flags & 1) || (obj->flag0 & 0x80000))
    {
        GXSetFog(GX_FOG_NONE, (GXColor) {255, 255, 255, 255}, 0.0f, 0.0f, 0.0f, 0.0f);
        return;
    }
    blendMapFog(cam, entry, &colour, &start, &end);
    GXSetFog(fogTypes[ortho][entry->fogDefs[0].type], colour, start, end, cam->near, cam->far);
}
static const u32 texMatrices[] =
{
    GX_TEXMTX0, GX_TEXMTX1, GX_TEXMTX2, GX_TEXMTX3, GX_TEXMTX4,
    GX_TEXMTX5, GX_TEXMTX6, GX_TEXMTX7, GX_TEXMTX8, GX_TEXMTX9
};

void mapSetTextureMatrix(MapMaterial * material)
{
    Mtx34 matrix, inverse, translation, rotation, scale;
    s32 coord, i;
    for (i = material->textureCount - 1, coord = 0; i >= 0; coord++, i--)
    {
        f32 angle = -material->transforms[i].rotation;
        f32 sx = material->transforms[i].scaleS;
        f32 sy = material->transforms[i].scaleT;
        f32 tx = material->transforms[i].translateS;
        f32 ty = -material->transforms[i].translateT;

        if (sx != 1.0f || sy != 1.0f || tx != 0.0f || ty != 0.0f || angle != 0.0f)
        {
            if (angle)
            {
                f32 x = 0.5f * material->transforms[i].centerS * material->transforms[i].scaleS;
                f32 y = (1.0f - 0.5f * material->transforms[i].centerT)
                        * material->transforms[i].scaleT;
                PSMTXTrans(matrix, x, y, 0.0f);
                PSMTXRotRad(DEG_TO_RAD(angle), rotation, 'z');
                PSMTXTrans(inverse, -x, -y, 0.0f);
                PSMTXConcat(matrix, rotation, rotation);
                PSMTXConcat(rotation, inverse, rotation);
            }
            if (sx || sy)
                PSMTXScale(scale, sx, sy, 1.0f);
            if (tx || ty)
                PSMTXTrans(translation, tx, ty, 0.0f);

            if (angle)
            {
                if (sx || sy)
                {
                    PSMTXConcat(rotation, scale, matrix);
                    if (tx || ty)
                        PSMTXConcat(matrix, translation, matrix);
                }
                else if (tx || ty)
                    PSMTXConcat(rotation, translation, matrix);
                else
                    PSMTXCopy(rotation, matrix);
            }
            else if (sx || sy)
            {
                if (tx || ty)
                    PSMTXConcat(scale, translation, matrix);
                else
                    PSMTXCopy(scale, matrix);
            }
            else if (tx || ty)
                PSMTXCopy(translation, matrix);

            GXLoadTexMtxImm(matrix, texMatrices[i], GX_MTX_2x4);
            GXSetTexCoordGen((GXTexCoordID) coord, GX_TG_MTX2x4,
                             (GXTexGenSrc) (GX_TG_TEX0 + material->textureCount - 1 - coord),
                             texMatrices[i]);
        }
        else
        {
            GXSetTexCoordGen((GXTexCoordID) coord, GX_TG_MTX2x4,
                             (GXTexGenSrc) (GX_TG_TEX0 + material->textureCount - 1 - coord),
                             GX_IDENTITY);
        }
    }
}
// NOT_DECOMPILED fn_8008A1B4

void mapSetPaperAmbColor(GXColor colour)
{
    wp->paperAmbColor = colour;
}

void mapResetPaperAmbColor()
{
    static GXColor defaultColour = {0x70, 0x70, 0x70, 0xff};
    mapSetPaperAmbColor(defaultColour);
}

// NOT_DECOMPILED mapSetMaterialLight

void mapSetPolygon(MapObj * obj, MapMesh * mesh)
{
    s32 i;
    MapWorkGroup * group = mapGetWork();
    u8 * positions = mesh->vertices->positions->data;
    u8 * normals = mesh->vertices->normals->data;
    GXCullMode cull;
    GXGetCullMode(&cull);
    GXCullMode mode = cullModes[obj->joint->drawMode->cullMode];
    if (cull != mode)
        GXSetCullMode(mode);
    u32 attributes = mesh->attributes;
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16,
                    (u8) group->entries[obj->mapEntryId].vcdTable->positionShift);
    GXSetArray(GX_VA_POS, positions, 6);
    GXSetVtxDesc(GX_VA_NRM, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_S8, 6);
    GXSetArray(GX_VA_NRM, normals, 3);

    for (i = 0; i < 2; i++)
    {
        if (!(attributes & (1 << (i + 2))))
            break;
        GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetArray(GX_VA_CLR0, mesh->vertices->colours[i]->data, 4);
    }
    for (i = 0; i < 8; i++)
    {
        if (!(attributes & (1 << (i + 4))))
            break;
        GXSetVtxDesc((GXAttr) (GX_VA_TEX0 + i), GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, (GXAttr) (GX_VA_TEX0 + i), GX_TEX_ST, GX_S16,
                        (u8) group->entries[obj->mapEntryId].vcdTable->textureShift[i]);
        GXSetArray((GXAttr) (GX_VA_TEX0 + i), mesh->vertices->texCoords[i]->data, 4);
    }
    if (obj->drawLists)
    {
        for (i = 0; i < mesh->count; i++)
            GXCallDisplayList(mesh->lists[i].commands, mesh->lists[i].size);
    }
    if (obj->boundsAlpha && !(obj->flag4 & 0x10))
    {
        GXSetNumChans(1);
        setBoundsMaterial(obj->boundsAlpha);
        setBoundsVertices();
        MapFileJoint * joint = obj->joint;
        drawBounds(&joint->bboxMin, &joint->bboxMax);
    }
}

// Keep the vertex setup in both paths. Extracting it changes MWCC register allocation.
void mapSetPolygonVtxDesc(MapObj * obj, MapMesh * mesh)
{
    s32 i;
    MapWorkGroup * group = mapGetWork();
    u8 * positions = mesh->vertices->positions->data;
    u8 * normals = mesh->vertices->normals->data;
    u32 attributes = mesh->attributes;
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16,
                    (u8) group->entries[obj->mapEntryId].vcdTable->positionShift);
    GXSetArray(GX_VA_POS, positions, 6);
    GXSetVtxDesc(GX_VA_NRM, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_S8, 6);
    GXSetArray(GX_VA_NRM, normals, 3);

    for (i = 0; i < 2; i++)
    {
        if (!(attributes & (1 << (i + 2))))
            break;
        GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetArray(GX_VA_CLR0, mesh->vertices->colours[i]->data, 4);
    }
    for (i = 0; i < 8; i++)
    {
        if (!(attributes & (1 << (i + 4))))
            break;
        GXSetVtxDesc((GXAttr) (GX_VA_TEX0 + i), GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, (GXAttr) (GX_VA_TEX0 + i), GX_TEX_ST, GX_S16,
                        (u8) group->entries[obj->mapEntryId].vcdTable->textureShift[i]);
        GXSetArray((GXAttr) (GX_VA_TEX0 + i), mesh->vertices->texCoords[i]->data, 4);
    }
}

void fn_8008B75C(MapObj * obj, MapMesh * mesh)
{
    if (obj->drawLists)
    {
        for (s32 i = 0; i < mesh->count; i++)
            GXCallDisplayList(mesh->lists[i].commands, mesh->lists[i].size);
    }
    if (obj->boundsAlpha && !(obj->flag4 & 0x10))
    {
        GXSetNumChans(1);
        setBoundsMaterial(obj->boundsAlpha);
        setBoundsVertices();
        MapFileJoint * joint = obj->joint;
        drawBounds(&joint->bboxMin, &joint->bboxMax);
    }
}

MapFileJoint * mapSearchDmdJointSub(MapFileJoint * joint, const char * name)
{
    if (strcmp(joint->name, name) == 0)
        return joint;
    MapFileJoint * found;
    if (joint->firstChild != NULL)
    {
        found = mapSearchDmdJointSub(joint->firstChild, name);
        if (found != NULL)
            return found;
    }
    if (joint->nextSibling != NULL)
    {
        found = mapSearchDmdJointSub(joint->nextSibling, name);
        if (found != NULL)
            return found;
    }
    return NULL;
}

MapFileJoint * mapSearchDmdJointSub2(MapFileJoint * joint, const char * name, const char * prefix)
{
    char path[256];
    strcpy(path, prefix);
    strcat(path, joint->name);
    if (strcmp(path, name) == 0)
        return joint;
    MapFileJoint * found;
    if (joint->firstChild != NULL)
    {
        strcat(path, "|");
        found = mapSearchDmdJointSub2(joint->firstChild, name, path);
        if (found != NULL)
            return found;
    }
    if (joint->nextSibling != NULL)
    {
        found = mapSearchDmdJointSub2(joint->nextSibling, name, prefix);
        if (found != NULL)
            return found;
    }
    return NULL;
}
MapMaterial * mapSearchDmdMaterial(const char * name)
{
    s32 mapCount;
    s32 count;
    MapMaterialNameTable * table;
    MapEntry * entry;
    s32 j;
    s32 i;

    entry = mapGetWork()->entries;
    mapCount = entry->mapCount;
    for (i = 0; i < mapCount; entry++, i++)
    {
        table = entry->materialNameTable;
        if (table == NULL)
            return NULL;
        count = table->count;
        for (j = 0; j < count; j++)
        {
            if (strcmp(table->entries[j].name, name) == 0)
                return table->entries[j].material;
        }
    }
    return NULL;
}

MapObj * mapGetMapObj(const char * name)
{
    s32 mapCount;
    s32 count;
    MapEntry * entry;
    s32 j;
    s32 i;
    MapObj * obj;

    MapWorkGroup * group = mapGetWork();
    if (name == NULL)
        return NULL;
    mapCount = group->entries[0].mapCount;
    entry = group->entries;
    for (i = 0; i < mapCount; entry++, i++)
    {
        obj = entry->mapObjs;
        count = entry->mapObjCount;
        for (j = 0; j < count; j++, obj++)
        {
            if (strcmp(obj->joint->name, name) == 0)
                return obj;
        }
    }
    return NULL;
}

// The flag, position and colour paths inline the search. Keep the public lookup above.
static inline MapObj * findMapObj(const char * name, bool allowSubName)
{
    s32 count;
    s32 mapCount;
    MapEntry * entry;
    s32 j;
    s32 i;
    MapObj * obj;

    entry = wp->groups[wp->activeGroup].entries;
    if (name == NULL)
        return NULL;
    mapCount = entry->mapCount;
    for (i = 0; i < mapCount; entry++, i++)
    {
        obj = entry->mapObjs;
        count = entry->mapObjCount;
        for (j = 0; j < count; j++, obj++)
        {
            if (allowSubName ? strstr(obj->joint->name, name) != NULL :
                               strcmp(obj->joint->name, name) == 0)
                return obj;
        }
    }
    return NULL;
}

void mapObjFlagOn(bool allowSubName, const char * name, u32 mask)
{
    MapObj * obj = !allowSubName ? findMapObj(name, false) : findMapObj(name, true);
    if (obj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(0, name);
        return;
    }
    if (!(mask & 0x80) || obj->dl_size[0] != 0)
        obj->flag0 |= mask;
}

void mapObjFlagOff(bool allowSubName, const char * name, u32 mask)
{
    MapObj * obj = !allowSubName ? findMapObj(name, false) : findMapObj(name, true);
    if (obj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(0, name);
        return;
    }
    obj->flag0 &= ~mask;
}

void mapFlgOn(MapObj * obj, u32 mask, bool allowSiblings)
{
    if (!(mask & 0x80) || obj->dl_size[0] != 0)
        obj->flag0 |= mask;
    if (obj->firstChild != NULL)
        mapFlgOn(obj->firstChild, mask, true);
    if (allowSiblings && obj->nextSibling != NULL)
        mapFlgOn(obj->nextSibling, mask, true);
}

void mapFlgOff(MapObj * obj, u32 mask, bool allowSiblings)
{
    obj->flag0 &= ~mask;
    if (obj->firstChild != NULL)
        mapFlgOff(obj->firstChild, mask, true);
    if (allowSiblings && obj->nextSibling != NULL)
        mapFlgOff(obj->nextSibling, mask, true);
}

void mapGrpFlagOn(bool allowSubName, const char * name, u32 mask)
{
    MapObj * obj = !allowSubName ? findMapObj(name, false) : findMapObj(name, true);
    if (obj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(0, name);
        return;
    }
    mapFlgOn(obj, mask, false);
}

void mapGrpFlagOff(bool allowSubName, const char * name, u32 mask)
{
    MapObj * obj = !allowSubName ? findMapObj(name, false) : findMapObj(name, true);
    if (obj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(0, name);
        return;
    }
    mapFlgOff(obj, mask, false);
}

void mapObjFlag4On(bool allowSubName, const char * name, u32 mask)
{
    MapObj * obj = !allowSubName ? findMapObj(name, false) : findMapObj(name, true);
    if (obj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(0, name);
        return;
    }
    if (!(mask & 0x80) || obj->dl_size[0] != 0)
        obj->flag4 |= mask;
}

void mapObjFlag4Off(bool allowSubName, const char * name, u32 mask)
{
    MapObj * obj = !allowSubName ? findMapObj(name, false) : findMapObj(name, true);
    if (obj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(0, name);
        return;
    }
    obj->flag4 &= ~mask;
}

void mapFlg4On(MapObj * obj, u32 mask, bool allowSiblings)
{
    if (!(mask & 0x80) || obj->dl_size[0] != 0)
        obj->flag4 |= mask;
    if (obj->firstChild != NULL)
        mapFlg4On(obj->firstChild, mask, true);
    if (allowSiblings && obj->nextSibling != NULL)
        mapFlg4On(obj->nextSibling, mask, true);
}

void mapFlg4Off(MapObj * obj, u32 mask, bool allowSiblings)
{
    obj->flag4 &= ~mask;
    if (obj->firstChild != NULL)
        mapFlg4Off(obj->firstChild, mask, true);
    if (allowSiblings && obj->nextSibling != NULL)
        mapFlg4Off(obj->nextSibling, mask, true);
}

void mapGrpFlag4On(bool allowSubName, const char * name, u32 mask)
{
    MapObj * obj = !allowSubName ? findMapObj(name, false) : findMapObj(name, true);
    if (obj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(0, name);
        return;
    }
    mapFlg4On(obj, mask, false);
}

void mapGrpFlag4Off(bool allowSubName, const char * name, u32 mask)
{
    MapObj * obj = !allowSubName ? findMapObj(name, false) : findMapObj(name, true);
    if (obj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(0, name);
        return;
    }
    mapFlg4Off(obj, mask, false);
}

void _setOffScrnId(MapObj * obj, s32 ofsId, bool allowSiblings)
{
    obj->offscreenId = (s16) ofsId;
    if (obj->firstChild != NULL)
        _setOffScrnId(obj->firstChild, ofsId, true);
    if (allowSiblings && obj->nextSibling != NULL)
        _setOffScrnId(obj->nextSibling, ofsId, true);
}

void mapObjSetOffScreen(const char * objName, const char * ofsName)
{
    MapObj * obj = findMapObj(objName, false);
    s32 id = offscreenNameToId(ofsName);
    if (obj == NULL)
    {
        mapErrorEntry(0, objName);
        return;
    }
    obj->offscreenId = (s16) id;
}

void mapGrpSetOffScreen(const char * objName, const char * ofsName)
{
    MapObj * obj = findMapObj(objName, false);
    s32 id = offscreenNameToId(ofsName);
    if (obj == NULL)
    {
        mapErrorEntry(0, objName);
        return;
    }
    if (obj->flag0 & 0x10)
        obj->offscreenId = (s16) id;
    else
        _setOffScrnId(obj, id, false);
}

// NOT_DECOMPILED mapObjClearOffScreen
// NOT_DECOMPILED mapGrpClearOffScreen

void func_8008f2a4(const char * ofsName)
{
    MapEntry * entry;
    MapWorkGroup * group;
    s32 id = offscreenNameToId(ofsName);
    group = &wp->groups[wp->activeGroup];
    entry = group->entries;
    for (s32 i = 0; i < group->entries[0].mapCount; entry++, i++)
    {
        s32 j;
        MapObj * obj = entry->mapObjs;
        for (j = 0; j < entry->mapObjCount; j++, obj++)
        {
            if (obj->flag0 & 0x100000)
                obj->offscreenId = (s16) id;
        }
    }
}

void func_8008f324(const char * ofsName)
{
    MapEntry * entry;
    MapWorkGroup * group;
    s32 id = offscreenNameToId(ofsName);
    group = &wp->groups[wp->activeGroup];
    entry = group->entries;
    for (s32 i = 0; i < group->entries[0].mapCount; entry++, i++)
    {
        s32 j;
        MapObj * obj = entry->mapObjs;
        for (j = 0; j < entry->mapObjCount; j++, obj++)
        {
            if (obj->offscreenId == id)
                obj->offscreenId = -1;
        }
    }
}

void mapObjRotate(const char * objName, f32 x, f32 y, f32 z)
{
    MapObj * obj = findMapObj(objName, false);
    if (obj == NULL)
        return;
    if (!(obj->flag0 & 0x100))
        PSMTXIdentity(obj->runtimeWorldMtx);

    Mtx34 rotX, rotY, rotZ;
    PSMTXRotRad(DEG_TO_RAD(x), rotX, 'x');
    PSMTXRotRad(DEG_TO_RAD(y), rotY, 'y');
    PSMTXRotRad(DEG_TO_RAD(z), rotZ, 'z');
    PSMTXConcat(obj->runtimeWorldMtx, rotZ, obj->runtimeWorldMtx);
    PSMTXConcat(obj->runtimeWorldMtx, rotY, obj->runtimeWorldMtx);
    PSMTXConcat(obj->runtimeWorldMtx, rotX, obj->runtimeWorldMtx);
    obj->flag0 |= 0x200100;
}

void mapObjTranslate(const char * objName, f32 x, f32 y, f32 z)
{
    MapObj * obj = findMapObj(objName, false);
    if (obj == NULL)
        return;
    if (!(obj->flag0 & 0x100))
        PSMTXIdentity(obj->runtimeWorldMtx);

    Mtx34 trans;
    PSMTXTrans(trans, x / 10.0f, y / 10.0f, z / 10.0f);
    PSMTXConcat(obj->runtimeWorldMtx, trans, obj->runtimeWorldMtx);
    obj->flag0 |= 0x200100;
}

void mapObjScale(const char * objName, f32 x, f32 y, f32 z)
{
    MapObj * obj = findMapObj(objName, false);
    if (obj == NULL)
        return;
    if (!(obj->flag0 & 0x100))
        PSMTXIdentity(obj->runtimeWorldMtx);

    Mtx34 scale;
    PSMTXScale(scale, x, y, z);
    PSMTXConcat(obj->runtimeWorldMtx, scale, obj->runtimeWorldMtx);
    obj->flag0 |= 0x200100;
}

void mapObjGetPosSub(MapObj * obj, Vec3 * pos, s32 * count, bool allowSiblings)
{
    if (obj->firstChild != NULL)
        mapObjGetPosSub(obj->firstChild, pos, count, true);
    else
    {
        Vec3 worldPos;
        PSMTXMultVec(obj->modelWorldMtx, &obj->translation, &worldPos);
        PSVECAdd(pos, &worldPos, pos);
        (*count)++;
    }
    if (allowSiblings && obj->nextSibling != NULL)
        mapObjGetPosSub(obj->nextSibling, pos, count, true);
}

void mapObjGetPos(const char * name, Vec3 * posOut)
{
    s32 count = 0;
    Vec3 pos = {0.0f, 0.0f, 0.0f};
    MapObj * obj = findMapObj(name, false);
    if (obj == NULL)
    {
        *posOut = (Vec3) {0.0f, 0.0f, 0.0f};
        return;
    }
    mapObjGetPosSub(obj, &pos, &count, false);
    PSVECScale(&pos, posOut, 1.0f / count);
}

void fn_80090360(MapObj * obj, Vec3 * minOut, Vec3 * maxOut, bool allowSiblings)
{
    if (obj->firstChild != NULL)
        fn_80090360(obj->firstChild, minOut, maxOut, true);
    else
    {
        Vec3 pos;
        PSMTXMultVec(obj->modelWorldMtx, &obj->joint->bboxMin, &pos);
        if (minOut->x > pos.x)
            minOut->x = pos.x;
        if (minOut->y > pos.y)
            minOut->y = pos.y;
        if (minOut->z > pos.z)
            minOut->z = pos.z;
        if (maxOut->x < pos.x)
            maxOut->x = pos.x;
        if (maxOut->y < pos.y)
            maxOut->y = pos.y;
        if (maxOut->z < pos.z)
            maxOut->z = pos.z;
        PSMTXMultVec(obj->modelWorldMtx, &obj->joint->bboxMax, &pos);
        if (minOut->x > pos.x)
            minOut->x = pos.x;
        if (minOut->y > pos.y)
            minOut->y = pos.y;
        if (minOut->z > pos.z)
            minOut->z = pos.z;
        if (maxOut->x < pos.x)
            maxOut->x = pos.x;
        if (maxOut->y < pos.y)
            maxOut->y = pos.y;
        if (maxOut->z < pos.z)
            maxOut->z = pos.z;
    }
    if (allowSiblings && obj->nextSibling != NULL)
        fn_80090360(obj->nextSibling, minOut, maxOut, true);
}

void fn_80090504(const char * name, Vec3 * minOut, Vec3 * maxOut)
{
    MapObj * obj = findMapObj(name, false);
    *minOut = (Vec3) {100000.0f, 100000.0f, 100000.0f};
    *maxOut = (Vec3) {-100000.0f, -100000.0f, -100000.0f};
    if (obj == NULL)
    {
        *minOut = (Vec3) {0.0f, 0.0f, 0.0f};
        *maxOut = (Vec3) {0.0f, 0.0f, 0.0f};
        return;
    }
    fn_80090360(obj, minOut, maxOut, false);
}

void mapSetFog(s32 groupId, s32 type, GXColor colour, f32 startZ, f32 endZ)
{
    MapFileFog * fog = &mapGetWork()->entries[0].fogDefs[groupId];
    fog->type = type;
    fog->startZ = startZ;
    fog->endZ = endZ;
    fog->colour = colour;
    fog->enabled = 1;
}

void mapFogOn()
{
    mapGetWork()->entries[0].flags |= 1;
}

void mapFogOff()
{
    mapGetWork()->entries[0].flags &= ~1;
}

void mapSetBlend(GXColor colour)
{
    MapEntry * entry = &mapGetWork()->entries[0];
    entry->blend1 = colour;
    entry->flags |= 2;
}

void mapSetBlend2(GXColor colour)
{
    MapEntry * entry = &mapGetWork()->entries[0];
    entry->blend2 = colour;
    entry->flags |= 4;
}

void mapGetBlend(GXColor * colour)
{
    MapEntry * entry = &mapGetWork()->entries[0];
    if (entry->flags & 2)
        *colour = entry->blend1;
    else
        *colour = (GXColor) {0xff, 0xff, 0xff, 0xff};
}

void mapGetBlend2(GXColor * colour)
{
    MapEntry * entry = &mapGetWork()->entries[0];
    if (entry->flags & 4)
        *colour = entry->blend2;
    else
        *colour = (GXColor) {0xff, 0xff, 0xff, 0xff};
}

void mapBlendOff()
{
    mapGetWork()->entries[0].flags &= ~2;
}

void mapBlendOff2()
{
    mapGetWork()->entries[0].flags &= ~4;
}

void mapSetColor(GXColor colour)
{
    MapEntry * entry = &mapGetWork()->entries[0];
    entry->colour = colour;
    entry->flags |= 8;
}

void mapObjSetColor(const char * name, GXColor colour)
{
    MapObj * obj = findMapObj(name, false);
    if (obj != NULL)
    {
        obj->colour = colour;
        obj->flag0 |= 0x2000;
    }
}

static void setColor(MapObj * obj, GXColor colour, bool allowSiblings)
{
    if (obj == NULL)
        return;
    obj->colour = colour;
    obj->flag0 |= 0x2000;
    if (obj->firstChild != NULL)
        setColor(obj->firstChild, colour, true);
    if (allowSiblings && obj->nextSibling != NULL)
        setColor(obj->nextSibling, colour, true);
}

void mapGrpSetColor(const char * name, GXColor colour)
{
    setColor(findMapObj(name, false), colour, false);
}

// The table builder reads at least three points. The evaluator handles two directly.
void spline_maketable(s32 count, Vec3 * points, f32 * knots, Vec3 * coeff)
{
    f32 * width = (f32 *) __memAlloc(HEAP_MAP, count * sizeof(f32));
    Vec3 * slope = (Vec3 *) __memAlloc(HEAP_MAP, count * sizeof(Vec3));

    knots[0] = 0.0f;
    for (s32 i = 1; i < count; i++)
    {
        f32 dx = points[i].x - points[i - 1].x;
        f32 dy = points[i].y - points[i - 1].y;
        f32 dz = points[i].z - points[i - 1].z;
        knots[i] = knots[i - 1] + sqrtf(dx * dx + dy * dy + dz * dz);
    }
    for (s32 i = 1; i < count; i++)
        knots[i] /= knots[count - 1U];

    coeff[0].x = 0.0f;
    coeff[0].y = 0.0f;
    coeff[0].z = 0.0f;
    coeff[count - 1U].x = 0.0f;
    coeff[count - 1U].y = 0.0f;
    coeff[count - 1U].z = 0.0f;
    for (s32 i = 0; i < count - 1; i++)
    {
        width[i] = knots[i + 1] - knots[i];
        if (width[i] == 0.0f)
            width[i] = 0.0001f;
        slope[i + 1].x = (points[i + 1].x - points[i].x) / width[i];
        slope[i + 1].y = (points[i + 1].y - points[i].y) / width[i];
        slope[i + 1].z = (points[i + 1].z - points[i].z) / width[i];
    }

    // Forward elimination reuses each consumed slope for the diagonal.
    coeff[1].x = slope[2].x - slope[1].x;
    coeff[1].y = slope[2].y - slope[1].y;
    coeff[1].z = slope[2].z - slope[1].z;
    slope[1].x = 2.0f * (knots[2] - knots[0]);
    slope[1].y = 2.0f * (knots[2] - knots[0]);
    slope[1].z = 2.0f * (knots[2] - knots[0]);
    for (s32 i = 1; i < count - 2; i++)
    {
        f32 x = width[i] / slope[i].x;
        f32 y = width[i] / slope[i].y;
        f32 z = width[i] / slope[i].z;
        coeff[i + 1].x = slope[i + 2].x - slope[i + 1].x - x * coeff[i].x;
        coeff[i + 1].y = slope[i + 2].y - slope[i + 1].y - y * coeff[i].y;
        coeff[i + 1].z = slope[i + 2].z - slope[i + 1].z - z * coeff[i].z;
        slope[i + 1].x = 2.0f * (knots[i + 2] - knots[i]) - x * width[i];
        slope[i + 1].y = 2.0f * (knots[i + 2] - knots[i]) - y * width[i];
        slope[i + 1].z = 2.0f * (knots[i + 2] - knots[i]) - z * width[i];
    }

    coeff[count - 2U].x -= width[count - 2U] * coeff[count - 1U].x;
    coeff[count - 2U].y -= width[count - 2U] * coeff[count - 1U].y;
    coeff[count - 2U].z -= width[count - 2U] * coeff[count - 1U].z;
    for (s32 i = count - 2; i > 0; i--)
    {
        coeff[i].x = (coeff[i].x - width[i] * coeff[i + 1].x) / slope[i].x;
        coeff[i].y = (coeff[i].y - width[i] * coeff[i + 1].y) / slope[i].y;
        coeff[i].z = (coeff[i].z - width[i] * coeff[i + 1].z) / slope[i].z;
    }

    __memFree(HEAP_MAP, slope);
    __memFree(HEAP_MAP, width);
}

static inline f32 splineComponent(f32 a, f32 b, f32 left, f32 right, f32 t, f32 width)
{
    f32 slope = (b - a) / width - width * (2.0f * left + right);
    return a + t * (slope + t * (3.0f * left + t * (right - left) / width));
}

void spline_getvalue(Vec3 * out, s32 count, Vec3 * points, f32 * knots,
                     Vec3 * coeff, f32 time)
{
    if (count == 2)
    {
        out->x = points[0].x + time * (points[1].x - points[0].x);
        out->y = points[0].y + time * (points[1].y - points[0].y);
        out->z = points[0].z + time * (points[1].z - points[0].z);
        return;
    }

    s32 low = 0;
    s32 high = count - 1;
    while (low < high)
    {
        s32 mid = (low + high) / 2;
        BOOL before = knots[mid] < time;
        if (before)
            low = mid + 1;
        if (!before)
            high = mid;
    }
    if (low > 0)
        low--;
    s32 next = low + 1;
    f32 t = time - knots[low];
    f32 width = knots[next] - knots[low];
    out->x = splineComponent(points[low].x, points[next].x, coeff[low].x, coeff[next].x,
                             t, width);
    out->y = splineComponent(points[low].y, points[next].y, coeff[low].y, coeff[next].y,
                             t, width);
    out->z = splineComponent(points[low].z, points[next].z, coeff[low].z, coeff[next].z,
                             t, width);
}

s32 Locate(MapFileContext * outCtx, void * mapDat, u32 mapDatSize)
{
    if (outCtx == NULL)
        return -1;

    memset(outCtx, 0, sizeof(MapFileContext));
    outCtx->flags |= 1;
    memcpy(&outCtx->fileHeader, mapDat, sizeof(MapFileHeader));
    if (outCtx->fileHeader.fileSize != mapDatSize)
        return -1;

    u8 * data = (u8 *) mapDat;
    u32 offset = sizeof(MapFileHeader);
    if (outCtx->fileHeader.mainDataSize != 0)
    {
        outCtx->mainData = data + offset;
        offset += outCtx->fileHeader.mainDataSize;
    }
    if (outCtx->fileHeader.relTableCount != 0)
    {
        outCtx->relTable = (u32 *) (data + offset);
        offset += outCtx->fileHeader.relTableCount * sizeof(u32);
    }
    if (outCtx->fileHeader.chunkTableCount != 0)
    {
        outCtx->chunkTable = (MapFileChunk *) (data + offset);
        offset += outCtx->fileHeader.chunkTableCount * sizeof(MapFileChunk);
    }
    if (outCtx->fileHeader.unknown_0x10 != 0)
    {
        outCtx->unknown_0x2c = data + offset;
        offset += outCtx->fileHeader.unknown_0x10 * 8;
    }
    if (offset < outCtx->fileHeader.fileSize)
        outCtx->stringTable = (const char *) (data + offset);
    outCtx->rawFile = mapDat;

    for (u32 i = 0; i < outCtx->fileHeader.relTableCount; i++)
    {
        u32 * field = (u32 *) ((u8 *) outCtx->mainData + outCtx->relTable[i]);
        // US0 treats values above the cached address base as already relocated.
        if (*field <= 0x80000000)
            *field += (u32) outCtx->mainData;
    }
    return 0;
}

BOOL mapTestXLU(u32 flag0, u32 flag4, GXColor colour, GXColor secondColour, u8 alpha,
                u8 param8, u8 param9)
{
    (void) param8;
    (void) param9;
    if (alpha != 255)
        return true;
    if ((flag0 & 0x2000) && colour.a != 255)
        return true;
    if ((flag4 & 0x1000) && secondColour.a != 255)
        return true;
    if (!(flag0 & 0x20000000) && (mapGetWork()->entries[0].flags & 2) &&
        mapGetWork()->entries[0].blend1.a != 255)
        return true;
    if (!(flag0 & 0x40000000) && (mapGetWork()->entries[0].flags & 4) &&
        mapGetWork()->entries[0].blend2.a != 255)
        return true;
    return false;
}
}
