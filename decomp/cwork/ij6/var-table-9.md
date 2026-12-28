# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082d42b0 | C-semantic | C-semantic, 29, 9/9, 232 | FAIL, 0, 0/9, 120 | -112 | discard |
| 0x082dfc2c | C-semantic | C-semantic, 29, 5/5, 180 | FAIL, 0, 0/5, 88 | -92 | discard |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
