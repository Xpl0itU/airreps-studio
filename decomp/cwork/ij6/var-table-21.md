# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081eb8d0 | C-semantic | C-semantic, 80, 12/12, 260 | C-semantic, 80, 12/12, 200 | -60 | keep |
| 0x082200bc | C-semantic | C-semantic, 58, 9/9, 360 | FAIL, 54, 8/9, 268 | -92 | discard |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
