# RESULTS-NT — Custom code ported to Rust (MagicPairing first)

Task NT (the maintainer's directive, 2026-12-29 22:47): "MagicPairing
and other existing and future custom code has to be ported to rust
too following the existing rust-porting rules." Standing rule
recorded with the task: all custom (non-stock-derived) code,
existing and future, gets a Rust port under the same rules as the
conversion ports (idiom standard v2 + the IX idiom table; baseline
= the custom C implementation; feature harnesses must pass on the
swapped build).

Hard boundaries held: v5 and its manifest are frozen (no
shipped-generation, placed-source or package changes on main);
the port lands as source + gate evidence only, staged for JV3;
nothing was flashed and no package is published. The two scratch
packages assembled for the boot leg (§4, gate iv) were emulator
inputs only, built in the disposable worktree and never committed;
the worktree's tracked package/manifest files were restored
byte-identical afterwards (verified with git status).

## 1. Inventory — the denominator

Exhaustive sweep of the tree for custom (non-stock-derived) code.
No sampling.

### (a) Standalone modules — 2

| Module | Source | Slot | Disposition |
|---|---|---|---|
| MagicPairing | `decomp/src/magicpairing/` (magicpairing.c 1038 lines, siv_crypto.c 276, trampoline.S, airoha_targets.h, targets.json) | 8,064 B (865 `0x0822F300`, 705 `0x0822F2E0`); 7,036 B cave form (605 `0x0822FBF8`) | **PORTED here** (§2, gates §4) |
| FastPair (P1) | `decomp/src/fastpair/` (fastpair.c 859, fastpair_crypto.c 207, headers) | 12,616 B (865 `0x0822BDD8`, 705 `0x0822BDB8`, 605 `0x0822C8F0`), opt-in `--fast-pair`, never shipped | **NOT ported — blocker, §5** |

No other standalone custom C exists anywhere in the tree.

### (b) Embedded in stock records / placed data

- **B1 — 12 native-form functions** (4 per model × 3 models),
  hand-written Thumb.S in `decomp/src/ultra/<model>/native/`,
  selected by build_segment.py's NATIVE dict. **None has a Rust
  port**; their ledger rows carry the stock C forms. Their Rust
  life is the host record's port carrying the native form as a
  recorded deliberate divergence — follow-on list, §6.
  - S865: apple_mode_gate `0x08263B0C` (constant-true stub),
    popup_is_enabled `0x0825CDB4` (cached, default ON),
    popup_mode_is_conditional `0x0825CE28` (default ON),
    volume_swipe_prompts `0x0824FE24` (up-click prompt 0x32→0x2E).
  - S705: `0x0825FD84`, `0x082597C8`, `0x08259844`, `0x0824C944`
    (same four roles, same order).
  - S605: `0x08261EE0`, `0x0825B864`, `0x0825B8D8`, `0x0824E2CC`
    (same four roles, same order).
- **B2 — placed data sections**: bt_name rodata (865
  `0x0831788C`, 705 `0x0830F7A0`; the 605 form is sections inside
  `bt_name_605.S`, including the NAME_RESET length immediates
  inside host record `0x0825A830`, which has no .rs); the DID
  legacy vendor byte 0x94→0x4C (865 `0x0832938D`, 705
  `0x08321289`) — opt-in `--did-apple-vendor` only, **not
  shipped**. Data: no port applies (the 605 host record is on the
  §6 follow-on list).
- **B3 — 77 generated hook/pointer sites** (MagicPairing 32 +
  FastPair 45 across the three models, from the modules'
  targets.json). The Rust swap keeps the module symbol names, so
  the sites are unaffected (verified by gate iii: the only
  out-of-slot byte changes in the swapped segment are these
  sites' encodings, §4).
- **B4 — NVDM edits**: records 3901/F202/F203 (name →
  "AirPods Pro") and FC06 (build tag), via
  `decomp/tools/nvdm_assemble.py` + `decomp/src/data/nvdm-defaults.json`.
  Data, no port.
- **B5**: nothing custom in startup/nvdm/boot/bt/app beyond the
  census conversions. The NR double-connection fix has no source
  home in this tree (it lives on branch `nr-fix`); its records
  are C conversions — follow-on, §6.

### (c) Data — no port applies

29 MP3 (28 ULTRA-adopted + 1 ours, Slide_Up
`YFY_NT_Slide_Up.mp3`, rid 0x010E, in `decomp/src/data/rofs/`),
2 generated prompt tables (`decomp/src/data/prompt-tables.json`;
our insertion is prompt 0x2E), and the NVDM default values (B4).

### Out of tree (classified, out of scope)

`scripts/magicpairing/` (superseded shipped-form copy; its live
use is the harness/oracle reference) and three Xtensa trees
(AB1561M / AB1562AE / AB1562E-1563E — other chips, own builders).
None are TigerBuilder build inputs.

## 2. The MagicPairing port

Files (new):

- `decomp/src/rust/magicpairing.rs` — crate root: per-target
  stock-address tables (the C header's three variants, selected
  by the same `--cfg TARGET_*` names the C build passes as
  `-D`), the `fw_*` FFI boundary (one scoped transmute + call per
  wrapper, the FN_THUMB shape), the state/NV/session layouts with
  compile-time assertions (State = 312 B, swipe fields at offsets
  310/311, NV record = 100 B with acc_ratchet at 8 — the harness's
  and the persisted format's proven values), and all module logic.
- `decomp/src/rust/magicpairing/siv_crypto.rs` — the AES-SIV /
  CMAC / KDF / RPA unit, transcribed from siv_crypto.c.
- `decomp/cwork/tools/mp_diff_test.py` — the gate (i) driver (§4).
- `decomp/tools/build_segment.py` — an `MP_RUST=1` switch inside
  `build_mp_module`: default (unset) is the C path, byte-identical
  to before; set, the module is built from the Rust port and the
  C sources are not compiled (swap, don't mix).

Transcription notes (fidelity traps found by reading the C in
this tree, each verified by the gates):

- The hook layer follows the C as it stands: SendKeys is
  collect-then-apply (P1 ratchet-epoch rules, FC/master TLVs),
  DeleteKeys is scoped (P4) or full with the F3 identity
  rotation, `mp_aacp_send_0031_hook(slot, orig_buf, orig_len)`
  returns void and sends keys + the case-tone push + the AWS
  sync, `mp_init_hook` allocates the state via fw_malloc and
  registers the CID 0x0030 node itself, `mp_write_info_rsp_hi`
  writes `orig_hi | 0x00010000` through the stock LE writer,
  the link-key hook checks the cache first (key_type 0x05) and
  falls through to the stock store, the swipe hooks take their
  real ABI (read hook: 5 args, the 5th supplied by the
  trampoline from the caller's stack slot; the tracked-state
  gate is dm(addr,1,0) / DID rc==0 with vendor 0x004C at
  DID+2 / peer(addr, rc)), and `mp_ble_adv_encrypt` takes no
  arguments and AES-encrypts the advertisement payload tail.
- `MP_DIAGNOSTICS` is excluded: it is an analysis-only build
  flavour, never shipped (Task NS verified the shipped module
  is MP_DIAGNOSTICS-free); the crate is the release form, and
  the state layout is the release layout.
- `trampoline.S` is not ported: the assembly hook trampolines
  are the register-level hook-entry shims the stock call sites
  land on (two of them marshal the swipe hooks' r4/r5 caller
  registers into the C ABI); they call the ported functions by
  name and stay as they are — the no-assembly rule's
  strictly-necessary, pre-existing case.

Idiom compliance (v2 + IX table), measured on the object:

- **0 undefined symbols** (the C module ELF also has 0; the
  module link is standalone, so any libcall reference would
  fail the build). Getting there took three measured fixes,
  recorded here because they are the port's real idiom content:
  (1) all byte movement goes through the module's own
  `mp_memcpy`/`mp_memset` (volatile element loops, kept out of
  line with `#[inline(never)]` — the C's own shape); ad-hoc copy
  loops, even constant-count ones, are recognised by LLVM and
  lowered to `__aeabi_memcpy` (measured in isolation and in the
  crate object). (2) Local buffers are constructed in place by
  the `zbuf!` macro (MaybeUninit + full write before any read,
  via mp_memset): a zeroed buffer *returned* from a helper is
  materialised through a temporary + `__aeabi_memcpy` whenever
  its address escapes (measured). (3) Every runtime-indexed
  local-buffer access goes through raw pointers derived from
  the owned array — no dynamic slice/array indexing survives,
  and the object's undefined-symbol list confirms no
  `panic_bounds_check` either.
- Exported symbol surface = the C module's, name for name
  (22 symbols: the 21 `mp_*` entries + `mp_l2cap_cid30_cb`,
  a local symbol in the C that the harness resolves via nm;
  global in the port — a symtab-only difference).
- No `copy_from_slice`, `fill`, `sort_unstable`, dynamic slice
  indexing, read zero-init array literals, `unwrap`, or
  `get_unchecked` anywhere in the crate.

Recorded build config: rustc `--edition 2021 --crate-type lib
--emit obj --target thumbv7em-none-eabi -C opt-level=z
-C target-cpu=cortex-m4 -C codegen-units=1 -C panic=abort
-C overflow-checks=off -C debuginfo=0
-C llvm-args=-enable-machine-outliner=never --cfg <TARGET_*>`,
with `.ARM.exidx`/`.ARM.extab` stripped (the census path's
treatment). Why z, not the census default s: at opt-level=s the
port measures 7,644 B of text and, with the 88 B trampoline,
exceeds the S605 cave (7,036 B); at z the object measures
6,814 B and the linked module content is 6,620 B, fitting every
slot. The gates below are config-independent (behavioural), and
the config is recorded here and in build_segment.py.

`make rust` (the whole tree, the new crate included): see §7.

## 3. Sizes (swap builds, gate iii inputs)

| Model | C content | Rust content | Δ | Slot |
|---|---|---|---|---|
| 865 | 5,296 B | 6,620 B | +1,324 B (+25.0%) | 8,064 B |
| 705 | 5,296 B | 6,620 B | +1,324 B (+25.0%) | 8,064 B |
| 605 | 5,296 B | 6,620 B | +1,324 B (+25.0%) | 7,036 B |

Rust module.bin (padded) sha256: 865
`1b8615f43b43d0f2571cb59cadd1abf045ca6e8951f33a2ad9e32104f10d93a6`,
705 `8355e2236a9eb9b3a1d2e5f1913521ead74c7a6e856f0ade17fbb709560b5ab6`,
605 `d31fd97f3dd130619dfdb077173c3fd906182a8764ca19da494a5f8c54050741`.
Rust segment sha256: 865
`dd97910f9ed501ab720ef78012e97e57759d6ed8b83e2819588a3efdf5cb20c0`,
705 `3b638988b9efe5cc4cafe190b1e5c8f990a072d5dc0d1a9a515bad8f7b8a0236`,
605 `42e3b64ec8ffb85a1466ad690ced338569498e86fd5393a7313523cf7093c800`.
(C baselines re-derived this run: module sha256 865
`c6ad51bcf2050196…`, 705 `738135ca76cc1a…`, 605
`8de322be612608…`; segment sha256 865 `3996c307f25244d3…`
(the standing confinement figure), 705 `c34efeb2046671…`, 605
`e34ddece8c44dd…` — all match the recorded figures.)

## 4. Gates — MagicPairing

### (i) Differential, C vs Rust (mp_diff_test.py)

134 scripted steps per model, run on both builds under the
stock harness's mocks, with the full observable state compared
after every step (return values, NV store, every mock
interaction log, allocator cursors, and the state/heap/
connection/buffer/packet-pool/list-head/advertisement memory).
The one layout-dependent observable — the state node's `cb`
field, which holds each build's own `mp_l2cap_cid30_cb`
address — is verified against each build's own symbol and then
masked. Battery: init (×2), the crypto surface (SIV
encrypt/decrypt at lengths 0,1,15,16,17,31,32,38,48,64,65,80,
81,96,128,200 — the >80 lengths exercise the F5 large path —
plus tampered-ciphertext decrypts, KDF1 at 0/1/3/64/65 steps,
KDF2, KDF3, RPA, ECB, the memory primitives), SendKeys in all
P1 forms, RequestKeys at 5 masks, the 0x0031 send hook, the
full handshake (same-ratchet and host-ahead-3), Msg1 wrong
hint, Msg3 without a session, the Ratchet/Ping/unknown/
bad-version CID 0x0030 surface, AWS receive (new IRK, repeat,
bad magic, short, wrong event), both case-tone bearers +
control writes + clamping + non-claiming, scoped + full
DeleteKeys, the swipe hooks through their trampolines (learn,
tracked getter, tag mismatch, max-level bound, selector/record
gates, DID-vendor gate), the link-key hook hit + miss, the
InfoRsp hook, the ATCI stub, BLE adv encryption, and a second
stateless instance pair for the no-state paths.

**Result: IDENTICAL on all 134 steps, on all three models**
(865, 705, 605 — the step counts and the instruction counts
below are the same for the three builds; the code differs only
in target addresses).

Instruction counts (MZ format; executed instructions counted
by a UC_HOOK_CODE hook over the module's address range during
the identical battery above — the module has no census record,
so this battery is its counting route; the stock-function mocks
are Python and are not counted). Seconds are the standing
lower-bound estimate (instructions ÷ 208 MHz, CPI 1.0);
hardware wall-clock is unmeasured.

| Section | C insns | Rust insns | Ratio | C est. | Rust est. |
|---|---|---|---|---|---|
| crypto | 486,766 | 646,730 | 1.3286 | 0.00234 s | 0.00311 s |
| init | 2,728 | 3,269 | 1.1983 | 0.00001 s | 0.00002 s |
| sendkeys | 8,243 | 10,248 | 1.2432 | 0.00004 s | 0.00005 s |
| requestkeys | 2,485 | 4,804 | 1.9332 | 0.00001 s | 0.00002 s |
| handshake | 41,973 | 55,389 | 1.3196 | 0.00020 s | 0.00027 s |
| cid30_misc | 1,922 | 2,163 | 1.1254 | 0.00001 s | 0.00001 s |
| aws_rx | 5,322 | 6,084 | 1.1432 | 0.00003 s | 0.00003 s |
| case_tones | 628 | 980 | 1.5605 | 0.00000 s | 0.00000 s |
| deletekeys | 4,636 | 5,578 | 1.2032 | 0.00002 s | 0.00003 s |
| swipe | 916 | 1,095 | 1.1954 | 0.00000 s | 0.00001 s |
| linkkey/inforsp/atci | 109 | 136 | 1.2477 | 0.00000 s | 0.00000 s |
| ble_adv | 1,370 | 1,692 | 1.2350 | 0.00001 s | 0.00001 s |
| no_state | 770 | 950 | 1.2338 | 0.00000 s | 0.00000 s |
| **TOTAL** | **557,868** | **739,118** | **1.3249** | **0.00268 s** | **0.00355 s** |

Direction, plainly: on this battery the Rust module executes
**+181,250 more instructions than the C (+32.49%, +0.871 ms
estimated)** — slower, concentrated in the crypto section
(+159,964 of the +181,250), where the C's plain loops are
word-optimised by GCC and the port's memory primitives are
deliberately volatile byte loops (the price of the
no-libcall discipline at opt-level=z). The module runs on
pairing events, not in the audio path; the delta is recorded
for the benchmark consolidation (Task NU) as measured, not
waived.

### (ii) Feature harness on the swapped build

The stock Unicorn harness battery (93 checks: `--expect-deletekeys
fixed --expect-f5 fixed --anydevice --case-sounds
--swipe-volume-memory`) on the Rust modules: **93 PASS / 0 FAIL
on each of 865, 705, 605**, and the full harness output is
**byte-identical to the C baseline's output** on each model.
The package builder's own audit harness step (same battery)
also reports 93/93 on the Rust-module build (§4 gate iv).

### (iii) Segment build with the swap — confinement

`build_segment.py --baseline custom` with MP_RUST=1, all three
models, rc=0. Segment diff vs the C-module baseline: 865 —
6,512 differing bytes; 705 — 6,511; 605 — 6,492. **Every
differing byte lies inside the module slot or inside one of
the module's 11 declared hook/pointer sites** (865: 24 bytes
in sites; 705: 21; 605: 24; 0 unexplained on every model).
The site bytes are the branch/pointer encodings that name
module symbols; their values necessarily change when the
module's internal layout changes. No other byte of the
segment moves.

### (iv) Boot trace on the swapped build

Judgement call, flagged: the emulator's verified loader
rejects hand-spliced images by design, so this leg was
executed by assembling full packages with the committed
builder (`scripts/build_custom_firmware.py --model 865`) in
the disposable worktree — once with the C module, once with
MP_RUST=1 — purely as emulator inputs. Both packages are
scratch artefacts; neither is committed, published, or
flashed, and the worktree's tracked package/manifest files
were restored afterwards.

The builder's full audit passed on the Rust build (round-trip
exact, header/segment SHA-256 recomputed, stock confinement,
NVDM diff = exactly {3901, F202, F203, FC06}, ROFS audit,
harness 93/93). Boot traces (emulator CLI, 50,000,001-cycle
budget), run directly on both scratch packages:

| Build | Instructions | Cycles | Reason | PC | Fault events |
|---|---|---|---|---|---|
| stock (control) | 24,002,595 | 50,000,001 | budget | 0x4000920 | 1 (stock's own) |
| C module | 24,002,595 | 50,000,001 | budget | 0x4000920 | identical |
| Rust module | 24,002,595 | 50,000,001 | budget | 0x4000920 | identical |

The single fault event is byte-identical across all three
(cycle 6,938,006, exception 5, address 0x1C20B608, PC
0x081E50D2 — stock's own BusFault). **Boot trace unchanged.**
(The module is not executed inside the boot window; the
trace equality is the expected and required outcome.)
Scratch package sizes: C variant 1,616,128 B (sha256
`8b13744434583b81…`), Rust variant 1,617,152 B (sha256
`262bb2ae81229903…`).

## 5. FastPair — class (a), not ported (blocker)

FastPair's C baseline is a moving target: a concurrent
programme has uncommitted edits in the integration tree to
exactly its sources (`decomp/src/fastpair/fastpair.c`,
`airoha_targets.h`, `targets.json`, `decomp/src/include/fastpair.h`,
`scripts/fastpair/fp_module_build.py`,
`scripts/fastpair/unicorn_harness.py`, plus new gate scripts),
and its P3 module-state-home defect is undecided (the Fast
Pair plan's named blocker). A behaviour-identical port cannot
be gated against a baseline that is changing underneath it,
so no FastPair port lands in NT. Its gate harness exists
(`scripts/fastpair/unicorn_harness.py`); the port becomes
possible — and is owed, under the standing rule — in the
tranche where the Fast Pair programme freezes its C.

## 6. (b)-class follow-on list

Rust life = the host record's own port carrying the change as
a recorded deliberate divergence; none of these is ported in
NT:

1. The 12 B1 native-form records (§1): 865 `0x08263B0C`,
   `0x0825CDB4`, `0x0825CE28`, `0x0824FE24`; 705 `0x0825FD84`,
   `0x082597C8`, `0x08259844`, `0x0824C944`; 605 `0x08261EE0`,
   `0x0825B864`, `0x0825B8D8`, `0x0824E2CC`.
2. NAME_RESET host record 605 `0x0825A830` (carries the
   bt_name_605 length immediates; no .rs exists).
3. The NR-fix pair — refresh `0x081FA540` and
   rhos_event_handler `0x081FAB14` (865): C conversions on
   branch `nr-fix`; when they are ported, the ports must
   carry the maintainer-approved partner-absent divergence
   (INVESTIGATION-T1 §10) as a recorded divergence.

## 7. Tree check

`make rust` over the whole tree with the new crate included:
**all 571 crates compile, rc=0** ("rust: all ports compile"),
the new crate under the Makefile's default config as well as
its recorded module config (warnings: two cosmetic
private-interface notes on the extern entry points' private
layout types).

## 8. Standing rule (restated)

New custom code lands with its Rust port in the same tranche,
or the tranche reports why not (as §5 does for FastPair).
Ports of custom code follow the conversion rules unchanged:
idiom standard v2 + IX table, baseline = the custom C,
feature harness on the swapped build, differential against
the C, confinement, boot leg, counts in MZ format.

## 9. Landed files

- `decomp/src/rust/magicpairing.rs` (new)
- `decomp/src/rust/magicpairing/siv_crypto.rs` (new)
- `decomp/cwork/tools/mp_diff_test.py` (new)
- `decomp/tools/build_segment.py` (MP_RUST switch; C path
  byte-identical when unset)
- `decomp/cwork/RESULTS-NT.md` (this file)

Nothing else. v5, its manifest, the ledgers and the census
files are untouched.
