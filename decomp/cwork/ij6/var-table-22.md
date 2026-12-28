# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08279bac | C-semantic | C-semantic, 31, 15/15, 188 | C-semantic, 31, 15/15, 164 | -24 | keep |
| 0x0829ec98 | C-semantic | C-semantic, 31, 9/9, 196 | C-semantic, 31, 9/9, 168 | -28 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
