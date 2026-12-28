# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08362708 | C-semantic | C-semantic, 29, 1/1, 172 | C-semantic, 29, 1/1, 128 | -44 | keep |
| 0x0823ca1c | C-semantic | C-semantic, 104, 3/3, 128 | C-semantic, 104, 3/3, 96 | -32 | keep |
| 0x0833cfc4 | C-semantic | C-semantic, 29, 4/4, 150 | C-semantic, 29, 4/4, 98 | -52 | keep |
| 0x081fd3f4 | C-semantic | C-semantic, 103, 1/1, 76 | C-semantic, 103, 1/1, 76 | 0 | no-change |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
