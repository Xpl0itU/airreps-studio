# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x083439e0 | C-semantic | C-semantic, 18, 6/6, 200 | C-semantic, 18, 6/6, 156 | -44 | keep |
| 0x082d0d90 | C-semantic | C-semantic, 87, 15/15, 228 | C-semantic, 87, 15/15, 188 | -40 | keep |
| 0x08265d38 | C-semantic | C-semantic, 103, 1/1, 148 | C-semantic, 103, 1/1, 168 | 20 | discard |
| 0x0821d744 | C-semantic | C-semantic, 104, 5/5, 112 | C-semantic, 104, 5/5, 68 | -44 | keep |
| 0x08202eb8 | C-semantic | C-semantic, 80, 4/4, 116 | C-semantic, 80, 4/4, 80 | -36 | keep |
| 0x082a60ea | C-semantic | C-semantic, 36, 4/4, 98 | C-semantic, 36, 4/4, 60 | -38 | keep |
| 0x08217880 | C-semantic | C-semantic, 104, 5/5, 128 | FAIL, 44, 4/5, 132 | 4 | discard |
| 0x082c84b0 | C-semantic | C-semantic, 79, 5/5, 136 | C-semantic, 79, 5/5, 100 | -36 | keep |
| 0x081e5378 | C-semantic | C-semantic, 48, 7/7, 184 | C-semantic, 48, 7/7, 184 | 0 | no-change |
| 0x082d51d0 | C-semantic | C-semantic, 7, 1/1, 144 | FAIL, 0, 0/1, 144 | 0 | discard |
| 0x08306348 | C-semantic | C-semantic, 35, 1/1, 92 | C-semantic, 35, 1/1, 100 | 8 | discard |
| 0x081f2210 | C-semantic | C-semantic, 79, 7/7, 116 | C-semantic, 79, 7/7, 76 | -40 | keep |
| 0x0825e0ec | C-semantic | C-semantic, 103, 6/6, 136 | C-semantic, 103, 6/6, 136 | 0 | no-change |
| 0x082d4a34 | C-semantic | C-semantic, 22, 7/7, 124 | C-semantic, 22, 7/7, 88 | -36 | keep |
| 0x08365c28 | C-semantic | C-semantic, 73, 16/16, 300 | C-semantic, 73, 16/16, 228 | -72 | keep |
| 0x08353534 | C-semantic | C-semantic, 72, 8/8, 248 | C-semantic, 72, 8/8, 208 | -40 | keep |
| 0x08212d78 | C-semantic | C-semantic, 103, 6/6, 132 | FAIL, 96, 3/6, 100 | -32 | discard |
| 0x0833b188 | C-semantic | C-semantic, 35, 1/1, 72 | C-semantic, 35, 1/1, 36 | -36 | keep |
| 0x082edcaa | C-semantic | C-semantic, 35, 1/1, 156 | C-semantic, 35, 1/1, 116 | -40 | keep |
| 0x08251f08 | C-semantic | C-semantic, 104, 9/9, 156 | C-semantic, 104, 9/9, 76 | -80 | keep |
| 0x081e6128 | C-semantic | C-semantic, 104, 4/4, 108 | C-semantic, 104, 4/4, 72 | -36 | keep |
| 0x082abea4 | C-semantic | C-semantic, 35, 3/3, 76 | C-semantic, 35, 3/3, 36 | -40 | keep |
| 0x082b109c | C-semantic | C-semantic, 79, 7/7, 144 | C-semantic, 79, 7/7, 104 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
