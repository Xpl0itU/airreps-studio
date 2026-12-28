# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082e3c5c | C-semantic | C-semantic, 28, 11/11, 452 | C-semantic, 28, 11/11, 404 | -48 | keep |
| 0x081d6164 | C-semantic | C-semantic, 47, 5/5, 448 | C-semantic, 47, 5/5, 408 | -40 | keep |
| 0x082990e8 | C-semantic | C-semantic, 35, 3/3, 452 | C-semantic, 35, 3/3, 416 | -36 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
