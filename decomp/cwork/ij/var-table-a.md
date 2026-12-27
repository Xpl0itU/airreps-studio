# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0821e0c0 | C-semantic | C-semantic, 103, 1/1, 88 | C-semantic, 103, 1/1, 60 | -28 | keep |
| 0x082790e8 | C-semantic | C-semantic, 50, 10/10, 152 | FAIL, 49, 9/10, 108 | -44 | discard |
| 0x082eb60e | C-semantic | C-semantic, 35, 3/3, 116 | C-semantic, 35, 3/3, 58 | -58 | keep |
| 0x082091d8 | C-semantic | C-semantic, 80, 3/3, 92 | C-semantic, 80, 3/3, 60 | -32 | keep |
| 0x083635d8 | C-semantic | C-semantic, 35, 1/1, 100 | C-semantic, 35, 1/1, 64 | -36 | keep |
| 0x082075e8 | C-semantic | C-semantic, 79, 5/5, 152 | C-semantic, 79, 5/5, 120 | -32 | keep |
| 0x082afe70 | C-semantic | C-semantic, 7, 6/6, 126 | C-semantic, 7, 6/6, 96 | -30 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
