#ifndef DTMF_DECODER_W4_OA1_H
#define DTMF_DECODER_W4_OA1_H
#include <stdint.h>
#include "../Encoder/dtmf_encoder_w3.h"

#define MAX_SAMPLES_w4_oa1 MAX_SAMPLES_W3
#define MAX_DIGITS_w4_oa1  MAX_DIGITS_W3

double goertzel_filter_w4_oa1(int16_t samples[], double freq, int sample_rate, int N);

char decode_digit_w4_oa1(int16_t samples[], int N, int sample_rate);

int dtmf_decoder_w4_oa1_top(
    int16_t input_samples[MAX_SAMPLES_w4_oa1],
    uint32_t totalSamples,
    uint32_t sampleRate,
    char decodedNumber[MAX_DIGITS_w4_oa1 + 1]);

#endif