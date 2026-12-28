# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0822d1fc | C-semantic | C-semantic, 87, 13/13, 736 | C-semantic, 87, 13/13, 724 | -12 | keep |
| 0x081d9e5c | C-semantic | C-semantic, 103, 1/1, 44 | C-semantic, 103, 1/1, 12 | -32 | keep |
| 0x08228ea0 | C-semantic | C-semantic, 113, 5/5, 200 | C-semantic, 113, 5/5, 156 | -44 | keep |
| 0x082dc472 | C-semantic | C-semantic, 21, 1/1, 176 | C-semantic, 21, 1/1, 142 | -34 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
