// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade_score.h>
#include <msl/math.h>

extern "C" {

EffEntry * fn_80250808(s32 type, f32 x, f32 y, f32 z);
void fn_80250970(EffEntry * entry, s32 score);
void fn_80250B44(EffEntry * entry);

void fn_1_5FFE0(ArcadeScoreRoll * work);
void fn_1_5FFF4(ArcadeScoreRoll * work, s32 score);
void fn_1_600E0(ArcadeScoreRoll * work, f32 delta);

void fn_1_5FFE0(ArcadeScoreRoll * work)
{
    work->score = 0;
    work->state = 0;
    work->effect = NULL;
}

void fn_1_5FFF4(ArcadeScoreRoll * work, s32 score)
{
    work->score = score;
    s32 i;
    s32 divisor = 1;
    work->digitCount = 1;
    work->stopped = 0;
    for (i = 0; i < 7; i++)
    {
        divisor *= 10;
        work->digits[i] = (score % divisor) / (divisor / 10);
        work->display[i] = 0;
        work->stopTime[i] = lbl_1_rodata_4AD24[DIGIT_INTERVAL] * i;
        work->ticks[i] = 0;
        if (i + 1 > work->digitCount && work->digits[i] > 0)
            work->digitCount = i + 1;
    }
    if (work->digitCount < 7)
        work->digitCount++;
    work->state = 1;
}

void fn_1_600E0(ArcadeScoreRoll * work, f32 delta)
{
    switch (work->state)
    {
        case 1:
            work->state = 2;
            work->elapsed = lbl_1_rodata_4AD24[ZERO];
            work->effect = fn_80250808(0, lbl_1_rodata_4AD24[ZERO], lbl_1_rodata_4AD24[ZERO], lbl_1_rodata_4AD24[ZERO]);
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
            }

            s32 i;
            s32 value = 0;
            for (i = 0; i < 7; i++)
                value += work->display[i] * pow(lbl_1_rodata_4AE20[1], i);
            fn_80250970(work->effect, value);
            if (work->stopped >= work->digitCount)
                work->state = 3;
            break;
        }
        case 3:
            work->state = 4;
            work->elapsed = lbl_1_rodata_4AD24[ZERO];
            fn_80250970(work->effect, work->score);
            fn_80250B44(work->effect);
            // fall through
        case 4:
            work->elapsed += delta;
            if (work->elapsed > lbl_1_rodata_4AD24[SHOW_TIME])
                work->state = 5;
            break;
        case 5:
            break;
    }
}

}
