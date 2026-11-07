/******************************************************************************
* File Name: khw4989_proj4_dtmf.h
*
* Author: Kyle Wong
*
* Created for CMPR-271 on: 4/16/2025
*
* Purpose: Stores header files
******************************************************************************/
#ifndef khw4989_PROJ4_DTMF_H
#define khw4989_PROJ4_DTMF_H

#include <stdint.h>

// Function Prototypes
void show_usage(void);
int is_valid_digit(char c);
void get_dtmf_freqs(char digit, float *freq1, float *freq2);
void generate_tone(int16_t *buffer, int start_index, float freq1, float freq2, float toneLength);
int generate_dtmf_file(const char* filename, float toneLength, const char* phoneNumber);

#endif