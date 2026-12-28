# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08364a60 | C-semantic | C-semantic, 35, 7/7, 300 | FAIL, 22, 7/7, 208 | -92 | discard |
| 0x081e0f5c | C-semantic | C-semantic, 103, 8/8, 232 | C-semantic, 103, 8/8, 188 | -44 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
