# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0829bba0 | C-semantic | C-semantic, 35, 3/3, 142 | C-semantic, 35, 3/3, 102 | -40 | keep |
| 0x08286384 | C-semantic | C-semantic, 103, 12/12, 136 | C-semantic, 103, 12/12, 76 | -60 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
