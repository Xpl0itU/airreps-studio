# DSP peripheral models — for the Xtensa (DSP0) emulator track

Date: 2026-12-14. Source: static census of the DSP0 main image
(`dsp0_s865_V310.1.865.10.CC.bin`) plus the dynamic drives in
`emulator/xtensa.test.ts`. No personal names are used; "the
maintainer" is the project owner. This is the DSP-side companion
to the CM4 programme's `emulator/docs/timing-model.md`: the same
standard applies — a peripheral is modelled only to the contract
the firmware code itself proves, latencies and hardware-owned
behaviour are labelled MODELLED, and anything the code does not
prove stays unmodelled and fails loud.

## 1. The audio hardware register window, 0xC9010000–0xC9012000 (Task CB)

### 1.1 Census [PROVEN]

239 L32R references to `0xC901xxxx` literals in the DSP main
image (Ghidra's L32R dump, `ghidra_out/l32r.txt`), naming **111
distinct register addresses** at offsets `0x0000`–`0x1638`, in
41 Ghidra-attributed functions; the remaining references sit in
extents Ghidra did not bound, all inside the audio module area
(file `0x4A059`–`0x50525`). The S605 DSP0 image carries the same
literal family over the same offset range. **All eleven corpus
DSOs contain zero `0xC901xxxx` literals** (aligned scan): the
loaded modules — including the hw_vivid_pt module, DSO #00 —
never address the block directly; every access is main-image
code. Referenced offsets cluster as:

| Cluster (offset) | Shape | Representative users (XIP) |
|---|---|---|
| `0x0000`–`0x0174` | interface bank A control + 4 channel-gain pairs (`0x124/0x12C` … `0x154/0x15C`) + `0x168`–`0x174` | init `0x0805DA84`, getter `0x0805D92C`, `0x0805DDF0`, `0x0805E950`, `0x080603F4`, `0x080612F0` |
| `0x021C`–`0x0220` | two registers | `0x0805E51C` |
| `0x0400`–`0x0468` | interface bank B: mirrors bank A's control head (`0x400/0x404/0x40C`) + channel pairs at `0x450/0x458`, `0x460/0x468` | init `0x0805DA84`, getter `0x0805D92C` |
| `0x0500`–`0x0508` | three registers | `0x08060094` |
| `0x0600`–`0x0648` | per-interface parameter group | `0x08059A38`, `0x0805E374`, `0x0805FB20`, `0x0805FD20`, `0x08060910` |
| `0x0900`–`0x0950` | global controls | getter/setter pair `0x08059848`/`0x08059890` (fields of `0x93C`–`0x950`), getter `0x0805D92C` (bits 1,3 of `0x900`) |
| `0x1004`–`0x10D0` | table/coefficient area, written in runs | upload `0x0806110C` (writes `0x1010`–`0x101C`, `0x10AC`, `0x10B0`), `0x0805DF80`, `0x0801E6D0` |
| `0x1604`–`0x1638` | second control group (OMIX applier cluster) | `0x0803C2E4`, `0x0803C338`, `0x0803C44C` |

Access styles, all proven from the code: (a) direct L32R-named
addresses, loaded and dereferenced in place; (b) **every write
in the image goes through the framework's masked-field setter**
(RAM `0x0428084C`, decoded on the booted core):
`*addr = (cur & ~mask) | (value & mask)` — a read-modify-write,
so a model of this block must return the last written value on
reads; a sibling at RAM `0x04280867` is the halfword form;
(c) the block base passed as an argument (fn `0x0805D64C` hands
`0xC9010000`, a buffer and counts 270/1000 to a RAM helper at
`0x0427BDB8` — a register-dump/enumeration shape).

### 1.2 The configuration getter on stream_init's path [PROVEN]

`stream_init` calls XIP `0x0805D92C` indirectly (literal-loaded
function pointer, call site `0x0806746E`) as its last step
before the Task BZ stop. The getter is a pure reader — no
writes, no loops:

* if out0 ≠ NULL: `*out0 = *(0xC9010000) & 0x3F`, then it loads
  `*(0xC9010400)` as an FP operand (see §1.4) and stores `*out0`
  again;
* if out1 ≠ NULL: `*out1 = (*(0xC9010014) & 0x000F0F0F) +
  ((*(0xC9010900) & 0xA) << 23)` — a status/config word composed
  from nibbles of bank A's `0x14` and bits 1,3 of the global
  `0x900`, shifted to bits 24,26.

The dedicated init routine `0x0805DA84` programmes both banks
through the setter with audio-shaped values: full writes of
`0xFFFFFFFF` to `0x0004`/`0x0404`; field clears with mask
`0x03FF03FF` (two 10-bit fields) at `0x0008`/`0x000C`/`0x0010`;
`0x77777777`-masked clear at `0x0030`; `0x00770077` at `0x040C`;
unity values (`0x100` in the low field, `0x10000` in the high
field) across the channel-gain slots `0x124`–`0x15C` and
`0x450`–`0x468`.

### 1.3 Contract: there is no completion semantics to model [PROVEN]

A poll search over every user function (backward branches whose
loop body loads from the block) finds exactly one loop — the
OMIX applier `0x0803C44C`'s **bounded** coefficient upload
(iterates a RAM table, copying five words per entry into
`0x1620`–`0x1634`) — and no unbounded wait anywhere. No user
spins on a status bit, no write is followed by a done-check,
and no interrupt/DMA handshake appears in the user set:
registers are programmed and take effect immediately, and
reads sample current state. The CM4 programme's
"write-then-poll" completion pattern does not exist here, so
**no completion behaviour and no latency is modelled** — there
is nothing code-provable to attach them to.

### 1.4 Identity [INFERRED from proven usage]

The block is the DSP-side **audio hardware (AFE-class)
register file**: two mirrored interface banks with per-channel
gain pairs, a global control group, per-interface parameter
groups, and a coefficient/table upload area, programmed by the
hal_audio-layer code that the ANC/vivid stream path configures
at stream init. The name rests on the usage facts of §1.1–1.2
(two banks, channel gains at unity defaults, 10-bit
sample-sized fields, table uploads from the OMIX applier); the
vendor's own block name is not in the image.

### 1.5 The model (in `emulator/xtensa.ts`)

`XtensaCore.installAudioMmio()` registers
`0xC9010000`–`0xC9012000` as store-and-return memory with the
shared access log (`mmioLog`), zero-initialised — the same
model class as the `0xA0000000` window. The modelled span ends
at `0x2000` (the highest census offset is `0x1638`); accesses
past it still fault, so any user the census missed announces
itself instead of silently succeeding. Pinned synthetically in
`emulator/xtensa.test.ts` ("audio register window …") and by
the stream_init drive (§2).

### 1.6 Dynamic result [PROVEN]

With the model in place, the Task BZ drive's stream_init runs
**78,586 instructions** (was 78,580): the getter's first two
reads complete against the model (R `0xC9010000` = 0,
R `0xC9010400` = 0, logged; no writes), and the run stops six
instructions later at the word `0x6A7540` (XIP `0x0805D946`),
decoded as the FP Newton-step instruction **maddn.s** — a
wall of a different class (instruction semantics, not
peripheral modelling). maddn.s stays unimplemented: its
result (f7) is never stored or returned at this, its only
dynamically reached site, so the site cannot settle the
semantics, and neither reference decoder defines them
(the core's fault text records this). Settling observations:
a site where an maddn.s result is observably consumed, a
hardware differential, or the vendor FP documentation for
this core configuration. Until then the getter's second half
(and the `0xC9010014`/`0xC9010900` reads behind it) is not
reached dynamically, though its contract is fully read
statically (§1.2).

**Task CC cross-reference:** the corpus-wide maddn.s
census is complete and the verdict is *narrowed, not
settled* — every credible site in both DSP0 images has a
dead result (this getter's included; its S605 twin is
byte-identical), no div0-seeded Newton sequence exists
in the corpus to pin the step formula, and no public
reference defines it. The narrowed candidates and the
named settling observations are recorded in
`dsp-emu/docs/xtensa-execution.md` (Task CC entry) and
the census numbers in `dsp-emu/census/CENSUS.md`; the
census tool is `dsp-emu/tools/maddn_census.ts`. The
model in §1.5 is unaffected and stream_init's dynamic
reach is unchanged.
