#ifndef __MORSE_H
#define __MORSE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#define MORSE_DOT_DURATION 120
#define MORSE_DASH_DURATION 360
#define MORSE_ELEMENT_GAP 120
#define MORSE_CHAR_GAP 360
#define MORSE_WORD_GAP 840

#define MAX_MORSE_CODE_LEN 12

typedef struct {
    char letter;
    const char *code;
} MorseTable_t;

extern const MorseTable_t MorseTable[];
extern const uint8_t MorseTableSize;

const char* LetterToMorse(char letter);
void PlayMorseCode(const char* code, uint16_t tone_freq);

#ifdef __cplusplus
}
#endif

#endif
