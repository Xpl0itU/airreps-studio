# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08359f4c | C-semantic | C-semantic, 36, 6/6, 3760 | C-semantic, 36, 6/6, 3888 | 128 | discard |
| 0x08256620 | C-semantic | C-semantic, 99, 5/5, 1512 | C-semantic, 99, 5/5, 1596 | 84 | discard |
| 0x0825cb80 | C-semantic | C-semantic, 103, 8/8, 856 | C-semantic, 103, 8/8, 904 | 48 | discard |
| 0x082f6a50 | C-semantic | coverage-partial, 57, 16/21, 5076 | coverage-partial, 57, 16/21, 5136 | 60 | discard |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
