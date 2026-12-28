# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082e64b4 | C-semantic | C-semantic, 45, 4/4, 124 | C-semantic, 45, 4/4, 84 | -40 | keep |
| 0x082be1cc | C-semantic | C-semantic, 36, 3/3, 66 | C-semantic, 36, 3/3, 36 | -30 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
