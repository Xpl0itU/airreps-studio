# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0828c56c | C-semantic | C-semantic, 103, 1/1, 92 | C-semantic, 103, 1/1, 84 | -8 | keep |
| 0x0824f038 | C-semantic | C-semantic, 103, 7/7, 132 | C-semantic, 103, 7/7, 128 | -4 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
