# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08212574 | C-semantic | C-semantic, 107, 16/16, 160 | C-semantic, 107, 16/16, 104 | -56 | keep |
| 0x081d3da8 | C-semantic | C-semantic, 103, 3/3, 168 | FAIL, 101, 2/3, 160 | -8 | discard |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
