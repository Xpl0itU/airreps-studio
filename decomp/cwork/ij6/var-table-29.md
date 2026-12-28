# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082482a4 | C-semantic | C-semantic, 113, 6/6, 116 | C-semantic, 113, 6/6, 108 | -8 | keep |
| 0x081f7434 | C-semantic | C-semantic, 89, 5/5, 88 | C-semantic, 89, 5/5, 84 | -4 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
