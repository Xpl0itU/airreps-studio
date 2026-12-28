# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0820a6d0 | C-semantic | C-semantic, 39, 8/8, 96 | C-semantic, 39, 8/8, 64 | -32 | keep |
| 0x081d468c | C-semantic | C-semantic, 103, 1/1, 100 | C-semantic, 103, 1/1, 64 | -36 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
