# fw-opt iteration table

**RUN ABORTED (partial table): driver failed for 0x08343024:     run(cmd) |   File "/home/hatch/workspace/airreps/fork-rewrite/decomp/cwork/tools/cprobe.py", line 97, in run |     raise RuntimeError((r.stderr or r.stdout).strip().splitlines()[-1] | RuntimeError: compilation terminated.**

**This table is PARTIAL — the run aborted.**

| address | standing | baseline (verdict, cmp, blocks, bytes) | variant (verdict, cmp, blocks, bytes) | Δbytes | decision |
|---|---|---|---|---|---|
| 0x081e5c48 | C-semantic | C-semantic, 15, 6/6, 80 | C-semantic, 15, 6/6, 74 | -6 | keep |

Instruction counts: n/a — the chain's entry points do not expose executed-instruction counts (recorded as null in the JSON table). Size = the compiled candidate's .text bytes (cprobe section build).
