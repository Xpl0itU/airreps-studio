# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081e6378 | C-semantic | C-semantic, 103, 8/8, 180 | C-semantic, 103, 8/8, 184 | 4 | discard |
| 0x081e6658 | C-semantic | C-semantic, 36, 6/6, 296 | C-semantic, 36, 6/6, 292 | -4 | keep |
| 0x082665ee | C-semantic | C-semantic, 9, 9/9, 204 | C-semantic, 9, 9/9, 202 | -2 | keep |
| 0x081cee50 | C-semantic | coverage-partial, 45, 3/6, 90 | coverage-partial, 45, 3/6, 90 | 0 | no-change |
| 0x0830a0c0 | C-semantic | C-semantic, 35, 1/1, 34 | C-semantic, 35, 1/1, 34 | 0 | no-change |
| 0x081cf478 | C-semantic | C-semantic, 36, 3/3, 52 | C-semantic, 36, 3/3, 52 | 0 | no-change |
| 0x08308e80 | C-semantic | C-semantic, 35, 1/1, 34 | C-semantic, 35, 1/1, 34 | 0 | no-change |
| 0x081e9310 | C-semantic | C-semantic, 35, 1/1, 42 | C-semantic, 35, 1/1, 44 | 2 | discard |
| 0x08309fb0 | C-semantic | C-semantic, 35, 1/1, 34 | C-semantic, 35, 1/1, 34 | 0 | no-change |
| 0x0830a390 | C-semantic | C-semantic, 35, 1/1, 34 | C-semantic, 35, 1/1, 34 | 0 | no-change |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
