# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0822a510 | C-semantic | C-semantic, 82, 4/4, 104 | C-semantic, 82, 4/4, 100 | -4 | keep |
| 0x081fed14 | C-semantic | C-semantic, 88, 8/8, 156 | FAIL, 1, 5/8, 160 | 4 | discard |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
