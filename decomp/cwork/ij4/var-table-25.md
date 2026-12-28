# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082b5b2c | C-semantic | C-semantic, 35, 7/7, 108 | C-semantic, 35, 7/7, 72 | -36 | keep |
| 0x082b8a94 | C-semantic | C-semantic, 79, 7/7, 116 | C-semantic, 79, 7/7, 72 | -44 | keep |
| 0x082045e0 | C-semantic | C-semantic, 103, 7/7, 152 | C-semantic, 103, 7/7, 120 | -32 | keep |
| 0x082abfb8 | C-semantic | C-semantic, 35, 3/3, 86 | C-semantic, 35, 3/3, 46 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
