#include "game.h"
#include "morse.h"
#include "usart.h"
#include "fifo.h"
#include <stdlib.h>
#include <stdio.h>

extern FIFO_HandleTypeDef rx_fifo;
extern volatile uint8_t beep_interrupt_flag;
extern void PlaySuccessMusic(void);
extern void PlayErrorMusic(void);

void Game_Init(GameContext_t *ctx)
{
    ctx->state = GAME_STATE_IDLE;
    ctx->replay_count = 0;
    ctx->guess_count = 0;
    ctx->score = 0;
    ctx->attempts_left = MAX_GUESSES;
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_RESET);
}

void Game_Start(GameContext_t *ctx)
{
    ctx->target_letter = 'A' + (rand() % 26);
    ctx->replay_count = 0;
    ctx->guess_count = 0;
    ctx->attempts_left = MAX_GUESSES;
    ctx->state = GAME_STATE_PLAYING;

    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_SET);

    PlayMorseCode(LetterToMorse(ctx->target_letter), 523);
    
    printf("\r\n========================================\r\n");
    printf("New Game Started!\r\n");
    printf("Listen to the Morse code and guess the letter\r\n");
    printf("Replays left: %d\r\n", MAX_REPLAYS - ctx->replay_count);
    printf("Attempts left: %d\r\n", ctx->attempts_left);
    printf("========================================\r\n");
}

void Game_Replay(GameContext_t *ctx)
{
    if (ctx->replay_count < MAX_REPLAYS)
    {
        ctx->replay_count++;
        printf("\r\n========================================\r\n");
        printf("Replay #%d (Remaining: %d)\r\n", ctx->replay_count, MAX_REPLAYS - ctx->replay_count);
        printf("========================================\r\n");
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_SET);
        PlayMorseCode(LetterToMorse(ctx->target_letter), 523);
    }
    else
    {
        printf("\r\nWarning: Replay attempts exhausted!\r\n");
    }
}

uint8_t Game_Guess(GameContext_t *ctx, char guess)
{
    if (guess == ctx->target_letter)
    {
        return 1;
    }
    return 0;
}

void Game_Success(GameContext_t *ctx)
{
    ctx->score += (MAX_GUESSES - ctx->guess_count + 1) * 10;
    printf("\r\nCorrect! \r\n");
    printf("Answer: %c\r\n", ctx->target_letter);
    printf("Score: %d\r\n", ctx->score);
    
    PlaySuccessMusic();
    HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_RESET);

    ctx->state = GAME_STATE_GAMEOVER;
}

void Game_Fail(GameContext_t *ctx, char guess)
{
    ctx->guess_count++;
    ctx->attempts_left--;
    
    printf("\r\nWrong! \r\n");
    printf("Your guess: %c\r\n", guess);
    printf("Attempts left: %d\r\n", ctx->attempts_left);
    
    PlayErrorMusic();
    for (uint8_t i = 0; i < 4; i++)
    {
        HAL_GPIO_TogglePin(GPIOE, GPIO_PIN_5);
        HAL_Delay(200);
    }
    
    if (ctx->attempts_left == 0)
    {
        printf("\r\nGame Over! Correct answer: %c\r\n", ctx->target_letter);
        ctx->state = GAME_STATE_GAMEOVER;
    }
}

void Game_Reset(GameContext_t *ctx)
{
    ctx->state = GAME_STATE_IDLE;
    ctx->replay_count = 0;
    ctx->guess_count = 0;
    ctx->attempts_left = MAX_GUESSES;
    FIFO_Clear(&rx_fifo);
    printf("\r\nSystem reset. Press Key1 to start new game\r\n");
}

void Game_PrintStatus(GameContext_t *ctx)
{
    printf("\r\n=== Game Status ===\r\n");
    printf("Score: %d\r\n", ctx->score);
    printf("Replays: %d/%d\r\n", ctx->replay_count, MAX_REPLAYS);
    printf("Attempts left: %d\r\n", ctx->attempts_left);
    printf("State: ");
    switch (ctx->state)
    {
        case GAME_STATE_IDLE: printf("Idle\r\n"); break;
        case GAME_STATE_PLAYING: printf("Playing\r\n"); break;
        case GAME_STATE_GUESSING: printf("Guessing\r\n"); break;
        case GAME_STATE_GAMEOVER: printf("Game Over\r\n"); break;
    }
}
