# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082ddbc4 | C-semantic | C-semantic, 45, 8/8, 108 | C-semantic, 45, 8/8, 60 | -48 | keep |
| 0x0823321c | C-semantic | C-semantic, 35, 1/1, 108 | C-semantic, 35, 1/1, 96 | -12 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
