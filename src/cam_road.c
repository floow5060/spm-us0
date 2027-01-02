/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/system.h>
#include <spm/spmario.h>
#include <msl/math.h>
#include <msl/string.h>

extern "C" {

// US0 road file fields accessed by the loader, camera switches and mesh queries.
typedef struct
{
    char name[0x20]; // Upper bound from the next observed field
    s32 unknown_0x20;
    u8 unknown_0x24[4];
    BOOL disabled3d;
    BOOL disabled2d;
    BOOL disabled;
    u8 unknown_0x34[0x7c - 0x34];
    f32 unknown_0x7c;
    u8 unknown_0x80[0x8c - 0x80];
    f32 height;
    u8 unknown_0x90[0xa8 - 0x90];
    s32 firstMesh;
    s32 meshCount;
    u8 unknown_0xb0[8];
} RoadEntry;
SIZE_ASSERT(RoadEntry, 0xb8)

typedef struct
{
    u8 unknown_0x0[0x58];
    s32 firstVertex;
    u8 unknown_0x5c[4];
    s32 firstFace;
    s32 faceCount;
} RoadMesh;
SIZE_ASSERT(RoadMesh, 0x68)

typedef struct
{
    s32 firstIndex;
    s32 indexCount;
} RoadFace;
SIZE_ASSERT(RoadFace, 8)

typedef struct
{
    f32 t;
    u8 unknown_0x4[4];
    f32 unknown_0x8;
    Vec3 unknown_0xc;
    Vec3 unknown_0x18;
    s32 unknown_0x24;
    u32 flags;
} RoadResult;
SIZE_ASSERT(RoadResult, 0x2c)

typedef struct RoadFile
{
    u8 unknown_0x0[0x44];
    char version[5]; // Known strings are four characters plus the terminator
    u8 unknown_0x49[0xc8 - 0x49];
    s32 entryCount;
    u8 unknown_0xcc[0xe8 - 0xcc];
    Vec3 * unknown_0xe8;
    RoadEntry * entries;
    RoadMesh * meshes;
    RoadFace * faces;
    void * unknown_0xf8;
    Vec3 * vertices;
    s32 * indices;
    void * unknown_0x104;
    void * unknown_0x108;
} RoadFile;
OFFSET_ASSERT(RoadFile, entries, 0xec)

typedef struct
{
    s32 unknown_0x0;
    s32 unknown_0x4;
    s32 unknown_0x8;
    f32 point1X, point1Y, point1Z;
    f32 point2X, point2Y, point2Z;
    RoadEntry * entry;
    f32 positionX, positionY, positionZ;
    f32 directionX, directionY, directionZ;
    f32 radius;
    f32 angle1;
    f32 angle2;
    f32 progress;
    OSTime time;
    f32 unknown_0x58;
    f32 unknown_0x5c;
} RoadState;
SIZE_ASSERT(RoadState, 0x60)
OFFSET_ASSERT(RoadState, entry, 0x24)
OFFSET_ASSERT(RoadState, time, 0x50)

typedef struct
{
    Vec3 unknown_0x0;
    Vec3 position;
    Vec3 target;
} RoadView;

typedef struct
{
    RoadFile * file;
    u8 unknown_0x4[4];
    RoadState current;
    RoadState sample;
    BOOL transitioning;
    BOOL movePosition;
    f32 transitionProgress;
    f32 rate;
    RoadState target;
    RoadState start;
    u32 transitionFlags;
    f32 unknown_0x19c[11];
    OSTime transitionTime;
    u32 version;
    u8 unknown_0x1d4[0x1ec - 0x1d4];
    Vec3 point1;
    Vec3 point2;
    s32 unknown_0x204;
    s32 unknown_0x208;
    CamEntry * camera;
} RoadWork;
SIZE_ASSERT(RoadWork, 0x210)
OFFSET_ASSERT(RoadWork, target, 0xd8)
OFFSET_ASSERT(RoadWork, start, 0x138)
OFFSET_ASSERT(RoadWork, transitionTime, 0x1c8)

void fn_8004F774(RoadView * out);
BOOL fn_8004F984(Vec3 point, Vec3 a, Vec3 b, Vec3 c, f32 * height);
BOOL fn_8005056C(s32 mode, RoadEntry * entry, Vec3 point, RoadResult * result);
const char * fn_80053C04(f32 x, f32 y, f32 z);

static RoadWork work;
static RoadWork * wp = &work;

double fn_80261BB0(double x, double z);
void fn_800511D0(Vec3 * a, Vec3 * b, Vec3 * delta, Vec3 * alongA, Vec3 * alongB,
                  f32 * signA, f32 * signB);
void fn_800523B8(s32 move, RoadState * a, RoadState * b, RoadState * other, RoadState * out, f32 t);

void fn_80053F04();

// The on-disc offsets become 32-bit pointers, as in filemgr.c.
#define APPLY_RELOC(field, base) ((u32) (field) + (u32) (base))

void fn_8004F53C();
void fn_8004F60C(RoadFile * file);
RoadWork * fn_80053080();
void fn_80053088();
void fn_800530FC(const char * name);
void fn_80053190(const char * name);
void fn_80053224();
void fn_8005326C();

void fn_8004F53C()
{
    memset(wp, 0, sizeof(*wp));
    wp->transitioning = 0;
    // US0 clears the same word twice here.
    wp->target.unknown_0x0 = 0;
    wp->target.unknown_0x0 = 0;
    wp->unknown_0x19c[0] = 0.005f;
    wp->unknown_0x19c[1] = 0.0f;
    wp->unknown_0x19c[2] = 0.004f;
    wp->unknown_0x19c[3] = 0.008f;
    wp->unknown_0x19c[4] = 1.0f;
    wp->unknown_0x19c[5] = 1.0f;
    wp->unknown_0x19c[6] = 2.0f;
    wp->unknown_0x19c[7] = 1.0f;
    wp->unknown_0x19c[8] = 1.0f;
    wp->unknown_0x19c[9] = 3.0f;
    wp->unknown_0x19c[10] = 1.0f;
    wp->unknown_0x204 = -1;
    wp->unknown_0x208 = 0;
}

void fn_8004F60C(RoadFile * file)
{
    fn_8004F53C();
    fn_80053F04();
    wp->file = file;
    if (file != NULL)
    {
        // The nine table pointers initially hold offsets from the file base.
        if ((u32) wp->file->unknown_0xe8 < (u32) wp->file)
        {
            wp->file->unknown_0xe8 = (Vec3 *) APPLY_RELOC(wp->file->unknown_0xe8, wp->file);
            wp->file->entries = (RoadEntry *) APPLY_RELOC(wp->file->entries, wp->file);
            wp->file->meshes = (RoadMesh *) APPLY_RELOC(wp->file->meshes, wp->file);
            wp->file->faces = (RoadFace *) APPLY_RELOC(wp->file->faces, wp->file);
            wp->file->unknown_0xf8 = (void *) APPLY_RELOC(wp->file->unknown_0xf8, wp->file);
            wp->file->vertices = (Vec3 *) APPLY_RELOC(wp->file->vertices, wp->file);
            wp->file->indices = (s32 *) APPLY_RELOC(wp->file->indices, wp->file);
            wp->file->unknown_0x104 = (void *) APPLY_RELOC(wp->file->unknown_0x104, wp->file);
            wp->file->unknown_0x108 = (void *) APPLY_RELOC(wp->file->unknown_0x108, wp->file);
        }

        if (strcmp(wp->file->version, "1.02") == 0)
            wp->version = 102;
        else if (strcmp(wp->file->version, "1.01") == 0)
            wp->version = 101;
        else
            wp->version = 100;
    }
}

void fn_8004F774(RoadView * out)
{
    const Vec3 * first = wp->file->unknown_0xe8;
    out->unknown_0x0.x = first->x;
    out->unknown_0x0.y = first->y;
    out->unknown_0x0.z = first->z;
    if (wp->current.unknown_0x0 == 0)
    {
        out->position.x = 0.0f;
        out->position.y = 100.0f;
        out->position.z = 100.0f;
        out->target.x = 0.0f;
        out->target.y = 0.0f;
        out->target.z = 0.0f;
    }
    else
    {
        RoadState * state = &wp->current;
        f32 x = state->positionX;
        f32 y = state->positionY;
        f32 z = state->positionZ;
        f32 dx = state->directionX;
        f32 dz = state->directionZ;
        f32 radius = state->radius;
        f32 angle = (3.141592f * state->angle1) / 180.0f;
        f32 tilt = state->angle2;
        f32 offsetX = dx * radius * cosf(angle);
        f32 offsetY = radius * sinf(angle);
        f32 offsetZ = dz * radius * cosf(angle);
        out->position.x = x + offsetX;
        out->position.y = y + offsetY;
        out->position.z = z + offsetZ;
        Mtx34 rotation;
        Vec3 offset, rotated, axis;
        axis.x = -dz;
        axis.y = 0.0f;
        axis.z = dx;
        PSMTXRotAxisRad(rotation, &axis, DEG_TO_RAD(tilt));
        offset.x = -offsetX;
        offset.y = -offsetY;
        offset.z = -offsetZ;
        PSMTXMultVec(rotation, &offset, &rotated);
        out->target.x = out->position.x + rotated.x;
        out->target.y = out->position.y + rotated.y;
        out->target.z = out->position.z + rotated.z;
    }
}

// NOT_DECOMPILED fn_8004F984

// NOT_DECOMPILED fn_8005056C

void fn_800511D0(Vec3 * a, Vec3 * b, Vec3 * delta, Vec3 * alongA, Vec3 * alongB,
                  f32 * signA, f32 * signB)
{
    f32 scaleA, scaleB;

    // Resolve the horizontal displacement along two independent axes.
    if (fabsf(a->z) > fabsf(a->x))
    {
        scaleB = (delta->x - a->x * (delta->z / a->z)) / (b->x - a->x * (b->z / a->z));
        scaleA = (delta->z - scaleB * b->z) / a->z;
    }
    else
    {
        scaleB = (delta->z - a->z * (delta->x / a->x)) / (b->z - a->z * (b->x / a->x));
        scaleA = (delta->x - scaleB * b->x) / a->x;
    }
    alongA->x = scaleA * a->x;
    alongA->z = scaleA * a->z;
    alongB->x = scaleB * b->x;
    alongB->z = scaleB * b->z;
    if (scaleA < 0.0f)
        *signA = -1.0f;
    else
        *signA = 1.0f;
    if (scaleB < 0.0f)
        *signB = -1.0f;
    else
        *signB = 1.0f;
}

// NOT_DECOMPILED fn_800512B8

// NOT_DECOMPILED fn_80052040

// The wrapper calls atan2 with the horizontal components in X, Z order.
static inline f32 roadAngle(const RoadState * state)
{
    f32 z = state->directionZ;
    f32 x = state->directionX;
    return (f32) fn_80261BB0(x, z);
}

void fn_800523B8(s32 move, RoadState * a, RoadState * b, RoadState * other, RoadState * out, f32 t)
{
    (void) other;
    // US0 evaluates the full curve from zero and uses a shorter pi approximation for t.
    f32 start, offset, base, scale, span;
    start = 0.0f;
    base = PI * start;
    scale = 2.0f / (1.0f + cosf(base));
    span = 1.0f - start;
    offset = cosf(base);
    f32 value = cosf(3.141592f * t * span + base);
    f32 curve = scale * (value + 0.5f * (1.0f - offset));
    f32 weight = 0.500001f * (2.0f - (1.0f + curve));
    if (weight > 1.0f)
        weight = 1.0f;
    if (move)
    {
        out->positionX = a->positionX + weight * (b->positionX - a->positionX);
        out->positionY = a->positionY + weight * (b->positionY - a->positionY);
        out->positionZ = a->positionZ + weight * (b->positionZ - a->positionZ);
    }
    else
    {
        out->positionX = b->positionX;
        out->positionY = b->positionY;
        out->positionZ = b->positionZ;
    }

    f32 angle = roadAngle(a);
    f32 target = roadAngle(b);
    while (angle - target > PI)
        angle -= PIx2;
    while (angle - target < -PI)
        angle += PIx2;
    angle += weight * (target - angle);
    out->directionX = sinf(angle);
    out->directionZ = cosf(angle);
    out->directionY = a->directionY + weight * (b->directionY - a->directionY);
    out->radius = a->radius + weight * (b->radius - a->radius);
    out->angle1 = a->angle1 + weight * (b->angle1 - a->angle1);
    out->angle2 = a->angle2 + weight * (b->angle2 - a->angle2);
    out->unknown_0x5c = a->unknown_0x5c + weight * (b->unknown_0x5c - a->unknown_0x5c);
}

void fn_800512B8(RoadState * out, RoadState * previous, f32 x, f32 y, f32 z,
                 f32 x2, f32 y2, f32 z2, f32 param);
u32 fn_80052040(RoadState * a, RoadState * b, f32 * step);
void fn_8005261C(CamEntry * camera, RoadView * out, f32 x, f32 y, f32 z,
                 f32 x2, f32 y2, f32 z2, f32 param);

static inline void beginRoadTransition(u32 flags, bool restart)
{
    wp->transitionFlags = flags;
    wp->transitioning = true;
    wp->transitionTime = gp->time;
    wp->transitionProgress = 0.0f;
    // A transition interrupted by a new road resumes from the interpolated view.
    wp->start = restart ? wp->current : wp->target;
    wp->target = wp->sample;
    if (wp->target.unknown_0x8 || wp->start.unknown_0x8 ||
        (wp->version == 102 && ((wp->target.entry && wp->target.entry->unknown_0x20) ||
                               (wp->start.entry && wp->start.entry->unknown_0x20))) ||
        (wp->target.entry && wp->target.entry->unknown_0x7c) ||
        (wp->start.entry && wp->start.entry->unknown_0x7c))
        wp->movePosition = true;
    else
        wp->movePosition = false;
}

// The counter rollover follows the same convention as shiftStep in cam_shift.c.
static inline f32 roadStep(f32 rate)
{
    u64 previous = (u64) OSTicksToMilliseconds(wp->transitionTime);
    u64 now = (u64) OSTicksToMilliseconds(gp->time);
    u64 elapsed;
    if (now >= previous)
        elapsed = now - previous;
    else
        elapsed = 0xffffffffffffffffULL - previous + now;
    return 60.0f * rate * (f32) elapsed / 1000.0f;
}

void fn_8005261C(CamEntry * camera, RoadView * out, f32 x, f32 y, f32 z,
                 f32 x2, f32 y2, f32 z2, f32 param)
{
    wp->camera = camera;
    wp->point1.x = x;
    wp->point1.y = y;
    wp->point1.z = z;
    wp->point2.x = x2;
    wp->point2.y = y2;
    wp->point2.z = z2;

    // Road coordinates use one tenth of the world-space distances.
    f32 firstX = x / 10.0f;
    f32 firstY = y / 10.0f;
    f32 firstZ = z / 10.0f;
    f32 secondX = x2 / 10.0f;
    f32 secondY = y2 / 10.0f;
    f32 secondZ = z2 / 10.0f;
    fn_800512B8(&wp->sample, &wp->target, firstX, firstY, firstZ,
                secondX, secondY, secondZ, param);

    if (wp->transitioning)
    {
        u32 flags = fn_80052040(&wp->target, &wp->sample, &wp->rate);
        if (flags)
            beginRoadTransition(flags, true);
        else
            wp->target = wp->sample;
    }
    if (!wp->transitioning)
    {
        u32 flags = fn_80052040(&wp->sample, &wp->target, &wp->rate);
        if (flags)
            beginRoadTransition(flags, false);
    }

    if (wp->transitioning)
    {
        wp->transitionProgress += roadStep(wp->rate);
        if (wp->transitionProgress > 1.0f)
            wp->transitionProgress = 1.0f;
        wp->transitionTime = gp->time;
        fn_800523B8(wp->movePosition, &wp->start, &wp->target, &wp->sample, &wp->current,
                    wp->transitionProgress);
        if (wp->movePosition)
            wp->current.unknown_0x8 = 1;
        else
            wp->current.unknown_0x8 = 0;
        if (wp->transitionProgress == 1.0f)
        {
            wp->current = wp->target;
            wp->transitioning = false;
        }
    }
    else
    {
        wp->current = wp->target = wp->sample;
    }
    fn_8004F774(out);
    out->target.x *= 10.0f;
    out->target.y *= 10.0f;
    out->target.z *= 10.0f;
    out->position.x *= 10.0f;
    out->position.y *= 10.0f;
    out->position.z *= 10.0f;
}

RoadWork * fn_80053080()
{
    return wp;
}

void fn_80053088()
{
    CamEntry * camera = wp->camera;
    s32 saved204 = wp->unknown_0x204;
    RoadFile * file = wp->file;
    u32 version = wp->version;
    fn_8004F53C();
    wp->camera = camera;
    wp->unknown_0x204 = saved204;
    wp->file = file;
    wp->version = version;
}

void fn_800530FC(const char * name)
{
    s32 count;
    RoadEntry * entry = wp->file->entries;
    if (wp->version == 102)
    {
        count = wp->file->entryCount;
        for (s32 i = 0; i < count; i++, entry++)
        {
            if (strcmp(entry->name, name) == 0)
            {
                entry->disabled = false;
                break;
            }
        }
    }
}

void fn_80053190(const char * name)
{
    s32 count;
    RoadEntry * entry = wp->file->entries;
    if (wp->version == 102)
    {
        count = wp->file->entryCount;
        for (s32 i = 0; i < count; i++, entry++)
        {
            if (strcmp(entry->name, name) == 0)
            {
                entry->disabled = true;
                break;
            }
        }
    }
}

void fn_80053224()
{
    RoadEntry * entry = wp->file->entries;
    if (wp->version == 102)
    {
        for (s32 i = 0; i < wp->file->entryCount; i++, entry++)
            entry->disabled = false;
    }
}

void fn_8005326C()
{
    RoadEntry * entry = wp->file->entries;
    if (wp->version == 102)
    {
        for (s32 i = 0; i < wp->file->entryCount; i++, entry++)
            entry->disabled = true;
    }
}

// NOT_DECOMPILED fn_800532B4

f32 fn_80053BB0(Vec3 * position)
{
    Vec3 pos, target;
    if (fn_800532B4(0, position, &pos, &target))
        return angleABf(pos.x, pos.z, target.x, target.z);
    return 0.0f;
}

// cam3dMain compares the returned road name with strcmp.
const char * fn_80053C04(f32 x, f32 y, f32 z)
{
    if (wp->file == NULL)
        return NULL;

    s32 * index;
    s32 i, j, l;
    RoadEntry * entry = wp->file->entries;
    RoadEntry * best = NULL;
    f32 height = -100000000.0f;
    Vec3 roadPos;
    Vec3 testPoint;
    x /= 10.0f;
    y /= 10.0f;
    z /= 10.0f;
    testPoint.x = roadPos.x = x;
    testPoint.y = roadPos.y = y;
    testPoint.z = roadPos.z = z;

    for (i = 0; i < wp->file->entryCount; i++, entry++)
    {
        s32 meshCount = entry->meshCount;
        RoadMesh * mesh = &wp->file->meshes[entry->firstMesh];
        if (wp->version == 102 && entry->disabled)
            continue;
        if (wp->version == 102)
        {
            if (camCheck3d(wp->camera == NULL ? CAM_ID_3D : wp->camera->cam_no))
            {
                if (entry->disabled3d)
                    continue;
            }
            else if (entry->disabled2d)
                continue;
        }
        if (meshCount == 0)
        {
            if (entry->height > y)
                continue;
            if (entry->height > height)
            {
                height = entry->height;
                best = entry;
            }
            continue;
        }

        for (j = 0; j < meshCount; j++, mesh++)
        {
            Vec3 * vertices = &wp->file->vertices[mesh->firstVertex];
            s32 faceCount = mesh->faceCount;
            RoadFace * face = &wp->file->faces[mesh->firstFace];
            for (s32 k = 0; k < faceCount; k++, face++)
            {
                // Each face is a triangle fan around the first vertex.
                s32 * first = &wp->file->indices[face->firstIndex];
                index = first + 1;
                s32 count = face->indexCount;
                for (l = 1; l < count - 1; index++, l++)
                {
                    if (fn_8004F984(testPoint, vertices[*first], vertices[index[0]], vertices[index[1]], &height))
                    {
                        best = entry;
                        break;
                    }
                }
            }
        }
    }

    if (best != NULL)
    {
        RoadResult result;
        result.unknown_0x8 = -1000000.0f;
        result.unknown_0x18.x = 0.0f;
        result.unknown_0x18.y = 0.0f;
        result.unknown_0x18.z = 0.0f;
        if (!fn_8005056C(0, best, roadPos, &result))
            best = NULL;
    }
    if (best != NULL)
        return best->name;
    return NULL;
}

}
