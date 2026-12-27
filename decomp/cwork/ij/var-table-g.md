# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08294340 | C-semantic | C-semantic, 79, 1/1, 88 | C-semantic, 79, 1/1, 60 | -28 | keep |
| 0x082a5d48 | C-semantic | C-semantic, 44, 10/10, 196 | C-semantic, 44, 10/10, 132 | -64 | keep |
| 0x082a13e4 | C-semantic | C-semantic, 30, 8/8, 162 | C-semantic, 30, 8/8, 114 | -48 | keep |
| 0x0827923c | C-semantic | C-semantic, 79, 5/5, 140 | C-semantic, 79, 5/5, 108 | -32 | keep |
| 0x081ceac8 | C-semantic | C-semantic, 91, 5/5, 104 | C-semantic, 91, 5/5, 64 | -40 | keep |
| 0x0824b828 | C-semantic | C-semantic, 103, 1/1, 88 | C-semantic, 103, 1/1, 80 | -8 | keep |
| 0x082ce82c | C-semantic | C-semantic, 79, 13/13, 324 | C-semantic, 79, 13/13, 280 | -44 | keep |
| 0x08238dbc | C-semantic | C-semantic, 21, 5/5, 244 | C-semantic, 21, 5/5, 212 | -32 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
