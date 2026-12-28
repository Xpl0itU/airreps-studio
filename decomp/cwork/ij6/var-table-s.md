# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082a9cf8 | C-semantic | C-semantic, 36, 4/4, 98 | C-semantic, 36, 4/4, 60 | -38 | keep |
| 0x081fcaa4 | C-semantic | C-semantic, 122, 5/5, 144 | C-semantic, 122, 5/5, 92 | -52 | keep |
| 0x08236466 | C-semantic | C-semantic, 28, 7/7, 104 | C-semantic, 28, 7/7, 76 | -28 | keep |
| 0x082b19cc | C-semantic | C-semantic, 28, 6/6, 112 | C-semantic, 28, 6/6, 80 | -32 | keep |
| 0x08212aac | C-semantic | C-semantic, 98, 9/9, 148 | C-semantic, 98, 9/9, 148 | 0 | no-change |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
