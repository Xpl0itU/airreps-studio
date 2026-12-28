# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082ce5dc | C-semantic | C-semantic, 88, 11/11, 284 | C-semantic, 88, 11/11, 260 | -24 | keep |
| 0x0824d278 | C-semantic | C-semantic, 103, 5/5, 268 | C-semantic, 103, 5/5, 240 | -28 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
