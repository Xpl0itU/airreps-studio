# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082a6dc4 | C-semantic | C-semantic, 104, 4/4, 128 | C-semantic, 104, 4/4, 92 | -36 | keep |
| 0x082076b8 | C-semantic | C-semantic, 80, 4/4, 108 | C-semantic, 80, 4/4, 68 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
