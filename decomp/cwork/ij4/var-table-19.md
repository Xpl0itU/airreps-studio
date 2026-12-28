# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082704d0 | C-semantic | C-semantic, 103, 4/4, 108 | C-semantic, 103, 4/4, 108 | 0 | no-change |
| 0x082bb9d0 | C-semantic | C-semantic, 37, 6/6, 98 | C-semantic, 37, 6/6, 70 | -28 | keep |
| 0x08218f68 | C-semantic | C-semantic, 36, 8/8, 144 | C-semantic, 36, 8/8, 128 | -16 | keep |
| 0x081f46e4 | C-semantic | C-semantic, 35, 6/6, 90 | C-semantic, 35, 6/6, 56 | -34 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
