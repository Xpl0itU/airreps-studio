# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081f0f5c | C-semantic | C-semantic, 36, 8/8, 80 | FAIL, 32, 5/8, 36 | -44 | discard |
| 0x08270510 | C-semantic | C-semantic, 103, 1/1, 92 | C-semantic, 103, 1/1, 88 | -4 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
