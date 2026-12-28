# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0829bc94 | C-semantic | C-semantic, 35, 3/3, 82 | C-semantic, 35, 3/3, 46 | -36 | keep |
| 0x082217cc | C-semantic | C-semantic, 113, 7/7, 192 | C-semantic, 113, 7/7, 140 | -52 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
