# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0820357c | C-semantic | C-semantic, 103, 5/5, 132 | C-semantic, 103, 5/5, 124 | -8 | keep |
| 0x082b7a9c | C-semantic | C-semantic, 35, 1/1, 88 | C-semantic, 35, 1/1, 60 | -28 | keep |
| 0x082e2660 | C-semantic | C-semantic, 28, 1/1, 84 | C-semantic, 28, 1/1, 52 | -32 | keep |
| 0x081f1be0 | C-semantic | C-semantic, 29, 4/4, 104 | C-semantic, 29, 4/4, 92 | -12 | keep |
| 0x08218a54 | C-semantic | C-semantic, 82, 6/6, 108 | C-semantic, 82, 6/6, 64 | -44 | keep |
| 0x082ce492 | C-semantic | C-semantic, 21, 1/1, 70 | C-semantic, 21, 1/1, 40 | -30 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
