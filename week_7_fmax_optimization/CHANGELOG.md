# Changelog — Week 7 (week_7_fmax_optimization

## Overview
- **Target Device:** Zynq-7000 (`xc7z020-clg400-1`), Vitis HLS `2026.1`
- **Top Modules:** `dtmf_decoder_w7_fmax_optimization_top` (decoder), `dtmf_encoder_w3_top` (encoder)
- **Focus:** Clock frequency (`Fmax`) exploration toward the 200–300 MHz stretch goal, compiler/HLS warning cleanup, code readability improvements, and full verification through C/RTL co-simulation.

## Code & Style Cleanup
- Created `Decoder/dtmf_decoder_w7_fmax_optimization.h` and `Decoder/dtmf_decoder_w7_fmax_optimization.c` preserving the standard repository folder layout (`../Encoder/dtmf_encoder_w3.h` and `../khw4989_proj4_wavefile.h`).
- Created `dtmf_testbench_w7_fmax_optimization.c` following the single-string testbench pattern (`"8675309"`) with relative include paths resolved for `week_7_fmax_optimization`.
- Narrowed Goertzel Q30 coefficient tables (`ROW_COEFF_Q30_44K1`, `COL_COEFF_Q30_44K1`) to `int32_t` while widening to `int64_t` during fixed-point arithmetic to preserve precision.
- Staged fixed-point recurrence and power calculations into explicit temporary variables (`sample_q30`, `prod_q1`, `q2_q30`, `sum_q30`, `diff_q30`, `cross_q30`, `power_sum`).
- Standardized loop index types (`uint32_t` for tone and digit loops), extracted constants (`DTMF_W7_WINDOW_SECONDS`, `GOERTZEL_SILENCE_THRESH`, `DTMF_KEYPAD`), and replaced raw pointer arithmetic with `&input_samples[offset]`.

## Timing (`Fmax`) & Synthesis Experiments
- **Baseline Reference (`II = 4`, `10.00 ns` clock target):** `141.26 MHz` estimated Fmax (`7.079 ns`), `24` DSPs, `3,475` FFs, `3,304` LUTs, `0` BRAM; `8,644,302` co-simulation cycles on `"8675309"`.
- **Aggressive Clock Run (`II = 4`, `5.00 ns` clock target):** Estimated Fmax dropped to `76.88 MHz` due to schedule squeezing on wide `int64_t` operations; all loop constraints still satisfied.
- **Relaxed Pipeline Run (`II = 7`, `6.00 ns` clock target):**
  - Estimated Fmax reached **143.31 MHz** (**6.978 ns** estimated clock period; `-2.60 ns` slack against `6.00 ns` target / `4.38 ns` with uncertainty).
  - Resource estimates: **20 DSPs**, **4,062 FFs**, **3,405 LUTs**, **0 BRAM**, **0 URAM**.
  - Top-level synthesis interval: `216,104,239` cycles (max trip count `100` digits; `DIGIT_LOOP` iteration latency `2,161,042` cycles).
  - Confirmed that `200–300 MHz` (`3.33 ns`–`5.00 ns`) remains a stretch target on `xc7z020-clg400-1` (`-1` speed grade).

## Verification
- **C Simulation:** Passed with `"8675309"` and generated `custom_dtmf_w7_fmax.wav`.
- **C Synthesis:** Passed with all loop constraints satisfied and VHDL/Verilog RTL generated.
- **C/RTL Co-Simulation:** Passed (`COSIM 212-1000`) using Verilog + XSIM on `"8675309"` with **15,127,234** cycles latency (**15,127,236** cycles total execution time; `DIGIT_LOOP` **15,127,197** cycles).

## Remaining / Out of Scope
- Vivado place-and-route / bitstream generation from generated VHDL/Verilog and physical Zynq board bring-up are not part of this milestone.
