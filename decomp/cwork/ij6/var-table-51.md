# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081e561e | C-semantic | C-semantic, 35, 1/1, 78 | C-semantic, 35, 1/1, 76 | -2 | keep |
| 0x082d5a9c | C-semantic | C-semantic, 65, 5/5, 116 | C-semantic, 65, 5/5, 76 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
