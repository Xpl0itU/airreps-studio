# Style guide — decompiled code readability

How decompiled/reimplemented code in this programme is named and
commented, so it stays readable **without ever weakening the
byte-match gate**. Companion documents: `COVERAGE.md` (what counts as
matching, and the counting method) and `TOOLCHAIN.md` (why the
asm-exact route exists). This file is only about presentation.

## The gate comes first

Readability never wins over the match. Concretely:

- **Asm-exact leaves (`src/<module>/*.S`)**: comments and alias
  symbols only. Instruction sequences are never restructured for
  elegance. An extra label at an existing address emits no bytes;
  anything else must be assumed to change bytes until the pipeline
  proves otherwise.
- **Readable C (`decompiled/`, DSP Ghidra exports)**: renames and
  comments only, unless a per-function Unicorn semantic-equivalence
  run passes for the changed function. Rename/comment-only edits are
  proven mechanically (below), not eyeballed. A body restructured
  into source-shaped C is adopted only on a semantic PASS from
  `tools/verify_c_cleanup.py`; INCONCLUSIVE never counts, and a
  FAIL reverts the rewrite (both outcomes happened in Task Q and
  are recorded in the affected files).
- After any cleanup pass, re-run the full verification and report
  before/after counts. A cleanup that changes a count is reverted,
  not explained away.

Verification commands:

```bash
# CM4: full byte-compare + ledger re-render (expect byte PASS 999 /
# FAIL 1 — the semantic-only NVDM checksum; Task Y, 2026-12-13)
python3 decomp/tools/pipeline.py

# CM4 semantic ground truth for the C checksum candidate (expect 320/320)
python3 decomp/tools/test_checksum_semantics.py

# Restructured readable-C bodies (expect PASS for every adopted file;
# run with the decomp-tools venv python, which has unicorn)
~/workspace/airreps/decomp-tools/venv/bin/python \
  decomp/tools/verify_c_cleanup.py --all-cleaned

# Rename-only proof for one cleaned C file (token streams must match
# modulo the rename map)
python3 decomp/tools/rename_only_check.py <original> <cleaned> <map.json>

# The cleanup tools themselves (idempotent; each self-verifies and
# reverts any file whose bytes/tokens would change)
python3 decomp/tools/readability_cleanup.py      # asm-exact leaves
python3 decomp/tools/cleanup_c_readability.py    # readable-C sets
```

## Naming scheme

### Functions

| Situation | Form | Example |
|---|---|---|
| Identity proven by independent evidence (builder records, census `known`, a name string in the image) | canonical name, no suffix | `scatter_copy`, `anc_get_device_by_mic_enum` |
| Behaviour clear from the function's own instruction/body pattern, no external identity | `<stem>__<addrhex8>` | `struct_init_fields__08235c6c`, `ret_const_0__081e4488` |
| Identity not yet established | `fn_<addrhex8>` | `fn_0821643c` |

Rules:

- The address suffix is part of the name: it guarantees uniqueness
  and keeps every name traceable to the census/ledger row.
- Stems describe only what the code demonstrably does
  (`field32_load_off04`, `word_copy_loop`, `opcode_dispatch`).
  Never borrow a plausible SDK/API name unless evidence in the image
  supports it (a referenced string, a known module path such as
  `LM_RoleSwitch.c`, an NVKEY/NVDM id, a RACE/AACP opcode, a CCNI
  msgid). Evidence-based names cite their evidence in the header.
- Pattern stems for the recurring leaf shapes: `ret_const_<k>`,
  `ret_r<N>`, `field<type>_load_off<off>`, `field<type>_store_off<off>`,
  `struct_init_fields`, `word_copy_loop`, `fill_loop`, `scan_loop`,
  `arith_<op>_<operands>`, `field_shuffle`, `leaf_<mnemonic-sequence>`
  (fallback). Types are `u8/u16/u32/u64/s8/s16` as loaded/stored.
- The machine-readable registry is `decomp/names.json`
  (address → name, confidence, evidence, source file, module,
  attribution grade). Since the Task Q restructure the `.S` leaves
  live merged in per-module files under `src/<module>/`; the
  pipeline finds candidates through the manifest `src/modules.json`
  (addr → file + section symbol), each function keeps its own
  `.text.func_<addrhex>` section, and the descriptive name is the
  primary label with `func_<addrhex>` kept as a secondary label at
  the same address. Module attribution itself is graded separately
  (known / evidence / locality / unassigned) — see MODULES.md.

