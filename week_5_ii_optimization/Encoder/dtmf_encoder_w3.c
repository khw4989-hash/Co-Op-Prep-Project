/******************************************************************************
* File Name: dtmf_encoder_w3.c
*
* Author: Kyle Wong
*
* Purpose: Week 3 HLS pragma-optimized DTMF encoder module.
******************************************************************************/

#include <math.h>
#include "../khw4989_proj4_wavefile.h"
#include "dtmf_encoder_w3.h"

#define PI_W3 3.141592653589793f

int is_valid_digit_w3(char c)
{
    return (c >= '0' && c <= '9') || c == '-' || c == '#' || c == '*';
}

void get_dtmf_freqs_w3(char digit, float *freq1, float *freq2)
{
    switch (digit)
    {
        case '1': *freq1 = 697.0f; *freq2 = 1209.0f; break;
        case '2': *freq1 = 697.0f; *freq2 = 1336.0f; break;
        case '3': *freq1 = 697.0f; *freq2 = 1477.0f; break;
        case '4': *freq1 = 770.0f; *freq2 = 1209.0f; break;
        case '5': *freq1 = 770.0f; *freq2 = 1336.0f; break;
        case '6': *freq1 = 770.0f; *freq2 = 1477.0f; break;
        case '7': *freq1 = 852.0f; *freq2 = 1209.0f; break;
        case '8': *freq1 = 852.0f; *freq2 = 1336.0f; break;
        case '9': *freq1 = 852.0f; *freq2 = 1477.0f; break;
        case '0': *freq1 = 941.0f; *freq2 = 1336.0f; break;
        case '*': *freq1 = 941.0f; *freq2 = 1209.0f; break;
        case '#': *freq1 = 941.0f; *freq2 = 1477.0f; break;
        case '-': *freq1 = 0.0f;   *freq2 = 0.0f;    break;
        default:  *freq1 = 0.0f;   *freq2 = 0.0f;    break;
    }
}

void generate_tone_w3(
    int16_t buffer[MAX_SAMPLES_W3],
    int start_index,
    float freq1,
    float freq2,
    int samples_per_digit)
{
    int max_allowed = MAX_SAMPLES_W3 - start_index;
    int loop_limit = (samples_per_digit < max_allowed) ? samples_per_digit : max_allowed;

    for (int i = 0; i < loop_limit; ++i)
    {
#pragma HLS PIPELINE II=1
        float sample = 0.0f;
        if (freq1 != 0.0f || freq2 != 0.0f)
        {
            sample = (float)AMPLITUDE * (
                sinf((float)i * freq1 * 2.0f * PI_W3 / (float)SAMPLE_RATE) +
                sinf((float)i * freq2 * 2.0f * PI_W3 / (float)SAMPLE_RATE));
        }
        buffer[start_index + i] = (int16_t)sample;
    }
}

int dtmf_encoder_w3_top(
    const char digits[MAX_DIGITS_W3],
    int num_digits,
    float tone_length,
    int16_t audio_out[MAX_SAMPLES_W3],
    uint32_t *out_total_samples)
{
#pragma HLS INTERFACE s_axilite port=return bundle=control
#pragma HLS INTERFACE s_axilite port=num_digits bundle=control
#pragma HLS INTERFACE s_axilite port=tone_length bundle=control
#pragma HLS INTERFACE s_axilite port=out_total_samples bundle=control
#pragma HLS INTERFACE bram port=digits
#pragma HLS INTERFACE bram port=audio_out

    if (tone_length < 0.1f || tone_length > 1.0f)
    {
        return -1;
    }

    if (num_digits <= 0 || num_digits > MAX_DIGITS_W3)
    {
        return -1;
    }

    for (int i = 0; i < num_digits; ++i)
    {
        if (!is_valid_digit_w3(digits[i]))
        {
            return -1;
        }
    }

    int samples_per_digit = (int)((float)SAMPLE_RATE * tone_length);
    uint32_t total_samples = (uint32_t)(samples_per_digit * num_digits);

    if (total_samples > MAX_SAMPLES_W3)
    {
        return -1;
    }

    for (int d = 0; d < num_digits; ++d)
    {
        float f1 = 0.0f;
        float f2 = 0.0f;
        get_dtmf_freqs_w3(digits[d], &f1, &f2);
        generate_tone_w3(audio_out, d * samples_per_digit, f1, f2, samples_per_digit);
    }

    *out_total_samples = total_samples;
    return 0;
}