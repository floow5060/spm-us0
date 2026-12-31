/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Adapted from the upstream animdrv work in e15abb51 for the current SPM headers.
    Shape and group lookups adapted from doldecomp/ttyd (see LICENSE-ttyd.txt).
*/

#include <common.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/filemgr.h>
#include <spm/mapdrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <msl/stdio.h>
#include <msl/string.h>
#include <wii/cx.h>
#include <wii/os/OSCache.h>
#include <wii/tpl.h>
#include <wii/os/OSTime.h>

extern "C" {

extern GXCullMode lbl_803C8720[4];
void fn_80086DDC(s32 count, s32 mode, u32 flag0, u32 flag4, Mtx34 mtx, AnimPose * pose);

#define ANIM_FLAG_Used 1
#define ANIM_POSE_RELEASE_NoAuto 2
#define MAX_MODELING_MTX_STACK 64

int printf(const char * format, ...);

static AnimWork work;
static AnimWork * wp = &work;
static Mtx34 modelStack[MAX_MODELING_MTX_STACK];
static Mtx34 * modelMtx;
static s32 g_modeling_mtx_lv;

#define TESTHEAP_SIZE 0x238000

AnimWork * animGetPtr()
{
    return wp;
}

OSTime animTimeGetTime(s32 releaseType)
{
    (void) releaseType;
    return OSTicksToMilliseconds(gp->time);
}

static void initTestHeap()
{
    if (!wp->testHeap)
        wp->testHeap = __memAlloc(HEAP_MAIN, TESTHEAP_SIZE);

    wp->testHeapNextFree = wp->testHeap;
}

static void * testAlloc(u32 size)
{
    AnimWork * workPtr = animGetPtr();
    void * alloc = workPtr->testHeapNextFree;

    if (size & 31)
        size += 32 - (size & 31);

    workPtr->testHeapNextFree = (void *) ((u32) workPtr->testHeapNextFree + size);
    workPtr = animGetPtr();
    if ((u32) workPtr->testHeapNextFree >= (u32) workPtr->testHeap + TESTHEAP_SIZE)
    {
        animPoseRefresh();
        return testAlloc(size);
    }

    return alloc;
}

// NOT_DECOMPILED animInit

void animMain()
{
    dispEntry(CAM_ID_0, 7, 0.0f, animPaperPoseDisp, NULL);
}

static s32 findFreeAnimGroup(AnimGroup ** out)
{
    for (s32 i = 0; i < wp->animGroupNum; i++)
    {
        AnimGroup * group = &wp->animGroups[i];
        if (!group->inUse)
        {
            *out = group;
            return i;
        }
    }
    *out = NULL;
    return -1;
}

static s32 findFreeTextureGroup(TextureGroup ** out)
{
    for (s32 i = 0; i < wp->textureGroupNum; i++)
    {
        TextureGroup * group = &wp->textureGroups[i];
        if (!group->inUse)
        {
            *out = group;
            return i;
        }
    }
    *out = NULL;
    return -1;
}

s32 textureGroupEntry(const char * name)
{
    char path[256];
    sprintf(path, "%s/%s-", "a", name);
    AnimWork * workPtr = animGetPtr();
    s32 i;
    s32 count = workPtr->textureGroupNum;
    for (i = 0; i < count; i++)
    {
        TextureGroup * group = &workPtr->textureGroups[i];
        if (group->inUse && group->file != NULL && strcmp(group->file->path, path) == 0)
        {
            group->refCnt++;
            return i;
        }
    }

    TextureGroup * group;
    s32 textureGroupId = findFreeTextureGroup(&group);
    SPM_ASSERT_(294, textureGroupId != -1, "テクスチャグループががいっぱいで登録できません。");
    group->inUse = 1;
    group->refCnt++;
    group->file = fileAlloc(path, FILETYPE_TPL);
    return textureGroupId;
}

s32 animGroupEntry(const char * filename)
{
    AnimWork * workPtr = animGetPtr();
    s32 i;
    s32 count = workPtr->animGroupNum;
    for (i = 0; i < count; i++)
    {
        AnimGroup * group = &workPtr->animGroups[i];
        if (group->inUse)
        {
            AnimPoseData * data = (AnimPoseData *) group->file->sp->data;
            if (strcmp(data->modelName, filename) == 0)
            {
                group->refCnt++;
                return i;
            }
        }
    }

    AnimGroup * group;
    s32 animGroupId = findFreeAnimGroup(&group);
    SPM_ASSERT_(434, animGroupId != -1, "アニメグループががいっぱいで登録できません。");
    group->inUse = 1;
    group->refCnt++;
    group->file = fileAllocf(FILETYPE_ANIMPOSE, "%s/%s", "a", filename);
    if (group->file == NULL)
    {
        group->inUse = 0;
        group->refCnt--;
        return -2;
    }
    AnimPoseData * data = (AnimPoseData *) group->file->sp->data;
    if (data == NULL)
    {
        fileFree(group->file);
        group->inUse = 0;
        group->refCnt--;
        return -2;
    }
    group->textureGroupId = textureGroupEntry(data->textureName);
    return animGroupId;
}

static AnimPoseData * getPoseData(AnimPose * pose)
{
    return (AnimPoseData *) wp->animGroups[pose->animGroupId].file->sp->data;
}

static void animPose_AllocBuffer(AnimPose * pose)
{
    pose->vtxPositions = (Unk *) testAlloc(sizeof(Vec3) * getPoseData(pose)->vertexPositionCount);
    pose->drawPositions =
        (Vec3 *) testAlloc(sizeof(Vec3) * getPoseData(pose)->vertexPositionCount);
    pose->vtxNormals = (Unk *) testAlloc(sizeof(Vec3) * getPoseData(pose)->vertexNormalCount);
    pose->drawNormals = (Vec3 *) testAlloc(sizeof(Vec3) * getPoseData(pose)->vertexNormalCount);

    pose->visibilityGrps = (s8 *) testAlloc(getPoseData(pose)->visibilityGroupCount);
    pose->visibilityGrps2 = pose->visibilityGrps;

    pose->grpTransformData =
        (Unk *) testAlloc(sizeof(u32) * getPoseData(pose)->groupTransformDataCount);
    pose->bufferNode = (f32 *) testAlloc(sizeof(f32) * getPoseData(pose)->groupTransformDataCount);

    // US0 allocates 24 bytes per transform. The element layout is still unknown.
    pose->texCoordTransforms =
        (TexTransform *) testAlloc(sizeof(TexTransform) * getPoseData(pose)->textureCoordinateTransformCount);
    pose->texAnimEntries = pose->texCoordTransforms;
}

void animPoseRefresh()
{
    initTestHeap();
    for (s32 i = 0; i < wp->animPoseNum; i++)
    {
        AnimPose * pose = wp->animPose + i;
        if (!pose->flag)
            continue;
        if (wp->inBattle && pose->releaseType == 0)
            continue;
        if (!wp->inBattle && pose->releaseType == 1)
            continue;

        animPose_AllocBuffer(pose);
        pose->lastAnimFrame0 = -1;
    }
}

// The model-specific selectors are in US0 data. Their purpose is still unknown.
extern s32 lbl_803C86A0[4];
extern s32 lbl_8056CF7C;

static s32 findFreePose(AnimPose ** out)
{
    for (s32 i = 0; i < wp->animPoseNum; i++)
    {
        AnimPose * pp = &wp->animPose[i];
        if (!pp->flag)
        {
            *out = pp;
            return i;
        }
    }
    *out = NULL;
    return -1;
}

s32 animPoseEntry(const char * filename, s32 releaseType)
{
    AnimPose * pp;
    s32 animPoseId = findFreePose(&pp);
    SPM_ASSERT_(630, animPoseId != -1, "アニメポーズががいっぱいで登録できません。");
    pp->flag |= ANIM_FLAG_Used;
    pp->paperPoseFlag = 0;
    pp->paperPoseSharedCnt = 0;
    pp->animGroupId = animGroupEntry(filename);
    if (pp->animGroupId == -2)
    {
        pp->flag = 0;
        return -2;
    }
    pp->curAnimIndex = 0;
    pp->startTime = animTimeGetTime(releaseType);
    pp->lastAnimFrame0 = -1;
    pp->unknown_0x48 = 0.0f;
    pp->unknown_0x88 = 0;
    pp->loopTimes = 0.0f;
    pp->unknown_0x78 = 0.0f;
    pp->unknown_0x7c = 0.0f;
    pp->unknown_0x84 = 0.0f;
    pp->releaseType = releaseType;
    pp->paperPoseId = -1;
    animPose_AllocBuffer(pp);
    pp->lastAnimFrame0 = -1;
    pp->gxFunc = NULL;
    pp->gxParam = NULL;
    pp->materialFlag = 0;
    pp->flag_f4 = 0;
    pp->materialLightFlag = 0;
    pp->materialEvtColor = (GXColor) {255, 255, 255, 255};
    pp->materialEvtColor2 = (GXColor) {255, 255, 255, 255};
    pp->materialAnmColor.r = 255;
    pp->materialAnmColor.g = 0;
    pp->materialAnmColor.b = 0;
    pp->materialAnmColor.a = 0;
    pp->dispCallback2 = NULL;
    pp->unknown_0x110 = pp->unknown_0x114 = 1.0f;
    pp->unknown_0x118 = 0.0f;
    pp->localTimeRate = 1.0f;
    PSMTXIdentity(pp->unknown_0x13c);

    if (strcmp(filename, "tst_vivi") == 0)
    {
        pp->unknown_0x134 = 1;
        pp->unknown_0x138 = &lbl_803C86A0[0];
    }
    else if (strcmp(filename, "c_vivian") == 0)
    {
        pp->unknown_0x134 = 1;
        pp->unknown_0x138 = &lbl_803C86A0[1];
    }
    else if (strcmp(filename, "c_maririn") == 0)
    {
        pp->unknown_0x134 = 2;
        pp->unknown_0x138 = &lbl_803C86A0[2];
    }
    else if (strcmp(filename, "c_majyorin") == 0)
    {
        pp->unknown_0x134 = 3;
        pp->unknown_0x138 = &lbl_803C86A0[3];
    }
    else
    {
        pp->unknown_0x134 = 0;
        pp->unknown_0x138 = &lbl_8056CF7C;
    }
    if (strcmp(filename, "p_dot_mario") == 0 || strcmp(filename, "p_dot_luigi") == 0 ||
        strcmp(filename, "p_dot_kuppa") == 0 || strcmp(filename, "p_dot_peach") == 0)
        pp->flag |= 0x200;
    pp->dispCallback = NULL;
    pp->dispParam = NULL;
    return animPoseId;
}

s32 animPaperPoseEntry(const char * filename, s32 releaseType)
{
    s32 id = animPaperPoseGetId(filename, releaseType);
    if (id >= 0)
    {
        AnimPose * pp = &wp->animPose[id];
        pp->paperPoseSharedCnt++;
        SPM_ASSERT_(771, pp->paperPoseSharedCnt < 32,
                "多量に同じペーパーポーズ'%s'がエントリされてます。\nちゃんとリリースが行われているかチェックして下さい。", filename);
        return id;
    }
    id = animPoseEntry(filename, releaseType);
    if (id == -2)
        return id;
    AnimPose * pp = &wp->animPose[id];
    pp->paperPoseFlag = 3;
    pp->paperPoseSharedCnt = 0;
    pp->flag |= ANIM_FLAG_Used;
    return id;
}

// US0 calls this lookup out of line from both animation setters.
#pragma dont_inline on
s32 func_80042ec8(s32 groupId, const char * animName)
{
    AnimPoseData * data = (AnimPoseData *) wp->animGroups[groupId].file->sp->data;
    s32 i;
    s32 count = data->animCount;
    // The animation argument can encode a small index or a name pointer.
    if ((s32) animName < 0)
    {
        const char * name = animName;
        for (i = 0; i < count; i++)
        {
            if (strcmp(data->anims[i].name, name) == 0)
                return i;
        }
    }
    else if ((s32) animName < count)
        return (s32) animName;
    return 0;
}
#pragma dont_inline reset

extern u8 lbl_80355CB8[];

static const char * findTextureName(const char * filename)
{
    s32 size = (s32) CXGetUncompressedSize(lbl_80355CB8);
    s32 i;
    const char * entry = (const char *) wp->ag2tg->data;
    for (i = 0; i < size; entry += 32, i += 32)
    {
        char model[64];
        char requested[64];
        strcpy(model, entry);
        strcpy(requested, filename);
        strlwr(model);
        strlwr(requested);
        if (strcmp(model, requested) == 0)
            return entry + 32;
    }
    SPM_ASSERT_(5256, 0,
                "アニメグループ %s で使っている\n テクスチャグループ名のサーチに失敗しました。\nアニメグループ名が間違っていないか確認してください。", filename);
    return "";
}

u32 animGroupBaseAsync(const char * filename, s32 unused, FilemgrCallback * readDoneCb)
{
    (void) unused;
    FileEntry * model = fileAsyncf(FILETYPE_ANIMPOSE, readDoneCb, "%s/%s", "a", filename);
    const char * textureName = findTextureName(filename);
    FileEntry * texture = fileAsyncf(FILETYPE_TPL, NULL, "%s/%s-", "a", textureName);
    if ((s32) model == -1)
        return 1;
    if (model == NULL)
        return 0;
    if ((s32) texture == -1)
        return 1;
    return texture != NULL;
}

static AnimPose * getPose(s32 id)
{
    SPM_ASSERT_(819, (id >= 0 && id < wp->animPoseNum),
                "無効な id=%d, %d を指定しました\n", id, wp->animPoseNum);
    SPM_ASSERT_(822, (flag( wp->animPose[ id ].flag, ANIM_FLAG_Used )),
                "未使用の id=%d を指定しました\n", id);
    return &wp->animPose[id];
}

static void releaseGroup(s32 id)
{
    AnimGroup * p = &wp->animGroups[id];
    p->refCnt--;
    SPM_ASSERT_(4244, p->refCnt >= 0, "アニメグループが不正に開放されてます。");
    if (p->refCnt <= 0)
    {
        p->inUse = 0;
        TextureGroup * tp = &wp->textureGroups[p->textureGroupId];
        tp->refCnt--;
        SPM_ASSERT_(4270, tp->refCnt >= 0, "テクスチャグループが不正に開放されてます。");
        if (tp->refCnt <= 0)
        {
            fileFree(tp->file);
            tp->inUse = 0;
        }
        fileFree(p->file);
    }
}

void animPosePeraOff(s32 id)
{
    getPose(id)->flag &= ~8;
}

void animPoseSetLocalTimeRate(s32 id, f32 rate)
{
    getPose(id)->localTimeRate = rate;
}

void animPoseSetLocalTime(s32 id, f32 frame)
{
    AnimPose * pp = getPose(id);
    // US0 truncates unsigned milliseconds before subtracting from the signed clock.
    pp->startTime = animTimeGetTime(pp->releaseType) - (OSTime) (u64) ((1000.0f / 60.0f) * frame);
    pp->paperStartTime = pp->startTime;
    if (pp->paperPoseId != -1)
    {
        AnimPose * paper = getPose(pp->paperPoseId);
        if (!(paper->paperPoseFlag & 2))
            paper->startTime = pp->startTime;
    }
}

void animPoseSetStartTime(s32 id, OSTime startTime)
{
    getPose(id)->startTime = startTime;
}

BOOL animPoseSetAnim(s32 id, const char * animName, bool forceReset)
{
    AnimPose * pp = getPose(id);
    s32 index = func_80042ec8(pp->animGroupId, animName);
    if (!forceReset && index == pp->curAnimIndex)
        return false;
    pp->curAnimIndex = index;
    if (pp->paperPoseId != -1 && (pp->flag & 2))
        pp->flag |= 4;
    pp->startTime = animTimeGetTime(pp->releaseType);
    pp->lastAnimFrame0 = -1;
    pp->unknown_0x48 = 0.0f;
    pp->unknown_0x88 = 0;
    pp->loopTimes = 0.0f;
    return true;
}

s32 animPaperPoseGetId(const char * filename, s32 releaseType)
{
    s32 count;
    AnimWork * workPtr = animGetPtr();
    s32 i;
    count = workPtr->animPoseNum;
    for (i = 0; i < count; i++)
    {
        AnimPose * pp = &workPtr->animPose[i];
        if ((pp->flag & ANIM_FLAG_Used) && (pp->paperPoseFlag & 1) &&
            (pp->paperPoseFlag & 2) && pp->releaseType == releaseType)
        {
            if (strcmp(getPoseData(pp)->modelName, filename) == 0)
                break;
        }
    }
    if (i == workPtr->animPoseNum)
        i = -1;
    return i;
}

void animPoseSetPaperAnimGroup(s32 id, const char * filename, BOOL enable)
{
    AnimPose * pp = getPose(id);
    if (filename == NULL)
    {
        pp->paperPoseId = -1;
        animPoseSetMaterialLightFlagOff(id, 1);
        return;
    }
    pp->paperPoseId = animPaperPoseGetId(filename, pp->releaseType);
    if (pp->paperPoseId < 0)
        pp->paperPoseId = animPaperPoseGetId(filename, 2);
    pp->paperAnimIndex = -1;
    pp->paperStartTime = animTimeGetTime(pp->releaseType);
    if (enable)
        pp->flag |= 6;
    else
        pp->flag &= ~6;
    animPoseSetMaterialLightFlagOn(id, 1);
}

// All three US0 callers pass 1 in r5. The callee ignores that argument.
void animPoseSetPaperAnim(s32 id, const char * name, s32 unused)
{
    (void) unused;
    AnimPose * pp = getPose(id);
    pp->paperAnimIndex = func_80042ec8(getPose(pp->paperPoseId)->animGroupId, name);
    pp->paperStartTime = animTimeGetTime(pp->releaseType);
    if (pp->paperPoseId != -1 && !(getPose(pp->paperPoseId)->paperPoseFlag & 2))
        animPoseMain(pp->paperPoseId);
}

void func_80043b90(s32 id)
{
    AnimPose * pp = getPose(id);
    if (!(pp->flag & 0x400))
    {
        pp->flag |= 0x400;
        pp->pauseTime = animTimeGetTime(pp->releaseType);
    }
}

void func_80043ca4(s32 id)
{
    AnimPose * pp = getPose(id);
    if (pp->flag & 0x400)
    {
        pp->flag &= ~0x400;
        pp->startTime = animTimeGetTime(pp->releaseType) - (pp->pauseTime - pp->startTime);
    }
}

// NOT_DECOMPILED fn_80043CC0

void fn_80044244(s32 id, const char * name, bool forceReset);

void fn_80044244(s32 id, const char * name, bool forceReset)
{
    AnimPose * pp = getPose(id);
    if (pp->paperPoseId != -1)
        animPoseSetAnim(pp->paperPoseId, name, forceReset);
}

void animPoseSetGXFunc(s32 id, AnimGXFunc * func, void * param)
{
    AnimPose * pp = getPose(id);
    pp->gxFunc = func;
    pp->gxParam = param;
}

f32 animPoseGetLoopTimes(s32 id)
{
    return getPose(id)->loopTimes;
}

void animPoseSetMaterialFlagOn(s32 id, u32 mask)
{
    getPose(id)->materialFlag |= mask;
}

void animPoseSetMaterialFlagOff(s32 id, u32 mask)
{
    getPose(id)->materialFlag &= ~mask;
}

void animPoseSetFlagF4On(s32 id, u32 mask)
{
    getPose(id)->flag_f4 |= mask;
}

void animPoseSetFlagF4Off(s32 id, u32 mask)
{
    getPose(id)->flag_f4 &= ~mask;
}

void animPoseSetMaterialLightFlagOn(s32 id, u32 mask)
{
    getPose(id)->materialLightFlag |= mask;
}

void animPoseSetMaterialLightFlagOff(s32 id, u32 mask)
{
    getPose(id)->materialLightFlag &= ~mask;
}

void animPoseSetMaterialEvtColor(s32 id, GXColor color)
{
    getPose(id)->materialEvtColor = color;
}

void animPoseSetMaterialAnmColor(s32 id, u8 r, u8 g, u8 b, u8 a)
{
    AnimPose * pp = getPose(id);
    pp->materialAnmColor.r = r;
    pp->materialAnmColor.g = g;
    pp->materialAnmColor.b = b;
    pp->materialAnmColor.a = a;
}

u32 animPoseGetMaterialFlag(s32 id)
{
    return getPose(id)->materialFlag;
}

u32 animPoseGetFlagF4(s32 id)
{
    return getPose(id)->flag_f4;
}

GXColor animPoseGetMaterialEvtColor(s32 id)
{
    return getPose(id)->materialEvtColor;
}

void animPoseSetDispCallback2(s32 id, void * func, void * evt)
{
    AnimPose * pp = getPose(id);
    pp->dispCallback2 = func;
    pp->dispParam2 = evt;
}

f32 fn_800450AC(BOOL loop, f32 frame, f32 start, f32 end, f32 * loops);

f32 fn_800450AC(BOOL loop, f32 frame, f32 start, f32 end, f32 * loops)
{
    f32 duration = end - start;
    if (duration == 0.0f)
    {
        *loops = frame - start;
        return start;
    }
    if (loop)
    {
        f32 elapsed = frame - start;
        if (elapsed < 0.0f)
        {
            *loops = 0.0f;
            return start;
        }
        *loops = elapsed / duration;
        return frame - (s32) *loops * duration;
    }
    if (frame < start)
    {
        *loops = 0.0f;
        return start;
    }
    if (frame > end)
    {
        *loops = (frame - start) / duration;
        return end;
    }
    *loops = (frame - start) / duration;
    return frame;
}

// NOT_DECOMPILED animPoseMain

void fn_80047058(s32 stage);

void fn_80047058(s32 stage)
{
    switch (stage)
    {
        case 1:
            GXSetZMode(true, GX_LEQUAL, true);
            GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
            GXSetZCompLoc(true);
            GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
            break;
        case 0:
        case 2:
            GXSetZMode(true, GX_LEQUAL, true);
            GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
            GXSetZCompLoc(false);
            GXSetAlphaCompare(GX_GEQUAL, 128, GX_AOP_OR, GX_NEVER, 0);
            break;
        case 3:
            GXSetZMode(true, GX_LEQUAL, false);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
            GXSetZCompLoc(true);
            GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
            break;
    }
    wp->unknown_0xe0 = stage;
}

void materialProc(s32 shape, s32 param2)
{
    (void) param2;

    if (shape == -1)
        return;

    Mtx34 modelview, normal;
    PSMTXConcat(camGetCurPtr()->viewMtx, *modelMtx, modelview);
    GXLoadPosMtxImm(modelview, GX_PNMTX0);
    PSMTXInvXpose(modelview, normal);
    GXLoadNrmMtxImm(normal, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);

    AnimPoseShape * shapeData = &wp->currentData->shapes[shape];
    s32 i;
    s32 subshapeCount;
    AnimPoseSubshape * subshape;
    subshape = &wp->currentData->subshapes[shapeData->firstSubshape];
    subshapeCount = shapeData->subshapeCount;
    if ((shapeData->stage != 0 || wp->unknown_0xe0 != 2) && shapeData->stage != wp->unknown_0xe0 &&
        wp->currentPose->materialEvtColor.a == 255 && wp->currentPose->materialEvtColor2.a == 255 &&
        wp->currentPose->materialAnmColor.r == 255)
    {
        return;
    }
    GXSetCullMode(lbl_803C8720[shapeData->cullModeIndex]);

    for (i = 0; i < subshapeCount; i++, subshape++)
    {
        s32 count = subshape->textureCount;
        if (wp->currentPose->gxParam == NULL)
        {
            Vec3 pos = {0.0f, 0.0f, 0.0f};
            PSMTXMultVec(*modelMtx, &pos, &pos);
            mapSetMaterialLight(wp->currentPose->materialLightFlag, pos);
            animSetMaterial_Texture(
                subshape->textureCount, subshape->samplerIds, wp->currentData->samplers,
                wp->currentPose->texAnimEntries, (s32) wp->currentData->textureCount,
                wp->currentData->textures,
                &wp->textureGroups[wp->animGroups[wp->currentPose->animGroupId].textureGroupId]);
            mapSetMaterialLastStageBlend(
                wp->currentPose->materialFlag, wp->currentPose->flag_f4,
                wp->currentPose->materialEvtColor, wp->currentPose->materialEvtColor2,
                wp->currentPose->materialAnmColor.r, wp->currentPose->materialAnmColor.g,
                wp->currentPose->materialAnmColor.b);
            if (camGetCurPtr() == camGetPtr(CAM_ID_3D))
                mapSetMaterialFog();
            fn_80086DDC(count, subshape->materialMode, wp->currentPose->materialFlag,
                        wp->currentPose->flag_f4, *modelMtx, wp->currentPose);
        }

        if (wp->currentPose->paperPoseFlag)
        {
            s32 first = animSetMaterial_ChangeTexture(
                subshape->textureCount, subshape->samplerIds, wp->currentData->samplers,
                wp->currentPose->texAnimEntries, (s32) wp->currentData->textureCount,
                wp->currentData->textures, 1, wp->paperTextures[0], wp->paperImages[0],
                wp->paperMtx[0]);
            s32 changed = first;
            if (!changed)
            {
                changed = animSetMaterial_ChangeTexture(
                    subshape->textureCount, subshape->samplerIds, wp->currentData->samplers,
                    wp->currentPose->texAnimEntries, (s32) wp->currentData->textureCount,
                    wp->currentData->textures, 2, wp->paperTextures[1], wp->paperImages[1],
                    wp->paperMtx[1]);
            }
            if (changed && subshape->materialMode == 0)
            {
                GXTexObj * mask = wp->paperTextures[2];
                if (mask != NULL)
                {
                    smartTexObj(mask, wp->paperImages[2]);
                    if (wp->unknown_0xe0 != 3)
                    {
                        GXSetZMode(true, GX_LEQUAL, true);
                        GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
                        GXSetZCompLoc(false);
                        GXSetAlphaCompare(GX_GEQUAL, 128, GX_AOP_OR, GX_NEVER, 0);
                    }
                    GXTexObj * texture = wp->paperTextures[first ? 0 : 1];
                    if (texture != NULL)
                    {
                        GXLoadTexObj(texture, GX_TEXMAP0);
                        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0,
                                          false, GX_PTIDENTITY);
                        GXLoadTexMtxImm(wp->paperMtx[first ? 0 : 1], GX_TEXMTX0, GX_MTX_2x4);
                    }
                    GXLoadTexObj(mask, GX_TEXMAP1);
                    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, false,
                                      GX_PTIDENTITY);
                    GXLoadTexMtxImm(wp->paperMtx[2], GX_TEXMTX1, GX_MTX_2x4);
                    fn_80086DDC(2, 12, wp->currentPose->materialFlag, wp->currentPose->flag_f4,
                                *modelMtx, wp->currentPose);
                }
            }
        }
        if ((wp->currentPose->flag & 0x10) && wp->paperTextures[0] != NULL &&
            wp->paperMtx[0] != NULL)
        {
            animSetMaterial_ChangeTexture(
                subshape->textureCount, subshape->samplerIds, wp->currentData->samplers,
                wp->currentPose->texAnimEntries, (s32) wp->currentData->textureCount,
                wp->currentData->textures, 1, wp->paperTextures[0], wp->paperImages[0],
                wp->paperMtx[0]);
        }
    }
}

