# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082afc58 | C-semantic | C-semantic, 103, 1/1, 224 | C-semantic, 103, 1/1, 196 | -28 | keep |
| 0x0823ff60 | C-semantic | C-semantic, 45, 17/17, 260 | FAIL, 1, 7/17, 240 | -20 | discard |
| 0x08346874 | C-semantic | C-semantic, 103, 7/7, 216 | C-semantic, 103, 7/7, 192 | -24 | keep |
| 0x08245b18 | C-semantic | C-semantic, 35, 1/1, 204 | C-semantic, 35, 1/1, 160 | -44 | keep |
| 0x081e05d8 | C-semantic | C-semantic, 105, 20/20, 384 | C-semantic, 105, 20/20, 316 | -68 | keep |
| 0x082867b0 | C-semantic | C-semantic, 88, 7/7, 164 | C-semantic, 88, 7/7, 132 | -32 | keep |
| 0x082f7ec0 | C-semantic | C-semantic, 23, 12/12, 184 | C-semantic, 23, 12/12, 160 | -24 | keep |
| 0x082eccc4 | C-semantic | C-semantic, 8, 7/7, 318 | FAIL, 7, 3/7, 254 | -64 | discard |
| 0x081d5cf0 | C-semantic | C-semantic, 56, 5/5, 228 | C-semantic, 56, 5/5, 188 | -40 | keep |
| 0x08294a64 | C-semantic | C-semantic, 82, 8/8, 248 | C-semantic, 82, 8/8, 224 | -24 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
