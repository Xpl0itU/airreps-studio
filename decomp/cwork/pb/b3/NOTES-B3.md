# NOTES-B3 — Task PB, worker B3: PA-10 caps discipline

Branch `pb-b3` (off `pb-tranche1` a0f8d9983). Scope per
INTEGRATION-MAP §6/§8-B3/§9: evaluation module + query hook +
Studio flag definitions + payload proposal. No blob patch, no
replay-site change (site unconverted, map gap 4), no package
built, no ledger edits, `custom-manifest.json` untouched,
`build_segment.py` untouched (the module rides the existing
MagicPairing Rust build via a `#[path]` submodule, exactly
like `siv_crypto.rs`).

## 1. Tables, with sources

### STOCK_ADVERTISED (46 pairs)

Source: the programme's own dissection of the stock
opcode-0x0002 blob in `librepods-aacp-reference.md` §9
(header `04 00 04 00 | 02 00 | 27 01`, flash 0x0830AE32 on
S865), cross-checked byte-for-byte against the programme's
unpacked stock image `unpacked_V310.1.865.10_fota.bin.raw`
at file offset 0x1E8E32. The 100-byte fragment (header +
body) hashes to sha256
`9769bcc938ce21352c0cdfaf12b84d95b952c433e9b984c77cc0197fc8acc730`.
The body reads as (identifier, value) byte pairs in stream
order: 46 pairs, 92 bytes, terminated by the next packet
header (`04 00 04 00 09 00 …`) in the fragment. §9 names a
subset of the identifiers ("ids include …"); the table in
`aacp_caps.rs` is the full stream, duplicates (0x00 ×5,
0x01 ×2) included, in stock order. The battery's reference
check re-derives the table from the image bytes and compares
(see §4).

Pairs (id, value), stock order:
0E/02, 02/04, 01/00, 00/00, 10/02, 40/01, 03/02, 00/00,
00/06, 04/00, 00/00, 0A/01, 0F/01, 09/01, 0B/01, 07/01,
00/00, 00/30, 01/00, 00/00, 50/02, A0/02, 90/01, B0/01,
18/02, C0/02, D0/02, 60/01, 11/01, F0/01, E0/02, 12/01,
13/01, 14/01, 15/01, 17/01, 23/01, 24/01, 25/01, 21/01,
22/01, 19/01, 28/01, 26/01, 29/01, 31/01.

### SERVICED (what the live handler services today)

Verified against the current source of
`decomp/src/rust/magicpairing.rs`, `mp_aacp_handle_ext`
(not the brief):

| Surface | Serviced | Evidence |
|---|---|---|
| AACP opcodes consumed (return 1) | 0x30 RequestKeys, 0x31 SendKeys, 0x32 DeleteKeys | dispatch tail of `mp_aacp_handle_ext`; any other opcode returns 0 |
| Opcode 0x09 control writes | identifiers 0x31 (case-tone enable), 0x40 (case-tone volume) only | `id != 0x31 && id != 0x40` returns 0 = stock handling continues |
| Legacy bearer `12 3A …` | consumed (case-tone enable) | head of `mp_aacp_handle_ext` |
| State push | advertises exactly 0x31/0x40 | `mp_send_case_tone_config` / `mp_send_case_tone_volume` |

The 0x0002 list lives in the control-identifier space (its
identifiers overlap the opcode-0x09 control space: 0x17,
0x23–0x29, 0x31, …), so the serviced subset of the
advertised set is exactly {(0x40, 0x01), (0x31, 0x01)} in
stock order. The proximity-key opcodes are a different
namespace (packet opcodes) and have no list entries to trim;
`aacp_caps.rs` records them as `SERVICED_OPCODES` so the
serviced set has one home. Note: control identifier 0x1F
(the buds' own chime volume, which the handler returns 0
for) does not appear in the 0x0002 list at all, so the trim
neither adds nor removes anything for it.

## 2. Flag definitions (Rust `aacp_caps.rs` = Studio `aacpCaps.ts`)

