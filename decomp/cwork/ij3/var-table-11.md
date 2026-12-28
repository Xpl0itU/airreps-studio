# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0825fa00 | C-semantic | C-semantic, 128, 10/10, 180 | C-semantic, 128, 10/10, 144 | -36 | keep |
| 0x082a56b0 | C-semantic | C-semantic, 36, 4/4, 108 | C-semantic, 36, 4/4, 72 | -36 | keep |
| 0x0835e978 | C-semantic | C-semantic, 28, 5/5, 112 | C-semantic, 28, 5/5, 68 | -44 | keep |
| 0x0820c460 | C-semantic | C-semantic, 106, 8/8, 148 | FAIL, 103, 5/8, 124 | -24 | discard |
| 0x0827abbc | C-semantic | C-semantic, 82, 3/3, 120 | C-semantic, 82, 3/3, 108 | -12 | keep |
| 0x081f67d4 | C-semantic | C-semantic, 41, 6/6, 156 | C-semantic, 41, 6/6, 140 | -16 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
