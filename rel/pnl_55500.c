// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/panel.h>
#include <spm/system.h>

extern "C" {

typedef struct
{
    s32 key;
    s32 count;
} PanelStage;

s32 fn_1_554F0(void * lhs, void * rhs);

void fn_1_55500(void);

void fn_1_55500(void)
{
    s32 stage = 0;
    lbl_1_bss_E8C->stageCounts[stage++] = 6;

    PanelStage group1[] = {
        {0, 6}, {0, 8}, {0, 8}, {0, 8}, {0, 10},
        {0, 10}, {0, 10}, {0, 12}, {0, 12}
    };
    for (s32 i = 0; i < 9; i++)
        group1[i].key = irand(1000);
    qqsort((char *) group1, 9, sizeof(PanelStage), fn_1_554F0);
    for (s32 i = 0; i < 9; i++)
        lbl_1_bss_E8C->stageCounts[stage++] = group1[i].count;

    PanelStage group2[] = {
        {0, 8}, {0, 8}, {0, 10}, {0, 10}, {0, 10},
        {0, 12}, {0, 12}, {0, 12}, {0, 12}, {0, 14}
    };
    for (s32 i = 0; i < 10; i++)
        group2[i].key = irand(1000);
    qqsort((char *) group2, 10, sizeof(PanelStage), fn_1_554F0);
    for (s32 i = 0; i < 10; i++)
        lbl_1_bss_E8C->stageCounts[stage++] = group2[i].count;

    PanelStage group3[] = {
        {0, 10}, {0, 10}, {0, 12}, {0, 12}, {0, 12},
        {0, 14}, {0, 14}, {0, 14}, {0, 14}
    };
    for (s32 i = 0; i < 9; i++)
        group3[i].key = irand(1000);
    qqsort((char *) group3, 9, sizeof(PanelStage), fn_1_554F0);
    for (s32 i = 0; i < 9; i++)
        lbl_1_bss_E8C->stageCounts[stage++] = group3[i].count;

    lbl_1_bss_E8C->stageCounts[stage++] = 16;
    if (stage > 30)
        __assert2(lbl_1_rodata_48920 + 415, 2054, lbl_1_rodata_48920 + 424, lbl_1_rodata_48920 + 447);
}

}
