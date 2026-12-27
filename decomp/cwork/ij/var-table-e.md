# fw-opt iteration table

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082e8370 | C-semantic | C-semantic, 50, 18/18, 296 | C-semantic, 50, 18/18, 182 | -114 | keep |
| 0x082c2154 | C-semantic | C-semantic, 98, 17/17, 296 | C-semantic, 98, 17/17, 200 | -96 | keep |
| 0x081e95cc | C-semantic | C-semantic, 45, 8/8, 192 | C-semantic, 45, 8/8, 172 | -20 | keep |
| 0x0826c8e8 | C-semantic | C-semantic, 104, 6/6, 192 | C-semantic, 104, 6/6, 180 | -12 | keep |
| 0x082006a4 | C-semantic | C-semantic, 83, 20/20, 652 | C-semantic, 83, 20/20, 628 | -24 | keep |
| 0x082dd6a0 | C-semantic | C-semantic, 72, 15/15, 412 | C-semantic, 72, 15/15, 200 | -212 | keep |
| 0x0825c210 | C-semantic | C-semantic, 103, 6/6, 368 | C-semantic, 103, 6/6, 344 | -24 | keep |
| 0x082e4570 | C-semantic | C-semantic, 8, 6/6, 464 | C-semantic, 8, 6/6, 424 | -40 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
