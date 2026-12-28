# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082e28c4 | C-semantic | C-semantic, 28, 7/7, 104 | C-semantic, 28, 7/7, 70 | -34 | keep |
| 0x081f9894 | C-semantic | C-semantic, 36, 12/12, 148 | C-semantic, 36, 12/12, 108 | -40 | keep |
| 0x08233574 | C-semantic | C-semantic, 35, 4/4, 108 | C-semantic, 35, 4/4, 64 | -44 | keep |
| 0x082aeb40 | C-semantic | C-semantic, 80, 9/9, 80 | C-semantic, 80, 9/9, 28 | -52 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
