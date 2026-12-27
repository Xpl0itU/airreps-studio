# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082201ac | C-semantic | C-semantic, 8, 8/8, 324 | C-semantic, 8, 8/8, 220 | -104 | keep |
| 0x08361ab4 | C-semantic | C-semantic, 15, 1/1, 208 | C-semantic, 15, 1/1, 180 | -28 | keep |
| 0x08365cf4 | C-semantic | C-semantic, 73, 8/8, 208 | C-semantic, 73, 8/8, 156 | -52 | keep |
| 0x08297400 | C-semantic | C-semantic, 35, 6/6, 188 | FAIL, 34, 6/6, 144 | -44 | discard |
| 0x083616c0 | C-semantic | C-semantic, 29, 5/5, 178 | C-semantic, 29, 5/5, 156 | -22 | keep |
| 0x08220810 | C-semantic | C-semantic, 105, 10/10, 340 | C-semantic, 105, 10/10, 308 | -32 | keep |
| 0x08209fbc | C-semantic | C-semantic, 114, 15/15, 360 | C-semantic, 114, 15/15, 316 | -44 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
