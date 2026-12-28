# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081e180c | C-semantic | C-semantic, 79, 6/6, 260 | FAIL, 0, 0/6, 236 | -24 | discard |
| 0x08346f10 | C-semantic | C-semantic, 88, 8/8, 192 | C-semantic, 88, 8/8, 136 | -56 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
