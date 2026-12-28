# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082c0948 | C-semantic | C-semantic, 21, 25/25, 240 | C-semantic, 21, 25/25, 208 | -32 | keep |
| 0x082bef30 | C-semantic | C-semantic, 87, 9/9, 220 | C-semantic, 87, 9/9, 172 | -48 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
