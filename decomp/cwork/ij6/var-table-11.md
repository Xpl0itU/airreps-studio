# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082693b0 | C-semantic | C-semantic, 128, 11/11, 196 | FAIL, 123, 5/11, 172 | -24 | discard |
| 0x082be6d4 | C-semantic | C-semantic, 39, 15/15, 344 | C-semantic, 39, 15/15, 308 | -36 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
