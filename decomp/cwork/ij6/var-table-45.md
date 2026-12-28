# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08301e64 | C-semantic | C-semantic, 35, 1/1, 132 | C-semantic, 35, 1/1, 104 | -28 | keep |
| 0x08220054 | C-semantic | C-semantic, 79, 6/6, 144 | FAIL, 0, 0/6, 112 | -32 | discard |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
