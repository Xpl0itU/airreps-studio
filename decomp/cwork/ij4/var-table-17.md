# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0836248c | C-semantic | C-semantic, 28, 1/1, 96 | C-semantic, 28, 1/1, 44 | -52 | keep |
| 0x0820c2ec | C-semantic | C-semantic, 80, 11/11, 160 | C-semantic, 80, 11/11, 116 | -44 | keep |
| 0x081fc234 | C-semantic | C-semantic, 103, 6/6, 108 | C-semantic, 103, 6/6, 84 | -24 | keep |
| 0x0829fe1c | C-semantic | C-semantic, 89, 5/5, 128 | C-semantic, 89, 5/5, 88 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
