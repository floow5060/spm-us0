/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol
*/

#include <common.h>
#include <spm/camdrv.h>
#include <spm/seq_mapchange.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>
#include <msl/string.h>

extern "C" {

static SeqMapChangeWork work;
static SeqMapChangeWork * wp = &work;

void seq_mapChangeInit(SeqWork * p)
{
    memset(wp, 0, sizeof(*wp));
    if (p->p0 != NULL)
    {
        SPM_ASSERT_(92, strlen((const char *)p->p0) < 32, "マップ名が長すぎ");
        strncpy(wp->areaName, p->p0, 3);
        strncpy(wp->mapName, p->p0, 32);
    }
    if (p->p1 != NULL)
    {
        SPM_ASSERT_(97, strlen((const char *)p->p1) < 32, "ドア名が長すぎ");
        strncpy(wp->beroName, p->p1, 32);
    }

    func_8023dc90(0, 1000);
    func_8023dc90(1, 1000);
    func_8023dc90(2, 1000);
    CamEntry * cam = camGetPtr(CAM_ID_2D);
    if ((cam->flag & 0x1000) && !(cam->flag & 0x4000))
        wp->unknown_0x70 = 1;
}

// NOT_DECOMPILED seq_mapChangeExit
// NOT_DECOMPILED seq_mapChangeMain
// NOT_DECOMPILED _unload
}
