# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0825e8fc | C-semantic | C-semantic, 89, 5/5, 116 | C-semantic, 89, 5/5, 76 | -40 | keep |
| 0x082cacec | C-semantic | C-semantic, 79, 9/9, 136 | C-semantic, 79, 9/9, 96 | -40 | keep |
| 0x082dcd38 | C-semantic | C-semantic, 35, 1/1, 144 | FAIL, 28, 1/1, 108 | -36 | discard |
| 0x08294ecc | C-semantic | C-semantic, 104, 4/4, 84 | C-semantic, 104, 4/4, 52 | -32 | keep |
| 0x0829f638 | C-semantic | C-semantic, 89, 5/5, 128 | C-semantic, 89, 5/5, 88 | -40 | keep |
| 0x08223954 | C-semantic | C-semantic, 37, 5/5, 132 | C-semantic, 37, 5/5, 126 | -6 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