| Bit | Rust name | Studio id | Default | Meaning |
|---|---|---|---|---|
| 0 | `FLAG_CASE_TONE_ENABLE` | `caseToneEnable` | on | advertise control id 0x31 |
| 1 | `FLAG_CASE_TONE_VOLUME` | `caseToneVolume` | on | advertise control id 0x40 |
| 2 | `FLAG_TRIM_TO_SERVICED` | `trimToServiced` | **off** | drop every non-serviced identifier |

`FLAGS_DEFAULT` = bits 0+1 = 3. `FLAGS_TRIM_TO_SERVICED_SET`
= 7. Bits outside `FLAGS_KNOWN` (0b111) are ignored.
Semantics of `evaluate(flags)`: a serviced identifier is
included iff its own flag is on; any other identifier is
included iff the trim flag is off. Output is byte pairs in
stock order, truncated at the caller's buffer capacity
(whole pairs only).

**Maintainer flag list entry:** `trimToServiced` is the one
flag that changes advertised behaviour. It is off by
default, in both the Rust module and the Studio definitions.
Enabling it is a maintainer decision for a future .CUSTOM
build; nothing in this tranche enables it anywhere.

i18n: keys `aacpCaps.caseToneEnable(.description)`,
`aacpCaps.caseToneVolume(.description)`,
`aacpCaps.trimToServiced(.description)` added to
`src/i18n/en.ts`, plus `src/i18n/zh.ts` — ZH is the one
locale typed as a full `Record<MessageKey, string>`, so new
keys must land there too or `tsc` fails (the other locales
are `Partial` dictionaries and fall back to English).

## 3. The magicpairing.rs diff (complete)

Two hunks, +28/−0 lines. (1) submodule declaration beside
`siv_crypto`'s:

```rust
#[path = "aacp_caps.rs"]
mod aacp_caps;
```

(2) one new entry point immediately before
`mp_aacp_handle_ext` (full text in
`decomp/cwork/pb/b3/magicpairing-hook.diff`):

```rust
#[no_mangle]
pub extern "C" fn mp_pb_caps_advertised(flags: u32, out: *mut u8, out_cap: u16) -> u16 {
    if out.is_null() {
        return 0;
    }
    // SAFETY: `out` is non-null (checked above) and
    // `out_cap` is the caller's declared extent for it —
    // the same caller-extent contract every buffer-taking
    // entry in this module relies on. The slice is formed
    // once, used only inside `aacp_caps::evaluate`, and
    // never retained; no other reference to the buffer
    // exists in this module, so no aliasing arises.
    let buf = unsafe { core::slice::from_raw_parts_mut(out, out_cap as usize) };
    aacp_caps::evaluate(flags, buf) as u16
}
```

