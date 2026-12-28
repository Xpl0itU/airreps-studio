# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08263814 | C-semantic | C-semantic, 103, 7/7, 288 | C-semantic, 103, 7/7, 256 | -32 | keep |
| 0x08360c94 | C-semantic | C-semantic, 25, 11/11, 312 | C-semantic, 25, 11/11, 304 | -8 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
