#ifndef __FIFO_H
#define __FIFO_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <string.h>

#define FIFO_SIZE 64

typedef struct {
    uint8_t buffer[FIFO_SIZE];
    uint16_t read_pos;
    uint16_t write_pos;
    uint16_t count;
} FIFO_HandleTypeDef;

void FIFO_Init(FIFO_HandleTypeDef *hfifo);
uint8_t FIFO_Put(FIFO_HandleTypeDef *hfifo, uint8_t data);
uint8_t FIFO_Get(FIFO_HandleTypeDef *hfifo, uint8_t *data);
uint16_t FIFO_Count(FIFO_HandleTypeDef *hfifo);
uint8_t FIFO_IsEmpty(FIFO_HandleTypeDef *hfifo);
uint8_t FIFO_IsFull(FIFO_HandleTypeDef *hfifo);
void FIFO_Clear(FIFO_HandleTypeDef *hfifo);

#ifdef __cplusplus
}
#endif

#endif
