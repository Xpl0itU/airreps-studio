# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081f8d70 | C-semantic | C-semantic, 94, 16/16, 136 | C-semantic, 94, 16/16, 116 | -20 | keep |
| 0x0834a9dc | C-semantic | C-semantic, 35, 4/4, 98 | FAIL, 28, 4/4, 96 | -2 | discard |
| 0x082969e8 | C-semantic | C-semantic, 103, 5/5, 192 | C-semantic, 103, 5/5, 192 | 0 | no-change |
| 0x08299468 | C-semantic | C-semantic, 35, 9/9, 490 | C-semantic, 35, 9/9, 466 | -24 | keep |
| 0x081f8a20 | C-semantic | C-semantic, 37, 12/12, 84 | C-semantic, 37, 12/12, 44 | -40 | keep |
| 0x08258c10 | C-semantic | C-semantic, 103, 1/1, 120 | C-semantic, 103, 1/1, 120 | 0 | no-change |
| 0x082b99c8 | C-semantic | C-semantic, 36, 4/4, 248 | C-semantic, 36, 4/4, 204 | -44 | keep |
| 0x0825a0fc | C-semantic | C-semantic, 103, 4/4, 148 | C-semantic, 103, 4/4, 160 | 12 | discard |
| 0x083652c8 | C-semantic | C-semantic, 35, 5/5, 260 | C-semantic, 35, 5/5, 216 | -44 | keep |
| 0x0823cb08 | C-semantic | C-semantic, 103, 1/1, 236 | C-semantic, 103, 1/1, 248 | 12 | discard |
| 0x082b5eee | C-semantic | C-semantic, 22, 9/9, 108 | C-semantic, 22, 9/9, 74 | -34 | keep |
| 0x0835be7c | C-semantic | C-semantic, 35, 1/1, 92 | C-semantic, 35, 1/1, 64 | -28 | keep |
| 0x0829803c | C-semantic | C-semantic, 80, 1/1, 136 | FAIL, 0, 0/1, 136 | 0 | discard |
| 0x081e9ff8 | C-semantic | C-semantic, 79, 6/6, 136 | C-semantic, 79, 6/6, 88 | -48 | keep |
| 0x08240064 | C-semantic | C-semantic, 103, 3/3, 92 | C-semantic, 103, 3/3, 56 | -36 | keep |
| 0x081d6d98 | C-semantic | C-semantic, 79, 3/3, 320 | C-semantic, 79, 3/3, 360 | 40 | discard |
| 0x0828ca60 | C-semantic | C-semantic, 55, 2/2, 40 | C-semantic, 55, 2/2, 8 | -32 | keep |
| 0x0827d4c0 | C-semantic | C-semantic, 94, 17/17, 528 | C-semantic, 94, 17/17, 500 | -28 | keep |
| 0x081f05d4 | C-semantic | C-semantic, 36, 5/5, 124 | C-semantic, 36, 5/5, 78 | -46 | keep |
| 0x082fd580 | C-semantic | C-semantic, 45, 5/5, 128 | C-semantic, 45, 5/5, 124 | -4 | keep |
| 0x08240b68 | C-semantic | C-semantic, 35, 1/1, 100 | C-semantic, 35, 1/1, 84 | -16 | keep |
| 0x082883bc | C-semantic | C-semantic, 35, 3/3, 112 | C-semantic, 35, 3/3, 100 | -12 | keep |
| 0x082263f0 | C-semantic | C-semantic, 45, 3/3, 112 | C-semantic, 45, 3/3, 64 | -48 | keep |
| 0x082609b8 | C-semantic | C-semantic, 103, 8/8, 144 | C-semantic, 103, 8/8, 96 | -48 | keep |
| 0x08254a44 | C-semantic | C-semantic, 103, 1/1, 104 | C-semantic, 103, 1/1, 76 | -28 | keep |
| 0x082abfe4 | C-semantic | C-semantic, 35, 3/3, 78 | C-semantic, 35, 3/3, 40 | -38 | keep |
| 0x0825b18a | C-semantic | C-semantic, 35, 6/6, 76 | C-semantic, 35, 6/6, 34 | -42 | keep |
| 0x082dec90 | C-semantic | C-semantic, 29, 1/1, 76 | C-semantic, 29, 1/1, 44 | -32 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
