# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082b4a98 | C-semantic | C-semantic, 29, 3/3, 106 | C-semantic, 29, 3/3, 68 | -38 | keep |
| 0x08209d9c | C-semantic | C-semantic, 31, 10/10, 104 | C-semantic, 31, 10/10, 64 | -40 | keep |
| 0x082b8f64 | C-semantic | C-semantic, 21, 1/1, 114 | C-semantic, 21, 1/1, 84 | -30 | keep |
| 0x081faf6c | C-semantic | C-semantic, 113, 3/3, 108 | C-semantic, 113, 3/3, 100 | -8 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
