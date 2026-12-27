# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082fcedc | C-semantic | C-semantic, 45, 7/7, 128 | C-semantic, 45, 7/7, 80 | -48 | keep |
| 0x081d7460 | C-semantic | C-semantic, 35, 1/1, 88 | C-semantic, 35, 1/1, 58 | -30 | keep |
| 0x0834b6d0 | C-semantic | C-semantic, 35, 1/1, 104 | C-semantic, 35, 1/1, 54 | -50 | keep |
| 0x082a6ea4 | C-semantic | C-semantic, 29, 4/4, 116 | C-semantic, 29, 4/4, 84 | -32 | keep |
| 0x082a2608 | C-semantic | C-semantic, 22, 4/4, 112 | C-semantic, 22, 4/4, 80 | -32 | keep |
| 0x08267e78 | C-semantic | C-semantic, 114, 5/5, 120 | C-semantic, 114, 5/5, 68 | -52 | keep |
| 0x0833e464 | C-semantic | C-semantic, 36, 5/5, 88 | C-semantic, 36, 5/5, 48 | -40 | keep |
| 0x08270490 | C-semantic | C-semantic, 115, 6/6, 112 | C-semantic, 115, 6/6, 84 | -28 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
