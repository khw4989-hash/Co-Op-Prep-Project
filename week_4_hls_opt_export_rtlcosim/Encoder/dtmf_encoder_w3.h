#ifndef DTMF_ENCODER_W3_H
#define DTMF_ENCODER_W3_H
#include <stdint.h>

#define MAX_SAMPLES_W3 (44100 * 30)
#define MAX_DIGITS_W3 100

int is_valid_digit_w3(char c);
void get_dtmf_freqs_w3(char digit, float *freq1, float *freq2);
void generate_tone_w3(
	int16_t buffer[MAX_SAMPLES_W3],
	int start_index,
	float freq1,
	float freq2,
	int samples_per_digit);
int dtmf_encoder_w3_top(
	const char digits[MAX_DIGITS_W3],
	int num_digits,
	float tone_length,
	int16_t audio_out[MAX_SAMPLES_W3],
	uint32_t *out_total_samples);
	
#endif