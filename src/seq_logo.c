#include <common.h>
#include <spm/camdrv.h>
#include <spm/memory.h>
#include <spm/debug.h>
#include <wii/cx.h>
#include <wii/vi.h>
#include <msl/string.h>
#include <spm/spmario.h>
#include <spm/animdrv.h>
#include <spm/dispdrv.h>
#include <spm/fadedrv.h>
#include <spm/filemgr.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <spm/seq_logo.h>

extern "C" {

u8 SCGetLanguage();
void fn_8023FA78();
void fn_8023FAA0();
extern const void * lbl_803E8BF0[7][2];
extern const u8 lbl_8036C460[];
void fn_8002F260(const char * filename);
bool fn_8012282C();
void fn_8019B56C();
bool fn_8019B670();
u16 fn_802362E8();
void fn_8023FA64();
void fn_80178AD8(s32 cameraId, void * param);
extern EvtScriptCode lbl_804A2578[];

static SeqLogoWork logoWork;
static SeqLogoWork * wp = &logoWork;

void seq_logoInit(SeqWork * work)
{
    (void) work;
    memset(wp, 0, sizeof(*wp));
    wp->unknown_0x8 = 0;
    wp->poseId = -1;

    u32 wide = (camGetPtr(CAM_ID_2D)->flag >> 28) & 1;
    const void * data = lbl_803E8BF0[SCGetLanguage()][wide];
    wp->healthAndSafetyTPL =
        (TPLHeader *) __memAlloc(HEAP_MAP, CXGetUncompressedSize(data));
    CXUncompressLZ(data, wp->healthAndSafetyTPL);
    TPLBind(wp->healthAndSafetyTPL);
    DCFlushRange(wp->healthAndSafetyTPL, CXGetUncompressedSize(data));

    data = lbl_8036C460;
    wp->holdSidewaysTPL =
        (TPLHeader *) __memAlloc(HEAP_MAP, CXGetUncompressedSize(data));
    CXUncompressLZ(data, wp->holdSidewaysTPL);
    TPLBind(wp->holdSidewaysTPL);
    DCFlushRange(wp->holdSidewaysTPL, CXGetUncompressedSize(data));

    debugReInit();
    fn_8023FA78();
}

void seq_logoExit(SeqWork * work)
{
    (void) work;
    __memFree(HEAP_MAP, wp->healthAndSafetyTPL);
    __memFree(HEAP_MAP, wp->holdSidewaysTPL);
    fn_8023FAA0();
    VISetTimeToDimming(VI_DM_15M);
}

void seq_logoMain(SeqWork * work)
{
    fn_8002F260("stg8");
    animGroupBaseAsync("etc_demo", 0, NULL);
    animGroupBaseAsync("n_yogen_demo", 0, NULL);
    fileAsyncf(FILETYPE_GENERIC, NULL, "%s/aa4_01.bin", getMapdataDvdRoot());
    fadeSetTransitionLengths(0, 0);
    if (!wp->unknown_0x8)
    {
        wp->unknown_0x8 = fn_8012282C();
    }
    if (wp->poseId == -1 && animGroupBaseAsync("EFF_block", 2, NULL))
        wp->poseId = animPoseEntry("EFF_block", 2);

    switch (work->stage)
    {
        // First picture: fade in, wait for a button or 15 seconds, fade out
        case 0:
            fadeEntry(1, 750, (GXColor) {0, 0, 0, 255});
            work->stage++;
            break;
        case 1:
            if (fadeIsFinish())
            {
                wp->startTime = gp->time;
                work->stage++;
            }
            break;
        case 2:
            if (OSTicksToMilliseconds(gp->time - wp->startTime) >= 1250)
            {
                fn_8019B56C();
                if (wpadGetButtonsPressed(0) & ~0x8000)
                    work->stage++;
                else if (OSTicksToMilliseconds(gp->time - wp->startTime) >= 15000)
                    work->stage++;
            }
            break;
        case 3:
            fadeEntry(2, 750, (GXColor) {0, 0, 0, 255});
            work->stage++;
            break;
        case 4:
            if (fadeIsFinish())
            {
                wp->startTime = gp->time;
                work->stage++;
            }
            break;

        // Second picture: the same after a short pause
        case 5:
            if (OSTicksToMilliseconds(gp->time - wp->startTime) >= 300)
            {
                fadeEntry(1, 750, (GXColor) {0, 0, 0, 255});
                work->stage++;
            }
            break;
        case 6:
            if (fadeIsFinish())
            {
                wp->startTime = gp->time;
                work->stage++;
            }
            break;
        case 7:
            if (OSTicksToMilliseconds(gp->time - wp->startTime) >= 1500)
            {
                if (wpadGetButtonsPressed(0) & ~0x8000)
                    work->stage++;
                else if (OSTicksToMilliseconds(gp->time - wp->startTime) >= 15000)
                    work->stage++;
            }
            break;
        case 8:
            fadeEntry(18, 750, (GXColor) {0, 0, 0, 255});
            work->stage++;
            break;

        // Check the save memory, then start the game
        case 9:
            if (fadeIsFinish() && fn_8019B670() && (fn_802362E8() & 8))
            {
                fn_8023FA64();
                wp->nandCheckEvtEntry = evtEntryType(lbl_804A2578, 0, 0, 0);
                wp->nandCheckEvtEntryId = wp->nandCheckEvtEntry->id;
                work->stage++;
            }
            break;
        case 10:
            if (!evtCheckID(wp->nandCheckEvtEntryId))
                seqSetSeq(SEQ_MAPCHANGE, "aa4_01", NULL);
            break;
    }

    dispEntry(CAM_ID_3D, 4, 0.0f, fn_80178AD8, work);
}

// NOT_DECOMPILED fn_80178AD8

}
