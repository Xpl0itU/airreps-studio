# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082d42b0 | C-semantic | C-semantic, 29, 9/9, 232 | C-semantic, 29, 9/9, 188 | -44 | keep |
| 0x082dfc2c | C-semantic | C-semantic, 29, 5/5, 180 | C-semantic, 29, 5/5, 144 | -36 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
