# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082b8484 | C-semantic | C-semantic, 29, 3/3, 90 | C-semantic, 29, 3/3, 52 | -38 | keep |
| 0x08346da8 | C-semantic | C-semantic, 35, 1/1, 120 | C-semantic, 35, 1/1, 80 | -40 | keep |
| 0x082abf16 | C-semantic | C-semantic, 35, 3/3, 98 | C-semantic, 35, 3/3, 60 | -38 | keep |
| 0x0821fd24 | C-semantic | C-semantic, 99, 8/8, 124 | C-semantic, 99, 8/8, 84 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
