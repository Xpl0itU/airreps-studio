# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0827b2cc | C-semantic | C-semantic, 28, 5/5, 152 | C-semantic, 28, 5/5, 136 | -16 | keep |
| 0x08307bb8 | C-semantic | C-semantic, 22, 5/5, 88 | C-semantic, 22, 5/5, 48 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
