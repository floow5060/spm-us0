/*
    WARNING: Not fully decompiled
    This file is currently not linked into the final dol

    Action command lifecycle reconstructed from US0 with the project acdrv interfaces.
*/

#include <common.h>
#include <spm/acdrv.h>
#include <spm/animdrv.h>
#include <spm/camdrv.h>
#include <spm/dispdrv.h>
#include <spm/fontmgr.h>
#include <spm/gxsub.h>
#include <spm/icondrv.h>
#include <spm/memory.h>
#include <spm/msgdrv.h>
#include <spm/pausewin.h>
#include <spm/spmario.h>
#include <spm/system.h>
#include <spm/wpadmgr.h>
#include <msl/math.h>
#include <msl/string.h>
#include <wii/mtx.h>
#include <wii/os/OSTime.h>

extern "C" {

// Callback roles and message bindings follow the 19 US0 action-command definitions.
AcFunc fn_800235BC;
AcFunc fn_800236C0;
AcFunc fn_8002402C;
AcDispFunc fn_8002403C;
AcFunc fn_8001D9C8;
AcFunc fn_8001DA60;
AcFunc fn_8001DE68;
AcDispFunc fn_8001DE78;
AcFunc fn_80022A44;
AcFunc fn_80022D7C;
AcFunc fn_80022FAC;
AcDispFunc fn_80022FBC;
AcFunc fn_8001E248;
AcFunc fn_8001E2AC;
AcFunc fn_8001E520;
AcDispFunc fn_8001E530;
AcFunc fn_8002434C;
AcFunc fn_800243F8;
AcFunc fn_80024A10;
AcDispFunc fn_80024A20;
AcFunc fn_8001E5DC;
AcFunc fn_8001E70C;
AcFunc fn_8001EF18;
AcDispFunc fn_8001EF54;
AcFunc fn_80024CB4;
AcFunc fn_80024D10;
AcFunc fn_80024F7C;
AcDispFunc fn_80024F8C;
AcFunc fn_80022420;
AcFunc fn_800224A0;
AcFunc fn_80022894;
AcDispFunc fn_800228A4;
AcFunc fn_8023DFD0;
AcFunc fn_8023E1B4;
AcFunc fn_8023E824;
AcDispFunc fn_8023E86C;
AcFunc fn_80249864;
AcFunc fn_802498C0;
AcFunc fn_80249CBC;
AcDispFunc fn_80249D08;
AcFunc fn_80249FB0;
AcFunc fn_8024A040;
AcFunc fn_8024A9D8;
AcDispFunc fn_8024AA24;

static const char msgKirakiraOtoshi[] = "msg_AC_kirakira_otoshi";
static const char msgPowBlock[] = "msg_AC_pow_block";
static const char msgBarrierFrame[] = "msg_AC_barrier_frame";
static const char msgKouraDePon[] = "msg_AC_koura_de_pon";
static const char msgKachikachiKoura[] = "msg_AC_kachikachi_koura";
static const char msgBiribiriKinoko[] = "msg_AC_biribiri_kinoko";
static const char msgObakeKinoko[] = "msg_AC_obake_kinoko";
static const char msgNemureYoikoyo[] = "msg_AC_nemure_yoikoyo";
static const char msgStopWatch[] = "msg_AC_stop_watch";
static const char msgNemuriKaihuku[] = "msg_AC_nemuri_kaihuku";
static const char msgHonooSakuretsu[] = "msg_AC_honoo_sakuretsu";
static const char msgKooriKaihuku[] = "msg_AC_koori_kaihuku";
static const char msgNomikomiKaihuku[] = "msg_AC_nomikomi_kaihuku";
static const char msgJiwajiwaKinoko[] = "msg_AC_jiwajiwa_kinoko";

static AcDef acDefs[19] = {
    {fn_800235BC, fn_800236C0, fn_8002402C, fn_8002403C, msgKirakiraOtoshi},
    {fn_8001D9C8, fn_8001DA60, fn_8001DE68, fn_8001DE78, msgPowBlock},
    {fn_80022A44, fn_80022D7C, fn_80022FAC, fn_80022FBC, msgBarrierFrame},
    {fn_80022A44, fn_80022D7C, fn_80022FAC, fn_80022FBC, msgKouraDePon},
    {fn_8001E248, fn_8001E2AC, fn_8001E520, fn_8001E530, msgKachikachiKoura},
    {fn_8002434C, fn_800243F8, fn_80024A10, fn_80024A20, msgBiribiriKinoko},
    {fn_8001E5DC, fn_8001E70C, fn_8001EF18, fn_8001EF54, msgObakeKinoko},
    {fn_80024CB4, fn_80024D10, fn_80024F7C, fn_80024F8C, msgNemureYoikoyo},
    {fn_80022420, fn_800224A0, fn_80022894, fn_800228A4, msgStopWatch},
    {fn_8023DFD0, fn_8023E1B4, fn_8023E824, fn_8023E86C, msgNemuriKaihuku},
    {fn_8023DFD0, fn_8023E1B4, fn_8023E824, fn_8023E86C, msgHonooSakuretsu},
    {fn_8023DFD0, fn_8023E1B4, fn_8023E824, fn_8023E86C, msgKooriKaihuku},
    {fn_8023DFD0, fn_8023E1B4, fn_8023E824, fn_8023E86C, msgHonooSakuretsu},
    {fn_8023DFD0, fn_8023E1B4, fn_8023E824, fn_8023E86C, msgHonooSakuretsu},
    {fn_8023DFD0, fn_8023E1B4, fn_8023E824, fn_8023E86C, msgHonooSakuretsu},
    {fn_8023DFD0, fn_8023E1B4, fn_8023E824, fn_8023E86C, msgHonooSakuretsu},
    {fn_8023DFD0, fn_8023E1B4, fn_8023E824, fn_8023E86C, msgNomikomiKaihuku},
    {fn_80249864, fn_802498C0, fn_80249CBC, fn_80249D08, msgJiwajiwaKinoko},
    {fn_80249FB0, fn_8024A040, fn_8024A9D8, fn_8024AA24, msgKouraDePon},
};

static AcWork work;
static AcWork * wp = &work;
static SmartAllocation * lp;

void acInit()
{
    memset(wp, 0, sizeof(AcWork));
    wp->num = 4;
    wp->entries = (AcEntry *) __memAlloc(HEAP_MAIN, sizeof(AcEntry) * wp->num);
}

void fn_8003EA88();

void fn_8003EA88()
{
    memset(wp->entries, 0, sizeof(AcEntry) * wp->num);
}

void fn_80040D9C(s32 id, Mtx34 mtx, GXColor colour);
void fn_8003EAA0(s32 cameraId, void * param);

void fn_8003EAA0(s32 cameraId, void * param)
{
    (void) cameraId;
    AcEntry * entry = (AcEntry *) param;
    Mtx34 mtx;
    PSMTXTrans(mtx, 0.0f, 30.0f, 0.0f);
    fn_80040D9C(entry->poseId, mtx, entry->colour);
}

void fn_8003EB0C(s32 cameraId, void * param);

void fn_8003EB0C(s32 cameraId, void * param)
{
    AcEntry * entry = (AcEntry *) param;
    Mtx34 mtx, offset, rot, scale;
    GXColor colour = {255, 255, 255, 255};
    CamEntry * camera = camGetPtr(cameraId);
    WpadWork * pad = wpadGetWork();
    f32 height = gp->framebufferHeight;
    f32 width = height * camera->aspect;
    f32 x = pad->statuses[0][0].pointingPos.x * width / 2.0f;
    f32 y = pad->statuses[0][0].pointingPos.y * -height / 2.0f;
    if (pad->statuses[0][0].dpdStatus >= 2)
    {
        if (entry->type != 6)
        {
            for (s32 i = 0; i < 4; i++)
            {
                PSMTXTrans(mtx, x, y, 0.0f);
                PSMTXRotRad((PI / 180.0f) * (90.0f * i), rot, 'z');
                PSMTXTrans(offset, -20.0f, 20.0f, 0.0f);
                PSMTXConcat(mtx, rot, mtx);
                PSMTXConcat(mtx, offset, mtx);
                iconDispGxCol(mtx, 0x4010, 0x20, colour);
            }
        }
        else
        {
            PSMTXTrans(mtx, x, y, 0.0f);
            PSMTXScale(scale, 0.6f, 0.6f, 0.6f);
            PSMTXConcat(mtx, scale, mtx);
            iconDispGxCol(mtx, 0x4010, 0x1b, colour);
        }
    }
}

void fn_80241380();

static inline BOOL pointerCentered()
{
    WpadWork * pad = wpadGetWork();
    u16 height = gp->framebufferHeight;
    f32 halfWidth, halfHeight;
    halfWidth = height * camGetPtr(CAM_ID_2D)->aspect / 2.0f;
    halfHeight = height / 2.0f;
    if (fabsf(pad->statuses[0][0].pointingPos.x * halfWidth) < halfWidth / 2.0f &&
        fabsf(pad->statuses[0][0].pointingPos.y * halfHeight) < halfHeight / 2.0f &&
        pad->statuses[0][0].dpdStatus >= 2)
        return true;
    return false;
}

void acMain()
{
    s32 i, alpha;
    AcEntry * entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if (!(entry->flags & AC_FLAG_IN_USE))
            continue;

        BOOL ready = false;
        if (entry->flags & AC_FLAG_POINTER)
        {
            switch (entry->state)
            {
                case 0:
                    if (animGroupBaseAsync("n_controler", 0, NULL))
                    {
                        entry->poseId = animPoseEntry("n_controler", 0);
                        animPoseSetMaterialFlagOn(entry->poseId, 0x60000000);
                        animPoseSetAnim(entry->poseId, "O_1", true);
                        entry->colour.a = 255;
                        entry->state++;
                    }
                    break;
                case 1:
                    if (animPoseGetLoopTimes(entry->poseId) < 1.0f)
                        break;
                    animPoseSetAnim(entry->poseId, "A_2", true);
                    entry->state++;
                    break;
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                {
                    if (pointerCentered())
                    {
                        entry->state = 10;
                        break;
                    }
                    if (animPoseGetLoopTimes(entry->poseId) < 1.0f)
                        break;
                    if (entry->state < 6)
                    {
                        animPoseSetAnim(entry->poseId, "A_2", true);
                        entry->state++;
                    }
                    else
                        entry->state = 20;
                    break;
                }
                case 10:
                case 20:
                {
                    alpha = entry->colour.a - 16;
                    if (alpha > 0)
                        entry->colour.a = (u8) alpha;
                    else
                    {
                        animPoseRelease(entry->poseId);
                        entry->poseId = -1;
                        entry->colour.a = 0;
                        entry->startTime = gp->time;
                        fn_80241380();
                        if (entry->state == 10)
                            entry->state = 21;
                        else
                            entry->state = 22;
                        const char * msg = msgSearch(acDefs[entry->type].msgName);
                        pausewinGetEntry(entry->pausewinEntryId)->msg = msg;
                    }
                    break;
                }
                case 21:
                    if ((f32) OSTicksToMilliseconds(gp->time - entry->startTime) > 500.0f)
                        entry->state++;
                    break;
                case 22:
                    ready = true;
                    break;
            }
            if (!ready)
                dispEntry(CAM_ID_2D, 4, 0.0f, fn_8003EB0C, entry);
        }
        else
        {
            switch (entry->type)
            {
                case 9:
                case 10:
                case 11:
                case 16:
                    ready = true;
                    break;
                case 12:
                case 13:
                case 14:
                case 15:
                    if ((f32) OSTicksToMilliseconds(gp->time - entry->startTime) > 1000.0f)
                        ready = true;
                    if (!ready && fn_8023EC00(entry))
                        entry->startTime -= OSMillisecondsToTicks(1000);
                    break;
                default:
                    if ((f32) OSTicksToMilliseconds(gp->time - entry->startTime) > 1000.0f)
                        ready = true;
                    break;
            }
        }
        if (ready)
        {
            alpha = entry->colour.a;
            alpha += 16;
            if (alpha > 255)
                alpha = 255;
            entry->colour.a = (u8) alpha;
            if (!(entry->flags & AC_FLAG_PAUSED) && entry->mainFunc)
                entry->mainFunc(entry);
            if (entry->dispFunc)
                dispEntry(CAM_ID_2D, 4, 601.0f, entry->dispFunc, entry);
        }
        if (entry->poseId != -1)
        {
            dispEntry(CAM_ID_0, 4, 0.0f, fn_8003EAA0, entry);
            dispEntry(CAM_ID_2D, 4, 0.0f, fn_8003EAA0, entry);
        }
    }
}

