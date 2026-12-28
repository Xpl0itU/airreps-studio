# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081d7498 | C-semantic | C-semantic, 104, 9/9, 176 | C-semantic, 104, 9/9, 96 | -80 | keep |
| 0x08209808 | C-semantic | C-semantic, 133, 13/13, 184 | C-semantic, 133, 13/13, 136 | -48 | keep |
| 0x0820e03c | C-semantic | C-semantic, 80, 8/8, 192 | C-semantic, 80, 8/8, 180 | -12 | keep |
| 0x082976ac | C-semantic | C-semantic, 123, 9/9, 216 | C-semantic, 123, 9/9, 176 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
