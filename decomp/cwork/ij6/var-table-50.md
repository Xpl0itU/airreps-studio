# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0822baa8 | C-semantic | C-semantic, 104, 4/4, 140 | FAIL, 1, 3/4, 124 | -16 | discard |
| 0x08285cd8 | C-semantic | C-semantic, 81, 5/5, 84 | C-semantic, 81, 5/5, 52 | -32 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
