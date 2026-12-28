# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08272d8c | C-semantic | C-semantic, 113, 3/3, 84 | C-semantic, 113, 3/3, 44 | -40 | keep |
| 0x08262a18 | C-semantic | C-semantic, 103, 5/5, 124 | C-semantic, 103, 5/5, 116 | -8 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
