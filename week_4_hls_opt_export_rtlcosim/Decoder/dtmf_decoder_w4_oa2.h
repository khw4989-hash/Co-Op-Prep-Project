#ifndef DTMF_DECODER_W3_H
#define DTMF_DECODER_W3_H
#include <stdint.h>
#include "../Encoder/dtmf_encoder_w3.h"

#define MAX_SAMPLES_w4_oa2 MAX_SAMPLES_W3
#define MAX_DIGITS_w4_oa2 MAX_DIGITS_W3

float goertzel_filter_w4_oa2(int16_t samples[], float freq, int sample_rate, int N);

char decode_digit_w4_oa2(int16_t samples[], int N, int sample_rate);

int dtmf_decoder_w4_oa2_top(
    int16_t input_samples[MAX_SAMPLES_w4_oa2],
    uint32_t totalSamples,
    uint32_t sampleRate,
    char decodedNumber[MAX_DIGITS_w4_oa2 + 1]);

#endif