AcEntry * acEntry(s32 type)
{
    s32 i;
    AcEntry * entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if (!(entry->flags & AC_FLAG_IN_USE))
            break;
    }
    SPM_ASSERT_(461, i < wp->num, "これ以上エントリできない");
    entry->type = type;
    entry->flags = AC_FLAG_IN_USE;
    entry->results = 0;
    entry->acDefEntry = NULL;
    entry->name = NULL;
    entry->pausewinEntryId = -1;
    entry->startTime = gp->time;
    entry->colour = (GXColor) {255, 255, 255, 0};
    entry->poseId = -1;
    entry->state = 0;
    if (acDefs[entry->type].msgName)
    {
        entry->pausewinEntryId = pausewinEntry(-170.0f, 110.0f, 340.0f, 60.0f, true, 0, 0,
                                               NULL, NULL, acMsgDisp, NULL, NULL);
        pausewinAppear(entry->pausewinEntryId);
        PausewinEntry * window = pausewinGetEntry(entry->pausewinEntryId);
        window->msg = msgSearch(acDefs[entry->type].msgName);
        u16 lines;
        FontGetMessageWidthLine(window->msg, &lines);
        f32 height = 20 + 24 * (lines + 1);
        window->height = height;
        window->pos.y = 140.0f + height;
    }
    entry->initFunc = acDefs[type].initFunc;
    entry->mainFunc = acDefs[type].mainFunc;
    entry->deleteFunc = acDefs[type].deleteFunc;
    entry->dispFunc = acDefs[type].dispFunc;
    if (entry->initFunc)
        entry->initFunc(entry);
    if (entry->flags & AC_FLAG_POINTER)
    {
        const char * msg = msgSearch("msg_AC_pointer");
        pausewinGetEntry(entry->pausewinEntryId)->msg = msg;
    }
    return entry;
}

