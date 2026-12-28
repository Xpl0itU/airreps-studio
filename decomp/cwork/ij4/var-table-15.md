# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082a026c | C-semantic | C-semantic, 29, 4/4, 176 | C-semantic, 29, 4/4, 136 | -40 | keep |
| 0x0826369c | C-semantic | C-semantic, 123, 4/4, 116 | C-semantic, 123, 4/4, 68 | -48 | keep |
| 0x082821ec | C-semantic | C-semantic, 35, 9/9, 136 | C-semantic, 35, 9/9, 100 | -36 | keep |
| 0x0835c4fc | C-semantic | C-semantic, 35, 1/1, 120 | C-semantic, 35, 1/1, 84 | -36 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
