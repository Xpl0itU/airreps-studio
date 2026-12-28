# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08358914 | C-semantic | C-semantic, 103, 6/6, 364 | C-semantic, 103, 6/6, 312 | -52 | keep |
| 0x081f5ee8 | C-semantic | C-semantic, 36, 7/7, 160 | C-semantic, 36, 7/7, 142 | -18 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
