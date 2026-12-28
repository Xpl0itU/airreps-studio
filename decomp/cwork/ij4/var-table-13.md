# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0820e358 | C-semantic | C-semantic, 105, 13/13, 164 | C-semantic, 105, 13/13, 112 | -52 | keep |
| 0x081e7d04 | C-semantic | C-semantic, 40, 8/8, 136 | C-semantic, 40, 8/8, 96 | -40 | keep |
| 0x081f41bc | C-semantic | C-semantic, 97, 6/6, 100 | C-semantic, 97, 6/6, 56 | -44 | keep |
| 0x082131d4 | C-semantic | C-semantic, 113, 6/6, 124 | C-semantic, 113, 6/6, 80 | -44 | keep |
| 0x082e8c66 | C-semantic | C-semantic, 7, 4/4, 92 | C-semantic, 7, 4/4, 38 | -54 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
