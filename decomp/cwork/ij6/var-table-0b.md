# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08212870 | C-semantic | C-semantic, 103, 5/5, 84 | C-semantic, 103, 5/5, 56 | -28 | keep |
| 0x08249534 | C-semantic | C-semantic, 103, 6/6, 136 | C-semantic, 103, 6/6, 84 | -52 | keep |
| 0x08239004 | C-semantic | C-semantic, 21, 3/3, 94 | C-semantic, 21, 3/3, 50 | -44 | keep |
| 0x081ce3d8 | C-semantic | C-semantic, 103, 3/3, 128 | C-semantic, 103, 3/3, 96 | -32 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
