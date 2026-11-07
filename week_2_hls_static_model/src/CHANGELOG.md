Week 2 Changelog: Static Memory Refactoring for HLS

## Overview
	Refactored the already existing C-based DTMF audio decoder from dynamic memory allocation ('malloc' / 'free') to fixed stack-allocated arrays in the hopes of ensuring compatability with Vitis HLS synthesis toolchains
	
## Changes Made

### 1. Added Static Array Boundary Macros 
* **What changed:** Defined 'MAX_SAMPLES' (30 seconds at 44.1kHz) and 'MAX_Digits' (100) macros.
* **Why:** HLS requires explicit, bounded memory sizes at compile-time to correctly map arrays to hardware memory resources such as BRAM or LUTRAM.

### 2. Replaced Dynamic Sample Allocation with Static Stack Array 
* **What changed:** Replaced 'int16_t* dataSamplesPtr = (int16_t*)malloc(...)' with a fixed size local array and added an overflow safety validation check
* **Why:** Removes allocation dependency and heap fragmentation

### 3. Replaced Dynamic String Buffer with Static Array
* **What changed:** Replaced 'char* decodedNumber = (char*)malloc(...)' with a fixed stack array and overflow validation check.
* **Why:** Gets rid of runtime memory allocation and heap fragmentation. 

### 4. Removed heap cleanup calls
* **What changed:** Removed all 'free()' calls and their associated null-pointer verifications
* **Why:** Stack-allocated static arrays automatically clean up after scope exit, so any explicit heap deallocation is unnecessary.


11/7/2026 1:30 AM: Finalized (tentative) Week 2 Changelog:
## Changes Made
	Along with all existing changes made above, the following has also been done:
	
### 5. Separation of Host I/O and Hardware Core
* **What changed:** Decoupled all standard library file operations ('fopen', 'fwrite', 'fread') from synthesizable components
* **Why:** Non-synthesizable file-system interactions have been restricted to host verification paths. This is to prevent compilation errors with Vitis HLS.

### 6. Encoder has been refactored into a callable utility library ('khw4989_proj4_dtmf_modified.c' and 'khw4989_proj4_dtmf_modified.h')
* **What changed:** Removed standalone 'main()' execution code from offline encoder and encapsulated the logic into a reusable API function: 'generate_dtmf_file(filename, toneLength, phoneNumber)'
* **Why:** Stops duplicate entry-point symbol conflicts and exposes reusable wave-generation code for host-side simulation without duplicating code.

### 7. Automated Wave Generation (kind of)
* **What changed:** For now, adjusting three values in the testbench code will allow the generation of a custom file.
* **Why:** Faster parameter testing, does not need manual file generation prior to testing the decoder.

### 8. Successful End-to-End Validation
* **What changed:** Successfully executed Vitis C Simulation ('CSim') with zero errors 
* **Why:** Confirms that static memory architectures work as intended.