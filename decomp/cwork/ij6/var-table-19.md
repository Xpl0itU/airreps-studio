# fw-opt iteration table

**RUN ABORTED (partial table): build_segment failed: **

**This table is PARTIAL — the run aborted.**

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08298fe8 | C-semantic | C-semantic, 35, 1/1, 376 | FAIL, 34, 1/1, 360 | -16 | discard |
| 0x082c2d58 | C-semantic | C-semantic, 58, 8/8, 224 | C-semantic, 58, 8/8, 200 | -24 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
