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
/* 0x008 */ u8 unknown_0x8[0x58C - 0x8];
/* 0x58C */ StagePose * poses;
} Ls4PoseWork;
SIZE_ASSERT(Ls4PoseWork, 0x590)
OFFSET_ASSERT(Ls4PoseWork, poses, 0x58C)

extern Ls4PoseWork * lbl_1_bss_B28;
extern const char lbl_1_rodata_43EB8[];

// Frame steps in the shared constant pool are 2 at index 19 and 3 at index 16.
extern const f32 lbl_1_rodata_43F78[];

// Offsets into the shared ls4_12.c string pool.
enum
{
    KURIBO = 17, // e_kuribo
    KURIBO_S = 26, // kuribo_S_1
    TOGE_S = 37, // toge_kuribo_S_1
    PATA_S = 53, // pata_kuribo_S_1
    NOKO = 69, // n_noko_2
    NKT_T = 78, // NKT_T_1
    PTP_T = 86, // PTP_T_1
    BUROSU = 94, // e_burosu_h
    BRO_T = 105, // BRO_T_1
    KAMEK = 113, // e_kamek
    KMK_T = 121, // KMK_T_1
    FILE_NAME = 129, // ls4_12.c
    COUNT_CHECK = 138, // num < max
    COUNT_MESSAGE = 148
};

s32 fn_1_36E64(EvtEntry * script, bool isFirstCall);

s32 fn_1_36E64(EvtEntry * script, bool isFirstCall)
{
    (void) isFirstCall;
    EvtScriptCode * args = script->pCurData;
    // Each entry occupies 0x40 bytes. Its internal layout is incomplete.
    enum { max = 128, ENTRY_SIZE = 0x40 };
    s32 num = 0;
    lbl_1_bss_B28 = (Ls4PoseWork *) __memAlloc(HEAP_MAP, sizeof(Ls4PoseWork));
    memset(lbl_1_bss_B28, 0, sizeof(Ls4PoseWork));
    lbl_1_bss_B28->count = 800;
    lbl_1_bss_B28->entries = __memAlloc(HEAP_MAP, lbl_1_bss_B28->count * ENTRY_SIZE);
    memset(lbl_1_bss_B28->entries, 0, lbl_1_bss_B28->count * ENTRY_SIZE);
    lbl_1_bss_B28->poses = (StagePose *) __memAlloc(HEAP_MAP, max * sizeof(StagePose));
    memset(lbl_1_bss_B28->poses, 0, max * sizeof(StagePose));

    for (s32 i = 0; i < 15; i++)
    {
        lbl_1_bss_B28->poses[num].model = lbl_1_rodata_43EB8 + KURIBO;
        lbl_1_bss_B28->poses[num].animation = lbl_1_rodata_43EB8 + KURIBO_S;
        lbl_1_bss_B28->poses[num].frame = lbl_1_rodata_43F78[19] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 15; i++)
    {
        lbl_1_bss_B28->poses[num].model = lbl_1_rodata_43EB8 + KURIBO;
        lbl_1_bss_B28->poses[num].animation = lbl_1_rodata_43EB8 + TOGE_S;
        lbl_1_bss_B28->poses[num].frame = lbl_1_rodata_43F78[19] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 15; i++)
    {
        lbl_1_bss_B28->poses[num].model = lbl_1_rodata_43EB8 + KURIBO;
        lbl_1_bss_B28->poses[num].animation = lbl_1_rodata_43EB8 + PATA_S;
        lbl_1_bss_B28->poses[num].frame = lbl_1_rodata_43F78[19] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 8; i++)
    {
        lbl_1_bss_B28->poses[num].model = lbl_1_rodata_43EB8 + NOKO;
        lbl_1_bss_B28->poses[num].animation = lbl_1_rodata_43EB8 + NKT_T;
        lbl_1_bss_B28->poses[num].frame = lbl_1_rodata_43F78[19] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 7; i++)
    {
        lbl_1_bss_B28->poses[num].model = lbl_1_rodata_43EB8 + NOKO;
        lbl_1_bss_B28->poses[num].animation = lbl_1_rodata_43EB8 + PTP_T;
        lbl_1_bss_B28->poses[num].frame = lbl_1_rodata_43F78[19] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 10; i++)
    {
        lbl_1_bss_B28->poses[num].model = lbl_1_rodata_43EB8 + BUROSU;
        lbl_1_bss_B28->poses[num].animation = lbl_1_rodata_43EB8 + BRO_T;
        lbl_1_bss_B28->poses[num].frame = lbl_1_rodata_43F78[16] * (f32) i;
        num++;
    }
    for (s32 i = 0; i < 6; i++)
    {
        lbl_1_bss_B28->poses[num].model = lbl_1_rodata_43EB8 + KAMEK;
        lbl_1_bss_B28->poses[num].animation = lbl_1_rodata_43EB8 + KMK_T;
        lbl_1_bss_B28->poses[num].frame = lbl_1_rodata_43F78[19] * (f32) i;
        num++;
    }
    lbl_1_bss_B28->poses[num].model = NULL;
    if (num >= max)
        __assert2(lbl_1_rodata_43EB8 + FILE_NAME, 1937, lbl_1_rodata_43EB8 + COUNT_CHECK,
                  lbl_1_rodata_43EB8 + COUNT_MESSAGE);
    evtSetValue(script, args[0], (s32) lbl_1_bss_B28->poses);
    return EVT_RET_CONTINUE;
}

}
