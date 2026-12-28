# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0827cfa4 | C-semantic | C-semantic, 81, 4/4, 104 | C-semantic, 81, 4/4, 60 | -44 | keep |
| 0x081e5518 | C-semantic | C-semantic, 103, 3/3, 100 | C-semantic, 103, 3/3, 68 | -32 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
