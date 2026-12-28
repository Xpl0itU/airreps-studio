# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081d6a90 | C-semantic | C-semantic, 35, 1/1, 314 | C-semantic, 35, 1/1, 276 | -38 | keep |
| 0x08251c2c | C-semantic | C-semantic, 79, 4/4, 176 | C-semantic, 79, 4/4, 172 | -4 | keep |
| 0x0835b994 | C-semantic | C-semantic, 35, 1/1, 264 | C-semantic, 35, 1/1, 232 | -32 | keep |
| 0x08355214 | C-semantic | C-semantic, 35, 5/5, 216 | C-semantic, 35, 5/5, 180 | -36 | keep |
| 0x08257b20 | C-semantic | C-semantic, 83, 8/8, 268 | C-semantic, 83, 8/8, 260 | -8 | keep |
| 0x082b8adc | C-semantic | C-semantic, 96, 13/13, 328 | C-semantic, 96, 13/13, 280 | -48 | keep |
| 0x081dd528 | C-semantic | C-semantic, 80, 9/9, 384 | C-semantic, 80, 9/9, 384 | 0 | no-change |
| 0x0821c274 | C-semantic | C-semantic, 29, 7/7, 180 | C-semantic, 29, 7/7, 176 | -4 | keep |
| 0x08274d3c | C-semantic | C-semantic, 113, 10/10, 240 | C-semantic, 113, 10/10, 236 | -4 | keep |
| 0x082156e4 | C-semantic | C-semantic, 82, 6/6, 308 | C-semantic, 82, 6/6, 292 | -16 | keep |
| 0x082ade88 | C-semantic | C-semantic, 35, 1/1, 180 | C-semantic, 35, 1/1, 136 | -44 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
