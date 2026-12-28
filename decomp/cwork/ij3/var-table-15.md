# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0821c3a8 | C-semantic | C-semantic, 28, 1/1, 136 | C-semantic, 28, 1/1, 104 | -32 | keep |
| 0x08265674 | C-semantic | C-semantic, 113, 3/3, 124 | C-semantic, 113, 3/3, 112 | -12 | keep |
| 0x083644d0 | C-semantic | C-semantic, 29, 4/4, 84 | C-semantic, 29, 4/4, 48 | -36 | keep |
| 0x0820f2dc | C-semantic | C-semantic, 83, 5/5, 144 | C-semantic, 83, 5/5, 116 | -28 | keep |
| 0x08220c20 | C-semantic | C-semantic, 79, 1/1, 96 | C-semantic, 79, 1/1, 52 | -44 | keep |
| 0x082ac034 | C-semantic | C-semantic, 28, 1/1, 68 | C-semantic, 28, 1/1, 40 | -28 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
