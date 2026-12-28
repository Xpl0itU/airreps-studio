# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082b30e2 | C-semantic | C-semantic, 22, 4/4, 124 | C-semantic, 22, 4/4, 90 | -34 | keep |
| 0x081ddc9c | C-semantic | C-semantic, 35, 5/5, 98 | C-semantic, 35, 5/5, 58 | -40 | keep |
| 0x08255fd8 | C-semantic | C-semantic, 87, 5/5, 136 | C-semantic, 87, 5/5, 88 | -48 | keep |
| 0x0829cbf8 | C-semantic | C-semantic, 29, 3/3, 140 | C-semantic, 29, 3/3, 104 | -36 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
