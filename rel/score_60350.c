// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <rel/arcade_score.h>
#include <msl/string.h>

extern "C" {

void fn_1_5FFF4(ArcadeScoreRoll * work, s32 score);

void fn_1_60350(ArcadeScoreRoll * work);
void fn_1_603A8(ArcadeResult * work);
void fn_1_603EC(ArcadeResult * work, s32 score, s32 tokens);

void fn_1_60350(ArcadeScoreRoll * work)
{
    if (work->effect != NULL)
    {
        effSoftDelete(work->effect);
        work->effect = NULL;
    }
    fn_1_5FFF4(work, 0);
    work->state = 0;
}

void fn_1_603A8(ArcadeResult * work)
{
    memset(work, 0, sizeof(ArcadeResult));
    work->state = 0;
    work->sound = -1;
}

void fn_1_603EC(ArcadeResult * work, s32 score, s32 tokens)
{
    work->score = score;
    work->tokens = tokens;
    work->stopped = 0;
    s32 i;
    s32 divisor = 1;
    work->digitCount = 1;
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

    divisor = 1;
    for (s32 i = 0; i < 3; i++)
    {
        divisor *= 10;
        work->tokenDigits[i] = (tokens % divisor) / (divisor / 10);
        work->tokenDisplay[i] = 0;
        work->tokenStopTime[i] = lbl_1_rodata_4AD24[DIGIT_INTERVAL] * i;
        work->tokenTicks[i] = 0;
    }
    work->state = 1;
}

}
