/******************************************************************************
* File Name: dtmf_decoder_w4_oa1.c
*
* Author: Kyle Wong
*
* Purpose: Week 4 Optimization Attempt 1 of the Week 3 HLS pragma-optimized DTMF decoder module using Goertzel.
******************************************************************************/
//Optimization Attempt 1: Removing the #pragma HLS UNROLL so the filter calls share hardware instead of duplicating logic in parallel.

#include <math.h>
#include "dtmf_decoder_w4_oa1.h"

#define PI_w4_oa1 3.141592653589793

double goertzel_filter_w4_oa1(int16_t samples[], double freq, int sample_rate, int N)
{
    double k = (0.5 + ((double)N * freq) / (double)sample_rate);
    double omega = (2.0 * PI_w4_oa1 / (double)N) * k;

    double sine = sin(omega);
    double cosine = cos(omega);
    double coeff = 2.0 * cosine;

    double q0 = 0.0;
    double q1 = 0.0;
    double q2 = 0.0;

    for (int i = 0; i < N; ++i)
    {
#pragma HLS PIPELINE
        q0 = (double)samples[i] + coeff * q1 - q2;
        q2 = q1;
        q1 = q0;
    }

    double real = (q1 - q2 * cosine);
    double imag = (q2 * sine);
    double magnitude_squared = (real * real) + (imag * imag);

    return magnitude_squared;
}

char decode_digit_w4_oa1(int16_t samples[], int N, int sample_rate)
{
    double row_freqs[4] = {697.0, 770.0, 852.0, 941.0};
    double col_freqs[3] = {1209.0, 1336.0, 1477.0};

    char keypad[4][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'},
        {'*', '0', '#'}
    };

    double max_row_power = -1.0;
    int max_row_index = -1;

    double max_col_power = -1.0;
    int max_col_index = -1;

    for (int i = 0; i < 4; ++i)
    {
// #pragma HLS UNROLL
        double power = goertzel_filter_w4_oa1(samples, row_freqs[i], sample_rate, N);
        if (power > max_row_power)
        {
            max_row_power = power;
            max_row_index = i;
        }
    }

    for (int i = 0; i < 3; ++i)
    {
// #pragma HLS UNROLL
        double power = goertzel_filter_w4_oa1(samples, col_freqs[i], sample_rate, N);
        if (power > max_col_power)
        {
            max_col_power = power;
            max_col_index = i;
        }
    }

    double silence_threshold = 1.0e9;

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

int dtmf_decoder_w4_oa1_top(
    int16_t input_samples[MAX_SAMPLES_w4_oa1],
    uint32_t totalSamples,
    uint32_t sampleRate,
    char decodedNumber[MAX_DIGITS_w4_oa1 + 1])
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

    if (numDigits > MAX_DIGITS_w4_oa1)
    {
        return -1;
    }

    for (uint32_t i = 0; i < numDigits; ++i)
    {
        int16_t *currentDigitSamples = input_samples + (i * samplesPerDigit);
        decodedNumber[i] = decode_digit_w4_oa1(currentDigitSamples, (int)samplesPerDigit, (int)sampleRate);
    }

    decodedNumber[numDigits] = '\0';
    return 0;
}