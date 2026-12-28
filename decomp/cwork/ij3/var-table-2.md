# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082e5e74 | C-semantic | C-semantic, 35, 1/1, 156 | C-semantic, 35, 1/1, 128 | -28 | keep |
| 0x082a5498 | C-semantic | C-semantic, 105, 8/8, 244 | C-semantic, 105, 8/8, 204 | -40 | keep |
| 0x081dd85c | C-semantic | C-semantic, 113, 4/4, 332 | C-semantic, 113, 4/4, 296 | -36 | keep |
| 0x08353490 | C-semantic | C-semantic, 35, 11/11, 232 | FAIL, 24, 7/11, 192 | -40 | discard |
| 0x08245aa4 | C-semantic | C-semantic, 54, 4/4, 192 | C-semantic, 54, 4/4, 152 | -40 | keep |
| 0x08346e0c | C-semantic | C-semantic, 21, 1/1, 192 | C-semantic, 21, 1/1, 116 | -76 | keep |
| 0x081d8d58 | C-semantic | C-semantic, 103, 4/4, 152 | C-semantic, 103, 4/4, 104 | -48 | keep |
| 0x082dd314 | C-semantic | C-semantic, 35, 15/15, 224 | FAIL, 0, 0/15, 164 | -60 | discard |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
