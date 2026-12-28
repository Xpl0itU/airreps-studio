# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082b17f0 | C-semantic | C-semantic, 35, 1/1, 84 | C-semantic, 35, 1/1, 48 | -36 | keep |
| 0x082d52e8 | C-semantic | C-semantic, 35, 1/1, 108 | C-semantic, 35, 1/1, 76 | -32 | keep |
| 0x0836258c | C-semantic | C-semantic, 35, 3/3, 124 | C-semantic, 35, 3/3, 84 | -40 | keep |
| 0x08271cdc | C-semantic | C-semantic, 103, 1/1, 136 | C-semantic, 103, 1/1, 132 | -4 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
