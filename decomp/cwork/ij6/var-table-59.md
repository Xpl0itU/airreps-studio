# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081e9a28 | C-semantic | C-semantic, 36, 7/7, 152 | C-semantic, 36, 7/7, 108 | -44 | keep |
| 0x081f42fc | C-semantic | C-semantic, 79, 3/3, 96 | C-semantic, 79, 3/3, 96 | 0 | no-change |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
