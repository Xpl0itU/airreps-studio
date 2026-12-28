# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08240a0c | C-semantic | C-semantic, 35, 4/4, 120 | C-semantic, 35, 4/4, 76 | -44 | keep |
| 0x08206cd0 | C-semantic | C-semantic, 103, 6/6, 124 | C-semantic, 103, 6/6, 116 | -8 | keep |
| 0x082207cc | C-semantic | C-semantic, 79, 1/1, 104 | C-semantic, 79, 1/1, 96 | -8 | keep |
| 0x081e3044 | C-semantic | C-semantic, 21, 1/1, 98 | C-semantic, 21, 1/1, 68 | -30 | keep |
| 0x0825d288 | C-semantic | C-semantic, 103, 6/6, 132 | C-semantic, 103, 6/6, 92 | -40 | keep |
| 0x082a1484 | C-semantic | C-semantic, 29, 4/4, 94 | C-semantic, 29, 4/4, 54 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