s32 acReturnResults(AcEntry * entry)
{
    return entry->results;
}

void acDelete(AcEntry * entry)
{
    if (entry->pausewinEntryId != -1)
        pausewinDelete(entry->pausewinEntryId);
    if (entry->deleteFunc)
        entry->deleteFunc(entry);
    entry->flags = 0;
}

void acPauseAll()
{
    s32 i;
    AcEntry * entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if (entry->flags & AC_FLAG_IN_USE)
            entry->flags |= AC_FLAG_PAUSED;
    }
}

void acUnpauseAll()
{
    s32 i;
    AcEntry * entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if (entry->flags & AC_FLAG_IN_USE)
            entry->flags &= ~AC_FLAG_PAUSED;
    }
}

bool fn_8003F5A4();

bool fn_8003F5A4()
{
    s32 i;
    AcEntry * entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if ((entry->flags & AC_FLAG_IN_USE) && entry->type != 9 && entry->type != 10 &&
            entry->type != 11 && entry->type != 16)
            break;
    }
    if (i < wp->num)
        return true;
    return false;
}

bool acIsRunning()
{
    s32 i;
    AcEntry * entry = wp->entries;
    for (i = 0; i < wp->num; i++, entry++)
    {
        if (entry->flags & AC_FLAG_IN_USE)
            break;
    }
    if (i < wp->num)
        return true;
    return false;
}