// NOT_DECOMPILED renderProc

extern f32 (*lbl_803C86B0[4])[2];
void fn_801A47E0(Mtx34 current, Mtx34 prior, f32 a, f32 b, f32 offset, f32 scale);

void dispProc(s32 previous, s32 index, s32 param3, s32 param4, f32 param5)
{
    if (index == -1)
        return;

    AnimPoseGroup * group = &wp->currentData->groups[index];
    if (wp->currentPose->visibilityGrps2[group->visibilityIndex])
    {
        f32 * node = &wp->currentPose->bufferNode[group->transformIndex];
        if (group->isJoint)
        {
            f32 x, y, z;
            if (previous == -1)
                x = y = z = 1.0f;
            else if (!wp->currentData->groups[previous].isJoint)
                x = y = z = 1.0f;
            else
            {
                s32 offset = wp->currentData->groups[previous].transformIndex;
                AnimJointTransform * prevNode =
                    (AnimJointTransform *) &wp->currentPose->bufferNode[offset];
                x = prevNode->scale.x;
                y = prevNode->scale.y;
                z = prevNode->scale.z;
            }
            pushGXModelMtx_JointNode__((AnimJointTransform *) node, x, y, z);
        }
        else
            pushGXModelMtx_TransformNode__((AnimNodeTransform *) node);

        if (wp->currentPose->flag & 0x40)
        {
            Vec3 * positions = (Vec3 *) wp->currentPose->worldPositions->data;
            Vec3 pos = { (*modelMtx)[0][3], (*modelMtx)[1][3], (*modelMtx)[2][3] };
            positions[index] = pos;
        }
        if (wp->currentPose->flag & 0x80)
        {
            Mtx34 * matrices = (Mtx34 *) wp->currentPose->worldMatrices->data;
            PSMTXCopy(*modelMtx, matrices[index]);
        }
        if ((wp->currentPose->flag & 0x20) && index == *wp->currentPose->unknown_0x138)
        {
            f32 offset = 0.0f;
            f32 scale = 0.0f;
            Mtx34 * current = modelMtx;
            Mtx34 * prior = &wp->currentPose->unknown_0x13c;
            f32 * pair =
                lbl_803C86B0[wp->currentPose->unknown_0x134][wp->currentPose->curAnimIndex];
            switch (wp->currentPose->unknown_0x134)
            {
                case 1:
                    offset = -2.0f;
                    scale = 0.5f;
                    break;
                case 2:
                    offset = -3.0f;
                    scale = 0.5f;
                    break;
                case 3:
                    offset = -1.0f;
                    scale = 0.5f;
                    break;
            }
            materialProc(group->shapeIndex, param3);
            fn_801A47E0(*current, *prior, pair[0], pair[1], offset, scale);
            wp->currentPose->flag &= ~0x20;
            for (s32 i = 0; i < 3; i++)
            {
                for (s32 j = 0; j < 3; j++)
                    (*prior)[i][j] += 0.04f * ((*current)[i][j] - (*prior)[i][j]);
            }
        }
        else
        {
            s32 skip = 0;
            if (wp->currentPose->dispCallback != NULL)
                skip = wp->currentPose->dispCallback(wp->currentPose->dispParam, index, *modelMtx);
            if (!skip)
                renderProc(group->shapeIndex, param3);
            dispProc(index, group->child, param3, param4, param5);
        }
        modelMtx = &modelStack[--g_modeling_mtx_lv];
    }
    dispProc(index, group->nextSibling, param3, param4, param5);
}

