# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082475f8 | C-semantic | C-semantic, 113, 6/6, 176 | C-semantic, 113, 6/6, 164 | -12 | keep |
| 0x08209444 | C-semantic | C-semantic, 103, 1/1, 140 | C-semantic, 103, 1/1, 120 | -20 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
