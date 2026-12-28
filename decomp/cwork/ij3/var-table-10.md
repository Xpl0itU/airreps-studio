# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0828b230 | C-semantic | C-semantic, 79, 1/1, 128 | C-semantic, 79, 1/1, 124 | -4 | keep |
| 0x0820e3c4 | C-semantic | C-semantic, 103, 8/8, 152 | C-semantic, 103, 8/8, 104 | -48 | keep |
| 0x081f470c | C-semantic | C-semantic, 104, 5/5, 136 | C-semantic, 104, 5/5, 80 | -56 | keep |
| 0x083441e4 | C-semantic | C-semantic, 35, 4/4, 112 | FAIL, 0, 0/4, 68 | -44 | discard |
| 0x08230c26 | C-semantic | C-semantic, 7, 4/4, 118 | C-semantic, 7, 4/4, 56 | -62 | keep |
| 0x081d7508 | C-semantic | C-semantic, 28, 1/1, 92 | C-semantic, 28, 1/1, 60 | -32 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
