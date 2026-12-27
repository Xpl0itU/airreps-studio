# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082925a4 | C-semantic | C-semantic, 81, 12/12, 492 | C-semantic, 81, 12/12, 412 | -80 | keep |
| 0x082f3108 | C-semantic | C-semantic, 55, 4/4, 728 | C-semantic, 55, 4/4, 612 | -116 | keep |
| 0x081d7d6e | C-semantic | C-semantic, 103, 1/1, 34 | C-semantic, 103, 1/1, 2 | -32 | keep |
| 0x082454dc | C-semantic | C-semantic, 38, 6/6, 192 | C-semantic, 38, 6/6, 144 | -48 | keep |
| 0x082c3820 | C-semantic | C-semantic, 35, 1/1, 112 | C-semantic, 35, 1/1, 100 | -12 | keep |
| 0x082c7ce8 | C-semantic | C-semantic, 79, 10/10, 260 | C-semantic, 79, 10/10, 244 | -16 | keep |
| 0x08357fac | C-semantic | C-semantic, 22, 7/7, 152 | C-semantic, 22, 7/7, 112 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
