#ifndef __GAME_H
#define __GAME_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#define MAX_GUESSES 3
#define MAX_REPLAYS 3

typedef enum {
    GAME_STATE_IDLE,
    GAME_STATE_PLAYING,
    GAME_STATE_GUESSING,
    GAME_STATE_GAMEOVER
} GameState_t;

typedef struct {
    GameState_t state;
    char target_letter;
    uint8_t replay_count;
    uint8_t guess_count;
    uint16_t score;
    uint8_t attempts_left;
} GameContext_t;

void Game_Init(GameContext_t *ctx);
void Game_Start(GameContext_t *ctx);
void Game_Replay(GameContext_t *ctx);
uint8_t Game_Guess(GameContext_t *ctx, char guess);
void Game_Success(GameContext_t *ctx);
void Game_Fail(GameContext_t *ctx, char guess);
void Game_Reset(GameContext_t *ctx);
void Game_PrintStatus(GameContext_t *ctx);

#ifdef __cplusplus
}
#endif

#endif
