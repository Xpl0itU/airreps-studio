# fw-opt iteration table

**RUN ABORTED (partial table): 0x08296b54: read variant: No such file or directory (os error 2)**

**This table is PARTIAL — the run aborted.**

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0833a06c | C-semantic | C-semantic, 35, 15/15, 252 | C-semantic, 35, 15/15, 248 | -4 | keep |
| 0x08266a08 | C-semantic | C-semantic, 113, 6/6, 124 | C-semantic, 113, 6/6, 120 | -4 | keep |
| 0x0821abdc | C-semantic | C-semantic, 35, 7/7, 152 | C-semantic, 35, 7/7, 92 | -60 | keep |
| 0x081ff6d4 | C-semantic | C-semantic, 104, 10/10, 168 | C-semantic, 104, 10/10, 152 | -16 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
