# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08257594 | C-semantic | C-semantic, 123, 7/7, 144 | C-semantic, 123, 7/7, 84 | -60 | keep |
| 0x082cc010 | C-semantic | C-semantic, 22, 3/3, 80 | C-semantic, 22, 3/3, 52 | -28 | keep |
| 0x08297efc | C-semantic | C-semantic, 79, 1/1, 116 | C-semantic, 79, 1/1, 104 | -12 | keep |
| 0x082ddb98 | C-semantic | C-semantic, 35, 1/1, 92 | C-semantic, 35, 1/1, 56 | -36 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
