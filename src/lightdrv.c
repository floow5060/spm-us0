#include <common.h>
#include <msl/string.h>
#include <spm/camdrv.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <spm/lightdrv.h>

extern "C" {

void fn_8007E244();
s32 fn_8007E74C(void * lhs, void * rhs);

typedef struct
{
/* 0x0 */ s32 count;
/* 0x4 */ MapLight * lights;
} LightWork;
SIZE_ASSERT(LightWork, 0x8)

typedef struct
{
/* 0x0 */ MapLight * light;
/* 0x4 */ f32 distance;
} LightSortEntry;
SIZE_ASSERT(LightSortEntry, 0x8)

extern LightWork * lbl_8056D008;
extern MapLight lbl_804C8B60; // paper light for the 3D camera
extern MapLight lbl_804C8BC0; // paper light for the other cameras

s32 fn_80055A38(); // camdrv.c, the current camera

// NOT_DECOMPILED fn_8007E090

void fn_8007E244()
{
    memset(lbl_8056D008->lights, 0, lbl_8056D008->count * sizeof(MapLight));
}

void lightMain()
{
    f32 scale[3] = {1.0f, 1.0f, 1.0f};
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    // The first three floats of each view row form a camera axis.
    Vec3 right = *(const Vec3 *) cam->viewMtx[0];
    Vec3 up = *(const Vec3 *) cam->viewMtx[1];
    Vec3 back = *(const Vec3 *) cam->viewMtx[2];
    Vec3 direction;
    direction.x = right.x * scale[0] + up.x * scale[1] + back.x * scale[2];
    direction.y = right.y * scale[0] + up.y * scale[1] + back.y * scale[2];
    direction.z = right.z * scale[0] + up.z * scale[1] + back.z * scale[2];
    PSVECNormalize(&direction, &direction);

    Vec3 position;
    position.x = direction.x * 1048576.0f;
    position.y = direction.y * 1048576.0f;
    position.z = direction.z * 1048576.0f;
    lbl_804C8B60.position = position;
}

// NOT_DECOMPILED fn_8007E38C

MapLight * lightNameToPtr(const char * name)
{
    s32 count;
    MapLight * light = lbl_8056D008->lights;
    count = lbl_8056D008->count;
    for (s32 i = 0; i < count; i++, light++)
    {
        if ((light->flags & 1) && strcmp(name, light->name) == 0)
            return light;
    }
    return NULL;
}

s32 fn_8007E74C(void * lhs, void * rhs)
{
    LightSortEntry * first = (LightSortEntry *) lhs;
    LightSortEntry * second = (LightSortEntry *) rhs;
    if (first->distance > second->distance)
        return 1;
    if (first->distance < second->distance)
        return -1;
    return 0;
}

// Callers reserve at least one slot. Sort by distance only when more than eight lights are active.
s32 fn_8007E774(Vec3 * position, MapLight ** lights, s32 capacity, u32 mask)
{
    LightSortEntry entries[32];
    s32 active = 0;
    s32 i;
    MapLight * light = lbl_8056D008->lights;
    s32 total = lbl_8056D008->count;
    for (i = 0; i < total; i++, light++)
    {
        if (light->flags & 1)
            active++;
    }

    u32 count;
    light = lbl_8056D008->lights;
    if (active > 8)
    {
        count = 0;
        for (i = 0; i < lbl_8056D008->count; i++, light++)
        {
            if (light->flags & 1)
            {
                entries[count].light = light;
                entries[count].distance = PSVECDistance(position, &light->position);
                count++;
            }
        }
        qqsort((char *) entries, count, sizeof(LightSortEntry), fn_8007E74C);
    }
    else
    {
        // Use map order without computing distances.
        count = 0;
        for (i = 0; i < lbl_8056D008->count; i++, light++)
        {
            if (light->flags & 1)
            {
                entries[count].light = light;
                count++;
            }
        }
    }

    s32 selected = 0;
    for (u32 i = 0; i < count; i++)
    {
        light = entries[i].light;
        u16 flags = light->flags;
        if (flags & 0x8000)
            continue;
        if (mask != 0 && !(mask & flags))
            continue;
        lights[selected] = light;
        if (++selected >= capacity)
            break;
    }
    for (s32 i = selected; i < capacity; i++)
        lights[i] = NULL;
    return selected;
}

MapLight * lightGetAmbient()
{
    MapLight * light = lbl_8056D008->lights;
    for (s32 i = 0; i < lbl_8056D008->count; i++, light++)
    {
        if ((light->flags & 1) && !(light->flags & 0x80) && (light->flags & 0x8000))
            return light;
    }
    return NULL;
}

MapLight * lightGetCharaAmbient()
{
    MapLight * light = lbl_8056D008->lights;
    for (s32 i = 0; i < lbl_8056D008->count; i++, light++)
    {
        if ((light->flags & 1) && (light->flags & 0x80) && (light->flags & 0x8000))
            return light;
    }
    return NULL;
}

BOOL lightCheckCharaLight()
{
    MapLight * light = lbl_8056D008->lights;
    for (s32 i = 0; i < lbl_8056D008->count; i++, light++)
    {
        if ((light->flags & 1) && (light->flags & 0x80))
            return true;
    }
    return false;
}

MapLight * lightGetPaper()
{
    return fn_80055A38() == CAM_ID_3D ? &lbl_804C8B60 : &lbl_804C8BC0;
}

}
