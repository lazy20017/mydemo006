#include "fifo.h"

void FIFO_Init(FIFO_HandleTypeDef *hfifo)
{
    hfifo->read_pos = 0;
    hfifo->write_pos = 0;
    hfifo->count = 0;
    memset(hfifo->buffer, 0, FIFO_SIZE);
}

uint8_t FIFO_Put(FIFO_HandleTypeDef *hfifo, uint8_t data)
{
    if (FIFO_IsFull(hfifo))
    {
        return 0;
    }
    
    hfifo->buffer[hfifo->write_pos] = data;
    hfifo->write_pos = (hfifo->write_pos + 1) % FIFO_SIZE;
    hfifo->count++;
    
    return 1;
}

uint8_t FIFO_Get(FIFO_HandleTypeDef *hfifo, uint8_t *data)
{
    if (FIFO_IsEmpty(hfifo))
    {
        return 0;
    }
    
    *data = hfifo->buffer[hfifo->read_pos];
    hfifo->read_pos = (hfifo->read_pos + 1) % FIFO_SIZE;
    hfifo->count--;
    
    return 1;
}

uint16_t FIFO_Count(FIFO_HandleTypeDef *hfifo)
{
    return hfifo->count;
}

uint8_t FIFO_IsEmpty(FIFO_HandleTypeDef *hfifo)
{
    return (hfifo->count == 0);
}

uint8_t FIFO_IsFull(FIFO_HandleTypeDef *hfifo)
{
    return (hfifo->count == FIFO_SIZE);
}

void FIFO_Clear(FIFO_HandleTypeDef *hfifo)
{
    hfifo->read_pos = 0;
    hfifo->write_pos = 0;
    hfifo->count = 0;
    memset(hfifo->buffer, 0, FIFO_SIZE);
}
