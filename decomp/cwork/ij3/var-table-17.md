# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082e46d8 | C-semantic | C-semantic, 30, 9/9, 120 | FAIL, 27, 7/9, 50 | -70 | discard |
| 0x0829cfa8 | C-semantic | C-semantic, 35, 3/3, 120 | C-semantic, 35, 3/3, 76 | -44 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
