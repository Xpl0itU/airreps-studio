# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082f7fec | C-semantic | C-semantic, 28, 12/12, 224 | C-semantic, 28, 12/12, 208 | -16 | keep |
| 0x081dece0 | C-semantic | C-semantic, 35, 1/1, 288 | C-semantic, 35, 1/1, 168 | -120 | keep |
| 0x0833cd94 | C-semantic | C-semantic, 51, 5/5, 264 | FAIL, 0, 0/5, 220 | -44 | discard |
| 0x0820c6c8 | C-semantic | C-semantic, 106, 8/8, 184 | FAIL, 103, 5/8, 160 | -24 | discard |
| 0x0823920c | C-semantic | C-semantic, 29, 8/8, 144 | C-semantic, 29, 8/8, 140 | -4 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