void animPoseDraw(s32 id, s32 xluStage, f32 x, f32 y, f32 z, f32 rotY, f32 scale)
{
    Mtx34 mtx;
    PSMTXTrans(mtx, x, y, z);
    animPoseDrawMtx(id, mtx, xluStage, rotY, scale);
}

// NOT_DECOMPILED animPoseDrawMtx

void animSetPaperTexObj(GXTexObj * tex0, GXTexObj * tex1, GXTexObj * tex2,
                        SmartAllocation * image0, SmartAllocation * image1,
                        SmartAllocation * image2, s32 offscreen0, s32 offscreen1)
{
    // Both US0 callers pass two flags, but the setter stores the first one twice.
    (void) offscreen1;
    wp->paperTextures[0] = image0 != NULL ? tex0 : NULL;
    wp->paperTextures[1] = image1 != NULL ? tex1 : NULL;
    wp->paperTextures[2] = image2 != NULL ? tex2 : NULL;
    wp->paperImages[0] = image0;
    wp->paperImages[1] = image1;
    wp->paperImages[2] = image2;
    wp->unknown_0xd8 = offscreen0;
    wp->unknown_0xdc = offscreen0;
}

void animPaperPoseRelease(s32 id)
{
    AnimPose * pp = getPose(id);
    SPM_ASSERT_(4331, flag(pp->flag, ANIM_FLAG_Used), "不正なpaperPoseId が使用されました。");
    SPM_ASSERT_(4332, pp->paperPoseFlag, "不正なpaperPoseId が使用されました。");
    if (--pp->paperPoseSharedCnt < 0)
    {
        releaseGroup(pp->animGroupId);
        pp->flag = 0;
    }
}

