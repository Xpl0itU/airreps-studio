# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081fb48a | C-semantic | C-semantic, 22, 6/6, 416 | C-semantic, 22, 6/6, 398 | -18 | keep |
| 0x083610fc | C-semantic | C-semantic, 8, 1/1, 326 | C-semantic, 8, 1/1, 294 | -32 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
