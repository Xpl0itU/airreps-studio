# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082cf5e8 | C-semantic | C-semantic, 35, 3/3, 104 | C-semantic, 35, 3/3, 58 | -46 | keep |
| 0x08230bc2 | C-semantic | C-semantic, 30, 9/9, 78 | C-semantic, 30, 9/9, 48 | -30 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
