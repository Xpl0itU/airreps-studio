# fw-opt iteration table

**RUN ABORTED (partial table): driver failed for 0x081fafec:            ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^ |   File "/home/hatch/workspace/airreps/fork-rewrite/decomp/cwork/tools/ft_formed.py", line 1870, in _link_extract |     raise RuntimeError( | RuntimeError: section .text.fn_081fafec empty after VMA link**

**This table is PARTIAL — the run aborted.**

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081ece72 | C-byte | C-byte, 35, 1/1, 4 | — | — | — |
| 0x081ed034 | C-byte | C-byte, 35, 1/1, 14 | — | — | — |
| 0x081ed064 | C-byte | C-byte, 35, 3/3, 6 | — | — | — |
| 0x081f6c96 | C-byte | C-byte, 28, 3/3, 8 | — | — | — |
| 0x081f70b0 | C-byte | C-byte, 28, 3/3, 8 | — | — | — |
| 0x081fae88 | C-byte | C-byte, 35, 1/1, 4 | — | — | — |
| 0x081fae90 | C-byte | C-byte, 35, 1/1, 2 | — | — | — |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
