# fw-opt iteration table

**RUN ABORTED (partial table): driver failed for 0x08283290:            ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^ |   File "/home/hatch/workspace/airreps/fork-rewrite/decomp/cwork/tools/ft_formed.py", line 1870, in _link_extract |     raise RuntimeError( | RuntimeError: section .text.fn_08283290 empty after VMA link**

**This table is PARTIAL — the run aborted.**

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x08281972 | C-byte | C-byte, 35, 1/1, 2 | — | — | — |
| 0x08281974 | C-byte | C-byte, 35, 1/1, 2 | — | — | — |
| 0x08281978 | C-byte | C-byte, 35, 1/1, 2 | — | — | — |
| 0x0828197a | C-byte | C-byte, 35, 1/1, 2 | — | — | — |
| 0x08281b34 | C-byte | C-byte, 28, 1/1, 8 | — | — | — |
| 0x08281ea4 | C-byte | C-byte, 21, 4/4, 22 | — | — | — |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
