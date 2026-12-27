# fw-opt iteration table

Zero-delta self-check: PASS

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x082ba8f8 | C-byte | C-byte, 22, 1/1, 64 | C-byte, 22, 1/1, 64 | 0 | no-change |
| 0x081ca518 | C-semantic | C-semantic, 46, 15/15, 684 | C-semantic, 46, 15/15, 684 | 0 | no-change |
| 0x081d0784 | C-semantic | C-semantic, 21, 13/13, 192 | C-semantic, 21, 13/13, 192 | 0 | no-change |
| 0x0823ae2a | C-semantic | C-semantic, 28, 7/7, 388 | C-semantic, 28, 7/7, 388 | 0 | no-change |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
