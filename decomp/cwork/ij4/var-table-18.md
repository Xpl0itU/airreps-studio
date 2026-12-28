# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x0835e2b0 | C-semantic | C-semantic, 35, 1/1, 144 | C-semantic, 35, 1/1, 104 | -40 | keep |
| 0x081f2e9c | C-semantic | C-semantic, 104, 3/3, 140 | C-semantic, 104, 3/3, 80 | -60 | keep |
| 0x082840a4 | C-semantic | C-semantic, 79, 1/1, 120 | C-semantic, 79, 1/1, 116 | -4 | keep |
| 0x081ec024 | C-semantic | C-semantic, 35, 8/8, 88 | C-semantic, 35, 8/8, 42 | -46 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
