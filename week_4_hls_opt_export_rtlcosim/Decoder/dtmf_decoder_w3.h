#ifndef DTMF_DECODER_W3_H
#define DTMF_DECODER_W3_H
#include <stdint.h>
#include "../Encoder/dtmf_encoder_w3.h"

double goertzel_filter_w3(int16_t samples[], double freq, int sample_rate, int N);

char decode_digit_w3(int16_t samples[], int N, int sample_rate);

int dtmf_decoder_w3_top(
    int16_t input_samples[MAX_SAMPLES_W3],
    uint32_t totalSamples,
    uint32_t sampleRate,
    char decodedNumber[MAX_DIGITS_W3 + 1]);

#endif