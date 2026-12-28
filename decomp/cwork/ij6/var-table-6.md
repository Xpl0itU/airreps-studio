# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082dc7b8 | C-semantic | C-semantic, 131, 17/17, 432 | C-semantic, 131, 17/17, 380 | -52 | keep |
| 0x082477d8 | C-semantic | C-semantic, 103, 1/1, 560 | C-semantic, 103, 1/1, 560 | 0 | no-change |
| 0x0829b2b0 | C-semantic | C-semantic, 36, 3/3, 532 | FAIL, 0, 0/3, 496 | -36 | discard |
| 0x08363344 | C-semantic | C-semantic, 29, 9/9, 174 | C-semantic, 29, 9/9, 132 | -42 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