### Variables (readable C)

Ghidra placeholders are renamed by role/type, never by guessed
semantics:

| Ghidra form | Cleaned form | Meaning |
|---|---|---|
| `param_N` | `argN` (or an evidence-based role name) | AAPCS argument N (arrives in rN-1) |
| `uVarN` / `iVarN` / `cVarN` / `sVarN` / `bVarN` / `lVarN` | `u32_N` / `i32_N` / `chr_N` / `i16_N` / `u8_N` / `i64_N` | typed value local |
| `puVarN` / `piVarN` / `ppuVarN` | `uptr_N` / `iptr_N` / `upptr_N` | pointer local |
| `uStack_<off>` etc. | `stack_u32_<off>` etc. | stack local — **the offset is kept** |
| `iRam<addr>`, `uRam<addr>`, … | `g_i32_<addr>`, `g_u32_<addr>`, … | global — **the address is kept** |
| `extraout_rN` | unchanged | Ghidra extra-output register; already descriptive |

Evidence-based role names for parameters are allowed when the body
itself proves the role (e.g. a parameter switched on as an opcode →
`opcode`; a store target → `out_value`; the byte-verified
`scatter_copy` parameters → `src`/`dst`/`end`). The header must say
what the evidence is.

### Never renamed (they are annotations, not names)

- `DAT_<addr>` DSP globals, `LAB_<addr>` and `code_r0x<addr>` labels,
  `func_0x<addr>` callee cross-references — the address *is* the
  information.
- Any address, offset, struct size, or register annotation in a
  comment or doc excerpt.

## Confidence marking

Every cleaned file header carries `[confidence: <level>]` for its
function name:

- **known** — independent evidence outside the function body
  (builder patch records, census `known`, ground-truth tests).
- **evidence** — the image itself names or documents it (name/log
  strings referenced in-body, module path strings).
- **pattern** — systematic descriptive name from the instruction/body
  pattern only. Correct as a description, not a claim of identity.
- **unresolved** — `fn_<addr>`; identity not yet established. The
  header records signature/callees only and says so.

Summaries state facts (inputs, outputs, side effects, registers,
hardware addresses touched) and mark inference as inference. No
speculation stated as fact; unknowns are written as unknowns.

## File headers

Asm-exact leaf (the per-function comment block inside its module
file; shape originally from `gen_asm.py` + `readability_cleanup.py`,
merged by `tools/restructure.py`):

```
/*
 * <name> — flash 0x........ (app+0x......), N bytes, leaf.
 *
 * Behaviour: <one or two factual sentences>
 * Registers: in/out/clobbers per AAPCS.
 * Naming: <evidence or "systematic pattern name ..."> [confidence: <level>]
 *
 * Generated by tools/gen_asm.py ... counts only while the
 * byte-compare in tools/pipeline.py passes. See decomp/STYLE.md.
 */
```

Readable C: a header block with the same fields (name, address,
summary, confidence, naming evidence) prepended above the untouched
Ghidra header/warnings, noting the tier (readable-C is **not**
byte-verified) and the rename scheme used in the file.

## Formatting

- Source layout (since Task Q): per-module files under
  `src/<module>/` (module map: MODULES.md); one function per
  *section* inside them. `decompiled/` mirrors the same module
  split, one function per file, address-based filenames (tooling
  looks those up by address). Shared definitions live once in
  `src/include/` with their evidence cited.
- Comments are `/* ... */` blocks in both `.S` and `.C`; keep them
  concise and factual — a header per function, inline comments only
  where a line is non-obvious (loop heads, predicated blocks,
  barrier instructions).
- Do not reflow Ghidra bodies: whitespace is free, but gratuitous
  reformatting makes rename-only proofs and future diffs noisy.

## Born readable

Later tranches apply this guide at generation time, not afterwards:
`gen_asm.py` already emits the header shape above (with a
`[confidence: pattern]` placeholder the tranche author upgrades when
evidence exists) and stages candidates as flat `func_<addr>.S`
files; before the verdict run, the tranche merges each candidate
into its module file (attribution per MODULES.md) and adds its
`src/modules.json` entry — the pipeline only verdicts what the
manifest names. Any new Ghidra export batch should be run through
`cleanup_c_readability.py` (extended with its name table) before it
is committed, and filed into its `decompiled/<module>/` directory.