AcEntry * acNameToPtr(const char * name)
{
    s32 count;
    s32 i;
    AcEntry * entry = wp->entries;
    count = wp->num;
    for (i = 0; i < count; i++, entry++)
    {
        if ((entry->flags & AC_FLAG_IN_USE) && entry->name && strcmp(name, entry->name) == 0)
            return entry;
    }
    return NULL;
}

void acMsgDisp(PausewinEntry * entry)
{
    Mtx34 mtx, scale;
    const char * msg = entry->msg;
    if (msg)
    {
        f32 width = FontGetMessageWidth(msg);
        f32 available = entry->width - 30.0f;
        if (width > available)
        {
            PSMTXScale(scale, available / width, 1.0f, 1.0f);
            width = available;
        }
        else
            PSMTXScale(scale, 1.0f, 1.0f, 1.0f);

        PSMTXTrans(mtx, entry->pos.x + (entry->width - width) / 2.0f, entry->pos.y - 10.0f, 0.0f);
        PSMTXConcat(mtx, scale, mtx);
        FontDrawStart_alpha((u8) entry->alpha);
        FontDrawMessageMtx(mtx, msg);
    }
}

static inline void setGaugePoint(Vec3 * out, f32 x, f32 y)
{
    Vec3 point = {0.0f, 0.0f, 0.0f};
    point.x = x;
    point.y = y;
    *out = point;
}

