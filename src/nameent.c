#include <common.h>
#include <spm/spmario.h>
#include <spm/evtmgr.h>
#include <msl/string.h>
#include <spm/filemgr.h>

extern "C" {

extern char lbl_804D0698[32];
extern const char * lbl_803E9630[];
extern const char * lbl_803E9A20[];
char * fn_80181EF0();
void fn_80181EFC();
void fn_80181FD0();

typedef struct
{
/* 0x00 */ u8 unknown_0x0[0x4 - 0x0];
/* 0x04 */ s32 state;
/* 0x08 */ FileEntry * tpl;
/* 0x0C */ s32 index;
/* 0x10 */ u8 unknown_0x10[0x18 - 0x10];
/* 0x18 */ Vec2 dest;
/* 0x20 */ Vec2 pos;
/* 0x28 */ const char ** letters;
/* 0x2C */ s32 inputIdx;
/* 0x30 */ f32 letterX;
/* 0x34 */ f32 destLetterX;
/* 0x38 */ EvtEntry * event;
/* 0x3C */ s32 eventId;
} NameEntWork;
SIZE_ASSERT(NameEntWork, 0x40)

static NameEntWork nameEntWork;
static NameEntWork * wp = &nameEntWork;

char * fn_80181EF0()
{
    return lbl_804D0698;
}

void fn_80181EFC()
{
    memset(wp, 0, sizeof(*wp));
    wp->state = 0;
    wp->tpl = NULL;
    wp->index = 0;
    wp->dest.x = -205.0f;
    wp->pos.x = -205.0f;
    wp->dest.y = 90.0f;
    wp->pos.y = 90.0f;
    wp->inputIdx = 0;
    wp->destLetterX = -203.0f;
    wp->letterX = -203.0f;
    if (gp->language == 0)
        wp->letters = lbl_803E9630;
    else
        wp->letters = lbl_803E9A20;
    memset(lbl_804D0698, 0, sizeof(lbl_804D0698));
}

void fn_80181FD0()
{
    fileFree(wp->tpl);
}

// NOT_DECOMPILED fn_80181FDC
// NOT_DECOMPILED fn_80182B70

}
