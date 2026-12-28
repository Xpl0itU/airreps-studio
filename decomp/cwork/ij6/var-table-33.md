# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082c3e58 | C-semantic | C-semantic, 34, 6/6, 110 | FAIL, 0, 0/6, 66 | -44 | discard |
| 0x0820c2a0 | C-semantic | C-semantic, 79, 7/7, 124 | C-semantic, 79, 7/7, 116 | -8 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
