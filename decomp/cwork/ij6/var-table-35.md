# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081d3334 | C-semantic | C-semantic, 35, 1/1, 136 | C-semantic, 35, 1/1, 124 | -12 | keep |
| 0x0829c8f0 | C-semantic | C-semantic, 103, 7/7, 96 | FAIL, 102, 6/7, 64 | -32 | discard |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
