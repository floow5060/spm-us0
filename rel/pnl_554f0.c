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

s32 fn_1_554F0(void * lhs, void * rhs)
{
    return ((PanelStage *) lhs)->key - ((PanelStage *) rhs)->key;
}

}
