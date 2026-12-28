# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082a32d0 | C-semantic | C-semantic, 28, 3/3, 104 | C-semantic, 28, 3/3, 72 | -32 | keep |
| 0x082aeae2 | C-semantic | C-semantic, 35, 11/11, 152 | C-semantic, 35, 11/11, 110 | -42 | keep |
| 0x082476bc | C-semantic | C-semantic, 30, 6/6, 132 | C-semantic, 30, 6/6, 92 | -40 | keep |
| 0x0823ba54 | C-semantic | C-semantic, 36, 3/3, 152 | C-semantic, 36, 3/3, 148 | -4 | keep |
| 0x082b3e56 | C-semantic | C-semantic, 21, 1/1, 88 | C-semantic, 21, 1/1, 58 | -30 | keep |
| 0x0834460e | C-semantic | C-semantic, 36, 8/8, 84 | C-semantic, 36, 8/8, 50 | -34 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
