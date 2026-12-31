/*
    US0 special textures. This object is not linked into the final DOL.
*/

#include <common.h>
#include <msl/string.h>
#include <spm/filemgr.h>
#include <spm/memory.h>
#include <spm/sptexture.h>
#include <spm/system.h>
#include <wii/gx.h>
#include <wii/tpl.h>

extern "C" {

void fn_8019B56C();
void fn_8019B57C();
bool fn_8019B670();

SptextureWork sptexture_work;
SptextureWork * sptexture_wp = &sptexture_work;
void * sptexture_image;

void sptextureInit()
{
    memset(sptexture_wp, 0, sizeof(*sptexture_wp));
    sptexture_wp->loaded = false;
    sptexture_wp->loadRequested = false;
}

void fn_8019B56C()
{
    sptexture_wp->loadRequested = true;
}

void fn_8019B57C()
{
    if (!sptexture_wp->loaded && sptexture_wp->loadRequested)
    {
        sptexture_wp->tpl = fileAsyncf(FILETYPE_TPL, NULL, "%s/sptexture.tpl",
                                       getSpmarioDVDRoot());
        if (sptexture_wp->tpl != NULL && (s32) sptexture_wp->tpl != -1)
        {
            sptexture_wp->tpl = fileAllocf(FILETYPE_TPL, "%s/sptexture.tpl",
                                           getSpmarioDVDRoot());
            sptexture_wp->loaded = true;
        }
    }
}

void sptextureGet(u32 id, GXTexObj * dest)
{
    if (sptexture_wp->loaded)
        TPLGetGXTexObjFromPalette((TPLHeader *) sptexture_wp->tpl->sp->data, dest, id);
    else
        GXInitTexObj(dest, &sptexture_image, 1, 1, GX_TF_I4, GX_CLAMP, GX_CLAMP, false);
}

bool fn_8019B670()
{
    return sptexture_wp->loaded;
}

}
