# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0835e26c | C-semantic | C-semantic, 45, 3/3, 100 | C-semantic, 45, 3/3, 100 | 0 | no-change |
| 0x08233368 | C-semantic | C-semantic, 12, 7/7, 120 | C-semantic, 12, 7/7, 112 | -8 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
