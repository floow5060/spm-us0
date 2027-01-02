/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Entry, position, normal and query routines adapted from ttyd/src/driver/hitdrv.c,
    including the general and vertical triangle tests. US0 adds a horizontal test.
    See LICENSE-ttyd.txt for the license and NOTICE.md for the source revision.
*/

#include <common.h>
#include <spm/hitdrv.h>
#include <spm/mapdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/mtx.h>

extern "C" {

static HitObj * activeHits;

// NOT_DECOMPILED fn_8006ADB0

void hitReinit()
{
    MapEntry * entry;
    MapWorkGroup * group;
    s32 j;
    s32 i;
    HitObj * hit;

    group = mapGetWork();
    entry = group->entries;
    for (i = 0; i < group->entries[0].mapCount; entry++, i++)
    {
        hit = entry->hitObjs;
        if (hit != NULL)
        {
            for (j = 0; j < entry->hitObjCount; j++, hit++)
            {
                if (hit->tris != NULL)
                    __memFree(HEAP_MAP, hit->tris);
            }
            __memFree(HEAP_MAP, entry->hitObjs);
            entry->hitObjs = NULL;
            entry->hitObjCount = 0;
        }
    }
}

typedef struct
{
    u8 * command;
    u32 unknown_0x4;
} HitDisplayList;
SIZE_ASSERT(HitDisplayList, 8)

typedef struct
{
    u8 unknown_0x0[3];
    u8 packed;
    s32 count;
    u8 unknown_0x8[8];
    union
    {
        s32 * strips[1];
        HitDisplayList lists[1];
    };
} HitMesh;
OFFSET_ASSERT(HitMesh, strips, 0x10)

HitObj * _hitEnt(MapFileJoint * joint, HitObj * parent, Mtx34 parentMtx, s32 mapEntryIdx)
{
    MapWorkGroup * group;
    MapEntry * entry;
    HitObj * hit;
    s32 count;
    s32 i, strip, part;
    HitMesh * mesh;
    s32 list;

    group = mapGetWork();
    entry = &group->entries[mapEntryIdx];
    count = entry->hitObjCount;
    hit = entry->hitObjs;
    for (i = 0; i < count; i++, hit++)
    {
        if (hit->joint == NULL || (hit->flags & HITOBJ_FLAG_DELETED))
            break;
    }
    // The US0 diagnostics use the original field names and source line numbers.
    if (i >= count)
        __assert2(__FILE__, 136, "i < group_p->kind[ kind_idx ].hitObjNum", "空きがない");

    hit->flags = 0;
    hit->joint = joint;
    hit->mapEntryIdx = (s16) mapEntryIdx;

    Mtx34 translation, scale, rotX, rotY, rotZ;
    PSMTXTrans(translation, joint->translation.x, joint->translation.y, joint->translation.z);
    PSMTXScale(scale, joint->scale.x, joint->scale.y, joint->scale.z);
    PSMTXRotRad(DEG_TO_RAD(joint->rotation.x), rotX, 'x');
    PSMTXRotRad(DEG_TO_RAD(joint->rotation.y), rotY, 'y');
    PSMTXRotRad(DEG_TO_RAD(joint->rotation.z), rotZ, 'z');
    PSMTXConcat(translation, rotZ, translation);
    PSMTXConcat(translation, rotY, translation);
    PSMTXConcat(translation, rotX, translation);
    PSMTXConcat(translation, scale, hit->jointMtx);
    PSMTXConcat(parentMtx, hit->jointMtx, hit->jointMtxWithParent);
    PSMTXIdentity(hit->unkIdentityMtx);

    hit->parent = parent;
    hit->nextSibling = NULL;
    hit->child = NULL;
    hit->tris = NULL;
    hit->shotCount = 0;
    if (joint->drawMode != NULL)
        hit->attr = joint->drawMode->attr;
    else
        hit->attr = 0;

    if (joint->partTableCount != 0)
    {
        PSVECAdd(&joint->bboxMin, &joint->bboxMax, &hit->position);
        PSVECScale(&hit->position, &hit->position, 0.5f);
    }
    else
        hit->position = joint->translation;
    PSMTXMultVec(hit->jointMtxWithParent, &hit->position, &hit->processedPosition);
    joint->bboxMin.x -= 0.1f;
    joint->bboxMin.y -= 0.1f;
    joint->bboxMin.z -= 0.1f;
    joint->bboxMax.x += 0.1f;
    joint->bboxMax.y += 0.1f;
    joint->bboxMax.z += 0.1f;
    Vec3 corner;
    PSMTXMultVec(hit->jointMtxWithParent, &hit->joint->bboxMax, &corner);
    hit->unkDistance = PSVECDistance(&corner, &hit->processedPosition);

    s32 totalTri = 0;
    for (part = 0; part < hit->joint->partTableCount; part++)
    {
        mesh = (HitMesh *) hit->joint->partTable[part].mesh;
        if (mesh == NULL)
            continue;
        if (!mesh->packed)
        {
            for (strip = 0; strip < mesh->count; strip++)
                totalTri += *mesh->strips[strip] - 2;
        }
        else
        {
            // The GX primitive command byte precedes the big-endian vertex count.
            for (list = 0; list < mesh->count; list++)
                totalTri += *(u16 *) (mesh->lists[list].command + 1) - 2;
        }
    }
    if (totalTri > 0)
    {
        hit->tris = (HitTriangle *) __memAlloc(HEAP_MAP, sizeof(HitTriangle) * totalTri);
        hit->totalTri = (s16) hitCalcVtxPosition(hit);
        if (hit->totalTri > totalTri)
            __assert2(__FILE__, 237, "hit_p->totalTri <= totalTri", "%s %d %d",
                      hit->joint->name, hit->totalTri, totalTri);
    }
    return hit;
}

HitObj * hitEntrySub(MapFileJoint * joint, HitObj * parent, Mtx34 parentMtx, BOOL ignoreSiblings,
                     s32 mapEntryIdx)
{
    HitObj * hit = _hitEnt(joint, parent, parentMtx, mapEntryIdx);
    if (joint->firstChild != NULL)
    {
        HitObj * child = hitEntrySub(joint->firstChild, hit, hit->jointMtxWithParent, false,
                                      mapEntryIdx);
        hit->child = child;
    }
    if (!ignoreSiblings && joint->nextSibling != NULL)
        hit->nextSibling = hitEntrySub(joint->nextSibling, parent, parentMtx, false, mapEntryIdx);
    return hit;
}

HitObj * hitEntry(MapFileJoint * joint, Mtx34 mtx, s32 mapEntryIdx)
{
    MapWorkGroup * group = mapGetWork();
    group->entries[mapEntryIdx].hitObjCount = mapGetJoints(joint);
    u32 size = (sizeof(HitObj) * (group->entries[mapEntryIdx].hitObjCount + 512) + 31) & ~31;
    group->entries[mapEntryIdx].hitObjs = (HitObj *) __memAlloc(HEAP_MAP, size);
    memset(group->entries[mapEntryIdx].hitObjs, 0, size);
    return hitEntrySub(joint, NULL, mtx, true, mapEntryIdx);
}

HitObj * hitEntryMOBJ(MapFileJoint * joint, Mtx34 mtx)
{
    MapWorkGroup * group = mapGetWork();
    s32 required = mapGetJoints(joint);
    s32 available = 0;
    HitObj * hit = group->entries[0].hitObjs;
    for (s32 i = 0; i < group->entries[0].hitObjCount; i++, hit++)
    {
        if (hit->joint == NULL && (hit->flags & HITOBJ_FLAG_DELETED))
            available++;
    }
    if (available < required)
    {
        group->entries[0].hitObjCount += required - available;
        if (group->entries[0].hitObjCount >= mapGetJoints(group->entries[0].rootMapObj->joint) + 512)
            __assert2(__FILE__, 308,
                      "group_p->kind[ 0 ].hitObjNum < mapGetJoints(group_p->kind[0].map_root->joint)+256*2",
                      "あふれた");
    }
    return hitEntrySub(joint, NULL, mtx, true, 0);
}

void hitDelete(const char * name)
{
    MapEntry * entry;
    s32 mapCount;
    s32 count;
    s32 j;
    s32 i;
    HitObj * hit;

    MapWorkGroup * group = mapGetWork();
    mapCount = group->entries[0].mapCount;
    entry = group->entries;
    for (i = 0; i < mapCount; entry++, i++)
    {
        hit = entry->hitObjs;
        count = entry->hitObjCount;
        for (j = 0; j < count; j++, hit++)
        {
            if (hit->flags & HITOBJ_FLAG_DELETED)
                continue;
            if (strcmp(name, hit->joint->name) == 0)
            {
                if (hit->tris != NULL)
                {
                    __memFree(HEAP_MAP, hit->tris);
                    hit->tris = NULL;
                    hit->totalTri = 0;
                }
                hit->joint = NULL;
                hit->flags |= HITOBJ_FLAG_DELETED;
                func_8006f710();
                return;
            }
        }
    }
}

void hitMain()
{
    MapEntry * entry;
    MapWorkGroup * group;
    s32 j;
    s32 i;
    MapAnimObj * anim;
    bool changed;

    group = mapGetWork();
    func_8006f710();
    entry = group->entries;
    for (i = 0; i < group->entries[0].mapCount; entry++, i++)
    {
        anim = entry->animData;
        changed = false;
        for (j = 0; j < entry->animCount; j++, anim++)
        {
            MapFileMeshTracks * tracks = anim->fileData->meshTracks;
            if (!(anim->flags & 1))
                continue;
            if ((anim->flags & 2) && (anim->flags & 0x1000))
                continue;
            if (tracks == NULL)
                continue;
            for (s32 k = 0; k < tracks->count; k++)
            {
                HitObj * hit = hitNameToPtr(tracks->tracks[k]->meshName);
                if (hit != NULL)
                {
                    mapCalcAnimMatrix(hit->animMtx, hit->jointMtx, anim, tracks->tracks[k]);
                    hit->flags |= HITOBJ_FLAG_MTX_RECALC | 0x10;
                    anim->flags |= 0x1000;
                    changed = true;
                }
            }
        }
        if (changed)
        {
            Mtx34 mtx;
            PSMTXScale(mtx, 10.0f, 10.0f, 10.0f);
            hitReCalcMatrix2(entry->rootHitObj, mtx, false);
        }
    }
}

void hitRecalcMatrices()
{
    MapEntry * entry;
    MapWorkGroup * group;
    s32 i;
    s32 j;
    HitObj * hit;

    group = mapGetWork();
    entry = group->entries;
    for (i = 0; i < group->entries[0].mapCount; entry++, i++)
    {
        hit = entry->hitObjs;

        for (j = 0; j < entry->hitObjCount; j++, hit++)
        {
            if (hit->flags & HITOBJ_FLAG_MTX_RECALC)
                break;
        }
        if (j < entry->hitObjCount)
        {
            Mtx34 mtx;
            PSMTXScale(mtx, 10.0f, 10.0f, 10.0f);
            hitReCalcMatrix2(entry->rootHitObj, mtx, false);
        }
    }
}

void hitObjFlagOn(bool allowSubName, const char * name, u16 mask)
{
    HitObj * hitObj = !allowSubName ? hitNameToPtr(name) : hitSubNameToPtr(name);
    if (hitObj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(1, name);
        return;
    }
    hitObj->flags |= mask;
}

void hitObjFlagOff(bool allowSubName, const char * name, u16 mask)
{
    HitObj * hitObj = !allowSubName ? hitNameToPtr(name) : hitSubNameToPtr(name);
    if (hitObj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(1, name);
        return;
    }
    hitObj->flags &= ~mask;
}

void hitFlgOn(HitObj * hitObj, u16 mask, bool allowSiblings)
{
    hitObj->flags |= mask;
    if (hitObj->child != NULL)
        hitFlgOn(hitObj->child, mask, true);
    if (allowSiblings && hitObj->nextSibling != NULL)
        hitFlgOn(hitObj->nextSibling, mask, true);
}

void hitFlgOff(HitObj * hitObj, u16 mask, bool allowSiblings)
{
    hitObj->flags &= ~mask;
    if (hitObj->child != NULL)
        hitFlgOff(hitObj->child, mask, true);
    if (allowSiblings && hitObj->nextSibling != NULL)
        hitFlgOff(hitObj->nextSibling, mask, true);
}

void hitGrpFlagOn(bool allowSubName, const char * name, u16 mask)
{
    HitObj * hitObj = !allowSubName ? hitNameToPtr(name) : hitSubNameToPtr(name);
    if (hitObj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(1, name);
        return;
    }
    hitFlgOn(hitObj, mask, false);
}

void hitGrpFlagOff(bool allowSubName, const char * name, u16 mask)
{
    HitObj * hitObj = !allowSubName ? hitNameToPtr(name) : hitSubNameToPtr(name);
    if (hitObj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(1, name);
        return;
    }
    hitFlgOff(hitObj, mask, false);
}

void hitObjAttrOn(bool allowSubName, const char * name, u32 mask)
{
    HitObj * hitObj = !allowSubName ? hitNameToPtr(name) : hitSubNameToPtr(name);
    if (hitObj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(1, name);
        return;
    }
    hitObj->attr |= mask;
}

void hitObjAttrOff(bool allowSubName, const char * name, u32 mask)
{
    HitObj * hitObj = !allowSubName ? hitNameToPtr(name) : hitSubNameToPtr(name);
    if (hitObj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(1, name);
        return;
    }
    hitObj->attr &= ~mask;
}

void hitAtrOn(HitObj * hitObj, u32 mask, bool allowSiblings)
{
    hitObj->attr |= mask;
    if (hitObj->child != NULL)
        hitAtrOn(hitObj->child, mask, true);
    if (allowSiblings && hitObj->nextSibling != NULL)
        hitAtrOn(hitObj->nextSibling, mask, true);
}

void hitAtrOff(HitObj * hitObj, u32 mask, bool allowSiblings)
{
    hitObj->attr &= ~mask;
    if (hitObj->child != NULL)
        hitAtrOff(hitObj->child, mask, true);
    if (allowSiblings && hitObj->nextSibling != NULL)
        hitAtrOff(hitObj->nextSibling, mask, true);
}

void hitGrpAttrOn(bool allowSubName, const char * name, u32 mask)
{
    HitObj * hitObj = !allowSubName ? hitNameToPtr(name) : hitSubNameToPtr(name);
    if (hitObj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(1, name);
        return;
    }
    hitAtrOn(hitObj, mask, false);
}

void hitGrpAttrOff(bool allowSubName, const char * name, u32 mask)
{
    HitObj * hitObj = !allowSubName ? hitNameToPtr(name) : hitSubNameToPtr(name);
    if (hitObj == NULL)
    {
        if (!allowSubName)
            mapErrorEntry(1, name);
        return;
    }
    hitAtrOff(hitObj, mask, false);
}

void hitReCalcMatrix(HitObj * hitObj, Mtx34 parentMtx)
{
    hitObj->flags |= HITOBJ_FLAG_MTX_RECALC;
    hitReCalcMatrix2(hitObj, parentMtx, false);
    Vec3 pos;
    PSMTXMultVec(hitObj->jointMtxWithParent, &hitObj->joint->bboxMax, &pos);
    hitObj->unkDistance = PSVECDistance(&pos, &hitObj->processedPosition);
}

void hitReCalcMatrix2(HitObj * hitObj, Mtx34 parentMtx, bool force)
{
    bool update = false;
    if (hitObj->flags & HITOBJ_FLAG_MTX_RECALC)
        update = true;
    if (force)
        update = true;
    if (update)
    {
        if (hitObj->flags & 0x10)
            PSMTXConcat(parentMtx, hitObj->animMtx, hitObj->jointMtxWithParent);
        else
            PSMTXConcat(parentMtx, hitObj->jointMtx, hitObj->jointMtxWithParent);
        if (hitObj->flags & 0x2000)
        {
            PSMTXConcat(hitObj->jointMtxWithParent, hitObj->unkIdentityMtx,
                       hitObj->jointMtxWithParent);
        }
        hitObj->flags &= ~HITOBJ_FLAG_MTX_RECALC;
        if (hitObj->flags & HITOBJ_FLAG_BOUND_MAPOBJ)
        {
            PSMTXConcat(hitObj->jointMtxWithParent, hitObj->owner.mapObj->runtimeWorldMtx,
                       hitObj->jointMtxWithParent);
        }
        PSMTXMultVec(hitObj->jointMtxWithParent, &hitObj->position, &hitObj->processedPosition);
        hitCalcVtxPosition(hitObj);
        hitObj->flags &= ~HITOBJ_FLAG_MTX_RECALC;
        if (hitObj->child != NULL)
            hitReCalcMatrix2(hitObj->child, hitObj->jointMtxWithParent, true);
        if (hitObj->nextSibling != NULL)
            hitReCalcMatrix2(hitObj->nextSibling, parentMtx, force);
    }
    else
    {
        if (hitObj->child != NULL)
            hitReCalcMatrix2(hitObj->child, hitObj->jointMtxWithParent, force);
        if (hitObj->nextSibling != NULL)
            hitReCalcMatrix2(hitObj->nextSibling, parentMtx, force);
    }
}

// NOT_DECOMPILED hitCalcVtxPosition

static inline void relativePosition(const Vec3 * origin, const Vec3 * vertex, Vec3 * delta)
{
    delta->x = origin->x - vertex->x;
    delta->y = origin->y - vertex->y;
    delta->z = origin->z - vertex->z;
}

static inline f32 dot(const Vec3 * a, const Vec3 * b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void setHitNormal(HitCheckQuery * query, HitTriangle * tri, f32 side)
{
    if (side >= 0.0f)
        query->hitNormal = tri->normal;
    else
    {
        query->hitNormal.x = -1.0f * tri->normal.x;
        query->hitNormal.y = -1.0f * tri->normal.y;
        query->hitNormal.z = -1.0f * tri->normal.z;
    }
}

BOOL func_8006da4c(HitCheckQuery * query, HitTriangle * tri)
{
    Vec3 d0, d1, d2;
    Vec3 cross0, cross1, cross2;
    Vec3 offset;

    relativePosition(&query->targetPos, &tri->v0, &d0);
    f32 side = dot(&tri->normal, &d0);
    f32 direction;
    if (query->singleSided)
    {
        if (side < 0.0f)
            return false;
        PSVECCrossProduct(&query->targetDir, &tri->edge0, &cross0);
        if (dot(&d0, &cross0) < 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v1, &d1);
        PSVECCrossProduct(&query->targetDir, &tri->edge1, &cross1);
        if (dot(&d1, &cross1) < 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v2, &d2);
        PSVECCrossProduct(&query->targetDir, &tri->edge2, &cross2);
        if (dot(&d2, &cross2) < 0.0f)
            return false;
        direction = dot(&tri->normal, &query->targetDir);
    }
    else
    {
        direction = dot(&tri->normal, &query->targetDir);
        if (direction * side >= 0.0f)
            return false;
        PSVECCrossProduct(&query->targetDir, &tri->edge0, &cross0);
        if (side * dot(&d0, &cross0) < 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v1, &d1);
        PSVECCrossProduct(&query->targetDir, &tri->edge1, &cross1);
        if (side * dot(&d1, &cross1) < 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v2, &d2);
        PSVECCrossProduct(&query->targetDir, &tri->edge2, &cross2);
        if (side * dot(&d2, &cross2) < 0.0f)
            return false;
    }

    if (query->targetDistance >= 0.0f && -side / direction >= query->targetDistance)
        return false;
    query->targetDistance = -side / direction;
    offset.x = query->targetDir.x * query->targetDistance;
    offset.y = query->targetDir.y * query->targetDistance;
    offset.z = query->targetDir.z * query->targetDistance;
    query->hitPos.x = query->targetPos.x + offset.x;
    query->hitPos.y = query->targetPos.y + offset.y;
    query->hitPos.z = query->targetPos.z + offset.z;
    setHitNormal(query, tri, side);
    return true;
}

BOOL func_8006debc(HitCheckQuery * query, HitTriangle * tri)
{
    Vec3 d0, d1, d2;

    relativePosition(&query->targetPos, &tri->v0, &d0);
    f32 side = tri->normal.x * d0.x + tri->normal.y * d0.y + tri->normal.z * d0.z;
    f32 direction;
    if (query->singleSided)
    {
        if (side < 0.0f)
            return false;
        if (d0.z * tri->edge0.x - d0.x * tri->edge0.z < 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v1, &d1);
        if (d1.z * tri->edge1.x - d1.x * tri->edge1.z < 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v2, &d2);
        if (d2.z * tri->edge2.x - d2.x * tri->edge2.z < 0.0f)
            return false;
    }
    else
    {
        if (tri->normal.y * side <= 0.0f)
            return false;
        if (side * (d0.z * tri->edge0.x - d0.x * tri->edge0.z) < 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v1, &d1);
        if (side * (d1.z * tri->edge1.x - d1.x * tri->edge1.z) < 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v2, &d2);
        if (side * (d2.z * tri->edge2.x - d2.x * tri->edge2.z) < 0.0f)
            return false;
    }

    direction = -tri->normal.y;
    if (query->targetDistance >= 0.0f && -side / direction >= query->targetDistance)
        return false;
    query->targetDistance = -side / direction;
    query->hitPos.x = query->targetPos.x;
    query->hitPos.y = query->targetPos.y - query->targetDistance;
    query->hitPos.z = query->targetPos.z;
    setHitNormal(query, tri, side);
    return true;
}

BOOL func_8006e160(HitCheckQuery * query, HitTriangle * tri)
{
    Vec3 d0, d1, d2;

    relativePosition(&query->targetPos, &tri->v0, &d0);
    f32 side = tri->normal.x * d0.x + tri->normal.y * d0.y + tri->normal.z * d0.z;
    f32 direction;
    if (query->singleSided)
    {
        if (side < 0.0f)
            return false;
        if (d0.z * tri->edge0.x - d0.x * tri->edge0.z > 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v1, &d1);
        if (d1.z * tri->edge1.x - d1.x * tri->edge1.z > 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v2, &d2);
        if (d2.z * tri->edge2.x - d2.x * tri->edge2.z > 0.0f)
            return false;
    }
    else
    {
        if (tri->normal.y * side >= 0.0f)
            return false;
        if (side * (d0.z * tri->edge0.x - d0.x * tri->edge0.z) > 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v1, &d1);
        if (side * (d1.z * tri->edge1.x - d1.x * tri->edge1.z) > 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v2, &d2);
        if (side * (d2.z * tri->edge2.x - d2.x * tri->edge2.z) > 0.0f)
            return false;
    }

    direction = tri->normal.y;
    if (query->targetDistance >= 0.0f && -side / direction >= query->targetDistance)
        return false;
    query->targetDistance = -side / direction;
    query->hitPos.x = query->targetPos.x;
    query->hitPos.y = query->targetPos.y + query->targetDistance;
    query->hitPos.z = query->targetPos.z;
    setHitNormal(query, tri, side);
    return true;
}

// Scalar triple product with dir.y == 0. Arguments must be side-effect free.
// Keeping the expression in the caller lets MWCC share direction loads across the tests.
#define HORIZONTAL_EDGE(delta, edge, dir) \
    ((delta).x * (-(edge).y * (dir).z) + \
     (delta).y * ((edge).x * (dir).z - (edge).z * (dir).x) + \
     (delta).z * ((edge).y * (dir).x))

BOOL func_8006e400(HitCheckQuery * query, HitTriangle * tri)
{
    Vec3 d0, d1, d2;

    relativePosition(&query->targetPos, &tri->v0, &d0);
    f32 side = tri->normal.x * d0.x + tri->normal.y * d0.y + tri->normal.z * d0.z;
    f32 direction;
    if (query->singleSided)
    {
        if (side < 0.0f)
            return false;
        if (HORIZONTAL_EDGE(d0, tri->edge0, query->targetDir) < 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v1, &d1);
        if (HORIZONTAL_EDGE(d1, tri->edge1, query->targetDir) < 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v2, &d2);
        if (HORIZONTAL_EDGE(d2, tri->edge2, query->targetDir) < 0.0f)
            return false;
    }
    else
    {
        if (side * (tri->normal.x * query->targetDir.x + tri->normal.z * query->targetDir.z) >= 0.0f)
            return false;
        if (side * HORIZONTAL_EDGE(d0, tri->edge0, query->targetDir) < 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v1, &d1);
        if (side * HORIZONTAL_EDGE(d1, tri->edge1, query->targetDir) < 0.0f)
            return false;
        relativePosition(&query->targetPos, &tri->v2, &d2);
        if (side * HORIZONTAL_EDGE(d2, tri->edge2, query->targetDir) < 0.0f)
            return false;
    }

    direction = tri->normal.x * query->targetDir.x + tri->normal.z * query->targetDir.z;
    if (query->targetDistance >= 0.0f && -side / direction >= query->targetDistance)
        return false;
    query->targetDistance = -side / direction;
    query->hitPos.x = query->targetPos.x + query->targetDir.x * query->targetDistance;
    query->hitPos.y = query->targetPos.y;
    query->hitPos.z = query->targetPos.z + query->targetDir.z * query->targetDistance;
    setHitNormal(query, tri, side);
    return true;
}

#undef HORIZONTAL_EDGE

static inline f32 hitDot(const Vec3 * a, const Vec3 * b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline f32 hitDistance(const Vec3 * a, const Vec3 * b)
{
    return (f32) sqrt((a->x - b->x) * (a->x - b->x) +
                      (a->y - b->y) * (a->y - b->y) +
                      (a->z - b->z) * (a->z - b->z));
}

static inline void saveHitVectors(HitCheckQuery * query, Vec3 * position, Vec3 * normal)
{
    position->x = query->hitPos.x;
    position->y = query->hitPos.y;
    position->z = query->hitPos.z;
    normal->x = query->hitNormal.x;
    normal->y = query->hitNormal.y;
    normal->z = query->hitNormal.z;
}

static inline void setHitSidedness(HitCheckQuery * query, HitObj * hit)
{
    if (hit->joint->drawMode->cullMode == 1)
        query->singleSided = 1;
    else
        query->singleSided = 0;
}

HitObj * hitCheckVecFilter(HitCheckQuery * query, HitFilterCallback * filter)
{
    Vec3 position, normal, unitNormal, midpoint;
    HitObj * hit;
    HitObj * result;
    s32 i;
    HitTriangle * tri;
    mapGetWork();
    result = NULL;
    f32 dz = query->targetDir.z;
    f32 dx = query->targetDir.x;
    f32 dy = query->targetDir.y;
    if (!(dx * dx + dy * dy + dz * dz))
        return NULL;

    f32 best = -1.0f;
    f32 radius = query->targetDistance / 2.0f;
    midpoint.x = dx * radius;
    midpoint.y = dy * radius;
    midpoint.z = dz * radius;
    midpoint.x = query->targetPos.x + midpoint.x;
    midpoint.y = query->targetPos.y + midpoint.y;
    midpoint.z = query->targetPos.z + midpoint.z;
    hit = activeHits;
    if (0.0f == dy)
    {
        for (; hit != NULL; hit = hit->nextActive)
        {
            if (filter != NULL && !filter(query, hit))
                continue;
            if (hitDistance(&midpoint, &hit->processedPosition) > radius + hit->unkDistance)
                continue;
            setHitSidedness(query, hit);
            tri = hit->tris;
            for (i = 0; i < hit->totalTri; i++, tri++)
            {
                if (query->singleSided && hitDot(&tri->normal, &query->targetDir) >= 0.0f)
                    continue;
                if (func_8006e400(query, tri) && (best < 0.0f || best > query->targetDistance))
                {
                    best = query->targetDistance;
                    result = hit;
                    saveHitVectors(query, &position, &normal);
                }
            }
        }
    }
    else if (0.0f == dx && 0.0f == dz)
    {
        if (-1.0f == dy)
        {
            for (; hit != NULL; hit = hit->nextActive)
            {
                if (filter != NULL && !filter(query, hit))
                    continue;
                if (hitDistance(&midpoint, &hit->processedPosition) > radius + hit->unkDistance)
                    continue;
                setHitSidedness(query, hit);
                tri = hit->tris;
                for (i = 0; i < hit->totalTri; i++, tri++)
                {
                    if (query->singleSided && tri->normal.y <= 0.0f)
                        continue;
                    if (func_8006debc(query, tri) && (best < 0.0f || best > query->targetDistance))
                    {
                        best = query->targetDistance;
                        result = hit;
                        saveHitVectors(query, &position, &normal);
                    }
                }
            }
        }
        else if (1.0f == dy)
        {
            for (; hit != NULL; hit = hit->nextActive)
            {
                if (filter != NULL && !filter(query, hit))
                    continue;
                if (hitDistance(&midpoint, &hit->processedPosition) > radius + hit->unkDistance)
                    continue;
                setHitSidedness(query, hit);
                tri = hit->tris;
                for (i = 0; i < hit->totalTri; i++, tri++)
                {
                    if (query->singleSided && tri->normal.y >= 0.0f)
                        continue;
                    if (func_8006e160(query, tri) && (best < 0.0f || best > query->targetDistance))
                    {
                        best = query->targetDistance;
                        result = hit;
                        saveHitVectors(query, &position, &normal);
                    }
                }
            }
        }
        else
            goto general; // Non-unit vertical rays still need the general test.
    }
    else
    {
general:
        for (; hit != NULL; hit = hit->nextActive)
        {
            if (filter != NULL && !filter(query, hit))
                continue;
            if (hitDistance(&midpoint, &hit->processedPosition) > radius + hit->unkDistance)
                continue;
            setHitSidedness(query, hit);
            tri = hit->tris;
            for (i = 0; i < hit->totalTri; i++, tri++)
            {
                if (query->singleSided && hitDot(&tri->normal, &query->targetDir) >= 0.0f)
                    continue;
                if (func_8006da4c(query, tri) && (best < 0.0f || best > query->targetDistance))
                {
                    best = query->targetDistance;
                    result = hit;
                    saveHitVectors(query, &position, &normal);
                }
            }
        }
    }

    if (result == NULL)
        return NULL;
    PSVECNormalize(&normal, &unitNormal);
    query->targetDistance = best;
    query->hitPos.x = position.x;
    query->hitPos.y = position.y;
    query->hitPos.z = position.z;
    query->hitNormal.x = unitNormal.x;
    query->hitNormal.y = unitNormal.y;
    query->hitNormal.z = unitNormal.z;
    return result;
}

HitObj * hitCheckFilter(f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz, HitFilterCallback * filter,
                        f32 * hitX, f32 * hitY, f32 * hitZ, f32 * distance,
                        f32 * normalX, f32 * normalY, f32 * normalZ)
{
    HitCheckQuery data;
    HitCheckQuery * query = &data;
    query->targetPos = (Vec3) {x, y, z};
    query->targetDir = (Vec3) {dx, dy, dz};
    query->targetDistance = *distance;
    HitObj * hit = hitCheckVecFilter(query, filter);
    if (hit == NULL)
        return NULL;
    *distance = query->targetDistance;
    *hitX = query->hitPos.x;
    *hitY = query->hitPos.y;
    *hitZ = query->hitPos.z;
    *normalX = query->hitNormal.x;
    *normalY = query->hitNormal.y;
    *normalZ = query->hitNormal.z;
    return hit;
}

BOOL fn_8006EE04(HitCheckQuery * query, HitObj * hit)
{
    if (hit->joint->drawMode->cullMode == 1)
        query->singleSided = 1;
    else
        query->singleSided = 0;
    s32 i;
    HitTriangle * tri = hit->tris;
    for (i = 0; i < hit->totalTri; i++, tri++)
    {
        if (query->singleSided && hitDot(&tri->normal, &query->targetDir) >= 0.0f)
            continue;
        if (func_8006e400(query, tri))

            return true;
    }
    return false;
}

BOOL chkFilterAttr(HitCheckQuery * query, HitObj * hitObj)
{
    return (hitObj->attr & query->user0) == 0;
}

HitObj * hitCheckAttr(f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz, u32 mask,
                        f32 * hitX, f32 * hitY, f32 * hitZ, f32 * distance,
                        f32 * normalX, f32 * normalY, f32 * normalZ)
{
    HitCheckQuery data;
    HitCheckQuery * query = &data;
    query->targetPos = (Vec3) {x, y, z};
    query->targetDir = (Vec3) {dx, dy, dz};
    query->targetDistance = *distance;
    query->user0 = mask;
    HitObj * hit = hitCheckVecFilter(query, chkFilterAttr);
    if (hit == NULL)
        return NULL;
    *distance = query->targetDistance;
    *hitX = query->hitPos.x;
    *hitY = query->hitPos.y;
    *hitZ = query->hitPos.z;
    *normalX = query->hitNormal.x;
    *normalY = query->hitNormal.y;
    *normalZ = query->hitNormal.z;
    return hit;
}

// NOT_DECOMPILED fn_8006F010

static inline f32 hitDistanceXY(Vec3 * point, Vec3 * origin, Vec3 * delta)
{
    delta->x = point->x - origin->x;
    delta->y = point->y - origin->y;
    delta->z = point->z - origin->z;
    return (f32) sqrt(delta->x * delta->x + delta->y * delta->y);
}

static inline f32 hitBoundsDistance(HitObj * hit, Vec3 * pos, f32 * extent)
{
    if (hit->attr & 0x40000000U)
    {
        Vec3 delta;
        f32 distance = hitDistanceXY(pos, &hit->processedPosition, &delta);
        PSMTXMultVec(hit->jointMtxWithParent, &hit->joint->bboxMax, &delta);
        *extent = hitDistanceXY(&delta, &hit->processedPosition, &delta);
        return distance;
    }
    else
    {
        f32 distance = hitDistance(pos, &hit->processedPosition);
        *extent = hit->unkDistance;
        return distance;
    }
}

HitObj * fn_8006F364(HitFilterCallback * filter, Vec3 * direction, s32 mode,
                     f32 x, f32 y, f32 z, f32 radius)
{
    MapEntry * entry;
    MapWorkGroup * group;
    s32 i, j;
    s32 bestHit, bestMap;
    HitCheckQuery * query;
    HitObj * hit;

    group = mapGetWork();
    HitCheckQuery storage;
    query = &storage;
    Vec3 pos = { x, y, z };
    f32 closest = -1.0f;
    query->user0 = mode ? 0x20000000U : 0x40000000U;
    entry = group->entries;
    bestHit = -1;

    for (i = 0; i < group->entries[0].mapCount; entry++, i++)
    {
        hit = entry->hitObjs;
        for (j = 0; j < entry->hitObjCount; j++, hit++)
        {
            if (hit->flags & (HITOBJ_FLAG_DELETED | 4 | HITOBJ_FLAG_DISABLE))
                continue;
            if (hit->joint->partTableCount == 0)
                continue;
            if (hit->attr & query->user0)
                continue;

            f32 extent;
            f32 distance = hitBoundsDistance(hit, &pos, &extent);
            if (distance > radius + extent)
                continue;
            if (filter != NULL && !filter(query, hit))
                continue;
            if ((closest < 0.0f || closest > distance) && fn_8006F010(hit, &pos, direction, radius))
            {
                closest = distance;
                bestHit = j;
                bestMap = i;
            }
        }
    }
    if (bestHit < 0)
        return NULL;
    return &group->entries[bestMap].hitObjs[bestHit];
}

void func_8006f710()
{
    MapWorkGroup * group;
    MapEntry * entry;
    s32 i;
    s32 j;
    HitObj * hit;
    HitObj * last;

    group = mapGetWork();
    entry = group->entries;
    activeHits = NULL;
    last = NULL;
    for (i = 0; i < group->entries[0].mapCount; i++, entry++)
    {
        hit = entry->hitObjs;
        for (j = 0; j < entry->hitObjCount; j++, hit++)
        {
            if (hit->flags & (HITOBJ_FLAG_DELETED | 4 | HITOBJ_FLAG_DISABLE))
                continue;
            if (hit->joint == NULL || hit->joint->partTableCount == 0)
                continue;
            if (last == NULL)
            {
                activeHits = hit;
                last = hit;
            }
            else
            {
                last->nextActive = hit;
                last = hit;
            }
        }
    }
    if (last != NULL)
        last->nextActive = NULL;
}

void func_8006f7cc(const char * name, f32 x, f32 y, f32 z)
{
    HitObj * hitObj = hitNameToPtr(name);
    if (hitObj == NULL)
        return;
    if (!(hitObj->flags & HITOBJ_FLAG_MTX_RECALC))
        PSMTXIdentity(hitObj->unkIdentityMtx);
    Mtx34 mtx;
    PSMTXTrans(mtx, x / 10.0f, y / 10.0f, z / 10.0f);
    PSMTXConcat(hitObj->unkIdentityMtx, mtx, hitObj->unkIdentityMtx);
    hitObj->flags |= HITOBJ_FLAG_MTX_RECALC | 0x2000;
}

void func_8006f884(const char * name, f32 x, f32 y, f32 z)
{
    HitObj * hitObj = hitNameToPtr(name);
    if (hitObj == NULL)
        return;
    if (!(hitObj->flags & HITOBJ_FLAG_MTX_RECALC))
        PSMTXIdentity(hitObj->unkIdentityMtx);
    Mtx34 mtx;
    PSMTXScale(mtx, x, y, z);
    PSMTXConcat(hitObj->unkIdentityMtx, mtx, hitObj->unkIdentityMtx);
    hitObj->flags |= HITOBJ_FLAG_MTX_RECALC | 0x2000;
}

HitObj * hitNameToPtr(const char * name)
{
    MapEntry * entry;
    s32 mapCount;
    s32 count;
    s32 j;
    s32 i;
    HitObj * hit;

    MapWorkGroup * group = mapGetWork();
    if (name == NULL)
        return NULL;
    mapCount = group->entries[0].mapCount;
    entry = group->entries;
    for (i = 0; i < mapCount; entry++, i++)
    {
        hit = entry->hitObjs;
        count = entry->hitObjCount;
        for (j = 0; j < count; j++, hit++)
        {
            if (hit->flags & HITOBJ_FLAG_DELETED)
                continue;
            if (strcmp(hit->joint->name, name) == 0)
                return hit;
        }
    }
    return NULL;
}

HitObj * hitSubNameToPtr(const char * name)
{
    MapEntry * entry;
    s32 mapCount;
    s32 count;
    s32 j;
    s32 i;
    HitObj * hit;

    MapWorkGroup * group = mapGetWork();
    if (name == NULL)
        return NULL;
    mapCount = group->entries[0].mapCount;
    entry = group->entries;
    for (i = 0; i < mapCount; entry++, i++)
    {
        hit = entry->hitObjs;
        count = entry->hitObjCount;
        for (j = 0; j < count; j++, hit++)
        {
            if (hit->flags & HITOBJ_FLAG_DELETED)
                continue;
            if (strstr(hit->joint->name, name) != NULL)
                return hit;
        }
    }
    return NULL;
}

void hitObjGetPosSub(HitObj * hit, Vec3 * pos, s32 * count, bool allowSiblings)
{
    if (hit->child != NULL)
        hitObjGetPosSub(hit->child, pos, count, true);
    else
    {
        Vec3 worldPos;
        PSMTXMultVec(hit->jointMtxWithParent, &hit->position, &worldPos);
        PSVECAdd(pos, &worldPos, pos);
        (*count)++;
    }
    if (allowSiblings && hit->nextSibling != NULL)
        hitObjGetPosSub(hit->nextSibling, pos, count, true);
}

void hitObjGetPos(const char * name, Vec3 * posOut)
{
    s32 count = 0;
    Vec3 pos = {0.0f, 0.0f, 0.0f};
    HitObj * hit = hitNameToPtr(name);
    if (hit == NULL)
    {
        *posOut = (Vec3) {0.0f, 0.0f, 0.0f};
        return;
    }
    hitObjGetPosSub(hit, &pos, &count, false);
    PSVECScale(&pos, posOut, 1.0f / count);
}

void hitObjGetNormal(const char * name, Vec3 * normalOut)
{
    HitObj * hit = hitNameToPtr(name);
    if (hit != NULL && hit->joint->partTableCount > 0)
        PSVECNormalize(&hit->tris->normal, normalOut);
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

void hitGetMapEntryBbox(s32 mapEntryIdx, Vec3 * minOut, Vec3 * maxOut)
{
    MapEntry * entry = &mapGetWork()->entries[mapEntryIdx];
    *minOut = (Vec3) {0.0f, 0.0f, 0.0f};
    *maxOut = (Vec3) {0.0f, 0.0f, 0.0f};
    HitObj * hit = entry->hitObjs;
    for (s32 i = 0; i < entry->hitObjCount; i++, hit++)
    {
        if (hit->joint == NULL || hit->joint->partTableCount == 0)
            continue;
        Vec3 pos;
        PSMTXMultVec(hit->jointMtxWithParent, &hit->joint->bboxMin, &pos);
        includePosition(minOut, maxOut, &pos);
        PSMTXMultVec(hit->jointMtxWithParent, &hit->joint->bboxMax, &pos);
        includePosition(minOut, maxOut, &pos);
    }
}

void hitGetBboxFromHitObj(HitObj * hit, Vec3 * minOut, Vec3 * maxOut, bool chkSiblings)
{
    if (hit->child != NULL)
        hitGetBboxFromHitObj(hit->child, minOut, maxOut, true);
    else
    {
        Vec3 pos;
        Vec3 local;
        const Vec3 * bboxMin = &hit->joint->bboxMin;
        local.x = bboxMin->x;
        local.y = bboxMin->y;
        local.z = bboxMin->z;
        local.x += 0.1f;
        local.y += 0.1f;
        local.z += 0.1f;
        PSMTXMultVec(hit->jointMtxWithParent, &local, &pos);
        includePosition(minOut, maxOut, &pos);

        const Vec3 * bboxMax = &hit->joint->bboxMax;
        local.x = bboxMax->x;
        local.y = bboxMax->y;
        local.z = bboxMax->z;
        local.x -= 0.1f;
        local.y -= 0.1f;
        local.z -= 0.1f;
        PSMTXMultVec(hit->jointMtxWithParent, &local, &pos);
        includePosition(minOut, maxOut, &pos);
    }
    if (chkSiblings && hit->nextSibling != NULL)
        hitGetBboxFromHitObj(hit->nextSibling, minOut, maxOut, true);
}

void func_80070790(const char * name, Vec3 * minOut, Vec3 * maxOut)
{
    HitObj * hit = hitNameToPtr(name);
    *minOut = (Vec3) {10000.0f, 10000.0f, 10000.0f};
    *maxOut = (Vec3) {-10000.0f, -10000.0f, -10000.0f};
    if (hit == NULL)
    {
        *minOut = (Vec3) {0.0f, 0.0f, 0.0f};
        *maxOut = (Vec3) {0.0f, 0.0f, 0.0f};
        return;
    }
    hitGetBboxFromHitObj(hit, minOut, maxOut, false);
}

const char * hitGetName(HitObj * hitObj)
{
    if (hitObj == NULL)
        return "";
    if (hitObj->flags & HITOBJ_FLAG_DELETED)
        return "";
    if (hitObj->joint == NULL)
        return "";

    s32 count;
    s32 i;
    HitObj * start;
    MapWorkGroup * group;
    MapEntry * entry;

    group = mapGetWork();
    entry = group->entries;
    count = entry->mapCount;
    for (i = 0; i < count; entry++, i++)
    {
        u32 size = (sizeof(HitObj) * (entry->hitObjCount + 512) + 31) & ~31;
        start = entry->hitObjs;
        if (hitObj >= start && (u8 *) hitObj < (u8 *) start + size)
            break;
    }
    if (i >= count)
        return "";
    return hitObj->joint->name;
}

u32 hitGetAttr(HitObj * hitObj)
{
    if (hitObj != NULL)
        return hitObj->attr;
    return 0;
}

void hitBindMapObj(const char * hitName, const char * mapObjName)
{
    HitObj * hitObj = hitNameToPtr(hitName);
    MapObj * mapObj = mapGetMapObj(mapObjName);
    if (mapObj == NULL)
    {
        mapErrorEntry(0, mapObjName);
        return;
    }
    if (hitObj == NULL)
    {
        mapErrorEntry(1, hitName);
        return;
    }
    hitObj->owner.mapObj = mapObj;
    hitObj->flags |= HITOBJ_FLAG_BOUND_MAPOBJ;
}

void hitBindUpdate(const char * name)
{
    HitObj * hitObj = hitNameToPtr(name);
    if (hitObj == NULL)
    {
        mapErrorEntry(1, name);
        return;
    }
    if (hitObj->flags & HITOBJ_FLAG_BOUND_MAPOBJ)
    {
        if (hitObj->parent != NULL)
            hitReCalcMatrix(hitObj, hitObj->parent->jointMtxWithParent);
        else
        {
            Mtx34 mtx;
            PSMTXScale(mtx, 10.0f, 10.0f, 10.0f);
            hitReCalcMatrix(hitObj, mtx);
        }
    }
}

// US0 checks the count before using these fixed-size arrays. Keep each nearest
// distance separate from the query fields updated by the triangle tests.
const s32 CHECK_MAX = 50;

static inline void storeQueryResult(HitCheckQuery * query, const f32 * distance,
                                    const Vec3 * position, Vec3 * normal, Vec3 * unitNormal)
{
    PSVECNormalize(normal, unitNormal);
    query->targetDistance = *distance;
    query->hitPos.x = position->x;
    query->hitPos.y = position->y;
    query->hitPos.z = position->z;
    query->hitNormal.x = unitNormal->x;
    query->hitNormal.y = unitNormal->y;
    query->hitNormal.z = unitNormal->z;
}

HitObj * hitCheckVecFilter2(HitCheckRay * rays, s32 num, HitFilterCallback * filter,
                            Vec3 * axis, f32 size)
{
    Vec3 positions[CHECK_MAX], normals[CHECK_MAX];
    f32 distances[CHECK_MAX], best[CHECK_MAX];
    Vec3 unitNormal;
    HitObj * hits[CHECK_MAX];
    HitObj * hit;
    s32 j;
    HitObj * result;
    s32 i;
    HitTriangle * tri;

    mapGetWork();
    SPM_ASSERT_NM_(3116, num > 0 && num <= CHECK_MAX)
    if (rays->query.targetDir.y == 0.0f)
        __assert2(__FILE__, 3117, "hcp->dir.y != 0.0f",
                  "hitCheckVecFilter2() を使いましょう(%.3f)", rays->query.targetDir.y);
    if ((rays->query.targetDir.x != 0.0f || rays->query.targetDir.z != 0.0f) == false)
        __assert2(__FILE__, 3118, "(hcp->dir.x != 0.0f || hcp->dir.z != 0.0f)",
                  "hitCheckVecFilter2() を使いましょう(%.3f %.3f)",
                  rays->query.targetDir.x, rays->query.targetDir.z);

    for (s32 i = 0; i < num; i++)
    {
        best[i] = -1.0f;
        hits[i] = NULL;
        rays[i].hit = NULL;
    }
    if (!hitDot(&rays->query.targetDir, &rays->query.targetDir))
        return NULL;

    for (hit = activeHits; hit != NULL; hit = hit->nextActive)
    {
        Vec3 delta = {hit->processedPosition.x - rays->query.targetPos.x,
                      hit->processedPosition.y - rays->query.targetPos.y,
                      hit->processedPosition.z - rays->query.targetPos.z};
        if (filter != NULL && !filter(&rays->query, hit))
            continue;
        if (fabsf(hitDot(&rays->query.targetDir, &delta)) > rays->query.targetDistance + hit->unkDistance)
            continue;
        if (fabsf(hitDot(axis, &delta)) > size + hit->unkDistance)
            continue;

        u32 singleSided = hit->joint->drawMode->cullMode == 1;
        for (s32 i = 0; i < num; i++)
            rays[i].query.singleSided = singleSided;
        tri = hit->tris;
        for (j = 0; j < hit->totalTri; j++, tri++)
        {
            if (rays->query.singleSided && hitDot(&tri->normal, &rays->query.targetDir) >= 0.0f)
                continue;
            for (i = 0; i < num; i++)
            {
                HitCheckQuery * query = &rays[i].query;
                if (func_8006da4c(query, tri) &&
                    (best[i] < 0.0f || best[i] > query->targetDistance))
                {
                    best[i] = query->targetDistance;
                    distances[i] = query->targetDistance;
                    saveHitVectors(query, &positions[i], &normals[i]);
                    hits[i] = hit;
                }
            }
        }
    }

    result = NULL;
    for (i = 0; i < num; i++)
    {
        rays[i].hit = hits[i];
        if (hits[i] != NULL)
        {
            result = hits[i];
            storeQueryResult(&rays[i].query, &distances[i], &positions[i], &normals[i], &unitNormal);
        }
    }
    return result;
}

HitObj * fn_80070F9C(HitCheckRay * rays, s32 num, HitFilterCallback * filter, f32 size)
{
    Vec3 positions[CHECK_MAX], normals[CHECK_MAX], midpoints[CHECK_MAX];
    f32 distances[CHECK_MAX], best[CHECK_MAX], radii[CHECK_MAX];
    HitObj * hits[CHECK_MAX];
    HitObj * result;
    s32 i;
    HitObj * hit;
    HitCheckRay * ray;
    HitTriangle * tri;
    s32 j;
    Vec3 unitNormal;

    mapGetWork();
    SPM_ASSERT_(3208, num > 0 && num <= CHECK_MAX, "num = %d", num)

    for (s32 i = 0; i < num; i++)
    {
        best[i] = -1.0f;
        hits[i] = NULL;
        radii[i] = rays[i].query.targetDistance / 2.0f;
        PSVECScale(&rays[i].query.targetDir, &midpoints[i], radii[i]);
        PSVECAdd(&rays[i].query.targetPos, &midpoints[i], &midpoints[i]);
        rays[i].hit = NULL;
    }
    if (!hitDot(&rays->query.targetDir, &rays->query.targetDir))
        return NULL;

    for (hit = activeHits; hit != NULL; hit = hit->nextActive)
    {
        if (filter != NULL && !filter(&rays->query, hit))
            continue;
        u32 singleSided = hit->joint->drawMode->cullMode == 1;
        ray = rays;
        for (i = 0; i < num; ray++, i++)
        {
            HitCheckQuery * query = &ray->query;
            if (0.0f == query->targetDir.y)
            {
                Vec3 delta = {hit->processedPosition.x - query->targetPos.x,
                              hit->processedPosition.y - query->targetPos.y,
                              hit->processedPosition.z - query->targetPos.z};
                f32 radius = query->targetDistance + hit->unkDistance;
                if (delta.x * delta.x + delta.z * delta.z > radius * radius)
                    continue;
                if (fabsf(delta.y) > size + hit->unkDistance)
                    continue;
                query->singleSided = singleSided;
                for (j = 0, tri = hit->tris; j < hit->totalTri; j++, tri++)
                {
                    if (query->singleSided && hitDot(&tri->normal, &query->targetDir) >= 0.0f)
                        continue;
                    if (func_8006e400(query, tri) &&
                        (best[i] < 0.0f || best[i] > query->targetDistance))
                    {
                        best[i] = query->targetDistance;
                        distances[i] = query->targetDistance;
                        saveHitVectors(query, &positions[i], &normals[i]);
                        hits[i] = hit;
                    }
                }
            }
            else
            {
                if (0.0f == query->targetDir.x && 0.0f == query->targetDir.z)
                {
                    if (-1.0f == query->targetDir.y)
                    {
                        Vec3 delta = {hit->processedPosition.x - query->targetPos.x,
                                      hit->processedPosition.y - query->targetPos.y,
                                      hit->processedPosition.z - query->targetPos.z};
                        f32 radius = size + hit->unkDistance;
                        if (fabsf(delta.y) > query->targetDistance + hit->unkDistance)
                            continue;
                        if (delta.x * delta.x + delta.z * delta.z > radius * radius)
                            continue;
                        query->singleSided = singleSided;
                        tri = hit->tris;
                        for (j = 0; j < hit->totalTri; j++, tri++)
                        {
                            if (query->singleSided && tri->normal.y <= 0.0f)
                                continue;
                            if (func_8006debc(query, tri) &&
                                (best[i] < 0.0f || best[i] > query->targetDistance))
                            {
                                best[i] = query->targetDistance;
                                distances[i] = query->targetDistance;
                                saveHitVectors(query, &positions[i], &normals[i]);
                                hits[i] = hit;
                            }
                        }
                        continue;
                    }
                    if (1.0f == query->targetDir.y)
                    {
                        Vec3 delta = {hit->processedPosition.x - query->targetPos.x,
                                      hit->processedPosition.y - query->targetPos.y,
                                      hit->processedPosition.z - query->targetPos.z};
                        f32 radius = size + hit->unkDistance;
                        if (fabsf(delta.y) > query->targetDistance + hit->unkDistance)
                            continue;
                        if (delta.x * delta.x + delta.z * delta.z > radius * radius)
                            continue;
                        query->singleSided = singleSided;
                        tri = hit->tris;
                        for (j = 0; j < hit->totalTri; j++, tri++)
                        {
                            if (query->singleSided && tri->normal.y >= 0.0f)
                                continue;
                            if (func_8006e160(query, tri) &&
                                (best[i] < 0.0f || best[i] > query->targetDistance))
                            {
                                best[i] = query->targetDistance;
                                distances[i] = query->targetDistance;
                                saveHitVectors(query, &positions[i], &normals[i]);
                                hits[i] = hit;
                            }
                        }
                        continue;
                    }
                }
                if (PSVECDistance(&midpoints[i], &hit->processedPosition) >
                    hit->unkDistance + radii[i])
                    continue;
                query->singleSided = singleSided;
                tri = hit->tris;
                for (j = 0; j < hit->totalTri; j++, tri++)
                {
                    if (query->singleSided && hitDot(&tri->normal, &query->targetDir) >= 0.0f)
                        continue;
                    if (func_8006da4c(query, tri) &&
                        (best[i] < 0.0f || best[i] > query->targetDistance))
                    {
                        best[i] = query->targetDistance;
                        distances[i] = query->targetDistance;
                        saveHitVectors(query, &positions[i], &normals[i]);
                        hits[i] = hit;
                    }
                }
            }
        }
    }
    result = NULL;
    for (s32 i = 0; i < num; i++)
    {
        rays[i].hit = hits[i];
        if (hits[i] != NULL)
        {
            result = hits[i];
            storeQueryResult(&rays[i].query, &distances[i], &positions[i], &normals[i], &unitNormal);
        }
    }
    return result;
}
HitObj * fn_800716C0(HitCheckQuery * query, HitFilterCallback * filter, HitTriangle * out)
{
    Vec3 position, normal, unitNormal, midpoint;
    HitTriangle * selected;
    HitObj * hit;
    HitObj * result;
    HitTriangle * tri;
    s32 i;
    mapGetWork();
    result = NULL;
    selected = NULL;
    f32 dz = query->targetDir.z;
    f32 dx = query->targetDir.x;
    f32 dy = query->targetDir.y;
    if (!(dx * dx + dy * dy + dz * dz))
        return NULL;

    f32 best = -1.0f;
    f32 radius = query->targetDistance / 2.0f;
    midpoint.x = dx * radius;
    midpoint.y = dy * radius;
    midpoint.z = dz * radius;
    midpoint.x = query->targetPos.x + midpoint.x;
    midpoint.y = query->targetPos.y + midpoint.y;
    midpoint.z = query->targetPos.z + midpoint.z;
    hit = activeHits;
    if (0.0f == dy)
    {
        for (; hit != NULL; hit = hit->nextActive)
        {
            if (filter != NULL && !filter(query, hit))
                continue;
            if (hitDistance(&midpoint, &hit->processedPosition) > radius + hit->unkDistance)
                continue;
            setHitSidedness(query, hit);
            HitTriangle * horizontalTri = hit->tris;
            for (i = 0; i < hit->totalTri; i++, horizontalTri++)
            {
                if (query->singleSided && hitDot(&horizontalTri->normal, &query->targetDir) >= 0.0f)
                    continue;
                if (func_8006e400(query, horizontalTri) && (best < 0.0f || best > query->targetDistance))
                {
                    best = query->targetDistance;
                    result = hit;
                    selected = horizontalTri;
                    saveHitVectors(query, &position, &normal);
                }
            }
        }
    }
    else if (0.0f == dx && 0.0f == dz)
    {
        if (-1.0f == dy)
        {
            for (; hit != NULL; hit = hit->nextActive)
            {
                if (filter != NULL && !filter(query, hit))
                    continue;
                if (hitDistance(&midpoint, &hit->processedPosition) > radius + hit->unkDistance)
                    continue;
                setHitSidedness(query, hit);
                tri = hit->tris;
                for (i = 0; i < hit->totalTri; i++, tri++)
                {
                    if (query->singleSided && tri->normal.y <= 0.0f)
                        continue;
                    if (func_8006debc(query, tri) && (best < 0.0f || best > query->targetDistance))
                    {
                        best = query->targetDistance;
                        result = hit;
                        selected = tri;
                        saveHitVectors(query, &position, &normal);
                    }
                }
            }
        }
        else if (1.0f == dy)
        {
            for (; hit != NULL; hit = hit->nextActive)
            {
                if (filter != NULL && !filter(query, hit))
                    continue;
                if (hitDistance(&midpoint, &hit->processedPosition) > radius + hit->unkDistance)
                    continue;
                setHitSidedness(query, hit);
                tri = hit->tris;
                for (i = 0; i < hit->totalTri; i++, tri++)
                {
                    if (query->singleSided && tri->normal.y >= 0.0f)
                        continue;
                    if (func_8006e160(query, tri) && (best < 0.0f || best > query->targetDistance))
                    {
                        best = query->targetDistance;
                        result = hit;
                        selected = tri;
                        saveHitVectors(query, &position, &normal);
                    }
                }
            }
        }
        else
            goto general; // Non-unit vertical rays still need the general test.
    }
    else
    {
general:
        for (; hit != NULL; hit = hit->nextActive)
        {
            if (filter != NULL && !filter(query, hit))
                continue;
            if (hitDistance(&midpoint, &hit->processedPosition) > radius + hit->unkDistance)
                continue;
            setHitSidedness(query, hit);
            tri = hit->tris;
            for (i = 0; i < hit->totalTri; i++, tri++)
            {
                if (query->singleSided && hitDot(&tri->normal, &query->targetDir) >= 0.0f)
                    continue;
                if (func_8006da4c(query, tri) && (best < 0.0f || best > query->targetDistance))
                {
                    best = query->targetDistance;
                    result = hit;
                    selected = tri;
                    saveHitVectors(query, &position, &normal);
                }
            }
        }
    }

    if (result == NULL)
        return NULL;
    PSVECNormalize(&normal, &unitNormal);
    *out = *selected;
    query->targetDistance = best;
    query->hitPos.x = position.x;
    query->hitPos.y = position.y;
    query->hitPos.z = position.z;
    query->hitNormal.x = unitNormal.x;
    query->hitNormal.y = unitNormal.y;
    query->hitNormal.z = unitNormal.z;
    return result;
}

s32 fn_80071E2C(HitFilterCallback * filter, s32 mode, HitObj ** hits, s32 capacity,
                f32 x, f32 y, f32 z, f32 radius)
{
    MapEntry * entry;
    MapWorkGroup * group;
    s32 i, j;
    HitCheckQuery * query;
    s32 count;
    HitObj * hit;

    group = mapGetWork();
    HitCheckQuery storage;
    query = &storage;
    Vec3 pos = { x, y, z };
    count = 0;
    // This path passes scratch space to the filter without initializing its fields.
    u32 mask = mode ? 0x40000000U : 0x20000000U;
    entry = group->entries;

    for (i = 0; i < group->entries[0].mapCount; entry++, i++)
    {
        hit = entry->hitObjs;
        for (j = 0; j < entry->hitObjCount; j++, hit++)
        {
            if (hit->flags & (HITOBJ_FLAG_DELETED | 4 | HITOBJ_FLAG_DISABLE))
                continue;
            if (hit->joint->partTableCount == 0)
                continue;
            if (!(hit->attr & mask))
                continue;

            f32 extent;
            f32 distance = hitBoundsDistance(hit, &pos, &extent);
            if (distance > radius + extent)
                continue;
            if (filter != NULL && !filter(query, hit))
                continue;
            if (count < capacity)
            {
                *hits++ = hit;
                count++;
            }
        }
    }
    return count;
}

}
