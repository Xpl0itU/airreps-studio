# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082edc68 | C-semantic | C-semantic, 35, 1/1, 100 | FAIL, 7, 1/1, 64 | -36 | discard |
| 0x082b1214 | C-semantic | C-semantic, 87, 8/8, 144 | C-semantic, 87, 8/8, 140 | -4 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
