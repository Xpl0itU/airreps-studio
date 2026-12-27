# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081d1138 | C-semantic | C-semantic, 103, 5/5, 104 | C-semantic, 103, 5/5, 88 | -16 | keep |
| 0x081de474 | C-semantic | C-semantic, 103, 5/5, 340 | C-semantic, 103, 5/5, 296 | -44 | keep |
| 0x08355554 | C-semantic | C-semantic, 35, 1/1, 240 | C-semantic, 35, 1/1, 192 | -48 | keep |
| 0x08259d18 | C-semantic | C-semantic, 21, 9/9, 148 | FAIL, 7, 8/9, 116 | -32 | discard |
| 0x083555cc | C-semantic | C-semantic, 35, 1/1, 216 | C-semantic, 35, 1/1, 168 | -48 | keep |
| 0x082c2ca4 | C-semantic | C-semantic, 39, 7/7, 244 | C-semantic, 39, 7/7, 124 | -120 | keep |
| 0x0820fc80 | C-semantic | C-semantic, 12, 5/5, 116 | C-semantic, 12, 5/5, 76 | -40 | keep |
| 0x0825644c | C-semantic | C-semantic, 103, 3/3, 112 | C-semantic, 103, 3/3, 72 | -40 | keep |
| 0x0821e90c | C-semantic | C-semantic, 103, 3/3, 184 | C-semantic, 103, 3/3, 148 | -36 | keep |
| 0x0826f5b0 | C-semantic | C-semantic, 28, 1/1, 74 | C-semantic, 28, 1/1, 56 | -18 | keep |
| 0x082fcbe4 | C-semantic | C-semantic, 35, 1/1, 128 | C-semantic, 35, 1/1, 124 | -4 | keep |
| 0x0834615c | C-semantic | C-semantic, 35, 6/6, 96 | C-semantic, 35, 6/6, 86 | -10 | keep |
| 0x0829d42c | C-semantic | C-semantic, 45, 7/7, 148 | C-semantic, 45, 7/7, 112 | -36 | keep |
| 0x082a2698 | C-semantic | C-semantic, 37, 12/12, 218 | C-semantic, 37, 12/12, 118 | -100 | keep |
| 0x0820e544 | C-semantic | C-semantic, 79, 3/3, 112 | FAIL, 0, 0/3, 72 | -40 | discard |
| 0x082eb4f2 | C-semantic | C-semantic, 28, 4/4, 74 | C-semantic, 28, 4/4, 46 | -28 | keep |
| 0x082a5ab0 | C-semantic | C-semantic, 36, 7/7, 128 | C-semantic, 36, 7/7, 92 | -36 | keep |
| 0x081d1738 | C-semantic | C-semantic, 38, 12/12, 46 | C-semantic, 38, 12/12, 2 | -44 | keep |
| 0x08262d04 | C-semantic | C-semantic, 8, 12/12, 292 | C-semantic, 8, 12/12, 192 | -100 | keep |
| 0x082a8278 | C-semantic | C-semantic, 36, 4/4, 112 | C-semantic, 36, 4/4, 76 | -36 | keep |
| 0x0833fa28 | C-semantic | C-semantic, 35, 3/3, 96 | C-semantic, 35, 3/3, 60 | -36 | keep |
| 0x08218c38 | C-semantic | C-semantic, 55, 1/1, 120 | C-semantic, 55, 1/1, 80 | -40 | keep |
| 0x08202fd0 | C-semantic | C-semantic, 103, 4/4, 92 | C-semantic, 103, 4/4, 72 | -20 | keep |
| 0x081fcf2c | C-semantic | C-semantic, 80, 12/12, 212 | C-semantic, 80, 12/12, 148 | -64 | keep |
| 0x081efe60 | C-semantic | C-semantic, 113, 3/3, 168 | C-semantic, 113, 3/3, 124 | -44 | keep |
| 0x081df6e0 | C-semantic | C-semantic, 104, 4/4, 76 | C-semantic, 104, 4/4, 40 | -36 | keep |
| 0x0823ee18 | C-semantic | C-semantic, 37, 5/5, 128 | C-semantic, 37, 5/5, 108 | -20 | keep |
| 0x0827de70 | C-semantic | C-semantic, 79, 7/7, 224 | C-semantic, 79, 7/7, 180 | -44 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
