# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08246fb4 | C-semantic | C-semantic, 67, 6/6, 112 | C-semantic, 67, 6/6, 104 | -8 | keep |
| 0x0821a27a | C-semantic | C-semantic, 28, 9/9, 80 | C-semantic, 28, 9/9, 44 | -36 | keep |
| 0x081eaea8 | C-semantic | C-semantic, 103, 4/4, 116 | C-semantic, 103, 4/4, 80 | -36 | keep |
| 0x081e61a8 | C-semantic | C-semantic, 104, 4/4, 108 | C-semantic, 104, 4/4, 72 | -36 | keep |
| 0x082603a0 | C-semantic | C-semantic, 103, 3/3, 152 | C-semantic, 103, 3/3, 108 | -44 | keep |
| 0x081dc1c0 | C-semantic | C-semantic, 103, 1/1, 172 | C-semantic, 103, 1/1, 132 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