void animPaperPoseDisp(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    s32 i = 0;
    for (AnimPose * pose = wp->animPose; i < wp->animPoseNum; i++, pose++)
    {
        if ((pose->flag & 1) && pose->paperPoseId != -1)
            animPaperPoseDispSub(0, pose);
    }
}

// NOT_DECOMPILED animPaperPoseDispSub
// NOT_DECOMPILED fn_8004B220

void animSetPaperTexMtx(Mtx34 mtx0, Mtx34 mtx1, Mtx34 mtx2)
{
    if (mtx0 == NULL)
        wp->paperMtx[0] = NULL;
    else
    {
        PSMTXCopy(mtx0, wp->paperMatrices[0]);
        wp->paperMtx[0] = wp->paperMatrices[0];
    }
    if (mtx1 == NULL)
        wp->paperMtx[1] = NULL;
    else
    {
        PSMTXCopy(mtx1, wp->paperMatrices[1]);
        wp->paperMtx[1] = wp->paperMatrices[1];
    }
    if (mtx2 == NULL)
        wp->paperMtx[2] = NULL;
    else
    {
        PSMTXCopy(mtx2, wp->paperMatrices[2]);
        wp->paperMtx[2] = wp->paperMatrices[2];
    }
}

AnimPose * animPoseGetAnimPosePtr(s32 id)
{
    return getPose(id);
}

AnimPoseData_AnimData * animPoseGetAnimDataPtr(s32 id)
{
    AnimPose * pp = getPose(id);
    return getPoseData(pp)->anims[pp->curAnimIndex].data;
}

AnimPoseData * animPoseGetAnimBaseDataPtr(s32 id)
{
    return getPoseData(getPose(id));
}

AnimPoseData_AnimTableEntry * animPoseGetCurrentAnim(s32 id)
{
    AnimPose * pp = getPose(id);
    return &getPoseData(pp)->anims[pp->curAnimIndex];
}

s32 func_8004ca08(s32 id, const char * name)
{
    return func_80042ec8(getPose(id)->animGroupId, name);
}

