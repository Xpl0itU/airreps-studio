# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082b2024 | C-semantic | C-semantic, 35, 3/3, 156 | C-semantic, 35, 3/3, 112 | -44 | keep |
| 0x08222f38 | C-semantic | C-semantic, 35, 6/6, 120 | C-semantic, 35, 6/6, 72 | -48 | keep |
| 0x08217578 | C-semantic | C-semantic, 103, 8/8, 104 | C-semantic, 103, 8/8, 64 | -40 | keep |
| 0x0828662c | C-semantic | C-semantic, 103, 1/1, 80 | C-semantic, 103, 1/1, 44 | -36 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
