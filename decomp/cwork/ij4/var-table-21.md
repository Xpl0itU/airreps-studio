# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0829ed10 | C-semantic | C-semantic, 82, 6/6, 152 | C-semantic, 82, 6/6, 108 | -44 | keep |
| 0x0825a4d0 | C-semantic | C-semantic, 103, 1/1, 88 | C-semantic, 103, 1/1, 84 | -4 | keep |
| 0x082a9d28 | C-semantic | C-semantic, 36, 4/4, 136 | C-semantic, 36, 4/4, 92 | -44 | keep |
| 0x08361c0c | C-semantic | C-semantic, 29, 1/1, 116 | C-semantic, 29, 1/1, 80 | -36 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
