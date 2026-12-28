# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082e6484 | C-semantic | C-semantic, 35, 1/1, 96 | C-semantic, 35, 1/1, 64 | -32 | keep |
| 0x08363fa4 | C-semantic | C-semantic, 47, 5/5, 116 | C-semantic, 47, 5/5, 68 | -48 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
