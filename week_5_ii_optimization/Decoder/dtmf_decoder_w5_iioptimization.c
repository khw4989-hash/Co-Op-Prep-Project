/******************************************************************************
* File Name: dtmf_decoder_w5_iioptimization.c
*
* Author: Kyle Wong
*
* Purpose: Week 5 II + High-Frequency Optimization of the DTMF decoder in
*          pure C using Q30 fixed-point int64_t Goertzel filtering with
*          sample scaling to prevent int64_t overflow at SAMPLE_RATE = 44100.
******************************************************************************/

#include <stdint.h>
#include "dtmf_decoder_w5_iioptimization.h"

#define GOERTZEL_Q_SHIFT     30
#define GOERTZEL_Q_ONE       (1LL << GOERTZEL_Q_SHIFT)
#define GOERTZEL_SAMPLE_SHR  8

/*
 * Precomputed Q30 Goertzel coefficients: round((2 * cos(2 * PI * freq / 44100.0)) * 2^30)
 * Rows:    697.0, 770.0, 852.0, 941.0 Hz
 * Columns: 1209.0, 1336.0, 1477.0 Hz
 */
static const int64_t ROW_COEFF_Q30_44K1[4] = {
    2136903517LL,
    2134573588LL,
    2131681058LL,
    2128212346LL
};

static const int64_t COL_COEFF_Q30_44K1[3] = {
    2115703133LL,
    2108696874LL,
    2100109638LL
};

static int64_t goertzel_power_q30(
    const int16_t samples[],
    int64_t coeff_q30,
    int N)
{
    int64_t q1 = 0;
    int64_t q2 = 0;

    GOERTZEL_SAMPLE_LOOP: for (int i = 0; i < N; ++i)
    {
#pragma HLS PIPELINE II=7
#pragma HLS LOOP_TRIPCOUNT min=44100 max=44100 avg=44100
        int64_t x_scaled = ((int64_t)samples[i]) >> GOERTZEL_SAMPLE_SHR;
        int64_t x_q30 = x_scaled << GOERTZEL_Q_SHIFT;
        int64_t scaled_q1_q30 = coeff_q30 * q1;
        int64_t q0_q30 = x_q30 + scaled_q1_q30 - (q2 << GOERTZEL_Q_SHIFT);
        int64_t q0 = q0_q30 >> GOERTZEL_Q_SHIFT;

        q2 = q1;
        q1 = q0;
    }

    int64_t q1_sq = q1 * q1;
    int64_t q2_sq = q2 * q2;
    int64_t cross = (coeff_q30 * q1 * q2) >> GOERTZEL_Q_SHIFT;
    return q1_sq + q2_sq - cross;
}

float goertzel_filter_w5_iioptimization(
    const int16_t samples[],
    float sine,
    float cosine,
    float coeff,
    int N)
{
    (void)sine;
    (void)cosine;

    int64_t coeff_q30 = (int64_t)(coeff * (float)GOERTZEL_Q_ONE);
    return (float)goertzel_power_q30(samples, coeff_q30, N);
}

char decode_digit_w5_iioptimization(
    const int16_t samples[],
    int N,
    int sample_rate)
{
    (void)sample_rate;

    const char keypad[4][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'},
        {'*', '0', '#'}
    };

    int64_t max_row_power = -1;
    int max_row_index = -1;

    int64_t max_col_power = -1;
    int max_col_index = -1;

    ROW_TONE_LOOP: for (int i = 0; i < 4; ++i)
    {
#pragma HLS LOOP_TRIPCOUNT min=4 max=4 avg=4
        int64_t power = goertzel_power_q30(samples, ROW_COEFF_Q30_44K1[i], N);
        if (power > max_row_power)
        {
            max_row_power = power;
            max_row_index = i;
        }
    }

    COL_TONE_LOOP: for (int i = 0; i < 3; ++i)
    {
#pragma HLS LOOP_TRIPCOUNT min=3 max=3 avg=3
        int64_t power = goertzel_power_q30(samples, COL_COEFF_Q30_44K1[i], N);
        if (power > max_col_power)
        {
            max_col_power = power;
            max_col_index = i;
        }
    }

    const int64_t silence_threshold = 10000LL;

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

int dtmf_decoder_w5_iioptimization_top(
    int16_t input_samples[MAX_SAMPLES_w5_iioptimization],
    uint32_t totalSamples,
    uint32_t sampleRate,
    char decodedNumber[MAX_DIGITS_w5_iioptimization + 1])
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

    if (numDigits > MAX_DIGITS_w5_iioptimization)
    {
        return -1;
    }

    DIGIT_LOOP: for (uint32_t i = 0; i < numDigits; ++i)
    {
#pragma HLS LOOP_TRIPCOUNT min=1 max=100 avg=18
        const int16_t *currentDigitSamples = input_samples + (i * samplesPerDigit);
        decodedNumber[i] = decode_digit_w5_iioptimization(
            currentDigitSamples,
            (int)samplesPerDigit,
            (int)sampleRate);
    }

    decodedNumber[numDigits] = '\0';
    return 0;
}