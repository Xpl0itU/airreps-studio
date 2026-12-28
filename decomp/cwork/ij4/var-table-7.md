# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081e7abc | C-semantic | C-semantic, 63, 10/10, 220 | C-semantic, 63, 10/10, 216 | -4 | keep |
| 0x081fdbc8 | C-semantic | C-semantic, 103, 7/7, 256 | C-semantic, 103, 7/7, 260 | 4 | discard |
| 0x082cac18 | C-semantic | C-semantic, 79, 13/13, 296 | C-semantic, 79, 13/13, 292 | -4 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
