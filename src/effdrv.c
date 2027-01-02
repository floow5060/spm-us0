/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/effdrv.h>
#include <spm/animdrv.h>
#include <spm/mario.h>
#include <spm/memory.h>
#include <spm/offscreendrv.h>
#include <spm/seqdrv.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <wii/tpl.h>
#include <msl/string.h>

extern "C" {

GXColor fn_80062E84(EffTargetUnion * target);

// The caller has checked the target kind and NPC pointer. A slot can be reused.
static inline NPCEntry * getTargetNpc(const EffTargetUnion * target)
{
    NPCEntry * npc = target->npc.npcEntry;
    bool valid = false;
    if (npc->id == target->npc.npcId && (npc->flag8 & 1))
        valid = true;
    return valid ? npc : NULL;
}

// Only the prefixes accessed by the two effect queries are known.
typedef struct
{
    u8 unknown_0x0[4];
    Vec3 pos;
} FireWorkPrefix;
OFFSET_ASSERT(FireWorkPrefix, pos, 4)

typedef struct
{
    u8 unknown_0x0[0x10];
    s32 unknown_0x10;
    u8 unknown_0x14[8];
    u8 unknown_0x1c;
} KamereFlashWorkPrefix;
OFFSET_ASSERT(KamereFlashWorkPrefix, unknown_0x1c, 0x1c)

typedef struct
{
    s16 id;
    const char * name;
} EffectName;
SIZE_ASSERT(EffectName, 8)

extern EffectName lbl_803C89C0[];
void fn_8005BBEC(void * data);
void fn_8005BDF0();
bool fn_8005BE44();
void fn_800614B4(s32 id, FileEntry ** tpl, s32 * textureId);
void fn_8006150C(s32 releaseType);
EffEntry * fn_800615CC(s32 type);
void fn_80061798();
bool fn_8006192C();
EffectName * fn_80061B10(const char * name);
void fn_8006325C(const char * name);
void fn_80063284(const char * name);
s32 fn_800632E4();
s32 fn_80061BB8(const Vec3 * pos, f32 radius);
s32 fn_80061C60();
EffEntry * fn_800615C4();
void fn_80061D00(const char * name, EffEntry ** matches, s32 * count);
void fn_80063080(EffTargetUnion * target);
void fn_80063094(EffTargetUnion * target);
void fn_800631E4(EffTargetUnion * target);
s32 fn_8006308C(const EffTargetUnion * target);
void fn_800631D4(EffTargetUnion * target, s32 fairyId);
void fn_80063178(EffTargetUnion * target, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz);

static EffWork work;
static EffWork * wp = &work;

void effInit()
{
    wp->entryCount = 512;
    wp->entries = (EffEntry *) __memAlloc(HEAP_MAIN, wp->entryCount * sizeof(EffEntry));
    wp->effectTpl = NULL;
    wp->effectN64Tpl = NULL;
    wp->typeStats[0].curCount = 0;
    wp->typeStats[0].maxCount = wp->entryCount;
    wp->typeStats[1].curCount = 0;
    wp->typeStats[1].maxCount = 32;
    wp->offscreenId = -1;
    fn_8005BBEC(wp->unknown_0x10);
    wp->loadTextures = false;
}

// NOT_DECOMPILED effGetTexObj

void fn_800614B4(s32 id, FileEntry ** tpl, s32 * textureId)
{
    *tpl = wp->effectTpl;
    *textureId = id;
}

// NOT_DECOMPILED effGetTexObjN64

void fn_8006150C(s32 releaseType)
{
    s32 i;
    s32 n = wp->entryCount;
    EffEntry * entry = wp->entries;
    for (i = 0; i < n; i++, entry++)
    {
        if ((entry->flags & EFF_FLAG_IN_USE) && entry->releaseType == releaseType)
            effDelete(entry);
    }
}

EffEntry * fn_800615C4()
{
    return fn_800615CC(0);
}

EffEntry * fn_800615CC(s32 type)
{
    s32 i;
    s32 n = wp->entryCount;
    if (wp->typeStats[type].curCount >= wp->typeStats[type].maxCount)
    {
        if (type == 0)
            SPM_ASSERT_(1746, 0, "EFFのエントリ最大数 をこえた");
        return NULL;
    }
    wp->typeStats[type].curCount++;

    EffEntry * entry = wp->entries;
    for (i = 0; i < n; i++, entry++)
    {
        if (entry->flags == 0)
            break;
    }
    if (i >= n)
    {
        if (type == 0)
            SPM_ASSERT_(1760, 0, "EFFのエントリ最大数 をこえた");
        return NULL;
    }

    entry->flags = EFF_FLAG_IN_USE;
    entry->releaseType = gp->unknown_0xc4 != 0;
    entry->effName = NULL;
    entry->type = (u16) type;
    entry->count = 0;
    entry->userWork = NULL;
    entry->mainFunc = NULL;
    entry->instanceName[0] = '\0';
    entry->extraWork = NULL;
    return entry;
}

// The caller supplies a non-null name that fits in instanceName.
void effSetName(EffEntry * entry, const char * name)
{
    s32 i;
    s32 n = wp->entryCount;
    EffEntry * other = wp->entries;
    for (i = 0; i < n; i++, other++)
    {
        if (other->flags && strcmp(other->instanceName, name) == 0)
            break;
    }
    SPM_ASSERT_(1814, i == n, "名前が重複(Eff) [ %s ]", name ? name : "no name\n");
    strcpy(entry->instanceName, name);
}

void fn_80061798()
{
    s32 i;
    s32 n = wp->entryCount;
    EffEntry * entry = wp->entries;
    for (i = 0; i < n; i++, entry++)
    {
        if (entry->releaseType != 2)
        {
            if (gp->unknown_0xc4)
            {
                if (entry->releaseType != 1)
                    continue;
            }
            else if (entry->releaseType != 0)
            {
                continue;
            }
        }
        if ((entry->flags & EFF_FLAG_IN_USE) && entry->mainFunc != NULL)
            entry->mainFunc(entry);
    }

    if (seqGetSeq() == SEQ_TITLE || wp->loadTextures)
    {
        if (wp->effectTpl == NULL)
        {
            if (fileAsyncf(FILETYPE_TPL, NULL, "%s/eff/effect.tpl", getSpmarioDVDRoot()))
                wp->effectTpl = fileAllocf(FILETYPE_TPL, "%s/eff/effect.tpl", getSpmarioDVDRoot());
        }
        if (wp->effectN64Tpl == NULL)
        {
            if (fileAsyncf(FILETYPE_TPL, NULL, "%s/eff/effect_n64.tpl", getSpmarioDVDRoot()))
                wp->effectN64Tpl = fileAllocf(FILETYPE_TPL, "%s/eff/effect_n64.tpl",
                                              getSpmarioDVDRoot());
        }
        fn_8005BDF0();
    }
}

// NOT_DECOMPILED fn_8006191C

bool fn_8006192C()
{
    if (wp->effectTpl == NULL)
        return false;
    if (wp->effectN64Tpl != NULL)
        return fn_8005BE44();
    return false;
}

void effDelete(EffEntry * entry)
{
    if (entry == NULL)
        return;
    if (entry->flags == 0)
        return;
    if (entry->extraWork != NULL)
        __memFree(HEAP_EFFECT, entry->extraWork);
    __memFree(HEAP_EFFECT, entry->userWork);
    entry->flags = 0;
    wp->typeStats[entry->type].curCount--;
}

void effSoftDelete(EffEntry * entry)
{
    if (entry == NULL)
        return;
    if (entry->flags == 0)
        return;
    if (entry->flags & 2)
        entry->flags |= EFF_FLAG_SOFT_DELETED;
    else
        effDelete(entry);
}

EffEntry * effNameToPtr(const char * name)
{
    s32 i;
    s32 count = wp->entryCount;
    EffEntry * entry = wp->entries;
    for (i = 0; i < count; i++, entry++)
    {
        if (entry->flags && strcmp(entry->instanceName, name) == 0)
            break;
    }
    if (i >= count)
        return NULL;
    return entry;
}

EffectName * fn_80061B10(const char * name)
{
    for (s32 i = 0; lbl_803C89C0[i].id != -1; i++)
    {
        if (strcmp(lbl_803C89C0[i].name, name) == 0)
            return &lbl_803C89C0[i];
    }
    SPM_ASSERT_(1966, 0, "指定された名前のエフェクトは存在しない '%s'\n", name);
    return NULL;
}

s32 fn_80061BB8(const Vec3 * pos, f32 radius)
{
    EffEntry * entry = wp->entries;
    s32 i;
    s32 total = 0;
    for (i = 0; i < wp->entryCount; i++, entry++)
    {
        if ((entry->flags & EFF_FLAG_IN_USE) && strcmp("Fire", entry->effName) == 0)
        {
            FireWorkPrefix * fire = (FireWorkPrefix *) entry->userWork;
            if (PSVECDistance(&fire->pos, pos) < radius)
                total++;
        }
    }
    return total;
}

s32 fn_80061C60()
{
    s32 n;
    EffEntry * entry;
    s32 i;
    s32 total = 0;
    entry = wp->entries;
    n = wp->entryCount;
    for (i = 0; i < n; i++, entry++)
    {
        if ((entry->flags & EFF_FLAG_IN_USE) && strcmp("kamere_flash", entry->effName) == 0)
        {
            KamereFlashWorkPrefix * flash = (KamereFlashWorkPrefix *) entry->userWork;
            if (flash->unknown_0x10 < 60)
                total++;
            else if (flash->unknown_0x1c > 175)
                total++;
        }
    }
    return total;
}

void fn_80061D00(const char * name, EffEntry ** matches, s32 * count)
{
    EffEntry * entry;
    s32 i;
    // The limit is checked after each write. Callers must provide at least one slot.
    s32 limit = *count;
    *count = 0;
    entry = wp->entries;
    for (i = 0; i < wp->entryCount; i++, entry++)
    {
        if ((entry->flags & EFF_FLAG_IN_USE) && strcmp(name, entry->effName) == 0)
        {
            matches[(*count)++] = entry;
            if (*count >= limit)
                break;
        }
    }
}

// NOT_DECOMPILED fn_80061DA0

// NOT_DECOMPILED fn_800622E0

static inline void copyGroupMatrix(s32 poseId, const char * name, Mtx34 out)
{
    s32 group = animPoseGetGroupIdx(poseId, name);
    if (group >= 0)
    {
        AnimPose * pose = animPoseGetAnimPosePtr(poseId);
        if (pose->flag & 0x80)
        {
            Mtx34 * matrices = (Mtx34 *) pose->worldMatrices->data;
            PSMTXCopy(matrices[group], out);
        }
        else
            animPoseWorldMatrixEvalOn(poseId);
    }
}

s32 fn_80062BEC(const EffTargetUnion * target, Mtx34 out);

s32 fn_80062BEC(const EffTargetUnion * target, Mtx34 out)
{
    NPCEntry * npc;
    NPCPart * part;
    s32 poseId;
    if (target->npc.type == TARGET_NULL)
        return false;
    if (target->npc.type == TARGET_MARIO)
    {
        PSMTXCopy(marioGetPtr()->unknown_0x130c, out);
        return true;
    }
    if (target->npc.type == TARGET_FAIRY)
        return false;
    if (target->npc.type == TARGET_GUIDE)
        return false;
    if (target->npc.type == TARGET_COORD)
    {
        const Vec3 * pos = &target->coord.pos;
        PSMTXTrans(out, pos->x, pos->y, pos->z);
        return true;
    }
    if (target->npc.type == TARGET_NPC && target->npc.npcEntry == NULL)
        return false;

    npc = getTargetNpc(target);
    if (npc == NULL)
        return false;
    if (target->npc.partId < 0)
    {
        mtx_setup(npc->cameraId, npc, NULL, &npc->m_Anim, npc->axisMovementUnit,
                  &npc->position, &npc->position, 0);
        PSMTXCopy(npc->m_Anim.transform, out);
        if (target->npc.groupName != NULL)
        {
            poseId = npc->m_Anim.m_nPoseId;
            copyGroupMatrix(poseId, target->npc.groupName, out);
        }
        return true;
    }

    part = npc->parts;
    if (part != NULL)
    {
        if (target->npc.partId >= 0)
            part = npcGetPartById(npc, target->npc.partId);
        if (part == NULL)
            return false;
        mtx_setup(npc->cameraId, npc, part, &part->m_Anim, part->axisMovementUnit,
                  &part->position, &npc->position, 0);
        PSMTXCopy(part->m_Anim.transform, out);
        if (target->npc.groupName != NULL)
        {
            if (target->npc.partId >= 0)
                poseId = part->m_Anim.m_nPoseId;
            else
                poseId = npc->m_Anim.m_nPoseId;
            copyGroupMatrix(poseId, target->npc.groupName, out);
        }
        return true;
    }
    return false;
}

GXColor fn_80062E84(EffTargetUnion * target)
{
    if (target->npc.type == TARGET_NULL)
        return (GXColor) {255, 255, 255, 255};
    if (target->npc.type == TARGET_MARIO)
        return (GXColor) {255, 255, 255, 255};
    if (target->npc.type == TARGET_FAIRY)
        return (GXColor) {255, 255, 255, 255};
    if (target->npc.type == TARGET_GUIDE)
        return (GXColor) {255, 255, 255, 255};
    if (target->npc.type == TARGET_COORD)
        return (GXColor) {255, 255, 255, 255};
    if (target->npc.type == TARGET_NPC && target->npc.npcEntry == NULL)
        return (GXColor) {255, 255, 255, 255};

    NPCEntry * npc = getTargetNpc(target);
    if (npc == NULL)
        return (GXColor) {255, 255, 255, 255};
    if (target->npc.partId < 0)
    {
        return npc->m_Anim.color;
    }

    NPCPart * part = npc->parts;
    if (part != NULL)
    {
        if (target->npc.partId >= 0)
            part = npcGetPartById(npc, target->npc.partId);
        if (part == NULL)
            return (GXColor) {255, 255, 255, 255};
        return part->m_Anim.color;
    }
    return (GXColor) {255, 255, 255, 255};
}

s32 fn_80062FA0(const EffTargetUnion * target, s32 partId, const char * groupName, Mtx34 out)
{
    EffTargetUnion copy = *target;
    if (copy.npc.type != TARGET_NPC)
        return false;
    copy.npc.partId = partId;
    copy.npc.groupName = groupName;
    return fn_80062BEC(&copy, out);
}

GXColor fn_80063018(const EffTargetUnion * target, s32 partId);

GXColor fn_80063018(const EffTargetUnion * target, s32 partId)
{
    EffTargetUnion copy = *target;
    if (copy.npc.type == TARGET_NPC)
        copy.npc.partId = partId;
    return fn_80062E84(&copy);
}

void fn_80063080(EffTargetUnion * target)
{
    target->mario.type = TARGET_NULL;
}

s32 fn_8006308C(const EffTargetUnion * target)
{
    return target->mario.type;
}

void fn_80063094(EffTargetUnion * target)
{
    target->mario.type = TARGET_MARIO;
}

// NOT_DECOMPILED fn_800630A0

void fn_80063178(EffTargetUnion * target, f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz)
{
    target->coord.type = TARGET_COORD;
    target->coord.pos = (Vec3) {x, y, z};
    target->coord.offset = (Vec3) {dx, dy, dz};
}

void fn_800631D4(EffTargetUnion * target, s32 fairyId)
{
    target->fairy.type = TARGET_FAIRY;
    target->fairy.fairyId = fairyId;
}

void fn_800631E4(EffTargetUnion * target)
{
    target->guide.type = TARGET_GUIDE;
}

// NOT_DECOMPILED fn_800631F0

void fn_8006325C(const char * name)
{
    wp->offscreenId = offscreenNameToId(name);
}

void fn_80063284(const char * name)
{
    s32 id = offscreenNameToId(name);
    if (wp->offscreenId != -1)
    {
        SPM_ASSERT_(3018, wp->offscreenId == id, "違うものを消そうとしています");
        wp->offscreenId = -1;
    }
}

s32 fn_800632E4()
{
    return wp->offscreenId;
}

}