void fn_8003F81C(u32 flags, s32 count, f32 x, f32 y, f32 progress, f32 first, f32 second,
                 f32 third, u8 alpha, f32 scaleX)
{
    Mtx34 mtx, scale;
    Vec3 left, right;
    GXColor colour;
    f32 innerWidth, height, maximum, width, start, top;
    maximum = 100.0f;
    width = 200.0f * scaleX;

    PSMTXTrans(mtx, x, y, 0.0f);
    PSMTXScale(scale, (width - 32.0f) / 8.0f, 1.0f, 1.0f);
    PSMTXConcat(mtx, scale, mtx);
    iconDispGxCol(mtx, 0x10, 0x11, (GXColor) {255, 255, 255, alpha});
    PSMTXTrans(mtx, x - (width - 32.0f) / 2.0f - 8.0f, y, 0.0f);
    iconDispGxCol(mtx, 0x10, 0x12, (GXColor) {255, 255, 255, alpha});
    PSMTXTrans(mtx, 8.0f + (x + (width - 32.0f) / 2.0f), y, 0.0f);
    iconDispGxCol(mtx, 0x10, 0x13, (GXColor) {255, 255, 255, alpha});

    innerWidth = 200.0f * scaleX - 22.0f;
    height = 17.0f;
    start = 11.0f + (x - (200.0f * scaleX) / 2.0f);
    top = (20.0f + y) - 9.0f;
    gxsubInit();
    if (count > 1)
    {
        setGaugePoint(&left, start, top);
        setGaugePoint(&right, start + innerWidth * first / 100.0f, top - height);
        colour = (GXColor) {33, 33, 117, alpha};
        gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
        if (second - first > 0.0f)
        {
            left.x = right.x;
            setGaugePoint(&right, start + innerWidth * second / 100.0f, top - height);
            colour = (GXColor) {29, 35, 163, alpha};
            gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
        }
        if (third - second > 0.0f)
        {
            left.x = right.x;
            setGaugePoint(&right, start + innerWidth * third / 100.0f, top - height);
            colour = (GXColor) {70, 12, 180, alpha};
            gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
        }
        if (maximum - third > 0.0f)
        {
            left.x = right.x;
            setGaugePoint(&right, start + innerWidth * maximum / 100.0f, top - height);
            colour = (GXColor) {115, 13, 19, alpha};
            gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
        }
        if (first > 0.0f && first != 100.0f)
        {
            f32 boundary = start + innerWidth * first / 100.0f;
            setGaugePoint(&left, boundary - 1.0f, top);
            setGaugePoint(&right, 1.0f + boundary, top - height);
            colour = (GXColor) {84, 40, 209, alpha};
            gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
        }
        if (second - first > 0.0f && second != 100.0f)
        {
            f32 boundary = start + innerWidth * second / 100.0f;
            setGaugePoint(&left, boundary - 1.0f, top);
            setGaugePoint(&right, 1.0f + boundary, top - height);
            colour = (GXColor) {125, 44, 181, alpha};
            gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
        }
        if (third - second > 0.0f && third != 100.0f)
        {
            f32 boundary = start + innerWidth * third / 100.0f;
            setGaugePoint(&left, boundary - 1.0f, top);
            setGaugePoint(&right, 1.0f + boundary, top - height);
            colour = (GXColor) {161, 27, 85, alpha};
            gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
        }
    }
    if (progress <= 0.0f)
        return;

    colour = (GXColor) {0, 228, 134, alpha};
    if (flags & 7)
    {
        if (flags & 2)
            colour = (GXColor) {255, 0, 0, alpha};
        else if (flags & 4)
            colour = (GXColor) {255, 255, 255, alpha};
        else
        {
            f32 t = intplGetValue(11, 0.0f, 3.0f, (s32) (gp->frameCounter % 10), 10);
            GXColor white = {255, 255, 255, alpha};
            GXColor black = {0, 0, 0, alpha};
            u8 r, g, b;
            if (t < 1.0f)
            {
                r = (u8) (colour.r * (1.0f - t) + white.r * t);
                g = (u8) (colour.g * (1.0f - t) + white.g * t);
                b = (u8) (colour.b * (1.0f - t) + white.b * t);
            }
            else if (t < 2.0f)
            {
                t -= 1.0f;
                r = (u8) (white.r * (1.0f - t) + black.r * t);
                g = (u8) (white.g * (1.0f - t) + black.g * t);
                b = (u8) (white.b * (1.0f - t) + black.b * t);
            }
            else
            {
                t -= 2.0f;
                r = (u8) (black.r * (1.0f - t) + colour.r * t);
                g = (u8) (black.g * (1.0f - t) + colour.g * t);
                b = (u8) (black.b * (1.0f - t) + colour.b * t);
            }
            colour = (GXColor) {r, g, b, colour.a};
        }
        setGaugePoint(&left, start, top);
        setGaugePoint(&right, start + innerWidth * progress, top - height);
        gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
        return;
    }

    f32 end = 100.0f * progress;
    if (end > first)
        end = first;
    if (end > 0.0f)
    {
        setGaugePoint(&left, start, top);
        setGaugePoint(&right, start + innerWidth * end / 100.0f, top - height);
        colour = (GXColor) {0, 228, 134, alpha};
        gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
    }

    end = 100.0f * progress;
    if (end > second)
        end = second;
    if (end - first > 0.0f)
    {
        setGaugePoint(&left, start + innerWidth * first / 100.0f, top);
        setGaugePoint(&right, start + innerWidth * end / 100.0f, top - height);
        colour = (GXColor) {46, 180, 242, alpha};
        gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
    }

    end = 100.0f * progress;
    if (end > third)
        end = third;
    if (end - second > 0.0f)
    {
        setGaugePoint(&left, start + innerWidth * second / 100.0f, top);
        setGaugePoint(&right, start + innerWidth * end / 100.0f, top - height);
        colour = (GXColor) {117, 112, 255, alpha};
        gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
    }

    end = 100.0f * progress;
    if (end > maximum)
        end = maximum;
    if (end - third > 0.0f)
    {
        setGaugePoint(&left, start + innerWidth * third / 100.0f, top);
        setGaugePoint(&right, start + innerWidth * end / 100.0f, top - height);
        colour = (GXColor) {243, 4, 188, alpha};
        gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
    }
}

