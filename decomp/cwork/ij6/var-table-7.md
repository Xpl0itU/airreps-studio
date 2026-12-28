# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0829c410 | C-semantic | C-semantic, 36, 5/5, 260 | C-semantic, 36, 5/5, 216 | -44 | keep |
| 0x082a1248 | C-semantic | C-semantic, 14, 1/1, 160 | C-semantic, 14, 1/1, 124 | -36 | keep |
| 0x082ceac8 | C-semantic | C-semantic, 79, 14/14, 308 | C-semantic, 79, 14/14, 260 | -48 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
