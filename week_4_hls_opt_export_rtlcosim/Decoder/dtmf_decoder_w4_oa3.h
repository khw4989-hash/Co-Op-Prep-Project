#ifndef DTMF_DECODER_W4_OA3_H
#define DTMF_DECODER_W4_OA3_H

#include <stdint.h>
#include "../Encoder/dtmf_encoder_w3.h"

#define MAX_SAMPLES_w4_oa3 MAX_SAMPLES_W3
#define MAX_DIGITS_w4_oa3 MAX_DIGITS_W3

/* Tone channel indices: 0..3 = row freqs (697, 770, 852, 941 Hz), 4..6 = col freqs (1209, 1336, 1477 Hz) */
#define NUM_DTMF_TONES_w4_oa3 7

float goertzel_filter_w4_oa3(
    int16_t samples[],
    float sine,
    float cosine,
    float coeff,
    int N);

char decode_digit_w4_oa3(int16_t samples[], int N, int sample_rate);

int dtmf_decoder_w4_oa3_top(
    int16_t input_samples[MAX_SAMPLES_w4_oa3],
    uint32_t totalSamples,
    uint32_t sampleRate,
    char decodedNumber[MAX_DIGITS_w4_oa3 + 1]);

#endif