void fn_80040664(u32 flags, f32 x, f32 y, f32 first, f32 second, f32 third, u8 alpha)
{
    Mtx34 mtx, scale;
    Vec3 left, right;
    GXColor colour;
    f32 innerWidth, span, maximum, start, top, height, width;
    maximum = 100.0f;
    width = 200.0f;

    PSMTXTrans(mtx, x, y, 0.0f);
    PSMTXScale(scale, (width - 32.0f) / 8.0f, 1.0f, 1.0f);
    PSMTXConcat(mtx, scale, mtx);
    iconDispGxCol(mtx, 0x10, 0x11, (GXColor) {255, 255, 255, alpha});
    PSMTXTrans(mtx, x - (width - 32.0f) / 2.0f - 8.0f, y, 0.0f);
    iconDispGxCol(mtx, 0x10, 0x12, (GXColor) {255, 255, 255, alpha});
    PSMTXTrans(mtx, 8.0f + (x + (width - 32.0f) / 2.0f), y, 0.0f);
    iconDispGxCol(mtx, 0x10, 0x13, (GXColor) {255, 255, 255, alpha});

    start = 11.0f + (x - 100.0f);
    top = (20.0f + y) - 9.0f;
    innerWidth = 178.0f;
    height = 17.0f;
    gxsubInit();
    span = 0.5f * (innerWidth * first / 100.0f);
    if (flags & 4)
    {
        colour = (GXColor) {255, 255, 255, alpha};
        setGaugePoint(&left, start, top);
        setGaugePoint(&right, start + innerWidth, top - height);
        gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
        return;
    }

    setGaugePoint(&left, start, top);
    setGaugePoint(&right, x + innerWidth / 2.0f, top - height);
    colour = (GXColor) {0, 0, 180, alpha};
    if (first == 100.0f)
        gxsubDrawQuad(left.x, left.y, innerWidth, right.y - left.y, colour);
    else
    {
        gxsubDrawQuad(left.x, left.y, span, right.y - left.y, colour);
        gxsubDrawQuad(right.x - span, left.y, span, right.y - left.y, colour);
    }
    if (second - first > 0.0f)
    {
        left.x += span;
        right.x -= span;
        span = 0.5f * (innerWidth * (second - first) / 100.0f);
        colour = (GXColor) {60, 0, 120, alpha};
        if (second == 100.0f)
            gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
        else
        {
            gxsubDrawQuad(left.x, left.y, span, right.y - left.y, colour);
            gxsubDrawQuad(right.x - span, left.y, span, right.y - left.y, colour);
        }
    }
    if (third - second > 0.0f)
    {
        left.x += span;
        right.x -= span;
        span = 0.5f * (innerWidth * (third - second) / 100.0f);
        colour = (GXColor) {120, 0, 60, alpha};
        if (third == 100.0f)
            gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
        else
        {
            gxsubDrawQuad(left.x, left.y, span, right.y - left.y, colour);
            gxsubDrawQuad(right.x - span, left.y, span, right.y - left.y, colour);
        }
    }
    if (maximum - third > 0.0f)
    {
        left.x += span;
        right.x -= span;
        colour = (GXColor) {180, 0, 0, alpha};
        gxsubDrawQuad(left.x, left.y, right.x - left.x, right.y - left.y, colour);
    }
}

