# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082cb394 | C-semantic | C-semantic, 87, 15/15, 340 | C-semantic, 87, 15/15, 288 | -52 | keep |
| 0x082e651c | C-semantic | C-semantic, 10, 8/8, 204 | C-semantic, 10, 8/8, 198 | -6 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
