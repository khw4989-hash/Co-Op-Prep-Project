/******************************************************************************
* File Name: dtmf_decoder_w4_oa2.c
*
* Author: Kyle Wong
*
* Purpose: Week 4 Optimization Attempt 2 of the Week 3 HLS pragma-optimized DTMF decoder module using Goertzel.
******************************************************************************/
//Optimization Attempt 2: Converting the Goertzel filter and power math from double to float

#include <math.h>
#include "dtmf_decoder_w4_oa2.h"

#define PI_w4_oa2 3.141592653589793f

float goertzel_filter_w4_oa2(int16_t samples[], float freq, int sample_rate, int N)
{
    float k = (0.5f + ((float)N * freq) / (float)sample_rate);
    float omega = (2.0f * PI_w4_oa2 / (float)N) * k;

    float sine = sinf(omega);
    float cosine = cosf(omega);
    float coeff = 2.0f * cosine;

    float q0 = 0.0f;
    float q1 = 0.0f;
    float q2 = 0.0f;

    for (int i = 0; i < N; ++i)
    {
#pragma HLS PIPELINE
        q0 = (float)samples[i] + coeff * q1 - q2;
        q2 = q1;
        q1 = q0;
    }

    float real = (q1 - q2 * cosine);
    float imag = (q2 * sine);
    float magnitude_squared = (real * real) + (imag * imag);

    return magnitude_squared;
}

char decode_digit_w4_oa2(int16_t samples[], int N, int sample_rate)
{
    float row_freqs[4] = {697.0f, 770.0f, 852.0f, 941.0f};
    float col_freqs[3] = {1209.0f, 1336.0f, 1477.0f};

    char keypad[4][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'},
        {'*', '0', '#'}
    };

    float max_row_power = -1.0f;
    int max_row_index = -1;

    float max_col_power = -1.0f;
    int max_col_index = -1;

    for (int i = 0; i < 4; ++i)
    {
#pragma HLS UNROLL
        float power = goertzel_filter_w4_oa2(samples, row_freqs[i], sample_rate, N);
        if (power > max_row_power)
        {
            max_row_power = power;
            max_row_index = i;
        }
    }

    for (int i = 0; i < 3; ++i)
    {
#pragma HLS UNROLL
        float power = goertzel_filter_w4_oa2(samples, col_freqs[i], sample_rate, N);
        if (power > max_col_power)
        {
            max_col_power = power;
            max_col_index = i;
        }
    }

    float silence_threshold = 1.0e9f;

    if (max_row_power < silence_threshold || max_col_power < silence_threshold)
    {
        return '-';
    }

    if (max_row_index >= 0 && max_col_index >= 0)
    {
        return keypad[max_row_index][max_col_index];
    }

    return '?';
}

int dtmf_decoder_w4_oa2_top(
    int16_t input_samples[MAX_SAMPLES_w4_oa2],
    uint32_t totalSamples,
    uint32_t sampleRate,
    char decodedNumber[MAX_DIGITS_w4_oa2 + 1])
{
#pragma HLS INTERFACE s_axilite port=return bundle=control
#pragma HLS INTERFACE s_axilite port=totalSamples bundle=control
#pragma HLS INTERFACE s_axilite port=sampleRate bundle=control
#pragma HLS INTERFACE bram port=input_samples
#pragma HLS INTERFACE bram port=decodedNumber

    if (sampleRate == 0)
    {
        return -1;
    }

    uint32_t samplesPerDigit = sampleRate * 1;
    if (samplesPerDigit == 0)
    {
        return -1;
    }

    uint32_t numDigits = totalSamples / samplesPerDigit;

    if (numDigits > MAX_DIGITS_w4_oa2)
    {
        return -1;
    }

    for (uint32_t i = 0; i < numDigits; ++i)
    {
        int16_t *currentDigitSamples = input_samples + (i * samplesPerDigit);
        decodedNumber[i] = decode_digit_w4_oa2(currentDigitSamples, (int)samplesPerDigit, (int)sampleRate);
    }

    decodedNumber[numDigits] = '\0';
    return 0;
}