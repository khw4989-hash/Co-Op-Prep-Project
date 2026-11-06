/******************************************************************************
* File Name: khw4989_proj4_dtmf.c
*
* Author: Kyle Wong
*
* Created for CMPR-271 on: 4/16/2025
*
* Purpose: Takes arguments from the command line and generates a Windows
* wave format file composed of DTMF tones.
******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "khw4989_proj4_wavefile.h"
#include "khw4989_proj4_dtmf.h"

#define PI 3.14159

int main(int argc, char* argv[])
{
    if (argc != 4) 
	{
        show_usage();
        return -1;
    }

    const char* filename = argv[1];
    float toneLength = atof(argv[2]);
    const char* phoneNumber = argv[3];

    if (toneLength < 0.1 || toneLength > 1.0) 
	{
        printf("\nError: Tone length must be between 0.1 and 1.0 seconds.\n");
        return -1;
    }

    for (int i = 0; i < (int)strlen(phoneNumber); ++i) 
	{
        if (!is_valid_digit(phoneNumber[i])) 
		{
            printf("\nError: Invalid digit in phone number: %c\n", phoneNumber[i]);
            return -1;
        }
    }

    FILE *outFile = fopen(filename, "wb");
    if (!outFile) 
	{
        perror("Error opening file");
        return -1;
    }

    int numDigits = (int)strlen(phoneNumber);
    int samplesPerDigit = (int)(SAMPLE_RATE * toneLength);
    int totalSamples = samplesPerDigit * numDigits;

    // Allocate memory for header and samples
    WAVEFILE *headerPtr = (WAVEFILE *)malloc(sizeof(WAVEFILE));
    if (!headerPtr) 
	{
        printf("Error allocating memory for header\n");
        fclose(outFile);
        return -1;
    }

    int16_t *dataSamplesPtr = (int16_t *)malloc(totalSamples * sizeof(int16_t));
    if (!dataSamplesPtr) 
	{
        printf("Error allocating memory for samples\n");
        free(headerPtr);
        fclose(outFile);
        return -1;
    }

    // Fill header fields
    memcpy(headerPtr->ChunkID, "RIFF", 4);
    headerPtr->ChunkSize = 36 + totalSamples * BYTES_PER_SAMPLE;
    memcpy(headerPtr->Format, "WAVE", 4);

    memcpy(headerPtr->SubChunk1ID, "fmt ", 4);
    headerPtr->SubChunk1Size = 16;
    headerPtr->AudioFormat = PCM_FORMAT;
    headerPtr->NumChannels = NUM_CHANNELS;
    headerPtr->SampleRate = SAMPLE_RATE;
    headerPtr->ByteRate = SAMPLE_RATE * NUM_CHANNELS * BYTES_PER_SAMPLE;
    headerPtr->BlockAlign = NUM_CHANNELS * BYTES_PER_SAMPLE;
    headerPtr->BitsPerSample = BYTES_PER_SAMPLE * 8;

    memcpy(headerPtr->SubChunk2ID, "data", 4);
    headerPtr->SubChunk2Size = totalSamples * BYTES_PER_SAMPLE;

    // Generate tone samples
    for (int d = 0; d < numDigits; ++d) 
	{
        float f1 = 0.0f, f2 = 0.0f;
        get_dtmf_freqs(phoneNumber[d], &f1, &f2);
        generate_tone(dataSamplesPtr, d * samplesPerDigit, f1, f2, toneLength);
    }

    fwrite(headerPtr, sizeof(WAVEFILE), 1, outFile);
    fwrite(dataSamplesPtr, sizeof(int16_t), totalSamples, outFile);

    fclose(outFile);
    free(headerPtr);
    free(dataSamplesPtr);

    return 0;
}

/******************************************************************************
* Function Name: show_usage
*
* Purpose: Shows user how to use this program
*
* Arguments: None
*
* Returns: Nothing
******************************************************************************/
void show_usage(void)
{
    printf("\nUsage: ./dtmf.exe X Y Z\n\n");
    printf(" Where X is the name of the Wave file to create\n");
    printf(" Where Y is the duration (in seconds) of each dtmf tone, valid range is 0.1 - 1.0\n");
    printf(" Where Z is the string of digits to create tones for (0-9, *, #, -)\n");
    printf("\nExample: ./dtmf.exe wavy.wav 0.3 123-3831\n");
}

int is_valid_digit(char c)
{
    return (c >= '0' && c <= '9') || c == '-' || c == '#' || c == '*';
}

void get_dtmf_freqs(char digit, float *freq1, float *freq2)
{
    switch (digit) 
	{
        case '1': *freq1 = 697; *freq2 = 1209; break;
        case '2': *freq1 = 697; *freq2 = 1336; break;
        case '3': *freq1 = 697; *freq2 = 1477; break;
        case '4': *freq1 = 770; *freq2 = 1209; break;
        case '5': *freq1 = 770; *freq2 = 1336; break;
        case '6': *freq1 = 770; *freq2 = 1477; break;
        case '7': *freq1 = 852; *freq2 = 1209; break;
        case '8': *freq1 = 852; *freq2 = 1336; break;
        case '9': *freq1 = 852; *freq2 = 1477; break;
        case '0': *freq1 = 941; *freq2 = 1336; break;
        case '*': *freq1 = 941; *freq2 = 1209; break;
        case '#': *freq1 = 941; *freq2 = 1477; break;
        case '-': *freq1 = 0;   *freq2 = 0;    break; // Silence...?
        default:  *freq1 = 0;   *freq2 = 0;    break;
    }
}

void generate_tone(int16_t *buffer, int start_index, float freq1, float freq2, float toneLength)
{
    int samples = (int)(SAMPLE_RATE * toneLength); //Dawg it's 4:30am I'm tired asf
    for (int i = 0; i < samples; ++i) 
	{
        float sample = 0.0f;
        if (freq1 != 0.0f || freq2 != 0.0f) 
		{
            sample = AMPLITUDE * (
                sinf(i * freq1 * 2.0f * PI / SAMPLE_RATE) +
                sinf(i * freq2 * 2.0f * PI / SAMPLE_RATE));
        }
        buffer[start_index + i] = (int16_t)sample;
    }
}
