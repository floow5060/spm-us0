// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/evtmgr_cmd.h>
#include <spm/memory.h>
#include <spm/system.h>
#include <msl/string.h>

extern "C" {

typedef struct
{
    const char * model;
    const char * animation;
    f32 frame;
} StagePose;
SIZE_ASSERT(StagePose, 0xC)

typedef struct
{
/* 0x000 */ u32 count;
/* 0x004 */ void * entries;
/* 0x008 */ u8 unknown_0x8[0x5AC - 0x8];
/* 0x5AC */ StagePose * poses;
} An4PoseWork;
SIZE_ASSERT(An4PoseWork, 0x5B0)
OFFSET_ASSERT(An4PoseWork, poses, 0x5AC)

extern An4PoseWork * lbl_1_bss_A80;
extern const char lbl_1_rodata_39D54[];

// Offsets into the shared an4_09.c string pool.
enum
{
    FILE_NAME = 1,
    ANGEL = 40, // n_angel_b
    ANIM_A = 50, // A_1
    ANIM_R = 54, // R_1
    TESITA = 58, // e_tesita_b
    COUNT_CHECK = 69, // num < max
    COUNT_MESSAGE = 79
};

static inline void addPose(s32 & num, s32 model, s32 animation, f32 frame)
{
    lbl_1_bss_A80->poses[num].model = lbl_1_rodata_39D54 + model;
    lbl_1_bss_A80->poses[num].animation = lbl_1_rodata_39D54 + animation;
    lbl_1_bss_A80->poses[num].frame = frame;
    num++;
}

s32 fn_1_2F650(EvtEntry * script, bool isFirstCall);

s32 fn_1_2F650(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    // Each entry occupies 0x40 bytes. Its internal layout is incomplete.
    enum { max = 128, ENTRY_SIZE = 0x40 };
    s32 num = 0;
    lbl_1_bss_A80 = (An4PoseWork *) __memAlloc(HEAP_MAP, sizeof(An4PoseWork));
    memset(lbl_1_bss_A80, 0, sizeof(An4PoseWork));
    lbl_1_bss_A80->count = 1000;
    lbl_1_bss_A80->entries = __memAlloc(HEAP_MAP, lbl_1_bss_A80->count * ENTRY_SIZE);
    memset(lbl_1_bss_A80->entries, 0, lbl_1_bss_A80->count * ENTRY_SIZE);
    lbl_1_bss_A80->poses = (StagePose *) __memAlloc(HEAP_MAP, max * sizeof(StagePose));
    memset(lbl_1_bss_A80->poses, 0, max * sizeof(StagePose));

    for (s32 i = 0; i < 20; i++)
        addPose(num, ANGEL, ANIM_A, (f32) i);
    for (s32 i = 0; i < 16; i++)
        addPose(num, ANGEL, ANIM_R, (f32) i);
    for (s32 i = 0; i < 32; i++)
        addPose(num, TESITA, ANIM_R, (f32) i);
    lbl_1_bss_A80->poses[num].model = NULL;
    if (num >= max)
        __assert2(lbl_1_rodata_39D54 + FILE_NAME, 244, lbl_1_rodata_39D54 + COUNT_CHECK,
                  lbl_1_rodata_39D54 + COUNT_MESSAGE);
    evtSetValue(script, args[0], (s32) lbl_1_bss_A80->poses);
    return EVT_RET_CONTINUE;
}

}