static inline void initTexture(GXTexObj * obj, ImageTableEntry * entry, s32 wrap, GXTlutObj * tlut)
{
    ImageHeader * image = entry->image;
    GXTexWrapMode wrapT, wrapS;
    wrapS = (GXTexWrapMode) image->wrapS;
    wrapT = (GXTexWrapMode) image->wrapT;
    if (wrap >= 0)
    {
        if (wrap & 4)
            wrapS = GX_MIRROR;
        else
            wrapS = (wrap & 1) ? GX_REPEAT : GX_CLAMP;
        if (wrap & 8)
            wrapT = GX_MIRROR;
        else
            wrapT = (wrap & 2) ? GX_REPEAT : GX_CLAMP;
    }
    bool mipmap = image->minLOD != image->maxLOD;
    if (tlut)
    {
        PaletteHeader * palette = entry->palette;
        GXInitTlutObj(tlut, palette->data, (GXTlutFmt) palette->format, palette->entryCount);
        image = entry->image;
        GXInitTexObjCI(obj, image->data, image->width, image->height, (GXTexFmt) image->format,
                       wrapS, wrapT, mipmap, 0);
    }
    else
        GXInitTexObj(obj, image->data, image->width, image->height, (GXTexFmt) image->format,
                     wrapS, wrapT, mipmap);
    image = entry->image;
    GXInitTexObjLOD(obj, (GXTexFilter) image->minFilter, (GXTexFilter) image->magFilter,
                    image->minLOD, image->maxLOD, image->LODBias, false, image->edgeLODEnable,
                    GX_ANISO_1);
}

static inline void loadPoseTexture(TPLHeader * tpl, s32 wrap, u32 id, GXTexMapID map, BOOL filter)
{
    GXTexObj obj;
    GXTlutObj tlut;
    if (TPLGet(tpl, id)->palette != NULL)
    {
        ImageTableEntry * entry = TPLGet(tpl, id);
        initTexture(&obj, entry, wrap, &tlut);
        if (filter)
            GXInitTexObjFilter(&obj, GX_LINEAR, GX_NEAR);
        GXLoadTlut(&tlut, 0);
        GXLoadTexObj(&obj, map);
    }
    else
    {
        ImageTableEntry * entry = TPLGet(tpl, id);
        initTexture(&obj, entry, wrap, NULL);
        if (filter)
            GXInitTexObjFilter(&obj, GX_LINEAR, GX_NEAR);
        GXLoadTexObj(&obj, map);
    }
}

void fn_8004C9D4(TPLHeader * tpl, s32 wrap, u32 id, GXTexMapID map);

void fn_8004C9D4(TPLHeader * tpl, s32 wrap, u32 id, GXTexMapID map)
{
    loadPoseTexture(tpl, wrap, id, map, false);
}

void fn_8004CC18(TPLHeader * tpl, s32 wrap, u32 id, GXTexMapID map, BOOL filter);

void fn_8004CC18(TPLHeader * tpl, s32 wrap, u32 id, GXTexMapID map, BOOL filter)
{
    loadPoseTexture(tpl, wrap, id, map, filter);
}

void fn_8004CE90(AnimPose * pose, Mtx34 mtx, f32 rotY, f32 scale)
{
    AnimPoseData * data = getPoseData(pose);
    Mtx34 result, rotation, scaling;
    if (!(pose->flag & 8) && rotY)
    {
        PSMTXRotRad(DEG_TO_RAD(rotY), rotation, 'y');
        PSMTXConcat(mtx, rotation, result);
        mtx = result;
    }
    if (scale != 1.0f)
    {
        PSMTXScale(scaling, scale, scale, scale);
        PSMTXConcat(mtx, scaling, result);
        mtx = result;
    }
    g_modeling_mtx_lv = 0;
    modelMtx = modelStack;
    PSMTXCopy(mtx, *modelMtx);
    wp->currentPose = pose;
    wp->currentData = data;
    evalProc(-1, data->groupCount - 1);
}

void evalProc(s32 previous, s32 index)
{
    if (index == -1)
        return;

    AnimPoseGroup * group = &wp->currentData->groups[index];
    if (wp->currentPose->visibilityGrps2[group->visibilityIndex])
    {
        f32 * node = &wp->currentPose->bufferNode[group->transformIndex];
        if (group->isJoint)
        {
            f32 x, y, z;
            if (previous == -1)
                x = y = z = 1.0f;
            else if (!wp->currentData->groups[previous].isJoint)
                x = y = z = 1.0f;
            else
            {
                s32 offset = wp->currentData->groups[previous].transformIndex;
                AnimJointTransform * prevNode = (AnimJointTransform *) &wp->currentPose->bufferNode[offset];
                x = prevNode->scale.x;
                y = prevNode->scale.y;
                z = prevNode->scale.z;
            }
            pushGXModelMtx_JointNode__((AnimJointTransform *) node, x, y, z);
        }
        else
            pushGXModelMtx_TransformNode__((AnimNodeTransform *) node);

        if (wp->currentPose->flag & 0x40)
        {
            Vec3 * positions = (Vec3 *) wp->currentPose->worldPositions->data;
            Vec3 pos = { (*modelMtx)[0][3], (*modelMtx)[1][3], (*modelMtx)[2][3] };
            positions[index] = pos;
        }
        if (wp->currentPose->flag & 0x80)
        {
            Mtx34 * matrices = (Mtx34 *) wp->currentPose->worldMatrices->data;
            PSMTXCopy(*modelMtx, matrices[index]);
        }
        if (!(wp->currentPose->flag & 0x20) || index != *wp->currentPose->unknown_0x138)
            evalProc(index, group->child);
        modelMtx = &modelStack[--g_modeling_mtx_lv];
    }
    evalProc(index, group->nextSibling);
}

void animPoseWorldPositionEvalOn(s32 id)
{
    AnimPose * pp = getPose(id);
    AnimPoseData * data = getPoseData(pp);
    if (!(pp->flag & 0x40))
    {
        pp->flag |= 0x40;
        // For release types outside 0..2 US0 passes through the pose id in r31.
        s32 type = id;
        switch (pp->releaseType)
        {
            case 0:
                type = 1;
                break;
            case 1:
                type = 2;
                break;
            case 2:
                type = 0;
                break;
        }
        pp->worldPositionCount = data->groupCount;
        pp->worldPositions = smartAlloc(data->groupCount * sizeof(Vec3), type);
    }
}

void animPoseWorldMatrixEvalOn(s32 id)
{
    AnimPose * pp = getPose(id);
    AnimPoseData * data = getPoseData(pp);
    if (!(pp->flag & 0x80))
    {
        pp->flag |= 0x80;
        // For release types outside 0..2 US0 passes through the pose id in r31.
        s32 type = id;
        switch (pp->releaseType)
        {
            case 0:
                type = 1;
                break;
            case 1:
                type = 2;
                break;
            case 2:
                type = 0;
                break;
        }
        pp->worldMatrixCount = data->groupCount;
        pp->worldMatrices = smartAlloc(data->groupCount * sizeof(Mtx34), type);
    }
}

void animPoseSetDispCallback(s32 id, AnimPoseDisplayCb * cb, void * param)
{
    AnimPose * pp = getPose(id);
    pp->dispCallback = cb;
    pp->dispParam = param;
}

static inline void pushModelMatrix()
{
    modelMtx = &modelStack[++g_modeling_mtx_lv];
    SPM_ASSERT_(2155, g_modeling_mtx_lv < MAX_MODELING_MTX_STACK, "マトリクススタックが溢れました");
}

