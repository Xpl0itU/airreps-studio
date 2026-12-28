# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081dc49c | C-semantic | C-semantic, 104, 5/5, 192 | C-semantic, 104, 5/5, 140 | -52 | keep |
| 0x0827185c | C-semantic | C-semantic, 103, 3/3, 188 | C-semantic, 103, 3/3, 176 | -12 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
