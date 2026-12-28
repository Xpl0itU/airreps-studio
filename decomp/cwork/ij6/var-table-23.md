# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082e025c | C-semantic | C-semantic, 28, 8/8, 148 | C-semantic, 28, 8/8, 120 | -28 | keep |
| 0x081e1c54 | C-semantic | C-semantic, 93, 8/8, 208 | FAIL, 90, 5/8, 200 | -8 | discard |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
