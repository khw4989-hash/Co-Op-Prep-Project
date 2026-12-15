/******************************************************************************
 * File Name: dtmf_decoder_w7_fmax_optimization.c
 * Author: Kyle Wong
 * Purpose: Week 7 Fmax-oriented Q30 fixed-point DTMF decoder with improved
 *          readability, warning hygiene, and staged arithmetic for high-clock
 *          synthesis exploration on xc7z020-clg400-1.
 ******************************************************************************/

#include <stdint.h>
#include "dtmf_decoder_w7_fmax_optimization.h"

#define GOERTZEL_Q_SHIFT        30
#define GOERTZEL_Q_ONE          (1LL << GOERTZEL_Q_SHIFT)
#define GOERTZEL_SAMPLE_SHR     8
#define GOERTZEL_NUM_ROWS       4U
#define GOERTZEL_NUM_COLS       3U
#define GOERTZEL_SILENCE_THRESH 10000LL

/* Precomputed Q30 coefficients: round(2 * cos(2 * pi * f / 44100) * 2^30) */
static const int32_t ROW_COEFF_Q30_44K1[GOERTZEL_NUM_ROWS] = {
    2136903517, /* 697 Hz */
    2134573588, /* 770 Hz */
    2131681058, /* 852 Hz */
    2128212346  /* 941 Hz */
};

static const int32_t COL_COEFF_Q30_44K1[GOERTZEL_NUM_COLS] = {
    2115703133, /* 1209 Hz */
    2108696874, /* 1336 Hz */
    2100109638  /* 1477 Hz */
};

static const char DTMF_KEYPAD[GOERTZEL_NUM_ROWS][GOERTZEL_NUM_COLS] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'},
    {'*', '0', '#'}
};

static int64_t goertzel_power_q30(
    const int16_t samples[],
    int32_t coeff_q30,
    int num_samples)
{
    int64_t q1 = 0;
    int64_t q2 = 0;
    const int64_t coeff_64 = (int64_t)coeff_q30;

    GOERTZEL_SAMPLE_LOOP:
    for (int i = 0; i < num_samples; ++i)
    {
#pragma HLS PIPELINE II=7
#pragma HLS LOOP_TRIPCOUNT min=44100 max=44100 avg=44100
        const int64_t sample_64 = (int64_t)samples[i];
        const int64_t scaled_sample = sample_64 >> GOERTZEL_SAMPLE_SHR;
        const int64_t sample_q30 = scaled_sample << GOERTZEL_Q_SHIFT;

        const int64_t prod_q1 = coeff_64 * q1;
        const int64_t q2_q30 = q2 << GOERTZEL_Q_SHIFT;

        const int64_t sum_q30 = sample_q30 + prod_q1;
        const int64_t diff_q30 = sum_q30 - q2_q30;
        const int64_t q0 = diff_q30 >> GOERTZEL_Q_SHIFT;

        q2 = q1;
        q1 = q0;
    }

    const int64_t q1_sq = q1 * q1;
    const int64_t q2_sq = q2 * q2;
    const int64_t cross_prod = coeff_64 * q1;
    const int64_t cross_q30 = (cross_prod * q2) >> GOERTZEL_Q_SHIFT;
    const int64_t power_sum = q1_sq + q2_sq;

    return power_sum - cross_q30;
}

float goertzel_filter_w7_fmax_optimization(
    const int16_t samples[],
    float sine,
    float cosine,
    float coeff,
    int N)
{
    (void)sine;
    (void)cosine;

    const int32_t coeff_q30 = (int32_t)(coeff * (float)GOERTZEL_Q_ONE);
    return (float)goertzel_power_q30(samples, coeff_q30, N);
}

char decode_digit_w7_fmax_optimization(
    const int16_t samples[],
    int N,
    int sample_rate)
{
    (void)sample_rate;

    int64_t max_row_power = -1;
    int max_row_index = -1;

    ROW_TONE_LOOP:
    for (uint32_t i = 0; i < GOERTZEL_NUM_ROWS; ++i)
    {
#pragma HLS LOOP_TRIPCOUNT min=4 max=4 avg=4
        const int64_t power = goertzel_power_q30(samples, ROW_COEFF_Q30_44K1[i], N);
        if (power > max_row_power)
        {
            max_row_power = power;
            max_row_index = (int)i;
        }
    }

    int64_t max_col_power = -1;
    int max_col_index = -1;

    COL_TONE_LOOP:
    for (uint32_t i = 0; i < GOERTZEL_NUM_COLS; ++i)
    {
#pragma HLS LOOP_TRIPCOUNT min=3 max=3 avg=3
        const int64_t power = goertzel_power_q30(samples, COL_COEFF_Q30_44K1[i], N);
        if (power > max_col_power)
        {
            max_col_power = power;
            max_col_index = (int)i;
        }
    }

    if (max_row_power < GOERTZEL_SILENCE_THRESH || max_col_power < GOERTZEL_SILENCE_THRESH)
    {
        return '-';
    }

    if (max_row_index >= 0 && max_col_index >= 0)
    {
        return DTMF_KEYPAD[max_row_index][max_col_index];
    }

    return '?';
}

int dtmf_decoder_w7_fmax_optimization_top(
    int16_t input_samples[DTMF_W7_MAX_SAMPLES],
    uint32_t totalSamples,
    uint32_t sampleRate,
    char decodedNumber[DTMF_W7_MAX_DIGITS + 1])
{
#pragma HLS INTERFACE s_axilite port=return bundle=control
#pragma HLS INTERFACE s_axilite port=totalSamples bundle=control
#pragma HLS INTERFACE s_axilite port=sampleRate bundle=control
#pragma HLS INTERFACE bram port=input_samples
#pragma HLS INTERFACE bram port=decodedNumber

    if (sampleRate == 0U)
    {
        return -1;
    }

    const uint32_t samples_per_digit = sampleRate * DTMF_W7_WINDOW_SECONDS;
    if (samples_per_digit == 0U)
    {
        return -1;
    }

    const uint32_t num_digits = totalSamples / samples_per_digit;
    if (num_digits > DTMF_W7_MAX_DIGITS)
    {
        return -1;
    }

    DIGIT_LOOP:
    for (uint32_t i = 0; i < num_digits; ++i)
    {
#pragma HLS LOOP_TRIPCOUNT min=1 max=100 avg=18
        const uint32_t offset = i * samples_per_digit;
        const int16_t *current_digit_samples = &input_samples[offset];
        decodedNumber[i] = decode_digit_w7_fmax_optimization(
            current_digit_samples,
            (int)samples_per_digit,
            (int)sampleRate);
    }

    decodedNumber[num_digits] = '\0';
    return 0;
}
