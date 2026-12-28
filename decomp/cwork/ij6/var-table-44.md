# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08226a6c | C-semantic | C-semantic, 36, 4/4, 104 | C-semantic, 36, 4/4, 100 | -4 | keep |
| 0x08205bac | C-semantic | C-semantic, 103, 9/9, 168 | C-semantic, 103, 9/9, 116 | -52 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
