Week 6 Changelog: String Verification & C/RTL Co-Simulation

## Overview
	Over the past 5 weeks, testing and resource/synthesis evaluation relied on a single string, so this week's focus was on verification across multiple strings
	in order to confirm that the Q30 fixed-point int64_t decoder wasn't limited to a single input sequence and does not degrade loop pipelining or timing slack. 
	Additionally, C Simulation only checks untimed/behavioral C execution, and C Synthesis only provides static estimates. Running C/RTL Co-Simulation verifies that
	the generated Verilog RTL actually executes cycle-accurately across AXI-Lite and BRAM interfaces and produces the exact same decoded digits as the C model. 

### 1. Strings Used for Testing:
		'0123456789*#-': For full keypad coverage (0-9, *, #) and silence (-). No issues.
		'0000': Checked consecutive digits to confirm filter state and accumulators reset cleanly without energy carryover. 
		'8675309': Tested an arbitrary multi-digit sequence with a clean C-Simulation match and matching synthesis metrics (7.079ns clock period, II = 4, etc)
		'-1-2-3-': Tested leading, internal, and trailing silence boundaries around active digits. No issues.
		'*#*#**##': Tested symbol-only and repeated non-numeric keys. No issues.
		'1234567890*#-1234567890*#-1234': Tested a 30-digit string (1,323,000 samples at 44,100 Hz, 1.0f tone length) at the MAX_SAMPLES_W3 buffer ceiling. No issues.

Disclaimer: In order to change the string being tested, there is a single line in the testbench that can be modified. As such, there are no additional files for this week.

### 2. Co-Simulation
		- Pass & Exact Match: Co-Simulation finished with PASS (COSIM 212-1000) on string '8675309' in 98.407 seconds (1m 42s total vitis-run time, 222.047 MB peak memory)
		- Cycle-Accurate Execution: Reported 8,644,302 cycles latency (min, max, and avg) and 8,644,304 cycles total execution time (8,644,266 cycles in DIGIT_LOOP)
			- Matches the 7 digits x 1.235M cycles per digit predicted by C Synthesis
		- Relevance: Proves that the Q30 fixed-point Goertzel hardware architecture (II = 4 in GOERTZEL_SAMPLE_LOOP) translates from C to Verilog RTL without functional drift
			or handshake stalls, giving a verified RTL baseline for hardware/integration work. 