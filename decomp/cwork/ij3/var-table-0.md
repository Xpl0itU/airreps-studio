# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081d4440 | C-semantic | C-semantic, 122, 13/13, 232 | C-semantic, 122, 13/13, 184 | -48 | keep |
| 0x081f3aa4 | C-semantic | C-semantic, 35, 13/13, 384 | C-semantic, 35, 13/13, 388 | 4 | discard |
| 0x081fea6c | C-semantic | C-semantic, 108, 14/14, 352 | C-semantic, 108, 14/14, 336 | -16 | keep |
| 0x08201074 | C-semantic | C-semantic, 103, 6/6, 196 | C-semantic, 103, 6/6, 192 | -4 | keep |
| 0x082030dc | C-semantic | C-semantic, 103, 10/10, 280 | C-semantic, 103, 10/10, 220 | -60 | keep |
| 0x082128a4 | C-semantic | C-semantic, 108, 9/9, 212 | C-semantic, 108, 9/9, 204 | -8 | keep |
| 0x08236a6c | C-semantic | C-semantic, 103, 4/4, 160 | C-semantic, 103, 4/4, 156 | -4 | keep |
| 0x08255668 | C-semantic | C-semantic, 104, 7/7, 216 | C-semantic, 104, 7/7, 216 | 0 | no-change |
| 0x0825f67c | C-semantic | C-semantic, 103, 3/3, 184 | C-semantic, 103, 3/3, 176 | -8 | keep |
| 0x0826378c | C-semantic | C-semantic, 125, 13/13, 176 | C-semantic, 125, 13/13, 112 | -64 | keep |
| 0x08266534 | C-semantic | C-semantic, 134, 12/12, 204 | C-semantic, 134, 12/12, 140 | -64 | keep |
| 0x0828f67c | C-semantic | C-semantic, 88, 8/8, 188 | C-semantic, 88, 8/8, 180 | -8 | keep |
| 0x08294d14 | C-semantic | C-semantic, 79, 2/2, 40 | C-semantic, 79, 2/2, 8 | -32 | keep |
| 0x082bd16c | C-semantic | C-semantic, 37, 7/7, 148 | C-semantic, 37, 7/7, 100 | -48 | keep |
| 0x082c5d40 | C-semantic | C-semantic, 96, 13/13, 236 | C-semantic, 96, 13/13, 156 | -80 | keep |
| 0x082cd3b8 | C-semantic | C-semantic, 134, 26/26, 460 | C-semantic, 134, 26/26, 400 | -60 | keep |
| 0x082d09dc | C-semantic | C-semantic, 103, 7/7, 196 | C-semantic, 103, 7/7, 160 | -36 | keep |
| 0x082d5760 | C-semantic | C-semantic, 35, 1/1, 140 | C-semantic, 35, 1/1, 112 | -28 | keep |
| 0x082de898 | C-semantic | C-semantic, 28, 1/1, 480 | C-semantic, 28, 1/1, 420 | -60 | keep |
| 0x082e5cb0 | C-semantic | C-semantic, 79, 3/3, 392 | C-semantic, 79, 3/3, 344 | -48 | keep |
| 0x082ec204 | C-semantic | C-semantic, 28, 8/8, 166 | C-semantic, 28, 8/8, 90 | -76 | keep |
| 0x0835f558 | C-semantic | C-semantic, 29, 4/4, 192 | C-semantic, 29, 4/4, 152 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
