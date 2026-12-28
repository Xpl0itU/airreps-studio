# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0820c6c8 | C-semantic | C-semantic, 106, 8/8, 184 | C-semantic, 106, 8/8, 168 | -16 | keep |
| 0x0833cd94 | C-semantic | C-semantic, 51, 5/5, 264 | FAIL, 0, 0/5, 220 | -44 | discard |
| 0x0836382c | C-semantic | C-semantic, 28, 1/1, 216 | C-semantic, 28, 1/1, 188 | -28 | keep |
| 0x082433ca | C-semantic | C-semantic, 35, 7/7, 170 | C-semantic, 35, 7/7, 160 | -10 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
