# fw-opt iteration table

**RUN ABORTED (partial table): driver failed for 0x081ceac8:            ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^ |   File "/home/hatch/workspace/airreps/fork-rewrite/decomp/cwork/tools/cprobe.py", line 217, in section_bytes |     raise RuntimeError(f"section .text.{symbol} empty/not found in object") | RuntimeError: section .text.fn_081ceac8 empty/not found in object**

**This table is PARTIAL — the run aborted.**

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
