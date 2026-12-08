#ifndef DTMF_DECODER_W5_IIOPTIMIZATION_H
#define DTMF_DECODER_W5_IIOPTIMIZATION_H

#include <stdint.h>
#include "../Encoder/dtmf_encoder_w3.h"

#define MAX_SAMPLES_w5_iioptimization MAX_SAMPLES_W3
#define MAX_DIGITS_w5_iioptimization MAX_DIGITS_W3

#define NUM_DTMF_TONES_w5_iioptimization 7

float goertzel_filter_w5_iioptimization(
    const int16_t samples[],
    float sine,
    float cosine,
    float coeff,
    int N);

char decode_digit_w5_iioptimization(
    const int16_t samples[],
    int N,
    int sample_rate);

int dtmf_decoder_w5_iioptimization_top(
    int16_t input_samples[MAX_SAMPLES_w5_iioptimization],
    uint32_t totalSamples,
    uint32_t sampleRate,
    char decodedNumber[MAX_DIGITS_w5_iioptimization + 1]);

#endif