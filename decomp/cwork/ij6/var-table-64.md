# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082b5cec | C-semantic | C-semantic, 79, 3/3, 112 | FAIL, 1, 2/3, 60 | -52 | discard |
| 0x0826bbb4 | C-semantic | C-semantic, 104, 6/6, 108 | C-semantic, 104, 6/6, 64 | -44 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
