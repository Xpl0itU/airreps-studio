# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0820e358 | C-semantic | C-semantic, 105, 13/13, 164 | FAIL, 102, 6/13, 132 | -32 | discard |
| 0x08262a68 | C-semantic | C-semantic, 80, 4/4, 124 | C-semantic, 80, 4/4, 68 | -56 | keep |
| 0x08294bc0 | C-semantic | C-semantic, 79, 1/1, 108 | C-semantic, 79, 1/1, 104 | -4 | keep |
| 0x08256e44 | C-semantic | C-semantic, 28, 1/1, 112 | C-semantic, 28, 1/1, 80 | -32 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
