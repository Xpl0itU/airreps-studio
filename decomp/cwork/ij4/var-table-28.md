# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08364062 | C-semantic | C-semantic, 35, 9/9, 84 | C-semantic, 35, 9/9, 56 | -28 | keep |
| 0x082864c4 | C-semantic | C-semantic, 21, 1/1, 98 | C-semantic, 21, 1/1, 54 | -44 | keep |
| 0x0827b290 | C-semantic | C-semantic, 35, 3/3, 112 | C-semantic, 35, 3/3, 96 | -16 | keep |
| 0x082cab84 | C-semantic | C-semantic, 29, 1/1, 72 | FAIL, 28, 1/1, 38 | -34 | discard |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
