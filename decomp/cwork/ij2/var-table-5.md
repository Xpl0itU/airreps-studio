# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082a6a00 | C-semantic | C-semantic, 36, 4/4, 116 | C-semantic, 36, 4/4, 76 | -40 | keep |
| 0x08240c60 | C-semantic | C-semantic, 104, 4/4, 168 | C-semantic, 104, 4/4, 156 | -12 | keep |
| 0x0835833c | C-semantic | C-semantic, 38, 10/10, 308 | C-semantic, 38, 10/10, 300 | -8 | keep |
| 0x082d4cc8 | C-semantic | C-semantic, 35, 4/4, 120 | C-semantic, 35, 4/4, 84 | -36 | keep |
| 0x081d4768 | C-semantic | C-semantic, 104, 3/3, 136 | C-semantic, 104, 3/3, 84 | -52 | keep |
| 0x082d057c | C-semantic | C-semantic, 31, 4/4, 108 | C-semantic, 31, 4/4, 76 | -32 | keep |
| 0x08217338 | C-semantic | C-semantic, 80, 6/6, 100 | C-semantic, 80, 6/6, 72 | -28 | keep |
| 0x083558ac | C-semantic | C-semantic, 29, 7/7, 148 | FAIL, 0, 0/7, 116 | -32 | discard |
| 0x08361334 | C-semantic | C-semantic, 80, 3/3, 224 | C-semantic, 80, 3/3, 184 | -40 | keep |
| 0x08308ad0 | C-semantic | C-semantic, 37, 8/8, 174 | C-semantic, 37, 8/8, 102 | -72 | keep |
| 0x0821ab20 | C-semantic | C-semantic, 37, 11/11, 136 | C-semantic, 37, 11/11, 132 | -4 | keep |
| 0x08218d80 | C-semantic | C-semantic, 79, 13/13, 160 | C-semantic, 79, 13/13, 148 | -12 | keep |
| 0x0826bc54 | C-semantic | C-semantic, 35, 4/4, 164 | FAIL, 34, 3/4, 120 | -44 | discard |
| 0x0826eba0 | C-semantic | C-semantic, 104, 7/7, 228 | C-semantic, 104, 7/7, 212 | -16 | keep |
| 0x081ed224 | C-semantic | C-semantic, 104, 9/9, 240 | FAIL, 99, 3/9, 248 | 8 | discard |
| 0x0835ead4 | C-semantic | C-semantic, 103, 8/8, 112 | C-semantic, 103, 8/8, 80 | -32 | keep |
| 0x0836341c | C-semantic | C-semantic, 28, 11/11, 428 | C-semantic, 28, 11/11, 384 | -44 | keep |
| 0x081e31bc | C-semantic | C-semantic, 28, 1/1, 92 | C-semantic, 28, 1/1, 30 | -62 | keep |
| 0x081eb1b8 | C-semantic | C-semantic, 104, 10/10, 176 | C-semantic, 104, 10/10, 128 | -48 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
