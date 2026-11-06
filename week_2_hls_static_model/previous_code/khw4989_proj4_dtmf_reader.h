/******************************************************************************
* File Name: khw4989_proj4_dtmf_reader.h
*
* Author: Kyle Wong
*
* Created for CMPR-271 on: 11/15/2025
*
* Purpose: Function prototypes for the DTMF reader program.
******************************************************************************/
#ifndef KHW4989_PROJ4_DTMF_READER_H
#define KHW4989_PROJ4_DTMF_READER_H

#include <stdio.h>
#include <stdint.h> 	

void show_reader_usage(void); //Displays correct program usage

double goertzel_filter(int16_t samples[], double freq, int sample_rate, int N);

char decode_digit(int16_t samples[], int N, int sample_rate);

#endif