# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082a2fcc | C-semantic | C-semantic, 29, 4/4, 128 | C-semantic, 29, 4/4, 92 | -36 | keep |
| 0x08243fe0 | C-semantic | C-semantic, 79, 3/3, 96 | C-semantic, 79, 3/3, 52 | -44 | keep |
| 0x081f7e14 | C-semantic | C-semantic, 7, 4/4, 80 | C-semantic, 7, 4/4, 52 | -28 | keep |
| 0x082225e8 | C-semantic | C-semantic, 132, 6/6, 200 | C-semantic, 132, 6/6, 188 | -12 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