void pushGXModelMtx_TransformNode__(AnimNodeTransform * node)
{
    Mtx34 translation, scaleMtx, rotationMtx, tmp;
    Mtx34 * transform;
    s32 flags = 0;
    f32 posX = node->translation.x;
    f32 posY = node->translation.y;
    f32 posZ = node->translation.z;
    f32 scaleX = node->scale.x;
    f32 scaleY = node->scale.y;
    f32 scaleZ = node->scale.z;
    f32 rotationX = 2.0f * node->rotation.x;
    f32 rotationY = 2.0f * node->rotation.y;
    f32 rotationZ = 2.0f * node->rotation.z;
    f32 rotationPivotX = node->rotationPivot.x;
    f32 rotationPivotY = node->rotationPivot.y;
    f32 rotationPivotZ = node->rotationPivot.z;
    f32 scalePivotX = node->scalePivot.x;
    f32 scalePivotY = node->scalePivot.y;
    f32 scalePivotZ = node->scalePivot.z;
    f32 rotationOffsetX = node->rotationOffset.x;
    f32 rotationOffsetY = node->rotationOffset.y;
    f32 rotationOffsetZ = node->rotationOffset.z;
    f32 scaleOffsetX = node->scaleOffset.x;
    f32 scaleOffsetY = node->scaleOffset.y;
    f32 scaleOffsetZ = node->scaleOffset.z;

    if (posX || posY || posZ)
    {
        PSMTXTrans(translation, posX, posY, posZ);
        flags |= 1;
    }
    if (scaleX != 1.0f || scaleY != 1.0f || scaleZ != 1.0f)
    {
        PSMTXScale(scaleMtx, scaleX, scaleY, scaleZ);
        flags |= 2;
    }
    if (scalePivotX != 0.0f || scalePivotY != 0.0f || scalePivotZ != 0.0f)
    {
        if (flags & 2)
        {
            Mtx34 pivot, inverse, offset;
            PSMTXTrans(inverse, -scalePivotX, -scalePivotY, -scalePivotZ);
            PSMTXTrans(pivot, scalePivotX, scalePivotY, scalePivotZ);
            PSMTXTrans(offset, scaleOffsetX, scaleOffsetY, scaleOffsetZ);
            PSMTXConcat(offset, pivot, tmp);
            PSMTXConcat(tmp, scaleMtx, tmp);
            PSMTXConcat(tmp, inverse, scaleMtx);
        }
        else if (scaleOffsetX || scaleOffsetY || scaleOffsetZ)
        {
            PSMTXTrans(scaleMtx, scaleOffsetX, scaleOffsetY, scaleOffsetZ);
            flags |= 2;
        }
    }

    PSMTXIdentity(rotationMtx);
    if (rotationZ)
    {
        PSMTXRotRad(DEG_TO_RAD(rotationZ), tmp, 'z');
        PSMTXConcat(rotationMtx, tmp, rotationMtx);
        flags |= 4;
    }
    if (rotationY)
    {
        PSMTXRotRad(DEG_TO_RAD(rotationY), tmp, 'y');
        PSMTXConcat(rotationMtx, tmp, rotationMtx);
        flags |= 4;
    }
    if (rotationX)
    {
        PSMTXRotRad(DEG_TO_RAD(rotationX), tmp, 'x');
        PSMTXConcat(rotationMtx, tmp, rotationMtx);
        flags |= 4;
    }

    if (rotationPivotX != 0.0f || rotationPivotY != 0.0f || rotationPivotZ != 0.0f)
    {
        if (flags & 4)
        {
            Mtx34 pivot, inverse, offset;
            PSMTXTrans(inverse, -rotationPivotX, -rotationPivotY, -rotationPivotZ);
            PSMTXTrans(pivot, rotationPivotX, rotationPivotY, rotationPivotZ);
            PSMTXTrans(offset, rotationOffsetX, rotationOffsetY, rotationOffsetZ);
            PSMTXConcat(offset, pivot, tmp);
            PSMTXConcat(tmp, rotationMtx, rotationMtx);
            PSMTXConcat(rotationMtx, inverse, rotationMtx);
        }
        else if (rotationOffsetX || rotationOffsetY || rotationOffsetZ)
        {
            PSMTXTrans(rotationMtx, rotationOffsetX, rotationOffsetY, rotationOffsetZ);
            flags |= 4;
        }
    }

    pushModelMatrix();
    switch (flags)
    {
        case 0:
            PSMTXIdentity(tmp);
            transform = &tmp;
            break;
        case 1:
            transform = &translation;
            break;
        case 2:
            transform = &scaleMtx;
            break;
        case 3:
            PSMTXConcat(translation, scaleMtx, tmp);
            transform = &tmp;
            break;
        case 4:
            transform = &rotationMtx;
            break;
        case 5:
            PSMTXConcat(translation, rotationMtx, tmp);
            transform = &tmp;
            break;
        case 6:
            PSMTXConcat(rotationMtx, scaleMtx, tmp);
            transform = &tmp;
            break;
        case 7:
            PSMTXConcat(translation, rotationMtx, tmp);
            PSMTXConcat(tmp, scaleMtx, translation);
            transform = &translation;
            break;
    }
    PSMTXConcat(modelStack[g_modeling_mtx_lv - 1], *transform, modelStack[g_modeling_mtx_lv]);
}

void pushGXModelMtx_JointNode__(AnimJointTransform * node, f32 parentX, f32 parentY, f32 parentZ)
{
    Mtx34 translation, scaleMtx, inverseScale, rotationMtx, tmp;
    Mtx34 * transform;
    s32 flags = 0;
    f32 posX = node->translation.x;
    f32 posY = node->translation.y;
    f32 posZ = node->translation.z;
    f32 scaleX = node->scale.x;
    f32 scaleY = node->scale.y;
    f32 scaleZ = node->scale.z;
    f32 rotationX = 2.0f * node->rotation.x;
    f32 rotationY = 2.0f * node->rotation.y;
    f32 rotationZ = 2.0f * node->rotation.z;
    f32 jointX = node->jointRotation.x;
    f32 jointY = node->jointRotation.y;
    f32 jointZ = node->jointRotation.z;

    if (posX || posY || posZ)
    {
        PSMTXTrans(translation, posX, posY, posZ);
        flags |= 1;
    }
    // US0 tests Z for equality in both joint scale checks, unlike a transform node.
    if (parentX != 1.0f || parentY != 1.0f || parentZ == 1.0f)
    {
        if (parentX && parentY && parentZ)
            PSMTXScale(inverseScale, 1.0f / parentX, 1.0f / parentY, 1.0f / parentZ);
        else
            PSMTXScale(inverseScale, 1.0f, 1.0f, 1.0f);
        flags |= 2;
    }
    if (scaleX != 1.0f || scaleY != 1.0f || scaleZ == 1.0f)
    {
        PSMTXScale(scaleMtx, scaleX, scaleY, scaleZ);
        flags |= 4;
    }

    PSMTXIdentity(rotationMtx);
    if (jointZ)
    {
        PSMTXRotRad(DEG_TO_RAD(jointZ), tmp, 'z');
        PSMTXConcat(rotationMtx, tmp, rotationMtx);
        flags |= 8;
    }
    if (jointY)
    {
        PSMTXRotRad(DEG_TO_RAD(jointY), tmp, 'y');
        PSMTXConcat(rotationMtx, tmp, rotationMtx);
        flags |= 8;
    }
    if (jointX)
    {
        PSMTXRotRad(DEG_TO_RAD(jointX), tmp, 'x');
        PSMTXConcat(rotationMtx, tmp, rotationMtx);
        flags |= 8;
    }
    if (rotationZ)
    {
        PSMTXRotRad(DEG_TO_RAD(rotationZ), tmp, 'z');
        PSMTXConcat(rotationMtx, tmp, rotationMtx);
        flags |= 8;
    }
    if (rotationY)
    {
        PSMTXRotRad(DEG_TO_RAD(rotationY), tmp, 'y');
        PSMTXConcat(rotationMtx, tmp, rotationMtx);
        flags |= 8;
    }
    if (rotationX)
    {
        PSMTXRotRad(DEG_TO_RAD(rotationX), tmp, 'x');
        PSMTXConcat(rotationMtx, tmp, rotationMtx);
        flags |= 8;
    }

    modelMtx = &modelStack[++g_modeling_mtx_lv];
    switch (flags)
    {
        case 0:
            PSMTXIdentity(tmp);
            transform = &tmp;
            break;
        case 1:
            transform = &translation;
            break;
        case 2:
            transform = &inverseScale;
            break;
        case 3:
            PSMTXConcat(translation, inverseScale, tmp);
            transform = &tmp;
            break;
        case 4:
            transform = &scaleMtx;
            break;
        case 5:
            PSMTXConcat(translation, scaleMtx, tmp);
            transform = &tmp;
            break;
        case 6:
            PSMTXConcat(inverseScale, scaleMtx, tmp);
            transform = &tmp;
            break;
        case 7:
            PSMTXConcat(translation, inverseScale, tmp);
            PSMTXConcat(tmp, scaleMtx, translation);
            transform = &translation;
            break;
        case 8:
            transform = &rotationMtx;
            break;
        case 9:
            PSMTXConcat(translation, rotationMtx, tmp);
            transform = &tmp;
            break;
        case 10:
            PSMTXConcat(inverseScale, rotationMtx, tmp);
            transform = &tmp;
            break;
        case 11:
            PSMTXConcat(translation, inverseScale, tmp);
            PSMTXConcat(tmp, rotationMtx, translation);
            transform = &translation;
            break;
        case 12:
            PSMTXConcat(rotationMtx, scaleMtx, tmp);
            transform = &tmp;
            break;
        case 13:
            PSMTXConcat(translation, rotationMtx, tmp);
            PSMTXConcat(tmp, scaleMtx, translation);
            transform = &translation;
            break;
        case 14:
            PSMTXConcat(inverseScale, rotationMtx, tmp);
            PSMTXConcat(tmp, scaleMtx, translation);
            transform = &translation;
            break;
        case 15:
            PSMTXConcat(translation, inverseScale, tmp);
            PSMTXConcat(tmp, rotationMtx, translation);
            PSMTXConcat(translation, scaleMtx, tmp);
            transform = &tmp;
            break;
    }
    PSMTXConcat(modelStack[g_modeling_mtx_lv - 1], *transform, modelStack[g_modeling_mtx_lv]);
}

