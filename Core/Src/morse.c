#include "morse.h"
#include "main.h"

extern volatile uint8_t beep_interrupt_flag;

extern void BeepPlay_Active(int tone, int volumeLevel);
extern void Beep_Delay_Active(uint32_t ms);

void MorseLED_Flash(void)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_SET);
}

void MorseLED_Off(void)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_RESET);
}

const MorseTable_t MorseTable[] = {
    {'A', ".-"},    {'B', "-..."},  {'C', "-.-."},  {'D', "-.."},
    {'E', "."},     {'F', "..-."},  {'G', "--."},   {'H', "...."},
    {'I', ".."},    {'J', ".---"},  {'K', "-.-"},   {'L', ".-.."},
    {'M', "--"},    {'N', "-."},    {'O', "---"},   {'P', ".--."},
    {'Q', "--.-"},  {'R', ".-."},   {'S', "..."},   {'T', "-"},
    {'U', "..-"},   {'V', "...-"},  {'W', ".--"},   {'X', "-..-"},
    {'Y', "-.--"},  {'Z', "--.."}
};

const uint8_t MorseTableSize = sizeof(MorseTable) / sizeof(MorseTable[0]);

const char* LetterToMorse(char letter)
{
    for (uint8_t i = 0; i < MorseTableSize; i++)
    {
        if (MorseTable[i].letter == letter)
        {
            return MorseTable[i].code;
        }
    }
    return "";
}

void PlayMorseCode(const char* code, uint16_t tone_freq)
{
    uint32_t dot_time = MORSE_DOT_DURATION;
    uint32_t dash_time = MORSE_DASH_DURATION;
    uint32_t element_gap = MORSE_ELEMENT_GAP;
    uint32_t char_gap = MORSE_CHAR_GAP;

    for (uint8_t i = 0; code[i] != '\0'; i++)
    {
        if (code[i] == '.')
        {
            BeepPlay_Active(tone_freq, 5);
            MorseLED_Flash();
            Beep_Delay_Active(dot_time);
            MorseLED_Off();
        }
        else if (code[i] == '-')
        {
            BeepPlay_Active(tone_freq, 5);
            MorseLED_Flash();
            Beep_Delay_Active(dash_time);
            MorseLED_Off();
        }

        if (code[i + 1] != '\0')
        {
            Beep_Delay_Active(element_gap);
        }
    }

    Beep_Delay_Active(char_gap);
}
