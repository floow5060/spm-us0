// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <evt_cmd.h>
#include <rel/adventure.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/evtmgr_cmd.h>
#include <spm/mapdrv.h>
#include <spm/memory.h>
#include <spm/npcdrv.h>
#include <spm/spmario_snd.h>
#include <spm/system.h>

extern "C" {

extern const char lbl_1_rodata_1C860[];
extern const f32 lbl_1_rodata_1C958[];
extern EvtScriptCode lbl_1_data_91E90[];
void fn_1_11C18(s32 cameraId, void * param);
void fn_1_11CDC(s32 cameraId, void * param);
void fn_1_11D74(s32 cameraId, void * param);
void fn_1_12668(void * param);
void fn_1_12948();
s32 fn_8023A348(u32 flags, const char * name, s32 fadeMsec);
s32 fn_1_12998(EvtEntry * script, bool isFirstCall);

enum
{
    KMR_ADV = 63, PEACH_ADV = 92, CURTAIN = 101, CLOSE_SOUND = 120, CLOSE_ANIM = 149,
    TEXTURE_PATH = 153, MUSIC = 169, OPEN_SOUND = 187, OPEN_ANIM = 215
};

s32 fn_1_12998(EvtEntry * script, bool isFirstCall)
{
    (void) script;
    if (isFirstCall)
    {
        lbl_1_bss_218 = (AdventureWork *) __memAlloc(HEAP_MAP, sizeof(AdventureWork));
        lbl_1_bss_218->state = 0;
        lbl_1_bss_218->poseId = -1;
        lbl_1_bss_218->texture = NULL;
        lbl_1_bss_218->brightness = 255;
        lbl_1_bss_218->textureX = lbl_1_rodata_1C958[18];
    }

    switch (lbl_1_bss_218->state)
    {
        case 0:
            if (animGroupBaseAsync(lbl_1_rodata_1C860 + CURTAIN, 0, NULL))
            {
                spsndBGMOff_f_d_alt(1, 500);
                spsndSFXOn(lbl_1_rodata_1C860 + CLOSE_SOUND);
                lbl_1_bss_218->poseId = animPoseEntry(lbl_1_rodata_1C860 + CURTAIN, 0);
                animPoseSetAnim(lbl_1_bss_218->poseId, lbl_1_rodata_1C860 + CLOSE_ANIM, true);
                lbl_1_bss_218->state++;
            }
            break;
        case 1:
        {
            if (!fileAsyncf(FILETYPE_TPL, NULL, lbl_1_rodata_1C860 + TEXTURE_PATH, getSpmarioDVDRoot()))
                break;
            if (animPoseGetLoopTimes(lbl_1_bss_218->poseId) < lbl_1_rodata_1C958[1])
                break;
            lbl_1_bss_218->texture = fileAllocf(FILETYPE_TPL, lbl_1_rodata_1C860 + TEXTURE_PATH,
                getSpmarioDVDRoot());
            mapGetWork()->entries[0].unloadCb = fn_1_12948;

            NPCEntry * peach = npcNameToPtr(lbl_1_rodata_1C860 + PEACH_ADV);
            animPoseSetDispCallback2(peach->m_Anim.m_nPoseId, (void *) fn_1_12668, NULL);
            peach->position = (Vec3) {-150.0f, -100.0f, 0.0f};
            peach->m_Anim.scale = (Vec3) {5.0f, 5.0f, 1.0f};
            NPCEntry * kmr = npcNameToPtr(lbl_1_rodata_1C860 + KMR_ADV);
            animPoseSetDispCallback2(kmr->m_Anim.m_nPoseId, (void *) fn_1_12668, NULL);
            kmr->position = (Vec3) {200.0f, -120.0f, 0.0f};
            kmr->m_Anim.scale = (Vec3) {3.5f, 3.5f, 0.1f};

            fn_8023A348(1, lbl_1_rodata_1C860 + MUSIC, 1000);
            spsndSFXOn(lbl_1_rodata_1C860 + OPEN_SOUND);
            animPoseSetAnim(lbl_1_bss_218->poseId, lbl_1_rodata_1C860 + OPEN_ANIM, true);
            lbl_1_bss_218->state++;
            break;
        }
        case 2:
            if (animPoseGetLoopTimes(lbl_1_bss_218->poseId) < lbl_1_rodata_1C958[1])
                break;
            animPoseRelease(lbl_1_bss_218->poseId);
            lbl_1_bss_218->poseId = -1;
            lbl_1_bss_218->state++;
            break;
        case 3:
            lbl_1_bss_218->event = evtEntry(lbl_1_data_91E90, 0, 0);
            lbl_1_bss_218->eventId = lbl_1_bss_218->event->id;
            lbl_1_bss_218->state++;
            break;
        case 4:
            if (evtCheckID(lbl_1_bss_218->eventId))
                break;
            fn_801A9F04(npcNameToPtr(lbl_1_rodata_1C860 + PEACH_ADV));
            fn_801A9F04(npcNameToPtr(lbl_1_rodata_1C860 + KMR_ADV));
            fileFree(lbl_1_bss_218->texture);
            lbl_1_bss_218->texture = NULL;
            __memFree(HEAP_MAP, lbl_1_bss_218);
            lbl_1_bss_218 = NULL;
            return EVT_RET_CONTINUE;
    }
    dispEntry(CAM_ID_2D, 4, lbl_1_rodata_1C958[0], fn_1_11C18, NULL);
    dispEntry(CAM_ID_2D, 4, lbl_1_rodata_1C958[3], fn_1_11D74, NULL);
    dispEntry(CAM_ID_2D, 14, lbl_1_rodata_1C958[0], fn_1_11CDC, NULL);
    return EVT_RET_BLOCK_WEAK;
}

}
