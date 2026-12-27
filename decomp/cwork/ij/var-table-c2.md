# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0820c358 | C-semantic | C-semantic, 103, 4/4, 164 | C-semantic, 103, 4/4, 144 | -20 | keep |
| 0x08283940 | C-semantic | C-semantic, 58, 8/8, 200 | C-semantic, 58, 8/8, 160 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
