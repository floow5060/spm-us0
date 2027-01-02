// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade_score.h>
#include <spm/spmario_snd.h>
#include <spm/wpadmgr.h>
#include <wii/wpad.h>
#include <msl/math.h>

extern "C" {

extern const char lbl_1_rodata_4AC3C[];
EffEntry * fn_80250E24(s32 type, f32 x, f32 y, f32 z);
void fn_80250FE8(EffEntry * entry, s32 score);
void fn_802511BC(EffEntry * entry, s32 number);
void fn_80251238(EffEntry * entry);

void fn_1_605D4(ArcadeResult * work, f32 delta);

void fn_1_605D4(ArcadeResult * work, f32 delta)
{
    switch (work->state)
    {
        case 1:
            work->state = 2;
            work->elapsed = lbl_1_rodata_4AD24[ZERO];
            work->effect = fn_80250E24(0, lbl_1_rodata_4AD24[ZERO], lbl_1_rodata_4AD24[ZERO], lbl_1_rodata_4AD24[ZERO]);
            work->sound = spsndSFXOn(lbl_1_rodata_4AC3C + 60); // SFX_MINI_POINT_COUNT1
            work->stopped = work->digitCount;
            // fall through
        case 2:
        {
            if (delta > lbl_1_rodata_4AD24[ZERO])
            {
                work->elapsed += delta;
                for (s32 i = 0; i < 7; i++)
                {
                    if (i < work->stopped)
                        work->display[i] = work->digits[i];
                    else
                    {
                        if ((++work->ticks[i] & 1) == 0)
                            work->display[i] = (work->display[i] + 1) % 10;
                        if (work->elapsed >= work->stopTime[i])
                        {
                            work->display[i] = work->digits[i];
                            if (work->stopped <= i)
                                work->stopped++;
                        }
                    }
                }
                for (s32 i = 0; i < 3; i++)
                    work->tokenDisplay[i] = 0;
            }

            s32 i;
            s32 value = 0;
            for (i = 0; i < 7; i++)
                value += work->display[i] * pow(lbl_1_rodata_4AE20[1], i);
            s32 tokens = 0;
            for (i = 0; i < 3; i++)
                tokens += work->tokenDisplay[i] * pow(lbl_1_rodata_4AE20[1], i);
            fn_80250FE8(work->effect, value);
            fn_802511BC(work->effect, tokens);
            if (work->stopped >= work->digitCount)
                work->state = 3;
            break;
        }
        case 3:
            work->state = 4;
            work->elapsed = lbl_1_rodata_4AD24[ZERO];
            work->stopped = 0;
            work->remaining = work->score;
            work->pendingPoints = 0;
            if (work->tokens == 0)
                work->pointsPerToken = 100;
            else
                work->pointsPerToken = work->score / work->tokens;
            work->awarded = 0;
            work->unknown_0xD4 = 0;
            work->step = work->remaining / 40;
            if (work->step < 1000)
                work->step = 1000;
            if (work->step > 12500)
                work->step = 12500;
            if (work->remaining / work->step > 100)
                work->step = work->remaining / 100;
            // fall through
        case 4:
            if (delta > lbl_1_rodata_4AD24[ZERO])
            {
                if (wpadGetButtonsPressed(0) & (WPAD_BTN_A | WPAD_BTN_B | WPAD_BTN_1 | WPAD_BTN_2))
                    work->state = 5;
                work->elapsed += delta;
                if (work->elapsed >= lbl_1_rodata_4AD24[PAYOUT_INTERVAL] || work->unknown_0xD4)
                {
                    work->elapsed -= lbl_1_rodata_4AD24[PAYOUT_INTERVAL];
                    if (work->remaining >= work->step)
                    {
                        work->remaining -= work->step;
                        work->pendingPoints += work->step;
                    }
                    else
                    {
                        work->pendingPoints += work->remaining;
                        work->remaining = 0;
                    }
                    if (work->pointsPerToken > 0)
                    {
                        while (work->pendingPoints >= work->pointsPerToken)
                        {
                            work->pendingPoints -= work->pointsPerToken;
                            work->awarded++;
                        }
                    }
                }
                fn_80250FE8(work->effect, work->remaining);
                fn_802511BC(work->effect, work->awarded);
            }
            if (work->remaining <= 0)
                work->state = 5;
            break;
        case 5:
            work->state = 6;
            work->elapsed = lbl_1_rodata_4AD24[ZERO];
            fn_80250FE8(work->effect, 0);
            fn_802511BC(work->effect, work->tokens);
            fn_80251238(work->effect);
            if ((u32) work->sound != 0xffffffff)
            {
                spsndSFXOff(work->sound);
                work->sound = -1;
            }
            spsndSFXOn(lbl_1_rodata_4AC3C + 82); // SFX_MINI_POINT_COUNT_END1
            // fall through
        case 6:
            work->elapsed += delta;
            if (wpadGetButtonsPressed(0) & (WPAD_BTN_A | WPAD_BTN_1 | WPAD_BTN_2))
                work->state = 7;
            break;
        case 7:
            break;
    }
}

}