void fn_80040C94(s32 count, u8 alpha, f32 x, f32 y)
{
    Vec3 pos;
    pos.x = x - 0.5f * (16.0f * (count + 2));
    pos.y = y;
    pos.z = 0.0f;
    iconDispGxAlpha(1.0f, &pos, 0x10, 0x15, alpha);
    pos.x += 16.0f;
    for (s32 i = 0; i < count; i++)
    {
        iconDispGxAlpha(1.0f, &pos, 0x10, 0x14, alpha);
        pos.x += 16.0f;
    }
    iconDispGxAlpha(1.0f, &pos, 0x10, 0x16, alpha);
}

void fn_80040D9C(s32 id, Mtx34 mtx, GXColor colour)
{
    Mtx34 offset, view;
    f32 projection[GX_PROJECTION_SZ];
    GXTexObj texture;
    CamEntry * camera = camGetPtr(CAM_ID_2D);
    if (id == -1)
        return;

    GXGetProjectionv(projection);
    GXSetProjection(camera->projMtx, camera->projectionType);
    PSMTXCopy(camGetCurPtr()->viewMtx, view);
    PSMTXCopy(camera->viewMtx, camGetCurPtr()->viewMtx);
    GXSetAlphaUpdate(true);
    GXSetDstAlpha(true, 255);
    animPoseSetMaterialFlagOn(id, 0x2000);
    animPoseSetMaterialEvtColor(id, colour);
    animPoseMain(id);
    animPoseDrawMtx(id, mtx, 1, 0.0f, 20.0f);
    animPoseDrawMtx(id, mtx, 2, 0.0f, 20.0f);
    animPoseDrawMtx(id, mtx, 3, 0.0f, 20.0f);
    GXSetDstAlpha(false, 0);
    PSMTXCopy(view, camGetCurPtr()->viewMtx);

    if (camGetCurPtr()->cam_no != CAM_ID_2D)
    {
        lp = smartAlloc(GXGetTexBufferSize(608, 480, GX_TF_I8, false, 0), 3);
        GXSetTexCopySrc(0, 0, 608, 480);
        GXSetTexCopyDst(608, 480, GX_CTF_A8, false);
        GXCopyTex(lp->data, true);
        GXPixModeSync();
    }
    else
    {
        SPM_ASSERT_(1157, lp, "もうだめぽ");
        GXInitTexObj(&texture, lp->data, 608, 480, GX_TF_I8, GX_CLAMP, GX_CLAMP, false);
        GXLoadTexObj(&texture, GX_TEXMAP0);
        GXSetCullMode(GX_CULL_NONE);
        GXSetFog(GX_FOG_NONE, (GXColor) {255, 255, 255, 255}, 0.0f, 0.0f, 0.0f, 0.0f);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, false, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE,
                      GX_AF_NONE);
        GXSetChanMatColor(GX_COLOR0A0, colour);
        GXSetNumTevStages(2);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, true, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetCullMode(GX_CULL_NONE);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetZCompLoc(true);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetZMode(false, GX_ALWAYS, false);
        GXSetNumTexGens(2);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);

        f32 height = gp->framebufferHeight;
        f32 width = height * camera->aspect;
        f32 shift = 4.0f;
        GXLoadPosMtxImm(camera->viewMtx, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        for (s32 i = 0; i < 4; i++)
        {
            switch (i)
            {
                case 0:
                    PSMTXTrans(offset, (1.0f / width) * shift, 0.0f, 0.0f);
                    GXLoadTexMtxImm(offset, GX_TEXMTX0, GX_MTX_2x4);
                    break;
                case 1:
                    PSMTXTrans(offset, 0.0f, (1.0f / height) * shift, 0.0f);
                    GXLoadTexMtxImm(offset, GX_TEXMTX0, GX_MTX_2x4);
                    break;
                case 2:
                    PSMTXTrans(offset, (-1.0f / width) * shift, 0.0f, 0.0f);
                    GXLoadTexMtxImm(offset, GX_TEXMTX0, GX_MTX_2x4);
                    break;
                case 3:
                    PSMTXTrans(offset, 0.0f, (-1.0f / height) * shift, 0.0f);
                    GXLoadTexMtxImm(offset, GX_TEXMTX0, GX_MTX_2x4);
                    break;
            }
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(-width / 2.0f, -height / 2.0f, 0.0f);
            GXTexCoord2f32(0.0f, 1.0f);
            GXPosition3f32(width / 2.0f, -height / 2.0f, 0.0f);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(width / 2.0f, height / 2.0f, 0.0f);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(-width / 2.0f, height / 2.0f, 0.0f);
            GXTexCoord2f32(0.0f, 0.0f);
            GXEnd();
        }
        lp = NULL;
    }
    GXSetProjectionv(projection);
}

}
