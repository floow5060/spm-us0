/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/homebuttondrv.h>
#include <spm/memory.h>
#include <spm/spmario.h>
#include <msl/string.h>
#include <wii/cx.h>
#include <wii/gx.h>
#include <wii/tpl.h>

extern "C" {

// Compressed HOME Menu texture palette.
extern const u8 lbl_80346760[];

s32 HBMGetSelectBtnNum();

void fn_802360A0();
void fn_8023F0F8();
int fn_8023F1B8(int event, int id);
s32 fn_8023FA48();
void fn_8023FA64();
void fn_8023FA78();
void fn_8023FA8C();
void fn_8023FAA0();
void fn_8023FAB4(s32 cameraId, void * param);

// .bss
static HomeButtonWork work;

// .sdata
static HomeButtonWork * wp = &work;

void fn_8023F0F8()
{
    memset(wp, 0, sizeof(*wp));
    size_t size = CXGetUncompressedSize(lbl_80346760);
    wp->tpl = (TPLHeader *) __memAlloc(HEAP_MAIN, size);
    CXUncompressLZ(lbl_80346760, wp->tpl);
    TPLBind(wp->tpl);
    wp->unknown_0x10 = 0;
    wp->unknown_0x11 = 0;
    wp->efbCopy = smartAlloc(GXGetTexBufferSize(gp->framebufferWidth, gp->framebufferHeight,
                                                GX_TF_RGB565, false, 0), SMART_TYPE_0);
    wp->flags |= 0x80;
}

// Sound callback of the Home Menu. Resumes the game's sound when the player returns to the game.
int fn_8023F1B8(int event, int id)
{
    (void) id;
    switch (event)
    {
        case 4:
            if (HBMGetSelectBtnNum() == 0 && !(wp->flags & HOMEBUTTON_FLAG_CONTROLLER_DC))
                fn_802360A0();
            break;
    }
    return 0;
}

// NOT_DECOMPILED fn_8023F204

s32 fn_8023FA48()
{
    return (wp->flags & (HOMEBUTTON_FLAG_OPEN | HOMEBUTTON_FLAG_CONTROLLER_DC)) != 0;
}

void fn_8023FA64()
{
    wp->flags &= ~HOMEBUTTON_FLAG_FORBIDDEN;
}

void fn_8023FA78()
{
    wp->flags |= HOMEBUTTON_FLAG_FORBIDDEN;
}

void fn_8023FA8C()
{
    wp->flags &= ~0x80;
}

void fn_8023FAA0()
{
    wp->flags |= 0x80;
}

// Copies the finished frame.
void fn_8023FAB4(s32 cameraId, void * param)
{
    (void) cameraId;
    (void) param;
    u16 width = gp->framebufferWidth;
    u16 height = gp->framebufferHeight;
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst(width, height, GX_TF_RGB565, false);
    GXCopyTex(wp->efbCopy->data, false);
    GXPixModeSync();
}

// NOT_DECOMPILED fn_8023FB2C

}
