# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082b54c4 | C-semantic | C-semantic, 28, 1/1, 128 | C-semantic, 28, 1/1, 88 | -40 | keep |
| 0x081dbf6c | C-semantic | C-semantic, 113, 5/5, 172 | C-semantic, 113, 5/5, 136 | -36 | keep |
| 0x0822f010 | C-semantic | C-semantic, 53, 6/6, 176 | C-semantic, 53, 6/6, 168 | -8 | keep |
| 0x082cf578 | C-semantic | C-semantic, 35, 3/3, 124 | C-semantic, 35, 3/3, 74 | -50 | keep |
| 0x082d4994 | C-semantic | C-semantic, 22, 1/1, 140 | C-semantic, 22, 1/1, 104 | -36 | keep |
| 0x08212e28 | C-semantic | C-semantic, 103, 5/5, 104 | C-semantic, 103, 5/5, 64 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
