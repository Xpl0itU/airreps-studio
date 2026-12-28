# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08204fc4 | C-semantic | C-semantic, 122, 5/5, 300 | C-semantic, 122, 5/5, 252 | -48 | keep |
| 0x08279960 | C-semantic | C-semantic, 29, 13/13, 316 | C-semantic, 29, 13/13, 264 | -52 | keep |
| 0x08363000 | C-semantic | C-semantic, 22, 3/3, 320 | C-semantic, 22, 3/3, 276 | -44 | keep |
| 0x08233944 | C-semantic | C-semantic, 87, 7/7, 204 | C-semantic, 87, 7/7, 144 | -60 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
