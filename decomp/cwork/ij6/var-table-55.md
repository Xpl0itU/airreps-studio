# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0820e4d8 | C-semantic | C-semantic, 28, 8/8, 112 | C-semantic, 28, 8/8, 96 | -16 | keep |
| 0x08212a14 | C-semantic | C-semantic, 87, 7/7, 120 | C-semantic, 87, 7/7, 84 | -36 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
