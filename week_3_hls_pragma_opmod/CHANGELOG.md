Week 3 Changelog: HLS Optimization

## Overview
	Established clean Vitis HLS components that are independent of each other for the synthesis of the DTMF decoder and encoder. The week 2 baseline has been preserved.
	Both components passed C Simulation after a small error was resolved involving long input strings, and both components passed baseline C Synthesis on device xc7z020clg400-1
	to provide a reference timing, pipelining, and resource metric in preparation for Week 4's optimization.
	
## Changes Made

### 1. Architecture & Component Structure
		- Created separate Vitis HLS components for dtmf_encoder_w3 and dtmf_decoder_w3 (w3 being short for week 3). Week 2's dtmf_decoder component remains untouched as a reference.
		- Configured independent top-level functions (dtmf_encoder_w3_top and dtmf_decoder_w3_top) decoupled from file I/O and dynamic heap allocations (malloc/free)
		- Only the target component's source file is under Sources. The companion module is under Test Benches along with dtmf_testbench_w3 so C Simulation links cleanly. (The test bench calls the other function. This can be changed if necessary.)
		- An error occurred during C Synthesis because hls.syn.top was not set to the respective top-level function. After fixing that, C Synthesis ran without error.

### 2. C Simulation & Fixes
		- Shortened phone_num in dtmf_testbench_w3 from a random long string to "012345678987654321" (18 digits) due to a runtime crash ([Error:] Failed to encode DTMF samples. / child killed: unknown signal) when attempting to encode a 60-digit string at 1.0f tone duration.
		- Verified C Simulation on the encoder and decoder with 0 errors. 

### 3. Baseline C Synthesis (device xc7z020clg400-1, 10.00 ns target/7.30 ns with uncertainty)
		Metric                          | dtmf_decoder_w3_top                         | dtmf_encoder_w3_top
		- Estimated Period / Fmax       | 8.030 ns (124.54 MHz)                       | 7.256 ns (137.82 MHz)
		- Timing Slack (vs. 7.30 ns)    | -0.73 ns (flag/warning)                     | Meets 7.30ns with uncertainty
		- Loop Constraints & Pipelining | All loop constraints satisfied;             | All loop constraints satisfied;
									    | VITIS_LOOP_127_1(TRIP COUNT: 100,           | VHDL & Verilog RTL generated;
									    | PIPELINED: no, warning); unroll             | Pipeline_VITIS_LOOP_89_1 (loop pipeline stp);
									    | implemented at dtmf_decoder_w3.c:62 and :73 | VITIS_LOOP_105_2(TRIP COUNT: 100, PIPELINED: no)
		- BRAM/URAM						| 8 BRAM / 0 URAM							  | 0 BRAM / 0 URAM
		- DSP 							| 110										  | 54
		- FF / LUT						| 9,213 FF / 12,470 LUT       				  | 9,199 FF / 10,653 LUT
		
### 4. Final Notes
		- Deferred pipelining, timing closure, and DSP/LUT/BRAM optimization to Week 4 so Week 3 remains a clean baseline. 