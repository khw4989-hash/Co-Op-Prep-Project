/******************************************************************************
* File Name: khw4989_proj4_dtmf_reader.c
*
* Author: Kyle Wong
*
* Created for CMPR-271 on: 11/15/2025
* Modified for EEEE488 Co-Op Prep on 11/3/2026
*
* Purpose: Reads a .wav file, analyzes its header, and decodes
* DTMF tones using the Goertzel algorithm.
* Goertzel info from Wikipedia (theory) and Github (reference code)
******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "khw4989_proj4_wavefile.h" //Reusing this
#include "khw4989_proj4_dtmf_reader.h" //New header file

#define PI 3.141592653589793 //For math functions
#define MAX_SAMPLES (44100 * 30) //Assumed max 30 seconds of audio at 44.1kHz
#define MAX_DIGITS 100 //Assumed max digits of 100

//New top-level function
int dtmf_decoder_top(int16_t input_samples[MAX_SAMPLES], uint32_t totalSamples, uint32_t sampleRate, char decodedNumber[MAX_DIGITS + 1])
{
    uint32_t samplesPerDigit = sampleRate * 1; // Assuming 1 second per digit
    uint32_t numDigits = totalSamples / samplesPerDigit;
    
    if(numDigits > MAX_DIGITS)
    {
        return -1; // Error: Exceeds static digit limit
    }

    for(uint32_t i = 0; i < numDigits; ++i)
    {
        int16_t* currentDigitSamples = input_samples + (i * samplesPerDigit);
        decodedNumber[i] = decode_digit(currentDigitSamples, samplesPerDigit, sampleRate);
    }
    
    decodedNumber[numDigits] = '\0'; 
    return 0;
}

void show_reader_usage(void)
{
	printf("\nUsage: ./khw4989_proj4_dtmf_reader.exe <filename.wav>\n\n");
	printf("This program analyzes a .wav file and decodes the DTMF tones. \n");
}

double goertzel_filter(int16_t samples[], double freq, int sample_rate, int N)
{
	//Calculate normalized frequency
	double k = (0.5 + (N * freq) / sample_rate);
	double omega = (2.0 * PI / N) * k;
	
	//Calculate coefficients
	double sine = sin(omega);
	double cosine = cos(omega);
	double coeff = 2.0 * cosine;
	
	//Initialize filter state variables
	double q0 = 0;
	double q1 = 0;
	double q2 = 0;
	
	//Run filter loop
	for(int i = 0; i < N; ++i)
	{
		q0 = (double)samples[i] + coeff * q1 - q2;
		q2 = q1; 
		q1 = q0;
	}
	
	//Calculate the magnitude squared
	double real = (q1 - q2 * cosine);
	double imag = (q2 * sine); 
	double magnitude_squared = (real * real) + (imag * imag);
	
	return magnitude_squared;
}

char decode_digit(int16_t samples[], int N, int sample_rate)
{
	//DTMF frequencies
	double row_freqs[4] = {697.0, 770.0, 852.0, 941.0};
	double col_freqs[3] = {1209.0, 1336.0, 1477.0}; //only 3 columns
	
	//Map the DTMF keypad:
	char keypad[4][3] = {{'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}, {'*', '0', '#'}};
	
	double max_row_power = -1.0;
	int max_row_index = -1;
	
	double max_col_power = -1.0;
	int max_col_index = -1;
	
	//Check all row frequencies
	for(int i = 0; i < 4; ++i)
	{
		double power = goertzel_filter(samples, row_freqs[i], sample_rate, N);
		if(power > max_row_power)
		{
			max_row_power = power;
			max_row_index = i;
		}
	}
	
	//Check all column frequencies
	for(int i = 0; i < 3; ++i)
	{
		double power = goertzel_filter(samples, col_freqs[i], sample_rate, N);
		if(power > max_col_power)
		{
			max_col_power = power;
			max_col_index = i;
		}
	}
	
	//Need a threshold to detect silence, or the '-' key
	double silence_threshold = 1.0e9; //1 billion
	
	if(max_row_power < silence_threshold || max_col_power < silence_threshold)
	{
		return '-';
	}
	
	//Map the strongest (row, col) index back to a character
	if(max_row_index >= 0 && max_col_index >= 0)
	{
		return keypad[max_row_index][max_col_index];
	}
	
	return '?'; //Returns ? if something went wrong. 
}