/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Icon allocation, lookup, deletion and display adapted from doldecomp/ttyd.
    See LICENSE-ttyd.txt.
    The Wicon stage and file handling follow US0.
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/icondrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/offscreendrv.h>
#include <spm/shadowdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/gx/GXFrameBuf.h>
#include <wii/gx/GXTexture.h>
#include <wii/mtx.h>
#include <wii/tpl.h>

extern "C" {

static IconWork work;
static IconWork * wp = &work;

void fn_8007EBAC(f32 value, f32 origin, u8 * a, u8 * b, u8 * c);
void fn_80072894(const char * name, s32 iconId);
void fn_8028ED8C(GXTexObj * dest, GXTexWrapMode wrapS, GXTexWrapMode wrapT);
void fn_800720C4();
void fn_80072C88(s32 cameraId, IconEntry * entry);
void fn_80074E68(const char * name);

void iconInit()
{
    memset(wp, 0, sizeof(*wp));
    wp->num = 256;
    wp->entries = (IconEntry *) __memAlloc(HEAP_MAIN, wp->num * sizeof(IconEntry));
}

void fn_800720C4()
{
    memset(wp->entries, 0, wp->num * sizeof(IconEntry));
}

typedef struct
{
    u16 flags;
    u16 width;
    u16 height;
    u16 stageCount;
    WiconEntryStage stages[1]; // variable count
} WiconEntry;
OFFSET_ASSERT(WiconEntry, stages, 8)

typedef struct
{
    u16 count;
    u16 offsets[1]; // byte offsets relative to the file start
} WiconFile;
OFFSET_ASSERT(WiconFile, offsets, 2)

static inline s32 iconCount()
{
    if (wp->wiconBin != NULL)
        return ((WiconFile *) wp->wiconBin->sp->data)->count;
    return 0;
}

static inline WiconEntry * getIconData(s32 iconId)
{
    if (wp->wiconTpl == NULL || wp->wiconBin == NULL)
        return NULL;
    if (iconId >= iconCount())
        iconId = 0;
    WiconFile * file = (WiconFile *) wp->wiconBin->sp->data;
    return (WiconEntry *) ((u8 *) file + file->offsets[(u16) iconId]);
}

static inline void initIconStage(IconEntry * entry, WiconEntry * data)
{
    entry->texWidth = data->width;
    entry->texHeight = data->height;
    entry->stageCount = data->stageCount;
    entry->curStageId = 0;
    entry->curStage.texId = data->stages[0].texId;
    entry->curStage.frames = data->stages[0].frames;
    if (data->flags & 1)
        entry->flags |= 0x1000;
}

void iconMain()
{
    if (wp->wiconTpl == NULL)
    {
        if (fileAsyncf(FILETYPE_TPL, NULL, "%s/wicon.tpl", getSpmarioDVDRoot()))
            wp->wiconTpl = fileAllocf(FILETYPE_TPL, "%s/wicon.tpl", getSpmarioDVDRoot());
    }
    if (wp->wiconBin == NULL)
    {
        if (fileAsyncf(FILETYPE_GENERIC, NULL, "%s/wicon.bin", getSpmarioDVDRoot()))
            wp->wiconBin = fileAllocf(FILETYPE_GENERIC, "%s/wicon.bin", getSpmarioDVDRoot());
    }
    if (wp->wiconTpl == NULL || wp->wiconBin == NULL)
        return;

    s32 i;
    IconEntry * entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if (!(entry->flags & 1))
            continue;

        if (entry->flags & 0x2000)
        {
            entry->flags &= ~0x2000;
            initIconStage(entry, getIconData(entry->iconId));
        }
        if (entry->flags & 0x1000)
        {
            if (entry->curStage.frames != 0)
                entry->curStage.frames--;
            if (entry->curStage.frames == 0)
            {
                if (++entry->curStageId >= entry->stageCount)
                    entry->curStageId = 0;
                WiconEntry * data = getIconData(entry->iconId);
                entry->curStage.texId = data->stages[entry->curStageId].texId;
                entry->curStage.frames = data->stages[entry->curStageId].frames;
            }
        }

        if (entry->flags & 2)
            continue;
        if (entry->flags & 0x10)
        {
            dispEntry(CAM_ID_2D, 7, 200.0f, (DispCallback *) iconDisp, entry);
        }
        else if (entry->flags & 0x100)
        {
            shadowEntry(entry->position.x, entry->position.y, entry->position.z, 10.0f);
            dispEntry(CAM_ID_7, 7, dispCalcZ(&entry->position), (DispCallback *) iconDisp, entry);
        }
        else if (entry->flags & 0x200)
        {
            shadowEntry(entry->position.x, entry->position.y, entry->position.z, 10.0f);
            dispEntry(CAM_ID_9, 7, dispCalcZ(&entry->position), (DispCallback *) iconDisp, entry);
        }
        else
        {
            CamEntry * cam = camGetPtr(CAM_ID_3D);
            Vec3 pos;
            PSMTXMultVec(cam->viewMtx, &entry->position, &pos);
            PSMTX44MultVec(cam->projMtx, &pos, &pos);
            if (fabsf(pos.x) > 1.5f || fabsf(pos.y) > 1.5f || pos.z >= 0.0f || pos.z < -1.0f)
                continue;

            fn_8007EBAC(entry->position.x, marioGetPtr()->position.x, &entry->alphaFactor,
                        &entry->unknown_0x3d, &entry->unknown_0x3e);
            if (!(entry->position.x > marioGetPtr()->position.x))
            {
                entry->alphaFactor = 255;
                entry->unknown_0x3d = 0;
                entry->unknown_0x3e = 0;
            }
            entry->colour.a = (u8) (entry->alphaFactor * entry->alpha / 255);
            if (entry->colour.a != 255)
                dispEntry(CAM_ID_3D, 10, dispCalcZ(&entry->position), (DispCallback *) iconDisp,
                          entry);
            else
                dispEntry(CAM_ID_3D, 7, dispCalcZ(&entry->position), (DispCallback *) iconDisp,
                          entry);
            if (entry->offscreenId != -1)
            {
                if (entry->colour.a != 255)
                    dispEntry(CAM_ID_1, 10, dispCalcZ(&entry->position),
                              (DispCallback *) fn_80072C88, entry);
                else
                    dispEntry(CAM_ID_1, 7, dispCalcZ(&entry->position),
                              (DispCallback *) fn_80072C88, entry);
            }
        }
    }
}

