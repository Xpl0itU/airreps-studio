# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082404b8 | C-semantic | C-semantic, 45, 7/7, 128 | C-semantic, 45, 7/7, 88 | -40 | keep |
| 0x081da798 | C-semantic | C-semantic, 14, 1/1, 120 | FAIL, 13, 1/1, 50 | -70 | discard |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
