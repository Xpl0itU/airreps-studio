# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082dc4ec | C-semantic | C-semantic, 22, 10/10, 348 | C-semantic, 22, 10/10, 280 | -68 | keep |
| 0x082edba0 | C-semantic | C-semantic, 35, 4/4, 394 | C-semantic, 35, 4/4, 282 | -112 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