void iconEntry(const char * name, s32 iconId)
{
    IconEntry * entry = wp->entries;
    s32 i;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
            break;
    }
    if (i < wp->num)
        __assert2(__FILE__, 303, "i >= wp->num", "名前が一緒 [ name = %s ]\n", name);

    entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if (!(entry->flags & 1))
            break;
    }
    if (i >= wp->num)
        __assert2(__FILE__, 310, "i < wp->num", "これ以上登録できません [ name = %s ]\n", name);

    memset(entry, 0, sizeof(*entry));
    entry->position = (Vec3) {0.0f, 0.0f, 0.0f};
    entry->scale = 1.0f;
    entry->colour = (GXColor) {255, 255, 255, 255};
    if (strlen(name) >= MAX_ICONOBJ_NAME)
        __assert2(__FILE__, 317, "strlen(name) < MAX_ICONOBJ_NAME",
                  "名前がながい [ name = %s ]\n", name);
    strcpy(entry->name, name);
    entry->offscreenId = -1;
    entry->iconId = (u16) iconId;
    entry->alpha = 255;

    WiconEntry * data = getIconData(iconId);
    if (data != NULL)
        initIconStage(entry, data);
    else
        entry->flags |= 0x2000;
    entry->flags |= 1;
}

void fn_80072894(const char * name, s32 iconId)
{
    IconEntry * entry = wp->entries;
    s32 i;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
            break;
    }
    if (i < wp->num)
        __assert2(__FILE__, 370, "i >= wp->num", "名前が一緒 [ name = %s ]\n", name);

    entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if (!(entry->flags & 1))
            break;
    }
    if (i >= wp->num)
        __assert2(__FILE__, 377, "i < wp->num", "これ以上登録できません [ name = %s ]\n", name);

    memset(entry, 0, sizeof(*entry));
    entry->position = (Vec3) {0.0f, 0.0f, 0.0f};
    entry->scale = 1.0f;
    entry->colour = (GXColor) {255, 255, 255, 255};
    if (strlen(name) >= MAX_ICONOBJ_NAME)
        __assert2(__FILE__, 384, "strlen(name) < MAX_ICONOBJ_NAME",
                  "名前がながい [ name = %s ]\n", name);
    strcpy(entry->name, name);
    entry->offscreenId = -1;
    entry->iconId = (u16) iconId;
    entry->alpha = 255;

    WiconEntry * data = getIconData(iconId);
    if (data != NULL)
        initIconStage(entry, data);
    else
        entry->flags |= 0x2000;
    entry->flags |= 0x11;
}

