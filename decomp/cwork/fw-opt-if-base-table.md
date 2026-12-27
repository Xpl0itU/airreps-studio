# fw-opt iteration table

**RUN ABORTED (partial table): driver failed for 0x082115cc:            ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^ |   File "/home/hatch/workspace/airreps/fork-rewrite/decomp/cwork/tools/ft_formed.py", line 1870, in _link_extract |     raise RuntimeError( | RuntimeError: section .text.fn_082115cc empty after VMA link**

**This table is PARTIAL — the run aborted.**

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08359f4c | C-semantic | C-semantic, 36, 6/6, 3760 | — | — | — |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
