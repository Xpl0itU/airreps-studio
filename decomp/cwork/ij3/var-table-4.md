# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08296b54 | C-semantic | C-semantic, 103, 7/7, 136 | C-semantic, 103, 7/7, 96 | -40 | keep |
| 0x08264bd4 | C-semantic | C-semantic, 36, 4/4, 128 | C-semantic, 36, 4/4, 92 | -36 | keep |
| 0x0827ab5c | C-semantic | C-semantic, 82, 5/5, 144 | C-semantic, 82, 5/5, 132 | -12 | keep |
| 0x08364908 | C-semantic | C-semantic, 35, 1/1, 132 | FAIL, 0, 0/1, 44 | -88 | discard |
| 0x081d5808 | C-semantic | C-semantic, 47, 5/5, 148 | C-semantic, 47, 5/5, 124 | -24 | keep |
| 0x082596a4 | C-semantic | C-semantic, 89, 6/6, 152 | C-semantic, 89, 6/6, 116 | -36 | keep |
| 0x08303694 | C-semantic | C-semantic, 35, 1/1, 124 | C-semantic, 35, 1/1, 96 | -28 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
