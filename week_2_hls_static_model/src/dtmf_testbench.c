#include <stdio.h>
#include <stdlib.h>
#include "khw4989_proj4_wavefile.h"
#include "khw4989_proj4_dtmf_reader.h"
#include "khw4989_proj4_dtmf_modified.h"

#define MAX_SAMPLES (44100 * 30)
#define MAX_DIGITS 100

int dtmf_decoder_top(int16_t input_samples[MAX_SAMPLES], uint32_t totalSamples, uint32_t sampleRate, char decodedNumber[MAX_DIGITS + 1]);

int main(int argc, char *argv[])
{
    printf("========================================\n");
    printf("Starting DTMF HLS C Simulation\n");
    printf("========================================\n");
    
    //For testing purposes, you can freely adjust the three values below:
    const char *test_filename = "custom_dtmf.wav";
    float toneLength         = 1.0f;
    const char *phoneNum     = "154654698465161985494651561589488485415452525285525252566859";

    // 2. Auto-generate the custom tone file 
    printf("Generating test file '%s' (Duration: %.2fs, Digits: %s)...\n", test_filename, toneLength, phoneNum);
    if (generate_dtmf_file(test_filename, toneLength, phoneNum) != 0)
    {
        printf("[Error!] Failed to generate DTMF audio file.\n");
        return -1;
    }

    // 3. Open the generated file for the hardware decoder test
    FILE *inFile = fopen(test_filename, "rb");
    if(inFile == NULL)
    {
		perror("Error opening test file");
        return -1;
    }
    
    WAVEFILE header;
    if(fread(&header, sizeof(WAVEFILE), 1, inFile) < 1)
    {
        printf("Error reading WAV header.\n");
        fclose(inFile);
        return -1;
    }
    
    uint32_t totalSamples = header.SubChunk2Size / header.BlockAlign;
    int16_t *dataSamplesPtr = (int16_t *)malloc(totalSamples * sizeof(int16_t));
    
    if(fread(dataSamplesPtr, header.SubChunk2Size, 1, inFile) < 1)
    {
        printf("Error reading sample data.\n");
        free(dataSamplesPtr);
        fclose(inFile);
        return -1;
    }
    
    char decodedNumber[MAX_DIGITS + 1];
    
    // Call the hardware top-level function
    int status = dtmf_decoder_top(dataSamplesPtr, totalSamples, header.SampleRate, decodedNumber);
    
    if(status == 0)
    {
        printf("\n[Success!] Decoded Phone Number: %s\n", decodedNumber);
    }
    else
    {
        printf("\n[Error!] Simulation failed with error code %d.\n", status);
    }
    
    free(dataSamplesPtr);
    fclose(inFile);
    printf("========================================\n");
    return status;
}