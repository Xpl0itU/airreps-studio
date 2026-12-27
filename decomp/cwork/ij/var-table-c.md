# fw-opt iteration table

**RUN ABORTED (partial table): driver failed for 0x0820c358:            ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^ |   File "/home/hatch/workspace/airreps/fork-rewrite/decomp/cwork/tools/ft_formed.py", line 1836, in _link_extract |     raise RuntimeError( | RuntimeError: undefined symbol memset is not an ext_<addr> binding or the record's own func_ self-call**

**This table is PARTIAL — the run aborted.**

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08248088 | C-semantic | C-semantic, 103, 4/4, 128 | C-semantic, 103, 4/4, 84 | -44 | keep |
| 0x0823abf4 | C-semantic | C-semantic, 103, 9/9, 100 | C-semantic, 103, 9/9, 56 | -44 | keep |
| 0x08245a30 | C-semantic | C-semantic, 54, 4/4, 192 | C-semantic, 54, 4/4, 152 | -40 | keep |
| 0x0827902c | C-semantic | C-semantic, 56, 3/3, 252 | C-semantic, 56, 3/3, 176 | -76 | keep |
| 0x0825a02c | C-semantic | C-semantic, 79, 9/9, 276 | C-semantic, 79, 9/9, 220 | -56 | keep |
| 0x0835c534 | C-semantic | C-semantic, 35, 4/4, 364 | FAIL, 0, 0/4, 312 | -52 | discard |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
