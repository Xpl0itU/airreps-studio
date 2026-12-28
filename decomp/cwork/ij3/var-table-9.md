# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08236162 | C-semantic | C-semantic, 35, 4/4, 122 | C-semantic, 35, 4/4, 128 | 6 | discard |
| 0x08364e20 | C-semantic | C-semantic, 35, 3/3, 102 | C-semantic, 35, 3/3, 62 | -40 | keep |
| 0x082de130 | C-semantic | C-semantic, 29, 1/1, 112 | C-semantic, 29, 1/1, 80 | -32 | keep |
| 0x082097c8 | C-semantic | C-semantic, 103, 6/6, 108 | C-semantic, 103, 6/6, 72 | -36 | keep |
| 0x082b7c4c | C-semantic | C-semantic, 28, 4/4, 74 | C-semantic, 28, 4/4, 44 | -30 | keep |
| 0x081cf78c | C-semantic | C-semantic, 29, 1/1, 112 | C-semantic, 29, 1/1, 80 | -32 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
