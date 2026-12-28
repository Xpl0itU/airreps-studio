# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082ba988 | C-semantic | C-semantic, 28, 1/1, 140 | C-semantic, 28, 1/1, 112 | -28 | keep |
| 0x08358b58 | C-semantic | C-semantic, 36, 4/4, 94 | C-semantic, 36, 4/4, 56 | -38 | keep |
| 0x082d4e24 | C-semantic | C-semantic, 36, 8/8, 88 | C-semantic, 36, 8/8, 50 | -38 | keep |
| 0x0829f4e8 | C-semantic | C-semantic, 101, 10/10, 188 | C-semantic, 101, 10/10, 148 | -40 | keep |
| 0x0833d9ee | C-semantic | C-semantic, 32, 6/6, 80 | C-semantic, 32, 6/6, 46 | -34 | keep |
| 0x082f7d78 | C-semantic | C-semantic, 35, 3/3, 108 | C-semantic, 35, 3/3, 96 | -12 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