void animSetMaterial_Texture(s32 count, s32 * ids, AnimSampler * samplers, TexTransform * entries,
                             s32 textureCount, AnimTexture * textures, TextureGroup * group)
{
    GXTexObj obj;
    GXTlutObj tlut;
    for (s32 i = 0; i < count; i++)
    {
        s32 id = ids[count - i - 1];
        AnimSampler * sampler = &samplers[id];
        s32 frameExt = entries[id].frameExt;
        s32 index = sampler->textureIndex + frameExt;
        if (index < 0 || index >= textureCount)
        {
            AnimPose * pp = wp->currentPose;
            AnimPoseData * data = getPoseData(pp);
            printf("Error: dispSetTevMode: ベースモデル%s アニメ %s 内で "
                   "フレームエクステンションの設定が行われていますが、該当するテクスチャがありません \n"
                   "frameExt番号 %d? が無いようです。モデルまたはアニメに修正が必要です。textureIdx=%d\n",
                   data->modelName, data->anims[pp->curAnimIndex].name, frameExt, index);
            index = 0;
        }
        s32 wrap = sampler->wrap;
        AnimTexture * tex = &textures[index];
        u32 imageId = tex->imageId;
        if (tex->type == 1 || tex->type == 2)
            continue;
        if (wp->currentPose->flag & 0x7000)
        {
            s32 offset = 0;
            if (wp->currentPose->flag & 0x1000)
                offset = 1;
            else if (wp->currentPose->flag & 0x2000)
                offset = 2;
            else if (wp->currentPose->flag & 0x4000)
                offset = 3;
            if (tex->type >= 10)
            {
                s32 j;
                for (j = 0; j < textureCount; j++)
                {
                    if (offset + tex->type == textures[j].type)
                        break;
                }
                if (j < textureCount)
                    imageId = textures[j].imageId;
            }
        }

        if (TPLGet((TPLHeader *) group->file->sp->data, imageId)->palette != NULL)
        {
            ImageTableEntry * entry = TPLGet((TPLHeader *) group->file->sp->data, imageId);
            initTexture(&obj, entry, wrap, &tlut);
            GXLoadTlut(&tlut, 0);
            GXLoadTexObj(&obj, (GXTexMapID) i);
        }
        else
        {
            ImageTableEntry * entry = TPLGet((TPLHeader *) group->file->sp->data, imageId);
            initTexture(&obj, entry, wrap, NULL);
            if (wp->currentPose->flag & 0x200)
                GXInitTexObjFilter(&obj, GX_NEAR, GX_NEAR);
            GXLoadTexObj(&obj, (GXTexMapID) i);
        }
    }

    for (s32 i = 0; i < count; i++)
    {
        Mtx34 rotation, translation, scale, tmp;
        Mtx34 * matrix;
        s32 flags = 0;
        TexTransform * entry = &entries[ids[count - i - 1]];
        f32 scaleS = entry->scaleS;
        f32 scaleT = entry->scaleT;
        f32 offsetS = entry->offsetS;
        f32 offsetT = entry->offsetT;
        f32 angle = entry->rotation;
        if (angle != 0.0f)
        {
            flags |= 1;
            PSMTXTrans(tmp, 0.5f, 0.5f, 0.0f);
            PSMTXRotRad(DEG_TO_RAD(-angle), rotation, 'z');
            PSMTXConcat(tmp, rotation, translation);
            PSMTXTrans(tmp, -0.5f, -0.5f, 0.0f);
            PSMTXConcat(translation, tmp, rotation);
        }
        // The original translation condition also tests scaleT against zero.
        if (offsetS != 0.0f || offsetT != 0.0f || scaleT != 0.0f)
        {
            flags |= 2;
            PSMTXTrans(translation, offsetS, 1.0f - offsetT - scaleT, 0.0f);
        }
        if (scaleS != 1.0f || scaleT != 1.0f)
        {
            flags |= 4;
            PSMTXScale(scale, scaleS, scaleT, 1.0f);
        }
        GXTexCoordID coord = (GXTexCoordID) i;
        GXTexGenSrc src = (GXTexGenSrc) (GX_TG_TEX0 + i);
        switch (flags)
        {
            case 0:
                GXSetTexCoordGen(coord, GX_TG_MTX2x4, src, GX_IDENTITY);
                continue;
            case 1:
                matrix = &rotation;
                break;
            case 2:
                matrix = &translation;
                break;
            case 3:
                PSMTXConcat(rotation, translation, tmp);
                matrix = &tmp;
                break;
            case 4:
                matrix = &scale;
                break;
            case 5:
                PSMTXConcat(rotation, scale, tmp);
                matrix = &tmp;
                break;
            case 6:
                PSMTXConcat(translation, scale, tmp);
                matrix = &tmp;
                break;
            case 7:
                PSMTXConcat(rotation, translation, tmp);
                PSMTXConcat(tmp, scale, translation);
                matrix = &translation;
                break;
        }
        u32 mtxId = (u32) (GX_TEXMTX0 + 3 * i);
        GXSetTexCoordGen(coord, GX_TG_MTX2x4, src, mtxId);
        GXLoadTexMtxImm(*matrix, mtxId, GX_MTX_2x4);
    }
}

s32 animSetMaterial_ChangeTexture(s32 count, s32 * ids, AnimSampler * samplers, TexTransform * entries,
                                  s32 textureCount, AnimTexture * textures, s32 type,
                                  GXTexObj * obj, SmartAllocation * image, Mtx34 mtx)
{
    for (s32 i = 0; i < count; i++)
    {
        s32 id = ids[count - i - 1];
        s32 frameExt = entries[id].frameExt;
        s32 index = samplers[id].textureIndex + frameExt;
        if (index < 0 || index >= textureCount)
        {
            index = 0;
            printf("Error: animSetMaterial_ChangeTexture: テクスチャがありません frameExt=%d\n", frameExt);
        }
        if (type == textures[index].type)
        {
            if (obj != NULL)
            {
                GXLoadTexObj(smartTexObj(obj, image), (GXTexMapID) i);
                GXTexCoordID coord = (GXTexCoordID) i;
                if (mtx != NULL)
                {
                    u32 mtxId = (u32) (GX_TEXMTX0 + 3 * i);
                    GXLoadTexMtxImm(mtx, mtxId, GX_MTX_2x4);
                    GXSetTexCoordGen(coord, GX_TG_MTX2x4, (GXTexGenSrc) (GX_TG_TEX0 + i), mtxId);
                }
                else
                    GXSetTexCoordGen(coord, GX_TG_MTX2x4, (GXTexGenSrc) (GX_TG_TEX0 + i), GX_IDENTITY);
            }
            return 1;
        }
    }
    return 0;
}

void fn_8004D500(s32 id, s32 shape);
void fn_8004D854(s32 id);

static inline void refreshPose(AnimPose * pose)
{
    if (pose->lastAnimFrame0 != -1)
        return;

    // US0 divides the unsigned byte distance by the pose stride.
    u32 offset = (u32) ((u8 *) pose - (u8 *) wp->animPose);
    s32 id = (s32) (offset / sizeof(AnimPose));
    if (pose->paperPoseFlag & 2)
    {
        AnimPoseData * data = getPoseData(pose);
        s32 positions = (s32) data->vertexPositionCount;
        s32 normals = (s32) data->vertexNormalCount;
        s32 count = positions + normals;
        if (count > wp->bufferCapacity)
        {
            SPM_ASSERT_(3957, 0, "共通バッファオーバー。頂点+法線数が%d > %d", count, wp->bufferCapacity);
        }
        else
        {
            if (wp->bufferCursor + count > wp->bufferCapacity)
                wp->bufferCursor = 0;
            wp->useSharedBuffer = 1;
            wp->sharedPositions = &wp->sharedBuffer[wp->bufferCursor];
            wp->bufferCursor += positions;
            wp->sharedNormals = &wp->sharedBuffer[wp->bufferCursor];
            wp->bufferCursor += normals;
        }
        animPoseMain(id);
        wp->useSharedBuffer = 0;
    }
    else
        animPoseMain(id);
}

double fn_80261BB0(double x, double z);
void fn_8028C600();

static inline f32 wrapAngle(f32 angle)
{
    while (angle < -360.0f)
        angle += 360.0f;
    while (angle >= 360.0f)
        angle -= 360.0f;
    return angle;
}

// Direction the 3D camera is looking in, from 0 to 360 degrees.
static inline f32 getViewAngle()
{
    CamEntry * cam = camGetPtr(CAM_ID_3D);
    f32 angle = (f32) fn_80261BB0(-(cam->target.x - cam->pos.x), -(cam->target.z - cam->pos.z)) *
                (180.0f / 3.141592f);
    angle = wrapAngle(angle);
    if (angle < 0.0f)
        angle += 360.0f;
    return angle;
}

