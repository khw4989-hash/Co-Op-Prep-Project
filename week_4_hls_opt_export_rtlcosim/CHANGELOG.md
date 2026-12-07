Week 4 Changelog: Optimization Attempts for Decoder

## Overview
	Achieved positive timing slack (`+0.010 ns`, `7.290 ns` estimated period, `137.17 MHz` estimated Fmax) and major BRAM, DSP, FF, and LUT 
	reductions in `w4_oa3` by combining `float` precision with precomputed DTMF lookup tables, and prepared `w3`-based block diagrams, 
	synthesis/II reports, and GitHub updates for advisor review.
	
## Changes Made

### 1. Optimization Attempts (w4_oa1, w4_oa2, w4_oa3) & Architecture Documentation
		- `w4_oa1`: Tested initial directive/pragma changes on top of the Week 3 decoder baseline, which worsened timing slack (`-1.24 ns`) and increased LUT utilization (`13,001` LUTs).
		- `w4_oa2`: Converted Goertzel filter and power calculations from `double` to `float` (`sinf`/`cosf`), cutting resource usage (`0` BRAM, `21` DSP, `3,950` FF, `6,918` LUT) and improving timing to `7.724 ns` (`-0.42 ns` slack), while leaving `hotbm_::sin_or_cos<float>` synthesized in hardware.
		- `w4_oa3` (`dtmf_decoder_w4_oa3_top`): Built on `w4_oa2` by precomputing Goertzel `sine`, `cosine`, and coefficient values for the seven DTMF frequencies into lookup tables, eliminating runtime `sinf`/`cosf` and `sin_or_cos<float>` synthesis overhead.
		- Created a three-slide PowerPoint block diagram referencing the `w3` baseline (`dtmf_encoder_w3`, `dtmf_decoder_w3`, and `dtmf_testbench_w3.c`) with layer-by-layer dataflow and function-level mapping, and organized synthesis/II reports (`csynth.rpt`, `dtmf_decoder_w4_oa3_top_csynth.rpt`, 
		  and `goertzel_filter_w4_oa3` pipeline report) for GitHub upload and advisor review.
		  
### 2. Simulation, Loop Constraints & Verification
		- Kept 'dtmf_decoder_w4_oa3' loop constraints satisfied across synthesis and generated both VHDL and Verilog RTL for `dtmf_decoder_w4_oa3_top`.
		- Confirmed `VITIS_LOOP_168_1` in `dtmf_decoder_w4_oa3_top_csynth.rpt` has trip count `0 ~ 100` with `Pipelined: no` and `Initiation Interval: -`,
			while per-sample pipelining and II details reside in `goertzel_filter_w4_oa3` and its pipeline report
			
### 3. C Synthesis Comparison (device xc7z020-clg400-1, 10.00 ns target / 7.30 ns with uncertainty)
		Metric	                        | dtmf_decoder_w4_oa2				| dtmf_decoder_w4_oa3 
		- Estimated Period / Fmax       | 7.724 ns							| 7.290 ns (137.17 MHz)
		- Timing Slack (vs. 7.3ns)      | -0.42 ns							| +0.010 ns (positive slack)
		- Loop Constraints & Pipelining | Runtime sin_or_cos<float> present | All loop constraints satisfied; VHDL & Verilog RTL generated; VITIS_LOOP_168_1 (TRIP COUNT: 0 ~ 100,  
										|									| PIPELINED: no, II: -); unroll implemented at dtmf_decoder_w4_oa3.c:93 and :109
		- BRAM / URAM                   | 0 BRAM / 0 URAM					| 0 BRAM / 0 URAM
		- DSP                           | 21								| 8
		- FF / LUT                      | 3,950 FF / 6,918 LUT				| 2,076 FF / 3,785 LUT
		
### 4. Final Notes
		Pushing OA code to GitHub and reports to advisor, awaiting further instructions. Until then, continuing to work on predetermined tasks from preliminary proposal. It is important to note
		that due to the lack of experience I have, unexpected issues were brought up that required full attention, which results in delays and pushbacks in the timeline. 