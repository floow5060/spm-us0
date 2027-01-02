/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <msl/math.h>
#include <spm/eff_sub.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/swdrv.h>
#include <spm/system.h>
#include <msl/string.h>
#include <wii/tpl.h>

extern "C" {

extern u16 lbl_8056D800;
void fn_8004C9D4(TPLHeader * tpl, s32 wrap, u32 id, GXTexMapID map);
void fn_8005F090(EffdataHeader * data, s16 base, s16 index, Mtx34 mtx, s32 alpha, s32 arg, f32 time);

void fn_8005BBEC(void * data);
void fn_8005BDF0();
bool fn_8005BE44();
void fn_8005BE70(s32 type);
void fn_8005F8C4(s32 value);
void fn_8005F8D0(s32 mode, GXColor colour1, GXColor colour2, f32 value);
void fn_8005F92C(s32 mode, f32 a, f32 b, f32 c);
void fn_8005F950(bool enable, f32 x, f32 z, f32 widthX, f32 widthZ);
void fn_8005F984(EffSubCallback * callback, void * param);
void fn_8005FA68(u32 handle, GXTexMapID map);
void fn_8005FB30(bool enable, f32 a, f32 b);
s32 fn_8005FB4C(const char * name, const char * anim);
u32 fn_8005FD6C(u32 handle);
u32 fn_8005FE60(EffdataHeader * data, s16 rangeIndex, s32 index);
u32 fn_8005FF14(EffdataHeader * data, s16 base, s16 index, s32 target);
u32 fn_80060298(u32 handle, s32 target);
EffSubCapture * fn_80060AB0();
bool fn_80060B40(const char * name);
void fn_80060BDC(GXColor * colour1, GXColor * colour2, f32 x);
s32 fn_800610B4();
void fn_800610C0(u8 value);
bool fn_800610E0(f32 * originX, f32 * originZ, f32 * widthX, f32 * widthZ, f32 x);

extern const GXColor lbl_803247C8[9];

typedef struct
{
    const char * tpl;
    const char * dat;
} EffdataPaths;

extern EffdataPaths lbl_803C8870[8];
extern const char * lbl_803C88B0[];

static EffSubWork * wp;

double acos(double x);

typedef struct
{
/* 0x00 */ Mtx34 * view;
/* 0x04 */ u8 unknown_0x4[4];
/* 0x08 */ Mtx34 * matrix;
/* 0x0C */ f32 scale;
/* 0x10 */ f32 angleY;
/* 0x14 */ f32 angleZ;
} EffTexMtxParams;
SIZE_ASSERT(EffTexMtxParams, 0x18)

static f32 projectionAngle;

void fn_8005B41C(Mtx34 src, Mtx34 dest);
void fn_8005B4F4(EffTexMtxParams * params, s32 mode, u32 id, u32 secondId, GXMtxType type);

// A zero row makes the normal matrix singular. US0 copies the input in that case.
void fn_8005B41C(Mtx34 src, Mtx34 dest)
{
    if ((src[0][0] == 0.0f && src[0][1] == 0.0f && src[0][2] == 0.0f) ||
        (src[1][0] == 0.0f && src[1][1] == 0.0f && src[1][2] == 0.0f) ||
        (src[2][0] == 0.0f && src[2][1] == 0.0f && src[2][2] == 0.0f))
    {
        PSMTXCopy(src, dest);
        return;
    }
    PSMTXInvXpose(src, dest);
    PSVECNormalize((Vec3 *) dest[0], (Vec3 *) dest[0]);
    PSVECNormalize((Vec3 *) dest[1], (Vec3 *) dest[1]);
    PSVECNormalize((Vec3 *) dest[2], (Vec3 *) dest[2]);
}

void fn_8005B4F4(EffTexMtxParams * params, s32 mode, u32 id, u32 secondId, GXMtxType type)
{
    Mtx34 mtx;
    switch (mode)
    {
        case 0:
        {
            Mtx34 temp, rotation;
            PSMTXRotRad(DEG_TO_RAD(params->angleY), mtx, 'Y');
            PSMTXRotRad(DEG_TO_RAD(-params->angleZ), rotation, 'Z');
            PSMTXConcat(mtx, rotation, mtx);
            fn_8005B41C(mtx, mtx);
            PSMTXScale(temp, 0.5f, 0.5f, 1.0f);
            PSMTXConcat(temp, mtx, mtx);
            PSMTXTrans(temp, 0.5f, 0.5f, 0.0f);
            PSMTXConcat(temp, mtx, mtx);
            GXLoadTexMtxImm(mtx, id, type);
            break;
        }
        case 1:
        {
            Mtx34 temp;
            PSMTXRotRad(-PI / 2.0f, mtx, 'Y');
            PSMTXConcat(mtx, *params->matrix, mtx);
            fn_8005B41C(mtx, mtx);
            PSMTXScale(temp, 0.5f - 0.25f * params->scale, 0.5f, 1.0f);
            PSMTXConcat(temp, mtx, mtx);
            PSMTXTrans(temp, 0.5f, 0.5f, 0.0f);
            PSMTXConcat(temp, mtx, mtx);
            GXLoadTexMtxImm(mtx, id, type);
            break;
        }
        case 2:
        {
            Mtx34 temp;
            f32 scale;
            Vec3 forward = {0.0f, 0.0f, -1.0f};
            Vec3 dir, half;
            f32 yaw = PI * params->angleY / 180.0f;
            f32 pitch = PI * params->angleZ / 180.0f;
            dir.x = -cosf(pitch) * sinf(yaw);
            dir.y = -sinf(pitch);
            dir.z = -cosf(pitch) * cosf(yaw);
            PSMTXMultVecSR(*params->view, &dir, &dir);
            VECHalfAngle(&dir, &forward, &half);
            fn_8005B41C(*params->matrix, mtx);
            PSMTXIdentity(temp);
            temp[0][0] = half.x;
            temp[0][1] = half.y;
            temp[0][2] = half.z;
            PSMTXConcat(temp, mtx, mtx);
            scale = 20.0f * params->scale;
            PSMTXScale(temp, scale, 1.0f, 1.0f);
            PSMTXConcat(temp, mtx, mtx);
            PSMTXTrans(temp, 1.0f - scale, 0.0f, 0.0f);
            PSMTXConcat(temp, mtx, mtx);
            GXLoadTexMtxImm(mtx, id, type);
            break;
        }
        case 3:
        {
            Mtx34 normal, temp;
            Vec3 dir, half, axis;
            Vec3 forward = {0.0f, 0.0f, 1.0f};
            f32 yaw = PI * params->angleY / 180.0f;
            f32 pitch = PI * params->angleZ / 180.0f;
            dir.x = cosf(pitch) * sinf(yaw);
            dir.y = sinf(pitch);
            dir.z = cosf(pitch) * cosf(yaw);
            PSMTXMultVecSR(*params->view, &dir, &dir);
            f32 dot = PSVECDotProduct(&dir, &forward);
            if (dot == -1.0f)
            {
                PSMTXScale(mtx, 0.0f, 0.0f, 0.0f);
                GXLoadTexMtxImm(mtx, id, GX_MTX_2x4);
                break;
            }
            VECHalfAngle(&dir, &forward, &half);
            half.x = -half.x;
            half.y = -half.y;
            half.z = -half.z;
            fn_8005B41C(*params->matrix, normal);
            if (dot == 1.0f)
                PSMTXIdentity(temp);
            else
            {
                PSVECCrossProduct(&half, &forward, &axis);
                PSMTXRotAxisRad(temp, &axis, (f32) acos(PSVECDotProduct(&forward, &half)));
            }
            PSMTXConcat(temp, normal, mtx);
            f32 scale = 2.0f * params->scale;
            PSMTXScale(temp, scale, scale, 1.0f);
            PSMTXConcat(temp, mtx, mtx);
            PSMTXTrans(temp, 0.5f, 0.5f, 0.0f);
            PSMTXConcat(temp, mtx, mtx);
            GXLoadTexMtxImm(mtx, id, type);
            break;
        }
        case 4:
        {
            Mtx34 temp;
            fn_8005B41C(*params->matrix, mtx);
            GXLoadTexMtxImm(mtx, id, GX_MTX_2x4);
            PSMTXScale(temp, 0.5f, 0.5f, 0.0f);
            PSMTXTrans(mtx, 0.5f, 0.5f, 1.0f);
            PSMTXConcat(mtx, temp, mtx);
            GXLoadTexMtxImm(mtx, secondId, type);
            break;
        }
        case 5:
        {
            Mtx34 projection, inverse, transform, view;
            Vec3 eye, target, up;
            projectionAngle += 0.0001f;
            eye = (Vec3) {10.0f * sinf(projectionAngle), 100.0f, 10.0f * cosf(projectionAngle)};
            target = (Vec3) {10.0f * sinf(projectionAngle), 0.0f, 10.0f * cosf(projectionAngle)};
            up = (Vec3) {0.0f, 0.0f, -1.0f};
            C_MTXLookAt(view, &eye, &up, &target);
            C_MTXLightFrustum(projection, -32.0f, 32.0f, -32.0f, 32.0f, 300.0f,
                              0.5f, 0.5f, 0.5f, 0.5f);
            PSMTXInverse(*params->view, inverse);
            PSMTXConcat(view, inverse, transform);
            PSMTXConcat(projection, transform, mtx);
            GXLoadTexMtxImm(mtx, secondId, type);
            break;
        }
    }
}

// Sets up the work area supplied by effInit.
void fn_8005BBEC(void * data)
{
    wp = (EffSubWork *) data;
    wp->captureBuffer = smartAlloc(GXGetTexBufferSize(304, 240, GX_TF_RGB565, false, 0),
                                   SMART_TYPE_0);
    wp->activeTplFile = NULL;
    wp->activeDatFile = NULL;
    wp->effdataTplFile = NULL;
    wp->effdataDatFile = NULL;
    wp->requestedName = NULL;
    wp->loadedName = NULL;
    wp->extraTplFile = NULL;
    wp->extraDatFile = NULL;
    wp->unknown_0x02c = -1;
    wp->callback = NULL;
    wp->unknown_0x050 = -1;
    wp->unknown_0x054 = 1.0f;
    wp->unknown_0x064 = 0;
    wp->colour1 = (GXColor) {255, 255, 255, 255};
    wp->colour2 = (GXColor) {255, 255, 255, 255};
    wp->overrideEffColor = false;
    wp->useDispBoundary = false;
    wp->unknown_0x090 = -1;
    wp->unknown_0x03c = -1;
    wp->unknown_0x040 = 0;
    wp->capture = NULL;
    wp->unknown_0x09c = 1;
    wp->captureKey = 0;
    wp->unknown_0x044 = 0.0f;
    wp->unknown_0x048 = 0.0f;
    wp->unknown_0x04c = false;
    wp->captures[0].copied = false;
    wp->captures[0].buffer = NULL;
    wp->unknown_0x0d8 = 0;
    wp->unknown_0x0dc = 0;
    wp->envSpecular = 0;
    wp->indTextures[0] = 0;
    wp->indTextures[1] = 0;
    wp->indTextures[2] = 0;
    wp->clipTexture = 0;
    wp->unknown_0x0e9 = 0;
}

// NOT_DECOMPILED fn_8005BDC0

// Clear the previous capture before advancing the capture key.
void fn_8005BDF0()
{
    fn_8005BE70(0);
    for (s32 i = 0; i < EFF_SUB_CAPTURE_COUNT; i++)
    {
        if (wp->captures[i].buffer != NULL)
        {
            wp->captures[i].buffer = NULL;
            wp->captures[i].copied = false;
        }
    }
    wp->captureKey++;
}

// Whether the common effect files are loaded
bool fn_8005BE44()
{
    if (wp->effdataTplFile == NULL)
        return false;
    return wp->effdataDatFile != NULL;
}

// The first group stores file metadata alongside its name.
static inline u32 readTextureCount(FileEntry * file)
{
    EffdataHeader * data = (EffdataHeader *) file->sp->data;
    EffdataGroup * group = data->groups;
    const char * name = group->name;
    if (name[0] == 'E' && name[1] == 'F' && name[2] == 'D' && name[3] == 'T')
        wp->datBody = group->body;
    else
        wp->datBody = NULL;
    return group->textureCount;
}

void fn_8005BE70(s32 type)
{
    const char * language = "";
    if (type >= 2)
        language = lbl_803C88B0[gp->language];

    if (wp->effdataTplFile == NULL)
    {
        if (fileAsyncf(FILETYPE_TPL, NULL, lbl_803C8870[type].tpl, getSpmarioDVDRoot(), language))
            wp->effdataTplFile = fileAllocf(FILETYPE_TPL, lbl_803C8870[type].tpl, getSpmarioDVDRoot(), language);
    }
    if (wp->effdataDatFile == NULL)
    {
        if (fileAsyncf(FILETYPE_EFFDAT, NULL, lbl_803C8870[type].dat, getSpmarioDVDRoot(), language))
        {
            wp->effdataDatFile = fileAllocf(FILETYPE_EFFDAT, lbl_803C8870[type].dat, getSpmarioDVDRoot(), language);
            wp->textureCount = readTextureCount(wp->effdataDatFile);
        }
    }

    if (wp->envSpecular == 0 && wp->effdataDatFile && wp->effdataTplFile)
        wp->envSpecular = fn_80060298((u32) fn_8005FB4C("system", "EnvSpeculer0"), 0);
    if (wp->indTextures[0] == 0 && wp->effdataDatFile && wp->effdataTplFile)
        wp->indTextures[0] = fn_80060298((u32) fn_8005FB4C("system", "IndTexture0"), 0);
    if (wp->indTextures[1] == 0 && wp->effdataDatFile && wp->effdataTplFile)
        wp->indTextures[1] = fn_80060298((u32) fn_8005FB4C("system", "IndTexture1"), 0);
    if (wp->indTextures[2] == 0 && wp->effdataDatFile && wp->effdataTplFile)
        wp->indTextures[2] = fn_80060298((u32) fn_8005FB4C("system", "IndTexture2"), 0);
    if (wp->clipTexture == 0 && wp->effdataDatFile && wp->effdataTplFile)
        wp->clipTexture = fn_80060298((u32) fn_8005FB4C("system", "ClipTexture0"), 0);

    if (wp->requestedName)
    {
        language = lbl_803C88B0[gp->language];
        if (wp->extraTplFile == NULL)
        {
            if (fileAsyncf(FILETYPE_TPL, NULL, "%s/eff/%s/%s.tpl", getSpmarioDVDRoot(), language, wp->requestedName))
                wp->extraTplFile = fileAllocf(FILETYPE_TPL, "%s/eff/%s/%s.tpl", getSpmarioDVDRoot(), language, wp->requestedName);
        }
        if (wp->extraDatFile == NULL)
        {
            if (fileAsyncf(FILETYPE_EFFDAT, NULL, "%s/eff/%s/%s.dat", getSpmarioDVDRoot(), language, wp->requestedName))
            {
                wp->extraDatFile = fileAllocf(FILETYPE_EFFDAT, "%s/eff/%s/%s.dat", getSpmarioDVDRoot(), language, wp->requestedName);
                wp->extraTextureCount = readTextureCount(wp->extraDatFile);
            }
        }
        if (wp->extraDatFile && wp->extraTplFile)
            wp->loadedName = wp->requestedName;
    }
    else
    {
        if (wp->extraTplFile)
        {
            fileFree(wp->extraTplFile);
            wp->extraTplFile = NULL;
        }
        if (wp->extraDatFile)
        {
            fileFree(wp->extraDatFile);
            wp->extraDatFile = NULL;
        }
        wp->loadedName = NULL;
    }
}

// NOT_DECOMPILED fn_8005C364

// NOT_DECOMPILED fn_8005F090

void fn_8005F714(s32 id, Mtx34 mtx, f32 time)
{
    u32 handle = (u32) id;
    u32 animIndex = handle & 0xffff;
    u32 extra = handle >> 31;
    u32 groupIndex = (handle >> 16) & 0x7fff;
    if (handle == 0xffffffff)
        return;

    wp->callbackIndex = 0;
    lbl_8056D800 = 0;
    Mtx34 scaled;
    PSMTXScale(scaled, 2.0f, 2.0f, 2.0f);
    PSMTXConcat(mtx, scaled, scaled);
    if (extra)
    {
        wp->activeTplFile = wp->extraTplFile;
        wp->activeDatFile = wp->extraDatFile;
    }
    else
    {
        wp->activeTplFile = wp->effdataTplFile;
        wp->activeDatFile = wp->effdataDatFile;
    }
    EffdataHeader * data = (EffdataHeader *) wp->activeDatFile->sp->data;
    EffdataGroup * group = &data->groups[groupIndex];
    if (group->nodeBase == 0xffffffff)
        return;

    if (animIndex == 0xffff)
    {
        u32 i;
        u32 count = group->animCount;
        for (i = 0; i < count; i++)
        {
            EffdataAnim * anim = &data->anims[group->firstAnim + i];
            if (anim->node != 0xffff)
                fn_8005F090(data, (s16) group->nodeBase, (s16) anim->node, scaled, 255, 0, time);
        }
    }
    else
    {
        EffdataAnim * anim = &data->anims[group->firstAnim + animIndex];
        if (anim->node != 0xffff)
            fn_8005F090(data, (s16) group->nodeBase, (s16) anim->node, scaled, 255, 0, time);
    }
}

void fn_8005F8C4(s32 value)
{
    wp->unknown_0x02c = value;
}

void fn_8005F8D0(s32 mode, GXColor colour1, GXColor colour2, f32 value)
{
    wp->unknown_0x050 = mode;
    wp->unknown_0x058 = colour1;
    wp->unknown_0x05c = colour2;
    wp->unknown_0x054 = value;
}

void fn_8005F92C(s32 mode, f32 a, f32 b, f32 c)
{
    wp->unknown_0x064 = mode;
    wp->unknown_0x068 = a;
    wp->unknown_0x06c = b;
    wp->unknown_0x070 = c;
}

void fn_8005F950(bool enable, f32 x, f32 z, f32 widthX, f32 widthZ)
{
    wp->useDispBoundary = enable;
    if (enable)
    {
        wp->dispBoundaryOriginX = x;
        wp->dispBoundaryOriginZ = z;
        wp->dispBoundaryWidthX = widthX;
        wp->dispBoundaryWidthZ = widthZ;
    }
}

void fn_8005F984(EffSubCallback * callback, void * param)
{
    wp->callback = callback;
    wp->callbackParam = param;
}

void fn_8005F998(GXColor colour)
{
    wp->colour1 = colour;
}

void fn_8005F9C0(GXColor colour)
{
    wp->colour2 = colour;
}

void effSubSetColorOverride(bool enable, GXColor col1, GXColor col2)
{
    wp->overrideEffColor = enable;
    if (enable)
    {
        wp->overrideEffColMask1 = col1;
        wp->overrideEffColMask2 = col2;
    }
}

void fn_8005FA44(s32 value)
{
    wp->unknown_0x090 = value;
}

void fn_8005FA50(s32 value)
{
    wp->unknown_0x03c = value;
}

void fn_8005FA5C(s32 value)
{
    wp->unknown_0x040 = value;
}

void fn_8005FA68(u32 handle, GXTexMapID map)
{
    u32 extra = handle >> 31;
    u32 id = (handle >> 16) & 0x7fff;
    s32 wrap = (s32) ((handle >> 8) & 0xff);
    FileEntry * file = extra ? wp->extraTplFile : wp->effdataTplFile;
    if (!(handle & 1))
        return;
    if (file == NULL)
        return;
    if (id < (extra ? wp->extraTextureCount : wp->textureCount))
        fn_8004C9D4((TPLHeader *) file->sp->data, wrap, id, map);
}

void fn_8005FACC(bool enable)
{
    if (enable)
        wp->capture = fn_80060AB0();
    else
        wp->capture = NULL;
    wp->unknown_0x09c = 1;
    wp->unknown_0x0a0 = 0;
}

void fn_8005FB24(s32 value)
{
    wp->unknown_0x09c = value;
}

void fn_8005FB30(bool enable, f32 a, f32 b)
{
    wp->unknown_0x04c = enable;
    wp->unknown_0x044 = a;
    wp->unknown_0x048 = b;
}

// NOT_DECOMPILED fn_8005FB4C

u32 fn_8005FD6C(u32 handle)
{
    u32 extra = handle >> 31;
    u32 animIndex = handle & 0xffff;
    u32 groupIndex = (handle >> 16) & 0x7fff;
    if (handle == 0xffffffff)
        return 0;
    FileEntry * file = extra ? wp->extraDatFile : wp->effdataDatFile;
    EffdataHeader * data = (EffdataHeader *) file->sp->data;
    EffdataGroup * group = &data->groups[groupIndex];
    if (group->nodeBase == 0xffffffff)
        return 0;
    if (animIndex == 0xffff)
    {
        u32 maximum = 0;
        for (u32 i = 0; i < group->animCount; i++)
        {
            EffdataAnim * anim = &data->anims[group->firstAnim + i];
            if (anim->node != 0xffff && anim->unknown_0x12 > maximum)
                maximum = anim->unknown_0x12;
        }
        return maximum;
    }
    EffdataAnim * anim = &data->anims[group->firstAnim + animIndex];
    if (anim->node == 0xffff)
        return 0;
    return anim->unknown_0x12;
}

u32 fn_8005FE60(EffdataHeader * data, s16 rangeIndex, s32 index)
{
    u16 i, count;
    EffdataRef * ref;
    EffdataRange * range = &data->ranges[rangeIndex];
    ref = &data->refs[range->first];
    count = range->count;
    for (i = 0; i < count; i++, ref++)
    {
        EffdataPart * part = &data->parts[ref->index];
        if (part->unknown_0x0a && part->textureIndex >= 0)
        {
            EffdataTexture * texture = &data->textures[part->textureIndex];
            s16 id = texture->index;
            if (wp->activeTplFile == NULL)
                return 0;
            if (index == wp->textureCursor)
                return ((u32) id << 16) | (texture->wrap << 8) | 1;
            wp->textureCursor++;
        }
    }
    return 0;
}

u32 fn_8005FF14(EffdataHeader * data, s16 base, s16 index, s32 target)
{
    EffdataNode * node = &data->nodes[base + index];
    u32 result;
    if (node->range != -1)
    {
        result = fn_8005FE60(data, node->range, target);
        if (result != 0)
            return result;
    }
    if (node->link2 != -1)
    {
        result = fn_8005FF14(data, base, node->link2, target);
        if (result != 0)
            return result;
    }
    if (node->link0 != -1)
    {
        result = fn_8005FF14(data, base, node->link0, target);
        if (result != 0)
            return result;
    }
    return 0;
}

u32 fn_80060298(u32 handle, s32 target)
{
    // The high bit selects the extra file pair. The low half selects the animation.
    u32 extra = handle & 0x80000000;
    u32 groupIndex = (handle >> 16) & 0x7fff;
    u32 animIndex = handle & 0xffff;
    wp->textureCursor = 0;
    if (handle == 0xffffffff)
        return 0;
    if (extra)
    {
        wp->activeTplFile = wp->extraTplFile;
        wp->activeDatFile = wp->extraDatFile;
    }
    else
    {
        wp->activeTplFile = wp->effdataTplFile;
        wp->activeDatFile = wp->effdataDatFile;
    }
    EffdataHeader * data = (EffdataHeader *) wp->activeDatFile->sp->data;
    EffdataGroup * group = &data->groups[groupIndex];
    if (group->nodeBase == 0xffffffff)
        return 0;
    if (animIndex == 0xffff)
    {
        for (u32 i = 0; i < group->animCount; i++)
        {
            EffdataAnim * anim = &data->anims[group->firstAnim + i];
            if (anim->node != 0xffff)
            {
                u32 result = fn_8005FF14(data, (s16) group->nodeBase, (s16) anim->node, target);
                if (result != 0)
                    return result | extra;
                return 0;
            }
        }
    }
    else
    {
        EffdataAnim * anim = &data->anims[group->firstAnim + animIndex];
        if (anim->node == 0xffff)
            return 0;
        // The single-animation path retains the file bit even if the lookup fails.
        return fn_8005FF14(data, (s16) group->nodeBase, (s16) anim->node, target) | extra;
    }
    return 0;
}

EffSubCapture * fn_80060AB0()
{
    for (s32 i = 0; i < EFF_SUB_CAPTURE_COUNT; i++)
    {
        if (wp->captures[i].buffer != NULL && wp->captureKey == wp->captures[i].key)
            return &wp->captures[i];
    }
    for (s32 i = 0; i < EFF_SUB_CAPTURE_COUNT; i++)
    {
        if (wp->captures[i].buffer == NULL)
        {
            wp->captures[i].buffer = wp->captureBuffer;
            wp->captures[i].copied = false;
            wp->captures[i].key = wp->captureKey;
            return &wp->captures[i];
        }
    }
    return &wp->captures[0];
}

bool fn_80060B40(const char * name)
{
    // The loader compares request pointers, even for equal strings.
    if (name != NULL)
    {
        if (wp->requestedName == NULL)
        {
            if (wp->extraTplFile != NULL || wp->extraDatFile != NULL)
                return false;
        }
        else if (wp->requestedName != name)
        {
            return false;
        }
    }
    wp->requestedName = name;
    if (name == NULL)
        return true;
    if (wp->loadedName == name)
        return wp->extraTplFile != NULL && wp->extraDatFile != NULL;
    return false;
}

void fn_80060BDC(GXColor * colour1, GXColor * colour2, f32 x)
{
    const char * map = gp->mapName;
    if (strncmp(map, "mi", 2) == 0 || strcmp(map, "an1_07") == 0)
    {
        *colour1 = (GXColor) {255, 230, 205, 255};
        *colour2 = (GXColor) {255, 123, 45, 255};
    }
    else if (strncmp(map, "ta", 2) == 0 || strcmp(map, "an1_06") == 0 ||
             strcmp(map, "gn1_05") == 0 || strcmp(map, "gn2_01") == 0 ||
             strcmp(map, "mac_04") == 0 || strcmp(map, "mac_14") == 0)
    {
        *colour1 = (GXColor) {174, 211, 255, 255};
        *colour2 = (GXColor) {59, 121, 245, 255};
    }
    else if (strcmp(map, "gn1_01") == 0)
    {
        if (swByteGet(0) < 221)
        {
            *colour1 = (GXColor) {118, 155, 103, 255};
            *colour2 = (GXColor) {85, 97, 85, 255};
        }
        else
        {
            *colour1 = (GXColor) {174, 211, 255, 255};
            *colour2 = (GXColor) {59, 121, 245, 255};
        }
    }
    else if (strcmp(map, "wa4_26") == 0)
    {
        *colour1 = (GXColor) {255, 255, 145, 255};
        *colour2 = (GXColor) {182, 182, 89, 255};
    }
    else if (strcmp(map, "an1_03") == 0)
    {
        f32 t = (x - 700.0f) / 700.0f;
        if (t < 0.0f)
            t = 0.0f;
        if (t > 1.0f)
            t = 1.0f;
        f32 inv = 1.0f - t;
        *colour1 = (GXColor) {(u8) (184.0f * t + 13.0f * inv), (u8) (112.0f * t + 98.0f * inv),
                              (u8) (193.0f * t + 150.0f * inv), 255};
        *colour2 = (GXColor) {(u8) (113.0f * t + 8.0f * inv), (u8) (69.0f * t + 64.0f * inv),
                              (u8) (121.0f * t + 91.0f * inv), 255};
    }
    else
    {
        *colour1 = (GXColor) {255, 255, 255, 255};
        *colour2 = (GXColor) {128, 128, 160, 255};
    }
}

s32 fn_800610B4()
{
    return wp->unknown_0x0e9;
}

void fn_800610C0(u8 value)
{
    wp->unknown_0x0e9 = value;
}

GXColor fn_800610CC(s32 colourIndex)
{
    return lbl_803247C8[colourIndex];
}

bool fn_800610E0(f32 * originX, f32 * originZ, f32 * widthX, f32 * widthZ, f32 x)
{
    const char * map = gp->mapName;
    if (strcmp(map, "mac_04") == 0)
    {
        *originZ = 0.0f;
        *widthZ = 300.0f;
        if (x < -40.0f)
        {
            *originX = -100.0f;
            *widthX = 100.0f;
            return true;
        }
        *originX = 250.0f;
        *widthX = 100.0f;
        return true;
    }
    if (strcmp(map, "mac_14") == 0)
    {
        *originZ = 0.0f;
        *widthZ = 100.0f;
        if (x < -190.0f)
        {
            *originX = -250.0f;
            *widthX = 100.0f;
            return true;
        }
        *originX = 100.0f;
        *widthX = 100.0f;
        return true;
    }
    if (strcmp(map, "gn1_01") == 0)
    {
        *originZ = -5.0f;
        *widthZ = 310.0f;
        if (x < 1410.0f)
        {
            *originX = 1337.0f;
            *widthX = 126.0f;
            return true;
        }
        *originX = 2561.0f;
        *widthX = 178.0f;
        return true;
    }
    if (strcmp(map, "an1_03") == 0)
    {
        *originX = 0.0f;
        *widthX = 1700.0f;
        *originZ = 0.0f;
        *widthZ = 520.0f;
        return true;
    }
    if (strcmp(map, "wa4_26") == 0)
    {
        *originX = 150.0f;
        *widthX = 700.0f;
        *originZ = 0.0f;
        *widthZ = 400.0f;
        return true;
    }
    if (strcmp(map, "gn2_01") == 0)
    {
        *originX = 175.0f;
        *widthX = 350.0f;
        *originZ = -5.0f;
        *widthZ = 310.0f;
        return true;
    }
    if (strcmp(map, "mi1_01") == 0)
    {
        *originZ = -5.0f;
        *widthZ = 310.0f;
        if (x < -1690.0f)
        {
            *originX = -1850.0f;
            *widthX = 300.0f;
            return true;
        }
        if (x < -790.0f)
        {
            *originX = -1050.0f;
            *widthX = 500.0f;
            return true;
        }
        *originX = -150.0f;
        *widthX = 900.0f;
        return true;
    }
    if (strcmp(map, "mi1_10") == 0)
    {
        *originX = -550.0f;
        *widthX = 900.0f;
        *originZ = -5.0f;
        *widthZ = 310.0f;
        return true;
    }
    return false;
}

}
