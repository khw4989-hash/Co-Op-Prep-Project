#ifndef DTMF_DECODER_W7_FMAX_OPTIMIZATION_H
#define DTMF_DECODER_W7_FMAX_OPTIMIZATION_H

#include <stdint.h>
#include "../Encoder/dtmf_encoder_w3.h"

#define DTMF_W7_MAX_SAMPLES    MAX_SAMPLES_W3
#define DTMF_W7_MAX_DIGITS     MAX_DIGITS_W3
#define DTMF_W7_NUM_TONES      7U
#define DTMF_W7_WINDOW_SECONDS 1U

float goertzel_filter_w7_fmax_optimization(
    const int16_t samples[],
    float sine,
    float cosine,
    float coeff,
    int N);

char decode_digit_w7_fmax_optimization(
    const int16_t samples[],
    int N,
    int sample_rate);

int dtmf_decoder_w7_fmax_optimization_top(
    int16_t input_samples[DTMF_W7_MAX_SAMPLES],
    uint32_t totalSamples,
    uint32_t sampleRate,
    char decodedNumber[DTMF_W7_MAX_DIGITS + 1]);

#endif