void _animPoseDrawMtx(AnimPose * pp, Mtx34 mtx, s32 xluStage, f32 rotY, f32 scale)
{
    AnimPoseData * data = getPoseData(pp);
    AnimPoseData_AnimData * anim = data->anims[pp->curAnimIndex].data;
    s32 param3 = pp->unknown_0x30;
    s32 param4 = pp->unknown_0x34;
    f32 param5 = pp->unknown_0x38;
    if (anim == NULL)
        return;
    if (wp->inBattle && pp->releaseType == 0)
        return;
    if (!wp->inBattle && pp->releaseType == 1)
        return;
    if (!(xluStage == 2 && (data->flags & 1)) && !(data->flags & (1u << xluStage)))
        return;

    s32 stage = xluStage;
    if (mapTestXLU(pp->materialFlag, pp->flag_f4, pp->materialEvtColor, pp->materialEvtColor2,
                   pp->materialAnmColor.r, pp->materialAnmColor.g, pp->materialAnmColor.b))
    {
        stage = 3;
    }
    if (pp->gxFunc != NULL)
        pp->gxFunc(stage);
    else
        fn_80047058(stage);

    Mtx34 result;
    if (pp->flag & 8)
    {
        // Turn towards whichever side faces the camera, smoothly unless flag 0x100 is set.
        Mtx34 tmp;
        rotY += -90.0f;
        pp->unknown_0x78 = rotY;
        f32 diff = wrapAngle(getViewAngle() - pp->unknown_0x78);
        if ((diff > 90.0f && diff <= 270.0f) || (diff < -90.0f && diff >= -270.0f))
            pp->unknown_0x84 = wrapAngle(180.0f + getViewAngle());
        else
            pp->unknown_0x84 = getViewAngle();
        while (pp->unknown_0x84 - pp->unknown_0x7c > 180.0f)
            pp->unknown_0x7c += 360.0f;
        while (pp->unknown_0x84 - pp->unknown_0x7c < -180.0f)
            pp->unknown_0x7c -= 360.0f;
        if (pp->flag & 0x100)
            pp->unknown_0x7c = pp->unknown_0x84;
        else
            pp->unknown_0x7c += 0.1f * (pp->unknown_0x84 - pp->unknown_0x7c);
        rotY = pp->unknown_0x7c;
        if (rotY != 0.0f)
        {
            PSMTXRotRad(DEG_TO_RAD(rotY), tmp, 'y');
            PSMTXConcat(mtx, tmp, result);
            mtx = result;
        }
        if (pp->unknown_0x80 == -1.0f)
        {
            PSMTXScale(tmp, 1.0f, 1.0f, -1.0f);
            PSMTXConcat(mtx, tmp, result);
            mtx = result;
        }
    }
    else if (rotY)
    {
        Mtx34 rotation;
        PSMTXRotRad(DEG_TO_RAD(rotY), rotation, 'y');
        PSMTXConcat(mtx, rotation, result);
        mtx = result;
    }
    if (scale != 1.0f)
    {
        Mtx34 scaling;
        PSMTXScale(scaling, scale, scale, scale);
        PSMTXConcat(mtx, scaling, result);
        mtx = result;
    }

    refreshPose(pp);
    g_modeling_mtx_lv = 0;
    modelMtx = modelStack;
    PSMTXCopy(mtx, *modelMtx);
    wp->currentPose = pp;
    wp->currentAnim = anim;
    wp->currentData = data;
    if (wp->useSharedBuffer)
    {
        DCFlushRange(wp->sharedPositions, getPoseData(pp)->vertexPositionCount * sizeof(Vec3));
        DCFlushRange(wp->sharedNormals, getPoseData(pp)->vertexNormalCount * sizeof(Vec3));
    }
    else
    {
        DCFlushRange(pp->drawPositions, getPoseData(pp)->vertexPositionCount * sizeof(Vec3));
        DCFlushRange(pp->drawNormals, getPoseData(pp)->vertexNormalCount * sizeof(Vec3));
    }
    fn_8028C600();
    dispProc(-1, data->groupCount - 1, param3, param4, param5);
}

static inline void drawPose(s32 id, s32 shape, bool singleShape)
{
    AnimPose * pp = getPose(id);
    s32 savedDC;
    s32 savedD8;
    AnimPoseData * data;
    AnimPoseData_AnimData * anim;
    AnimPose * pose;
    AnimMatrixPtr matrix2;
    AnimMatrixPtr matrix1;
    AnimMatrixPtr matrix0;
    SmartAllocation * image2;
    SmartAllocation * image1;
    SmartAllocation * image0;
    GXTexObj * tex2;
    GXTexObj * tex1;
    GXTexObj * tex0;

    pose = wp->currentPose;
    anim = wp->currentAnim;
    data = wp->currentData;
    tex0 = wp->paperTextures[0];
    tex1 = wp->paperTextures[1];
    tex2 = wp->paperTextures[2];
    image0 = wp->paperImages[0];
    image1 = wp->paperImages[1];
    image2 = wp->paperImages[2];
    matrix0 = wp->paperMtx[0];
    matrix1 = wp->paperMtx[1];
    matrix2 = wp->paperMtx[2];
    savedD8 = wp->unknown_0xd8;
    savedDC = wp->unknown_0xdc;

    wp->currentPose = pp;
    wp->currentAnim = getPoseData(pp)->anims[pp->curAnimIndex].data;
    wp->currentData = getPoseData(pp);
    wp->paperTextures[0] = NULL;
    wp->paperTextures[1] = NULL;
    wp->paperTextures[2] = NULL;
    wp->paperImages[0] = NULL;
    wp->paperImages[1] = NULL;
    wp->paperImages[2] = NULL;
    wp->paperMtx[0] = NULL;
    wp->paperMtx[1] = NULL;
    wp->paperMtx[2] = NULL;
    wp->unknown_0xd8 = 0;
    wp->unknown_0xdc = 0;

    refreshPose(pp);
    if (singleShape)
        renderProc(shape, pp->unknown_0x30);
    else
        dispProc(-1, wp->currentData->groupCount - 1, pp->unknown_0x30, pp->unknown_0x34, pp->unknown_0x38);

    wp->currentPose = pose;
    wp->currentAnim = anim;
    wp->currentData = data;
    wp->paperTextures[0] = tex0;
    wp->paperTextures[1] = tex1;
    wp->paperTextures[2] = tex2;
    wp->paperImages[0] = image0;
    wp->paperImages[1] = image1;
    wp->paperImages[2] = image2;
    wp->paperMtx[0] = matrix0;
    wp->paperMtx[1] = matrix1;
    wp->paperMtx[2] = matrix2;
    wp->unknown_0xd8 = savedD8;
    wp->unknown_0xdc = savedDC;
}

void fn_8004D500(s32 id, s32 shape)
{
    drawPose(id, shape, true);
}

void fn_8004D854(s32 id)
{
    drawPose(id, -1, false);
}

s32 animPoseGetShapeIdx(s32 id, const char * name)
{
    s32 count;
    AnimPoseData * data = getPoseData(getPose(id));
    AnimPoseShape * shape = data->shapes;
    count = data->shapeCount;
    for (s32 i = 0; i < count; i++, shape++)
    {
        if (strcmp(shape->nameAndData, name) == 0)
            return i;
    }
    return -1;
}

s32 animPoseGetGroupIdx(s32 id, const char * name)
{
    s32 count;
    AnimPoseData * data = getPoseData(getPose(id));
    AnimPoseGroup * group = data->groups;
    count = data->groupCount;
    for (s32 i = 0; i < count; i++, group++)
    {
        if (strcmp(group->name, name) == 0)
            return i;
    }
    return -1;
}

s32 animPoseGetGroupIdxSubname(s32 id, const char * name)
{
    s32 count;
    AnimPoseGroup * group;
    s32 i;
    size_t len;
    AnimPoseData * data = getPoseData(getPose(id));
    group = data->groups;
    len = strlen(name);
    count = data->groupCount;
    for (i = 0; i < count; i++, group++)
    {
        size_t groupLen = strlen(group->name);
        if (groupLen >= len && strncmp(group->name + (groupLen - len), name, len) == 0)
            return i;
    }
    return -1;
}

void animPoseRelease(s32 id)
{
    AnimPose * pp = getPose(id);
    SPM_ASSERT_(4295, flag(pp->flag, ANIM_FLAG_Used), "不正なposeId が使用されました。");
    if (pp->paperPoseFlag)
    {
        SPM_ASSERT_(4299, (pp->paperPoseId == -1), "不正なposeId が使用されました。");
        animPaperPoseRelease(id);
    }
    else
    {
        if (pp->flag & 0x40)
            smartFree(pp->worldPositions);
        if (pp->flag & 0x80)
            smartFree(pp->worldMatrices);
        releaseGroup(pp->animGroupId);
        pp->flag = 0;
    }
}

// NOT_DECOMPILED animPoseAutoRelease
}
