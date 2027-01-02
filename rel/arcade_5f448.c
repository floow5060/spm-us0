// US0 REL text fragment. The original source file boundary is unknown.
#include <common.h>
#include <spm/mario_pouch.h>

extern "C" {

void fn_1_5F448(s32 game, s32 characterId, s32 score);

void fn_1_5F448(s32 game, s32 characterId, s32 score)
{
    MarioPouchWork * pouch = pouchGetPtr();
    s32 rank;
    for (rank = 0; rank < 5; rank++)
    {
        if (pouch->minigameScores[game][rank].score <= score)
            break;
    }
    if (rank < 5)
    {
        for (s32 i = 4; i > rank; i--)
            pouch->minigameScores[game][i] = pouch->minigameScores[game][i - 1];

        PouchMinigameScore * record = &pouch->minigameScores[game][rank];
        record->characterId = characterId;
        record->score = score;
        record->recordedAt = 0;
        record->unknown_0x10 = 0;
    }
}

}
