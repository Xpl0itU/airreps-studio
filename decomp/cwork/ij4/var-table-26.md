# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0834ab7c | C-semantic | C-semantic, 35, 3/3, 130 | C-semantic, 35, 3/3, 122 | -8 | keep |
| 0x082b09b8 | C-semantic | C-semantic, 28, 1/1, 76 | C-semantic, 28, 1/1, 44 | -32 | keep |
| 0x081fcb3c | C-semantic | C-semantic, 35, 9/9, 100 | C-semantic, 35, 9/9, 56 | -44 | keep |
| 0x082a7b70 | C-semantic | C-semantic, 36, 4/4, 114 | C-semantic, 36, 4/4, 72 | -42 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