void iconDelete(const char * name)
{
    s32 count;
    IconEntry * entry = wp->entries;
    count = wp->num;
    for (s32 i = 0; i < count; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
        {
            entry->flags &= ~1;
            break;
        }
    }
}

void iconDisp(s32 cameraId, IconEntry * entry)
{
    CamEntry * cam = camGetPtr(cameraId);
    Mtx34 trans, scale, rot, mtx;
    PSMTXTrans(trans, entry->position.x, entry->position.y, entry->position.z);
    PSMTXScale(scale, entry->scale, entry->scale, entry->scale);
    if (!(entry->flags & 0x400))
    {
        PSMTXRotRad(DEG_TO_RAD(-cam->targetAngle), rot, 'y');
        PSMTXConcat(trans, rot, trans);
    }
    PSMTXConcat(trans, scale, trans);
    PSMTXConcat(cam->viewMtx, trans, mtx);
    iconGX(mtx, entry);
}

void fn_80072C88(s32 cameraId, IconEntry * entry)
{
    CamEntry * cam = camGetPtr(cameraId);
    if (entry->offscreenId == -1)
        return;

    Mtx34 trans, scale, rot, mtx;
    PSMTXTrans(trans, entry->position.x, entry->position.y, entry->position.z);
    PSMTXScale(scale, entry->scale, entry->scale, entry->scale);
    if (!(entry->flags & 0x400))
    {
        PSMTXRotRad(DEG_TO_RAD(-cam->targetAngle), rot, 'y');
        PSMTXConcat(trans, rot, trans);
    }
    PSMTXConcat(trans, scale, trans);
    PSMTXConcat(cam->viewMtx, trans, mtx);
    sysWaitDrawSync();
    GXClearBoundingBox();
    iconGX(mtx, entry);
    sysWaitDrawSync();
    u16 left, top, right, bottom;
    GXReadBoundingBox(&left, &top, &right, &bottom);
    offscreenAddBoundingBox(entry->offscreenId, left, top, right, bottom);
}

// NOT_DECOMPILED iconDispGxAlpha

void iconDispGx(f32 scale, const Vec3 * position, u32 flags, s32 iconId)
{
    iconDispGxAlpha(scale, (Vec3 *) position, flags, iconId, 255);
}

void iconDispGx2(Mtx34 mtx, u32 flags, s32 iconId)
{
    CamEntry * cam = camGetCurPtr();
    IconEntry icon;
    IconEntry * entry = &icon;
    Mtx34 view;
    if (wp->wiconTpl == NULL || wp->wiconBin == NULL)
        return;
    if (iconId == ICON_ID_NO_DRAW)
        return;

    entry->flags = flags;
    entry->colour = (GXColor) {255, 255, 255, 255};
    entry->iconId = (u16) iconId;
    entry->rotation.x = 0.0f;
    entry->rotation.y = 0.0f;
    entry->rotation.z = 0.0f;
    WiconEntry * data = getIconData(iconId);
    entry->texWidth = data->width;
    entry->texHeight = data->height;
    entry->curStage.texId = data->stages[0].texId;
    entry->curStage.frames = data->stages[0].frames;
    if (data->stageCount > 1)
    {
        s32 duration = 0;
        for (s32 i = 0; i < data->stageCount; i++)
            duration += data->stages[i].frames;

        s32 frame = (s32) gp->frameCounter % duration;
        for (s32 i = 0; i < data->stageCount; i++)
        {
            if (frame < data->stages[i].frames)
            {
                entry->curStage.texId = data->stages[i].texId;
                break;
            }
            frame -= data->stages[i].frames;
        }
    }
    PSMTXConcat(cam->viewMtx, mtx, view);
    iconGX(view, entry);
}

