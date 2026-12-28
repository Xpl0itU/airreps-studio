# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082deafc | C-semantic | C-semantic, 29, 1/1, 72 | C-semantic, 29, 1/1, 44 | -28 | keep |
| 0x0828f704 | C-semantic | C-semantic, 80, 4/4, 124 | C-semantic, 80, 4/4, 116 | -8 | keep |
| 0x081dc5ec | C-semantic | C-semantic, 103, 1/1, 168 | C-semantic, 103, 1/1, 120 | -48 | keep |
| 0x0825319c | C-semantic | C-semantic, 103, 4/4, 132 | C-semantic, 103, 4/4, 88 | -44 | keep |
| 0x0823f23c | C-semantic | C-semantic, 7, 4/4, 84 | C-semantic, 7, 4/4, 48 | -36 | keep |
| 0x083445d8 | C-semantic | C-semantic, 36, 6/6, 80 | C-semantic, 36, 6/6, 46 | -34 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
