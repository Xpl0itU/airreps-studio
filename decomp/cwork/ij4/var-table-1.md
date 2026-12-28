# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081d26bc | C-semantic | C-semantic, 134, 12/12, 584 | C-semantic, 134, 12/12, 592 | 8 | discard |
| 0x083536a4 | C-semantic | C-semantic, 72, 5/5, 484 | C-semantic, 72, 5/5, 412 | -72 | keep |
| 0x081e5678 | C-semantic | C-semantic, 103, 6/6, 420 | C-semantic, 103, 6/6, 416 | -4 | keep |
| 0x082110e0 | C-semantic | C-semantic, 103, 5/5, 196 | C-semantic, 103, 5/5, 184 | -12 | keep |
| 0x082369f8 | C-semantic | C-semantic, 103, 4/4, 152 | C-semantic, 103, 4/4, 148 | -4 | keep |
| 0x08210f54 | C-semantic | C-semantic, 80, 6/6, 168 | C-semantic, 80, 6/6, 164 | -4 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
