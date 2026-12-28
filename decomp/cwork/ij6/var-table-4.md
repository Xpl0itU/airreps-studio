# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08265ce4 | C-semantic | C-semantic, 80, 4/4, 108 | C-semantic, 80, 4/4, 36 | -72 | keep |
| 0x081d075a | C-semantic | C-semantic, 35, 1/1, 92 | C-semantic, 35, 1/1, 76 | -16 | keep |
| 0x081dd9d4 | C-semantic | C-semantic, 35, 1/1, 158 | C-semantic, 35, 1/1, 154 | -4 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
