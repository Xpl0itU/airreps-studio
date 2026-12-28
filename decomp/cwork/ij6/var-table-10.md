# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0820bfc4 | C-semantic | C-semantic, 103, 15/15, 364 | FAIL, 1, 3/15, 164 | -200 | discard |
| 0x082517dc | C-semantic | C-semantic, 87, 8/8, 276 | FAIL, 5, 5/8, 264 | -12 | discard |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