No existing dispatch path, return value, or state push is
touched; nothing calls the new entry. The one new unsafe
surface is the single slice formation above; its claim was
checked against the code (null check dominates it; the
slice's extent is exactly `out_cap`; it does not escape).
`aacp_caps.rs` itself is pure safe code on slices and
iterators — no `copy_from_slice`, `fill`, dynamic indexing,
zero-init array literals, `unwrap`, or `get_unchecked`
(chain-REFUSED idioms all absent).

## 4. Gate evidence

Commands (NT precedent, map §7). Pre-change baseline was
built and harnessed **before** any edit, on this branch's
starting tree.

Segment build (both runs):
`MP_RUST=1 python3 decomp/tools/build_segment.py --model 865 --baseline custom`

- Pre-change: rc 0; stock confinement `diff_bytes_total:
  7980, diff_bytes_inside_change_set: 7980,
  diff_ranges_outside_change_set: [], confinement_pass:
  true`. module.bin sha256
  `1b8615f43b43d0f2571cb59cadd1abf045ca6e8951f33a2ad9e32104f10d93a6`,
  segment.bin sha256
  `dd97910f9ed501ab720ef78012e97e57759d6ed8b83e2819588a3efdf5cb20c0`.
- Post-change: rc 0; stock confinement `diff_bytes_total:
  7974, diff_bytes_inside_change_set: 7974,
  diff_ranges_outside_change_set: [], confinement_pass:
  true`. module.bin sha256
  `9bf5a58f6e7e4827ad52c3334ae5fee704efb7a0bad46611996428825408f787`,
  segment.bin sha256
  `056080552af219fc4f739ec13151754942783553131737ea1b6b0d34252e5532`.
  A second post-change build reproduced segment.bin
  bit-for-bit (same sha256) — the build is deterministic on
  this tree, so the pre/post diff below is attributable to
  this change alone.
- Pre-vs-post segment diff: 528 bytes in 7 clusters.
  521 bytes inside the module slot (segment offsets
  0x66694–0x66699, 0x66BB4–0x66DBF; slot at 0x65300, 8064
  bytes, size unchanged). The remaining 7 bytes are 5
  single/double-byte changes at 0x4F03A, 0x4F248,
  0x90A74–0x90A75, 0x91AE2–0x91AE3, 0xB15F2: each sits in a
  Thumb branch immediate (`…F0 17…`, `…F7 D6…` patterns) at
  an existing MagicPairing call site, retargeted to the same
  function at its shifted in-slot address (module code grew
  inside the fixed-size slot; `mp_pb_caps_advertised` lands
  at 0x08230BB0 per module.elf nm). No other bytes differ.

Feature harness (both runs, model 865):
`unicorn_harness.py --model 865 --module <seg>/module.bin
--elf <seg>/mp-module/module.elf --expect-deletekeys fixed
--expect-f5 fixed --anydevice --case-sounds
--swipe-volume-memory` (via the venv python
`~/workspace/airreps/mp-build/venv/bin/python`, the
`run_harness` invocation of `build_custom_firmware.py`).

- Pre-change: rc 0, `[PASS]` count 93, `RESULT: all checks passed`.
- Post-change: rc 0, `[PASS]` count 93, `RESULT: all checks passed`.
- `diff harness-pre-full.log harness-post-full.log` — no
  output: **the two harness outputs are byte-identical.**

Caps battery (`decomp/cwork/pb/b3/`): `caps_battery.rs`
(host rustc, `--edition 2021 -O`) dumps `evaluate()` for all
8 combinations of the defined bits plus truncation/empty
cases; `check_caps.py` re-implements the semantics
independently in Python, parses the table and flag constants
out of `aacp_caps.rs`, cross-checks the table against the
stock image bytes, and verifies obligations (a), (b), (c)
over the exhaustive 3-bit space. Verbatim result:

```
checks=49 fails=0
```

Per-flag-word reference results (from the battery dump,
`caps_battery.out`): flags=0 → 44 pairs (both serviced
identifiers removed, nothing else); flags=3 (default) → 46
pairs = stock; flags=7 (trim preset) → 2 pairs, bytes
`40013101` = {(0x40,0x01), (0x31,0x01)} in stock order;
flags=5 → `3101` only; flags=6 → `4001` only; flags=4
(trim, both serviced flags off) → empty.

Unicorn probe of the shipped module bytes
(`caps_probe.py`, module at the harness base 0x0822F300,
entry at 0x08230BB0 from module.elf, no stubs — the function
is pure). Verbatim (`caps_probe.out`):

```
mp_pb_caps_advertised @ 0x08230BB0
flags=3 cap=128 len=92 hex=0E0202040100000010024001030200000006040000000A010F0109010B01070100000030010000005002A0029001B0011802C002D00260011101F001E002120113011401150117012301240125012101220119012801260129013101
flags=7 cap=128 len=4 hex=40013101
flags=3 cap=4 len=4 hex=0E020204
flags=3 cap=0 len=0 hex=
flags=3 out=null len=0
```

The flags=3 output equals the stock blob body byte-for-byte
(same hex as the battery's flags=3 line and as the image
bytes at 0x1E8E32+8).

Studio: `npx vitest run src/lib/aacpCaps.test.ts` — 6/6
passed. Full `src/lib` suite (`npx vitest run src/lib`):
`Test Files 2 failed | 62 passed (64)`, `Tests 2 failed |
1402 passed (1404)` — the two failures are
`huilian-fota.test.ts` (OTA chunk-echo retry timing) and
`race.test.ts` (H22 late-reply timing), both timing tests in
code this tranche does not touch. Control run with the
tranche's `src/` changes stashed: the same `race.test.ts`
test fails on the pristine tree and `huilian-fota` passes
solo with the changes applied — load-dependent flakes
(host load average was 14–22 during the full run), not
regressions from this change. TypeScript `npx tsc -b`:
zero errors outside `e2e/`; the 192 `e2e/` errors are all
`playwright-core` module-not-found from the borrowed
node_modules (pre-existing environment artefact, present
before this change). (node_modules in this worktree is a
symlink to the fork-rewrite checkout's; no dependency
change.)

## 5. Payload proposal (draft text for RESULTS-PB.md)

> **PA-10 payload proposal.** Phase B delivers the caps
> evaluation as a proven, inert module: `aacp_caps.rs`
> evaluates the advertised set from a flag word (default =
> the stock set exactly; opt-in trim = exactly the serviced
> subset {0x31, 0x40}), exposed as the pure query
> `mp_pb_caps_advertised` in the MagicPairing module, with
> the flag surface defined for Studio in `src/lib/aacpCaps.ts`.
> Nothing consumes the evaluated set yet. A future
> integration that makes the trim real needs, in order:
>
> 1. **Conversion of the 0x0002 replay site.** The blob at
>    flash 0x0830AE32 (S865) is replayed by stock code in the
>    AACP session-setup path that has no converted source
>    today (INTEGRATION-MAP §6, gap 4). That path must be
>    converted (C-first, per the conversion programme) or
>    otherwise hooked at a converted boundary so the replayed
>    list can come from `evaluate()` instead of the static
>    fragment. Until then the advertised set on the wire is
>    the stock set, whatever the flags say.
> 2. **A flag delivery path.** The flags are .CUSTOM options
>    in Studio (`aacpCaps.ts`); a build-time or NVKEY-carried
>    route from the Studio option to the bud-side flag word
>    must be chosen at integration time (no build-time option
>    mechanism for module behaviour exists today, map §6).
> 3. **The exact advertised-set diff the trim would
>    produce** (from the battery, flags 3 → 7): the list
>    shrinks from 46 pairs / 92 bytes to 2 pairs / 4 bytes,
>    keeping exactly (0x40, 0x01) and (0x31, 0x01) in stock
>    order and removing these 44 pairs: 0E/02, 02/04, 01/00,
>    00/00, 10/02, 03/02, 00/00, 00/06, 04/00, 00/00, 0A/01,
>    0F/01, 09/01, 0B/01, 07/01, 00/00, 00/30, 01/00, 00/00,
>    50/02, A0/02, 90/01, B0/01, 18/02, C0/02, D0/02, 60/01,
>    11/01, F0/01, E0/02, 12/01, 13/01, 14/01, 15/01, 17/01,
>    23/01, 24/01, 25/01, 21/01, 22/01, 19/01, 28/01,
>    26/01, 29/01. The packet's length field (the `27 01`
>    word after the opcode) and any live-value patching the
>    replay performs must be re-derived at that point; the
>    evaluation module emits the pair list only.
> 4. **Host-behaviour check before enabling the trim in any
>    shipped build:** the trim changes what hosts are told;
>    per the dossier it is a maintainer flag-list item, and
>    the 0x004D question (gap 5) stays open — this proposal
>    does not assume TB honours host feature flags.

## 6. Named gaps / remaining work

- Replay site unconverted (map gap 4): the evaluated set
  does not reach the wire. Integration path in §5.
- Host 0x004D honouring unknown (map gap 5): not assumed
  anywhere in the module; the module header says so.
- Studio options UI wiring: this tranche delivers the flag
  *definitions* (names, bits, defaults, labels) only. A
  rendered options surface (a control card or a
  custom-manifest listing) is remaining work — the manifest
  edit is the coordinator's Phase C call, and no editor
  component was built here.
- Models 705/605: the harness gate was run on 865 only (the
  brief's minimum). The caps module is target-independent
  (no per-target constants), but the 93/93 × 3 NT precedent
  is not re-proven here; a Phase C sweep can run the same
  build+harness on 705/605 unchanged.
- The 0x0002 pair grammar: (id, value) byte pairs is the
  reading the programme's dissection and the fragment's own
  termination support; §9 of the reference names identifiers
  without stating a pair grammar. If a future capture shows
  a different grammar for the head of the list, the table —
  one constant — is the only thing that changes; the flag
  semantics and obligations are stated against the table.
- Boot trace (map §7 step 4) not run: the change adds an
  uncalled pure function; the harness-output identity and
  the confinement diff are the evidence offered instead.