void iconDispGxCol(Mtx34 mtx, u32 flags, s32 iconId, GXColor colour)
{
    CamEntry * cam = camGetCurPtr();
    IconEntry icon;
    IconEntry * entry = &icon;
    Mtx34 view;
    if (wp->wiconTpl == NULL || wp->wiconBin == NULL)
        return;
    if (iconId == ICON_ID_NO_DRAW)
        return;

    entry->flags = flags;
    entry->colour = colour;
    entry->iconId = (u16) iconId;
    entry->rotation.x = 0.0f;
    entry->rotation.y = 0.0f;
    entry->rotation.z = 0.0f;
    WiconEntry * data = getIconData(iconId);
    entry->texWidth = data->width;
    entry->texHeight = data->height;
    entry->curStage.texId = data->stages[0].texId;
    entry->curStage.frames = data->stages[0].frames;
    if (data->stageCount > 1)
    {
        s32 duration = 0;
        for (s32 i = 0; i < data->stageCount; i++)
            duration += data->stages[i].frames;

        s32 frame = (s32) gp->frameCounter % duration;
        for (s32 i = 0; i < data->stageCount; i++)
        {
            if (frame < data->stages[i].frames)
            {
                entry->curStage.texId = data->stages[i].texId;
                break;
            }
            frame -= data->stages[i].frames;
        }
    }
    PSMTXConcat(cam->viewMtx, mtx, view);
    iconGX(view, entry);
}

void iconGetTexObj(GXTexObj * dest, s32 iconId)
{
    // The fallback texture and the stage loop still differ in the US0 object.
    static u8 blank[32];
    if (wp->wiconTpl == NULL || wp->wiconBin == NULL)
    {
        GXInitTexObj(dest, blank, 1, 1, GX_TF_I4, GX_CLAMP, GX_CLAMP, false);
        return;
    }

    WiconEntry * data = getIconData(iconId);
    u16 texId = data->stages[0].texId;
    if (data->stageCount > 1)
    {
        s32 duration = 0;
        for (s32 i = 0; i < data->stageCount; i++)
            duration += data->stages[i].frames;

        s32 frame = (s32) gp->frameCounter % duration;
        for (s32 i = 0; i < data->stageCount; i++)
        {
            if (frame < data->stages[i].frames)
            {
                texId = data->stages[i].texId;
                break;
            }
            frame -= data->stages[i].frames;
        }
    }

    TPLHeader * tpl = (TPLHeader *) wp->wiconTpl->sp->data;
    TPLGetGXTexObjFromPalette(tpl, dest, texId);
    GXInitTexObjLOD(dest, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, false, false, GX_ANISO_1);
}

void iconGetTexObj2(GXTexObj * dest, s32 iconId, GXTexWrapMode wrapS, GXTexWrapMode wrapT)
{
    iconGetTexObj(dest, iconId);
    fn_8028ED8C(dest, wrapS, wrapT);
}

void iconGetWidthHight(u16 * width, u16 * height, s32 iconId)
{
    WiconEntry * data = getIconData(iconId);
    *width = data->width;
    *height = data->height;
    if (*width == 0 && *height == 0)
    {
        TPLHeader * tpl = (TPLHeader *) wp->wiconTpl->sp->data;
        ImageTableEntry * image = TPLGet(tpl, data->stages[0].texId);
        *width = image->image->width;
        *height = image->image->height;
    }
}

// NOT_DECOMPILED iconGX

IconEntry * iconNameToPtr(const char * name)
{
    s32 count;
    IconEntry * entry = wp->entries;
    count = wp->num;
    for (s32 i = 0; i < count; i++, entry++)
    {
        if ((entry->flags & 1) && strcmp(entry->name, name) == 0)
            return entry;
    }
    return NULL;
}

void iconSetPos(const char * name, f32 x, f32 y, f32 z)
{
    IconEntry * entry = iconNameToPtr(name);
    if (entry != NULL)
        entry->position = (Vec3) {x, y, z};
}

void iconFlagOn(const char * name, u32 flag)
{
    IconEntry * entry = iconNameToPtr(name);
    if (entry != NULL)
        entry->flags |= flag;
}

void iconFlagOff(const char * name, u32 flag)
{
    IconEntry * entry = iconNameToPtr(name);
    if (entry != NULL)
        entry->flags &= ~flag;
}

void iconSetScale(const char * name, f32 scale)
{
    IconEntry * entry = iconNameToPtr(name);
    if (entry != NULL)
        entry->scale = scale;
}

