# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08356394 | C-semantic | C-semantic, 53, 10/10, 184 | FAIL, 28, 5/10, 124 | -60 | discard |
| 0x081cf944 | C-semantic | C-semantic, 39, 10/10, 154 | FAIL, 3, 5/10, 120 | -34 | discard |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
