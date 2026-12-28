# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082cab84 | C-semantic | C-semantic, 29, 1/1, 72 | C-semantic, 29, 1/1, 42 | -30 | keep |
| 0x082434b8 | C-semantic | C-semantic, 35, 3/3, 94 | C-semantic, 35, 3/3, 88 | -6 | keep |
| 0x081fb3b6 | C-semantic | C-semantic, 35, 1/1, 88 | C-semantic, 35, 1/1, 82 | -6 | keep |
| 0x08245604 | C-semantic | C-semantic, 28, 1/1, 100 | C-semantic, 28, 1/1, 46 | -54 | keep |
| 0x081cb26c | C-semantic | C-semantic, 103, 6/6, 176 | C-semantic, 103, 6/6, 164 | -12 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
