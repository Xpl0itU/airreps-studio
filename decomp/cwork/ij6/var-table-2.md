# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081ebba8 | C-semantic | C-semantic, 103, 4/4, 140 | C-semantic, 103, 4/4, 140 | 0 | no-change |
| 0x082b29dc | C-semantic | C-semantic, 35, 7/7, 84 | C-semantic, 35, 7/7, 52 | -32 | keep |
| 0x08271984 | C-semantic | C-semantic, 89, 4/4, 156 | C-semantic, 89, 4/4, 148 | -8 | keep |
| 0x082b9a88 | C-semantic | C-semantic, 22, 1/1, 132 | C-semantic, 22, 1/1, 100 | -32 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
