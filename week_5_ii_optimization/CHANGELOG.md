Week 5 Changelog: II Optimization

## Overview
	Advising professor suggested the use of generative AI to highlight issues with w4_oa3, leading to slow initiation intervals. Generative AI offered 
	insights and various modifications to original code. Initiation interval brought down to 4 (target: single digit, start at 14. Iteration Latency = 4,
	Pipelined = yes). Timing estimated to be 7.079ns top-level (6.912ns in GOERTZEL_SAMPLE_LOOP) vs. 10.00ns target (7.30 ns with 2.70 ns uncertainty)
	+0.221ns positive slack (~141.3 MHz Fmax). Latency: 1,234,902 cycles per digit (12.35ms at 100 MHz; 1.235 sec max across 100 digits). 
	
### 1. Goertzel Arithmetic & Data Types
		- Switched the Goertzel filter recurrence from floating-point to pure-C Q30fixed-point int64_t arithmetic (GOERTZEL_Q_SHIFT = 30), 
		  resolving the floating-point recurrence delay (24.504 ns estimated period against a 10.00 ns target) and bringing top-level timing 
		  down to 7.079 ns (+0.221 ns positive slack with 2.70 ns uncertainty)
		-   Added input sample pre-scaling (GOERTZEL_SAMPLE_SHR = 8, shifting int16_t samples right by 8 bits) before the Q30 filter loop to 
			prevent signed int64_t overflow over 44,100 samples per digit, with silence_threshold adjusted to 10000LL
### 2. 44,100 Hz Coefficients
		- Kept the 44,100 Hz sample rate and encoded the DTMF row (697, 770, 852, 941 Hz) and column (1209, 1336, 1477 Hz) coefficients directly 
		  as precomputed Q30 constants (round(2 * cos(2 * pi * freq / 44100.0) * 2^30)) in ROW_COEFF_Q30_44K1 and COL_COEFF_Q30_44K1 to avoid 
		  floating-point coefficients or runtime/BRAM lookup overhead
### 3. Loop Pipelining & Tripcount Pragmas
		- Added #pragma HLS PIPELINE II=7 and #pragma HLS LOOP_TRIPCOUNT min=44100 max=44100 avg=44100 on GOERTZEL_SAMPLE_LOOP, achieving II = 4 
		  (Iteration Latency = 4, Pipelined = yes, 176,400 loop cycles per tone invocation, and 1,234,902 cycles per digit)
### 4. Synthesis & CSim Status (xc7z020-clg400-1, Vitis HLS 2026.1)
		- Clock: 10.00ns target (7.30 ns with uncertainty), 7.079ns estimated top-level (6.912ns in Pipeline_GOERTZEL_SAMPLE_LOOP), +0.221ns slack
		- Resources: 0 BRAM_18K, 24 DSP, 3,475 FF, 3,304 LUT, 0 URAM
		- C Simulation: Passed (0 errors) with exact string match on sample string "012345678987654321"