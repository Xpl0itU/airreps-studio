# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081ce5f4 | C-semantic | C-semantic, 104, 4/4, 112 | C-semantic, 104, 4/4, 104 | -8 | keep |
| 0x081ed070 | C-semantic | C-semantic, 103, 6/6, 76 | C-semantic, 103, 6/6, 44 | -32 | keep |
| 0x081dbc1c | C-semantic | C-semantic, 35, 1/1, 140 | C-semantic, 35, 1/1, 100 | -40 | keep |
| 0x0823d668 | C-semantic | C-semantic, 103, 5/5, 128 | C-semantic, 103, 5/5, 76 | -52 | keep |
| 0x082551bc | C-semantic | C-semantic, 104, 4/4, 76 | C-semantic, 104, 4/4, 40 | -36 | keep |
| 0x0834ae68 | C-semantic | C-semantic, 36, 3/3, 100 | C-semantic, 36, 3/3, 88 | -12 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
