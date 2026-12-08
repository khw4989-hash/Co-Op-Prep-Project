#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "khw4989_proj4_wavefile.h"
#include "Encoder/dtmf_encoder_w3.h"
#include "Decoder/dtmf_decoder_w5_iioptimization.h"

static int write_wav_file_w5_iioptimization(
    const char *filename,
    const int16_t *samples,
    uint32_t total_samples,
    uint32_t sample_rate)
{
    FILE *out_file = fopen(filename, "wb");
    if (!out_file)
    {
        perror("Error opening output WAV file");
        return -1;
    }

    WAVEFILE header;
    memcpy(header.ChunkID, "RIFF", 4);
    header.ChunkSize = 36 + total_samples * BYTES_PER_SAMPLE;
    memcpy(header.Format, "WAVE", 4);
    memcpy(header.SubChunk1ID, "fmt ", 4);
    header.SubChunk1Size = 16;
    header.AudioFormat = PCM_FORMAT;
    header.NumChannels = NUM_CHANNELS;
    header.SampleRate = sample_rate;
    header.ByteRate = sample_rate * NUM_CHANNELS * BYTES_PER_SAMPLE;
    header.BlockAlign = NUM_CHANNELS * BYTES_PER_SAMPLE;
    header.BitsPerSample = BYTES_PER_SAMPLE * 8;
    memcpy(header.SubChunk2ID, "data", 4);
    header.SubChunk2Size = total_samples * BYTES_PER_SAMPLE;

    if (fwrite(&header, sizeof(WAVEFILE), 1, out_file) < 1)
    {
        printf("Error writing WAV header.\n");
        fclose(out_file);
        return -1;
    }

    if (fwrite(samples, sizeof(int16_t), total_samples, out_file) < total_samples)
    {
        printf("Error writing WAV sample data.\n");
        fclose(out_file);
        return -1;
    }

    fclose(out_file);
    return 0;
}

int main(void)
{
    printf("========================================\n");
    printf("Starting DTMF HLS C Simulation (Week 5 II Optimization)\n");
    printf("========================================\n");

    const char *test_filename = "custom_dtmf_w5_iioptimization.wav";
    float tone_length = 1.0f;
    const char phone_num[MAX_DIGITS_w5_iioptimization] = "012345678987654321";
    int num_digits = (int)strlen(phone_num);

    static int16_t sample_buffer[MAX_SAMPLES_w5_iioptimization];
    uint32_t total_samples = 0;

    printf("Encoding digits (Duration: %.2fs, Digits: %s)...\n", tone_length, phone_num);
    if (dtmf_encoder_w3_top(phone_num, num_digits, tone_length, sample_buffer, &total_samples) != 0)
    {
        printf("[Error:] Failed to encode DTMF samples.\n");
        return -1;
    }

    if (write_wav_file_w5_iioptimization(test_filename, sample_buffer, total_samples, SAMPLE_RATE) != 0)
    {
        return -1;
    }

    char decoded_number[MAX_DIGITS_w5_iioptimization + 1];
    int status = dtmf_decoder_w5_iioptimization_top(
        sample_buffer,
        total_samples,
        SAMPLE_RATE,
        decoded_number);

    if (status == 0)
    {
        printf("\n[Success!] Decoded Phone Number: %s\n", decoded_number);
        if (strcmp(phone_num, decoded_number) == 0)
        {
            printf("[Match!] Decoded string matches input exactly.\n");
        }
        else
        {
            printf("[Not a match.] Expected: %s\n", phone_num);
        }
    }
    else
    {
        printf("\n[Error:] Decoder failed with error code %d.\n", status);
        return -1;
    }

    printf("========================================\n");
    return 0;
}