void iconSetAlpha(const char * name, u8 alpha)
{
    IconEntry * entry = iconNameToPtr(name);
    if (entry != NULL)
        entry->alpha = alpha;
}

static u16 bigDigits[] = {
    ICON_0_BIG, ICON_1_BIG, ICON_2_BIG, ICON_3_BIG, ICON_4_BIG,
    ICON_5_BIG, ICON_6_BIG, ICON_7_BIG, ICON_8_BIG, ICON_9_BIG
};
static u16 smallDigits[] = {
    ICON_0_SMALL, ICON_1_SMALL, ICON_2_SMALL, ICON_3_SMALL, ICON_4_SMALL,
    ICON_5_SMALL, ICON_6_SMALL, ICON_7_SMALL, ICON_8_SMALL, ICON_9_SMALL
};

s32 fn_8007493C(Mtx34 mtx, s32 value, s32 keta, u32 flags, GXColor colour, u32 iconFlags);

// HUD counters use nonnegative values. US0 displays at most eight digits.
s32 fn_8007493C(Mtx34 mtx, s32 value, s32 keta, u32 flags, GXColor colour, u32 iconFlags)
{
    BOOL big = !(flags & 1);
    f32 width = big ? 20.0f : 16.0f;
    s32 total = 0;
    s32 i;
    if (keta > 8)
        __assert2(__FILE__, 1136, "keta <= 8", "桁溢れてる");
    width *= 1.2f;
    s32 digits[8];
    s32 remainder, leading;
    leading = value / 100000000;
    remainder = value % 100000000;
    digits[7] = remainder / 10000000;
    remainder %= 10000000;
    digits[6] = remainder / 1000000;
    remainder %= 1000000;
    digits[5] = remainder / 100000;
    remainder %= 100000;
    digits[4] = remainder / 10000;
    remainder %= 10000;
    digits[3] = remainder / 1000;
    remainder %= 1000;
    digits[2] = remainder / 100;
    remainder %= 100;
    digits[1] = remainder / 10;
    remainder %= 10;
    digits[0] = remainder;

    s32 count;
    if (flags & 2)
        count = 8;
    else if (leading)
        count = 8;
    else if (digits[7])
        count = 8;
    else if (digits[6])
        count = 7;
    else if (digits[5])
        count = 6;
    else if (digits[4])
        count = 5;
    else if (digits[3])
        count = 4;
    else if (digits[2])
        count = 3;
    else if (digits[1])
        count = 2;
    else
        count = 1;
    if (count > keta)
        count = keta;

    if (!(flags & 8))
    {
        Mtx34 transform;
        for (i = 0; i < count; i++)
        {
            PSMTXTrans(transform, -i * width, 0.0f, 0.0f);
            PSMTXConcat(mtx, transform, transform);
            iconDispGxCol(transform, iconFlags | (!(flags & 4) ? 0x10UL : 0UL),
                          big ? bigDigits[digits[i]] : smallDigits[digits[i]], colour);
            total = (s32) (total + width);
        }
    }
    else
    {
        Mtx34 transform;
        for (i = 0; i < count; i++)
        {
            PSMTXTrans(transform, i * width, 0.0f, 0.0f);
            PSMTXConcat(mtx, transform, transform);
            iconDispGxCol(transform, iconFlags | (!(flags & 4) ? 0x10UL : 0UL),
                          big ? bigDigits[digits[count - 1 - i]] :
                                smallDigits[digits[count - 1 - i]], colour);
            total = (s32) (total + width);
        }
    }
    return total;
}

void fn_80074E68(const char * name)
{
    IconEntry * entry = wp->entries;
    s32 id = offscreenNameToId(name);
    for (s32 i = 0; i < wp->num; i++, entry++)
    {
        if ((entry->flags & 1) && !(entry->flags & 0x10))
            entry->offscreenId = id;
    }
}

void fn_80074ED0(const char * name);

void fn_80074ED0(const char * name)
{
    s32 i;
    IconEntry * ip = wp->entries;
    s32 id = offscreenNameToId(name);
    for (i = 0; i < wp->num; i++, ip++)
    {
        if ((ip->flags & 1) && !(ip->flags & 0x10) && ip->offscreenId != -1)
        {
            SPM_ASSERT_(1244, ip->offscreenId == id, "違うものを消そうとしています");
            ip->offscreenId = -1;
        }
    }
}

}
