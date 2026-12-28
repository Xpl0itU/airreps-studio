# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081e4fc8 | C-semantic | C-semantic, 103, 1/1, 288 | C-semantic, 103, 1/1, 280 | -8 | keep |
| 0x082d4914 | C-semantic | C-semantic, 22, 1/1, 180 | C-semantic, 22, 1/1, 140 | -40 | keep |
| 0x0823ed18 | C-semantic | C-semantic, 114, 10/10, 304 | C-semantic, 114, 10/10, 296 | -8 | keep |
| 0x082b0c40 | C-semantic | C-semantic, 36, 12/12, 264 | C-semantic, 36, 12/12, 224 | -40 | keep |
| 0x082de19c | C-semantic | C-semantic, 38, 3/3, 272 | C-semantic, 38, 3/3, 236 | -36 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
