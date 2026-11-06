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

int main(int argc, char* argv[])
{
	//Argument Validation
	if(argc != 2)
	{
		show_reader_usage();
		return -1;
	}
	
	const char* filename = argv[1];
	FILE *inFile = NULL;
	
	//Opening .wav file
	inFile = fopen(filename, "rb"); //rb = read binary
	if(inFile == NULL)
	{
		perror("Error opening file");
		return -1;
	}
	
	//Reading WAV Header
	WAVEFILE header;
	
	//Read the header from the file into struct
	size_t bytesRead = fread(&header, sizeof(WAVEFILE), 1, inFile);
	
	if(bytesRead < 1)
	{
		printf("Error: Could not read WAVE header from file. \n");
		fclose(inFile);
		return -1;
	}
	
	//Print Header Information
	printf("\n--- WAV File Header Analysis ---\n");
	printf("File Name: %s\n", filename);
	
	//Print "PCM" if format is 1, otherwise prints the number
	printf("Audio Format: %s (%u) \n", (header.AudioFormat == PCM_FORMAT) ? "PCM" : "Compressed", header.AudioFormat);
	
	printf("Sample Rate: %u Hz\n", header.SampleRate);
	printf("Number of Channels: %u\n", header.NumChannels);
	printf("Byte Rate: %u bytes/sec\n", header.ByteRate);
	printf("Bits per Sample: %u bits\n", header.BitsPerSample);
	
	//Calculate total samples
	uint32_t totalSamples = header.SubChunk2Size / header.BlockAlign;
	printf("Total Samples: %u\n", totalSamples);
	printf("Amplitude: %u\n", AMPLITUDE);
	
	//Calculate number of digits, on the assumption that tone length is 1 second
	uint32_t samplesPerDigit = header.SampleRate * 1;
	uint32_t numDigits = totalSamples / samplesPerDigit;
	printf("Number of Digits: %u\n", numDigits);
	printf("----------------------------------\n\n");
	
	//Read Sample Data (Static Array version)
	if(totalSamples > MAX_SAMPLES)
	{
		printf("Error: Total samples exceed static buffer limit (%d). \n", MAX_SAMPLES);
		fclose(inFile);
		return -1;
	}
	
	int16_t dataSamplesPtr[MAX_SAMPLES];

	size_t samplesRead = fread(dataSamplesPtr, header.SubChunk2Size, 1, inFile);

	if(samplesRead < 1)
	{
		printf("Error: Could not read sample data from file. \n");
		fclose(inFile);
		return -1;
	}
	
	printf("Successfully read %u samples into memory. \n", totalSamples);
	
	//Decode Tones(Goertzel)
	if(numDigits > MAX_DIGITS)
	{
		printf("Error: Number of digits exceeds static buffer limit (%d).\n", MAX_DIGITS);
		fclose(inFile);
		return -1;
	}

	char decodedNumber[MAX_DIGITS + 1];
	printf("Decoding phone number... \n");
	
	for(uint32_t i = 0; i < numDigits; ++i)
	{
		int16_t* currentDigitSamples = dataSamplesPtr + (i * samplesPerDigit);
		
		decodedNumber[i] = decode_digit(currentDigitSamples, samplesPerDigit, header.SampleRate);
	}
	
	decodedNumber[numDigits] = '\0'; //Add the null terminator to make it a valid string
	printf("----------------------------------\n");
	printf("Decoded Phone Number: %s\n", decodedNumber);
	printf("----------------------------------\n\n");
	
	//Cleanup
	fclose(inFile);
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