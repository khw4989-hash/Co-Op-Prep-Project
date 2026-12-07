/******************************************************************************
* File Name: dtmf_decoder_w4_oa3.c
*
* Author: Kyle Wong
*
* Purpose: Week 4 Optimization Attempt 3 of the Week 3 HLS pragma-optimized DTMF decoder module using Goertzel.
******************************************************************************/
// Optimization Attempt 3 (built on w4_oa2): Precomputing Goertzel sine, cosine,
// and coefficient values for the 7 DTMF frequencies in lookup tables to avoid
// synthesizing sinf/cosf in hardware.

#include "dtmf_decoder_w4_oa3.h"

#define PI_w4_oa3 3.141592653589793f

/*
 * Precomputed float lookup tables for the 7 DTMF frequencies:
 *   Index 0..3: 697.0f, 770.0f, 852.0f, 941.0f Hz (rows)
 *   Index 4..6: 1209.0f, 1336.0f, 1477.0f Hz (columns)
 *
 * For sample_rate = 8000 Hz and N = 8000 samples (1.0s tone):
 *   k_i = (int)(0.5f + (8000.0f * freq_i) / 8000.0f) = round(freq_i)
 *   omega_i = (2.0f * PI_w4_oa3 * k_i) / 8000.0f
 *   coeff_i = 2.0f * cos(omega_i)
 *
 * Replace these constants if your sample_rate or N changes.
 */
static const float ROW_SINE_LUT_w4_oa3[4] = {
     0.5254717f,  0.1873813f, -0.3239174f, -0.7489557f
};
static const float ROW_COSINE_LUT_w4_oa3[4] = {
     0.8508111f,  0.9822872f,  0.9460854f,  0.6626200f
};
static const float ROW_COEFF_LUT_w4_oa3[4] = {
     1.7016222f,  1.9645745f,  1.8921709f,  1.3252401f
};

static const float COL_SINE_LUT_w4_oa3[3] = {
     0.0707372f, -0.8910065f,  0.4227932f
};
static const float COL_COSINE_LUT_w4_oa3[3] = {
     0.9974950f,  0.4539905f, -0.9062268f
};
static const float COL_COEFF_LUT_w4_oa3[3] = {
     1.9949900f,  0.9079810f, -1.8124536f
};

float goertzel_filter_w4_oa3(
    int16_t samples[],
    float sine,
    float cosine,
    float coeff,
    int N)
{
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

char decode_digit_w4_oa3(int16_t samples[], int N, int sample_rate)
{
    (void)sample_rate;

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
        float power = goertzel_filter_w4_oa3(
            samples,
            ROW_SINE_LUT_w4_oa3[i],
            ROW_COSINE_LUT_w4_oa3[i],
            ROW_COEFF_LUT_w4_oa3[i],
            N);
        if (power > max_row_power)
        {
            max_row_power = power;
            max_row_index = i;
        }
    }

    for (int i = 0; i < 3; ++i)
    {
#pragma HLS UNROLL
        float power = goertzel_filter_w4_oa3(
            samples,
            COL_SINE_LUT_w4_oa3[i],
            COL_COSINE_LUT_w4_oa3[i],
            COL_COEFF_LUT_w4_oa3[i],
            N);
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

int dtmf_decoder_w4_oa3_top(
    int16_t input_samples[MAX_SAMPLES_w4_oa3],
    uint32_t totalSamples,
    uint32_t sampleRate,
    char decodedNumber[MAX_DIGITS_w4_oa3 + 1])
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

    if (numDigits > MAX_DIGITS_w4_oa3)
    {
        return -1;
    }

    for (uint32_t i = 0; i < numDigits; ++i)
    {
        int16_t *currentDigitSamples = input_samples + (i * samplesPerDigit);
        decodedNumber[i] = decode_digit_w4_oa3(currentDigitSamples, (int)samplesPerDigit, (int)sampleRate);
    }

    decodedNumber[numDigits] = '\0';
    return 0;
}