# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0821c0a4 | C-semantic | C-semantic, 105, 8/8, 268 | C-semantic, 105, 8/8, 232 | -36 | keep |
| 0x081d029c | C-semantic | C-semantic, 35, 7/7, 180 | C-semantic, 35, 7/7, 180 | 0 | no-change |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
