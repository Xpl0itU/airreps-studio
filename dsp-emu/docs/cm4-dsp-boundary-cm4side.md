# CM4 ↔ DSP0 boundary — the CM4-side view (S865, V310.1.865.10)

Date: 2026-12-12. Companion to `dsp-firmware-map.md` (DSP-side) and
`anc-control-path.md` (DSP-side ANC). Scope: what the **CM4 application
segment** (flash XIP `0x081CA000–0x08367000`, unpacked raw `0x0A8000`,
length `0x19D000`) proves about loading, booting, clocking and talking
to DSP0. Method: string/literal-pool scans over the whole segment,
census-guided (`census-s865.json`) Capstone disassembly of the CCNI,
clock and exception clusters, and the decoded scatter table in
`s865-app-map.md`. Nothing was executed; nothing was flashed. No
personal names are used; "the maintainer" is the project owner.

Every fact is marked **proven** (bytes/code cited) or **inferred**
(interpretation of proven facts). Where the CM4 app is silent, this
document says so instead of guessing.

## Key addresses (all proven as referenced by CM4 code, unless noted)

| Address | What | Evidence |
|---|---|---|
| `0xA2200000` | `ccni_cm4` register block (CM4-originated CCNI) | region table entry @ flash `0x0832213C`; code below |
| `0xA2210000` | `ccni_dsp0` register block (DSP0-originated CCNI) | region table entry @ `0x0832214C`; code below |
| `0xA21F0000–0xA21F0218` | `hw_semaphore_reg` block | region table entry @ `0x0832215C` |
| `0xA2090000` | system/bus config block (identity **inferred**: programmed at reset + by the CCNI-adjacent cluster) | reset code, `s865-app-map.md` step 2; §2 |
| `0xA2230000` | control block written only from the CCNI registration path (+0x10/+0x14/+0x18) — DSP-related, identity **inferred** | fn `0x081D053C`, §2 |
| `0xA2110000` (+0x0C, +0x150, +0x564 used) | power-management (SPM-like) block — **inferred** identity | AT+SM handler cluster `0x081E16xx`, §2/§5 |
| `0xA2240044` | status/reset register polled until 0 by the power handler | `0x081E1696` |
| `0xA2020000` | `cksys` clock block; field register at +0x230 | region table `cksys_230/280/304`; fn `0x081CD8EC` |
| `0xA2030B00/B30/B60` | `cksys_xo_clk` registers | region table @ `0x083221FC+` |
| `0xA2040100/0200` | `mixedsys_d` registers; divider fields at +0x200 | region table; fn `0x081CD770` |
| `0xA2050004/0028/0038` | `xpll_ctrl` registers (PLL control) | region table @ `0x0832224C+` |
| `0xA2060014` | `dcxo_pwr_ctrl` | region table @ `0x0832227C` |
| `0xA2220300` | `cksys_bus_clk` | region table @ `0x0832228C` |
| `0x0428FC5C` | CCNI **TX payload array**: 8 ch × 8 B (2 words/ch) | send fn `0x14201E24`, §3 |
| `0x0428FC9C` | CCNI **RX payload array**: 8 ch × 8 B | ISR `0x081D0074`, §3 |
| `0x0428FCDC` | per-channel CCNI registration/flag words (32 × u32) | fns `0x081D0520/0x081D053C`, §3 |
| `0x0830C850` | CCNI callback table, 32 entries (flash) | §3 |
| `0x14201E24` | real `ccni_send` body (sysram-resident; flash src `0x0833B304`) | §3 |
| `0x142412AC` | DSP register-context pointer/struct used by the CM4 fault-dump code (in `cached_sysram_data`) | dump fn `0x082694A4` (23 refs) |
| `0x14209798` | flag byte set by the CCNI channel-8 callback | fn `0x081D014C`, §2 |
| `0x14206D60` | CCNI initialised-state byte (0xFF = uninitialised) | fn `0x081CFFCC`, §3 |
| `0x04024404`-area / `0x0425B7CC` | message payload structs in CM4 RAM / `share_zidata` handed to `ccni_send` | §3 |

The region table itself is **proven**: 46 entries of
`{name_ptr, start, end, 1}` at flash `0x08321FBC–0x0832229C`, used by
the exception/minidump code. It is the CM4 firmware's own peripheral
map and is the source of the block names above. Note it contains **no**
`0x045xxxxx/0x046xxxxx` DSP-sysram entry: in the CM4 dump map, DSP
memory is described by a separate DSP region mechanism (§4).

## 1. DSP loading

**Headline: the CM4 application does not load the DSP0 image. No
runtime DSP loader exists in the app segment — proven as far as a
negative can be.**

* An aligned literal scan of the entire app segment finds **zero**
  references to the DSP0 flash address in any CM4 view:
  `0x08014000` (flash XIP view of mover dst `0x14000`) and the length
  `0x000A8000` never appear as data words in the segment. **Proven**
  (scan over all byte offsets, not just aligned).
* The app's own scatter table (fully decoded in `s865-app-map.md`
  step 6) copies/zeroes only CM4 TCM (`0x04000000…`), sysram text/data
  (`0x14200000…`, `0x042xxxxx` aliases) — **no entry touches the DSP
  image, DSP RAM (`0x045/0x046xxxxx`), or flash `0x14000`. **Proven.**
* Mover segment 0 contains **no CM4 code at all**: an ARM-Thumb sweep
  decodes 0.00 % of it (`dsp-firmware-map.md` evidence 1) — it *is*
  the Xtensa DSP0 image. So there is no in-package CM4 mover/bootloader
  that could copy it. **Proven.**
* What does place the image is the FOTA package's mover table
  (TLV `0x0012`, `docs/firmware-analysis.md` §2): mover 0 =
  `[src 0x1000, len 0xA8000, dst 0x14000]`. The consumer of that table
  is therefore the on-chip ROM / preloader, which runs before the CM4
  app — **inferred** (the table and dst are proven; the ROM consumer
  is not in any shipped segment).
* The DSP0 image carries its own load description in its header at
  image `+0x48`: count word `0x15` (21), then DSP-space addresses
  `0x04680000`, `0x04540FF0`, `0x04691E70`, `0x04691F60`, `0x04691EF4`
  and a `0x20000000`-stepping region-descriptor run from `+0x68`
  (bytes **proven**, semantics **inferred** — see `dsp-firmware-map.md`).
  One header word, `0x08026010` at `+0x5C`, points into the DSP image's
  own flash XIP view (flash `0x24010`), i.e. the header is written to
  be read in the `0x08xxxxxx` flash view as well as by the DSP.

**Emulator consequence:** DSP loading is a ROM-step in the integrated
emulator: place segment 0 at flash `0x14000` per the mover table and
let the DSP-side header table (companion spec) drive DSP RAM
placement. Do not model a CM4-side loader; there is none.

## 2. Reset & boot handshake

**Headline: no CM4 code in the app releases the DSP from reset or
programs a DSP entry/vector address. DSP start is a boot-ROM/preloader
act (inferred); the CM4 app's first DSP-visible act is CCNI bring-up,
and its only DSP-alive signal found is a CCNI channel-8 message.**

* No app code writes a DSP boot/entry address: there is no reference
  to the DSP header table addresses (`0x04680000` etc.) as aligned
  literals anywhere in the app segment, and no write sequence
  resembling "program vector, release reset" was found in the
  clock/power clusters examined. **Proven as a negative scan;
  conclusion inferred.**
* The reset path (`0x081CA000`, `s865-app-map.md`) programs the
  `0xA2090000` block (`0x110` @+0x00, `0x02000012` @+0x04,
  `0x01260125` @+0x84, unlock magic `0x1456789A` @+0x0C, `0x40`
  @+0x30) before scatter-load — this is chip/bus configuration the
  DSP also depends on, but nothing in it is DSP-specific on its face.
  **Proven writes; block identity inferred.**
* The same `0xA2090000` block is re-programmed by the CCNI-adjacent
  cluster at `0x081CFB80–0x081CFF14`: e.g. fn `0x081CFEB8` writes two
  0x30-byte field sets at +0x00 (arg 0) and +0x30 (arg 1) containing
  address-like words `0x07FF0012 / 0x0FFF0013`-style pairs and size
  fields `0x16/0x19/0x46/0x49` — consistent with bus/memory-region
  windows for two agents (**inferred**; values proven). Fn
  `0x081D053C` additionally pulses `0xA2090000+0x64` with
  `0x011C011B` then `0x001C001B` when CCNI channel 1 is registered.
  **Proven.**
* Runtime DSP power control *does* exist in the app, in the AT+SM
  test/power handler cluster around `0x081E1200–0x081E1800` (command
  strings `AT+SM=PWR,DSP,0/1` → `DSP Power Off/On`, `AT+SM=PWR,ALL,0/1`
  → `AUDIO/DSP MTCMOS Off/On` at flash `0x08312E1E–0x08312EDB`):
  it writes `0xA211000C`, `0xA2110150` (literal adjacent to the command
  table at `0x0822E1BC`), `0xA2110564` (values `0x100`, `0x101`,
  `0x1000100` by case), and polls `0xA2240044` until it reads 0
  (`0x081E1696–0x081E169E`). **Proven pokes;** that `0xA211xxxx` is the
  SPM/power block and `0xA2240044` a reset/status register is
  **inferred** from the command context. This is a test/power path,
  not the boot path.
* **DSP-alive signal (CM4 side):** the CCNI RX dispatcher (§3) routes
  channel 8 to a dedicated callback at `0x081D014C` whose entire job
  is: set flag byte `*(0x14209798) = 1`, then log via `0x08267E20`.
  Channel 8 is also special-cased *inside* the dispatcher (status
  bit 8 of `ccni_dsp0+0x0C` is handled before the per-channel loop,
  with a fixed event word `0x02010008`). **Proven code.** That this is
  the DSP boot-done/sync heartbeat is **inferred** (a one-way
  flag-set channel with no payload is exactly that shape); the flag's
  reader was not located (no other literal reference to `0x14209798`
  exists outside the dump code's literal pool, so the reader likely
  accesses it via a base+offset).
* The dispatcher also treats status bit 8 as an event that must be
  re-armed by writing bit 8 into `ccni_dsp0+0x00` (fn `0x081D003C`)
  before invoking callback table entry 8. **Proven.**

**Not determinable from the CM4 side:** who de-asserts DSP reset, what
entry the DSP starts at, and any boot-time shared-memory magic — none
of it is in the app. The emulator should model DSP start as part of
the ROM boot step, with the channel-8 CCNI message as the CM4-visible
" DSP is up" edge.

## 3. CCNI mailbox (CM4 side)

**Headline: CCNI is fully implemented in the app — two 12-byte-plus
register blocks, 32 channels, 8-byte payloads for channels 0–7 staged
in a dedicated RAM window at `0x0428FC5C–0x0428FCDC`, one IRQ (19),
and a 2-word message format whose high halfword is the message ID.**

### Registers (**proven** from code; semantics of individual regs
### partly inferred)

Block layout as used (region table bounds each block at 0xC bytes,
but code also reads +0x0C — the table's end value is one word short
of actual use):

* `ccni_cm4` `0xA2200000` (CM4 → DSP direction):
  * `+0x04` — doorbell: send ORs `1<<channel` into it
    (fn `0x14201E24`, below). **Proven.**
  * `+0x08` — written `0xFFFFFFFF` at CCNI init (fn `0x081CFFCC`).
    **Proven write;** mask/clear-all semantics **inferred**.
  * `+0x0C` — channel-busy status: send fails with −3 if the channel
    bit is already set. **Proven.**
* `ccni_dsp0` `0xA2210000` (DSP → CM4 direction):
  * `+0x00` — in-service/mask word: ISR sets the channel bit before
    dispatch (fn `0x081D003C`), handlers clear it (fn `0x081D00FC`);
    a set bit suppresses re-dispatch of that channel. **Proven ops.**
  * `+0x08` — bit set by handlers at entry (fn `0x081D0004`), and
    written `0xFFFFFFFF` at init. **Proven ops;** ack-role **inferred**.
  * `+0x0C` — pending status read by the ISR; bit per channel, bit 8
    special (above). **Proven.**

All three `ccni_dsp0` bit helpers validate `channel < 32`
(`arg & 0xE0` must be 0 in the low byte) and run inside a
critical section (veneer pair `0x08309FB0/0x0830A390`).

### Init (**proven**)

Fn `0x081CFFCC` (called from the main init chain via `0x08261B58`,
the first init call in `main` at `0x08261ABC`): if state byte at
`0x14206D60` == −1 (uninitialised): write `0xFFFFFFFF` to
`ccni_cm4+0x08` and `ccni_dsp0+0x08`, register ISR handler
`0x081D0074` for **IRQ 19** (fn `0x081CC4E8`, which stores the handler
at `0x1420905C + 19*4` and sets the NVIC pending-clear at
`0xE000E100`-bank), enable IRQ 19 (fn `0x081CC444`, NVIC ISER at
`0xE000E100`), set state byte to 0.

### Receive path (**proven**)

ISR/dispatcher `0x081D0074` (116 B): loops channels 0–31 over
`ccni_dsp0+0x0C`; per pending, unmasked channel it builds the event
word `channel | 0x02010000`, sets the channel's `+0x00` bit, loads
the callback from the table at flash `0x0830C850`, and for channels
0–7 passes a pointer to a stack copy of the 2-word payload read from
the RX array at `0x0428FC9C + ch*8`. Callback table (**proven**,
32 entries):

| Channel | Callback | Role |
|---|---|---|
| 0 | `0x081DA06C` | the audio/DSP message handler (1,478 B dispatch, below) |
| 1–7, 9–31 | `0x081D0134` | default handler: pulses `dsp0 +0x00` set → `+0x08` set → `+0x00` clear (an ack/no-op) |
| 8 | `0x081D014C` | flag-set + log (§2) |

Registration: fn `0x081D053C` (called from the big audio-init fn
`0x081D92F8`) records per-channel words at `0x0428FCDC + ch*4` and,
for channel 1, additionally pokes `0xA2230000+0x10/+0x14/+0x18` and
pulses `0xA2090000+0x64` (§2). The `0x0428FCDC` array immediately
follows the RX payload array (`0x0428FC9C + 8*8 = 0x0428FCDC`) —
the whole CCNI RAM window is one contiguous block (§4). **Proven
layout;** the `0xA2230000` pokes' purpose is **inferred** (DSP
mailbox-address programming is the plausible read).

### Send path (**proven**)

Real body at sysram `0x14201E24` (flash veneer `0x08309870`; other
veneer `0x08366A08`). Signature `ccni_send(event_word, msg_ptr)`:

1. Validate event word: bits 31–24 must be `0x01`; bits 23–16 must
   **not** be `0x01`; low byte must have bits 7–5 clear
   (`event & 0xE0 == 0` after the earlier checks — channel = low
   byte, 0–31). Failure → return −4 (`mvn #3`).
2. Enter critical section; if `ccni_cm4+0x0C` already has the channel
   bit set → exit, return −3 (busy).
3. If `event & 0xF8 == 0` (channels 0–7 in the plain form): copy the
   2 message words from `msg_ptr` to TX array
   `0x0428FC5C + ch*8`.
4. OR `1<<channel` into `ccni_cm4+0x04` (doorbell); return 0.

Event-word encoding, from the validator + the one fully-literal call
site found (**proven bytes; field names inferred**): a real send at
`0x08233038` uses event `0x01020005` with payload pointer
`0x0425B7CC` — i.e. `[31:24]=0x01` send, `[23:16]=0x02`,
`[15:8]=0x00`, `[7:0]=channel 5`. Received events are constructed by
the ISR as `[31:24]=0x02, [23:16]=0x01` + channel. The exception path
has its own wrapper, fn `0x081E4FA0`: it calls `ccni_send` with the
context pointer at `*(0x14206EA8)` and, on failure, raises the
`[exception]:mcu send ccni to dsp fail` exception (string at
`0x0830E56A`). Only six direct call sites of the send veneer were
found in flash code (`0x081D92F8`, `0x081E4FA0`, `0x082327BC`,
`0x08232FB0`, `0x082350FC`, + the `0x08345C90` veneer user); other
senders presumably call the sysram body directly or via pointers —
**the full sender census is not determinable from flash code alone.**

### Message format & ID space (**proven** from the channel-0 handler)

A message is **2 words (8 bytes)**. In the channel-0 handler
`0x081DA06C` (the callback for the audio CCNI channel): on entry it
pulses the ack sequence (`+0x00` set, `+0x08` set, `+0x00` clear for
its channel), then takes `msgid = payload_word0 >> 16`,
`param = payload_word0 & 0xFFFF`, `arg2 = payload_word1`, and
dispatches through a compare tree. IDs observed in that tree
(**proven constants**): `0x07xx` and `0x0Dxx` outliers (`0x0708`,
`0x0D05`, `0x0D07`), and a dense audio space `0x8000–0x8Cxx`:
`0x8000–0x8058` (sub-tree), `0x8024`, `0x8026`, `0x8028`, `0x8041`,
`0x8081`, `0x8090`, `0x8200/8207/8209`, `0x8300/8307/8309`,
`0x8400/8406/8408`, `0x8500/8501/8507`, `0x8600/8601/8607/8609/8620`,
`0x8700/8701/8704/8707`, `0x877F/8781`, `0x8800/8801`, `0x8900/8901`,
`0x8A00–0x8A0B` (jump-table sub-range), `0x8B03`, `0x8C00`. The
handler also reads a state halfword at `*(0x14206D78)+0x0C` and ORs
`0x8000` into it for one ID class — a per-session audio state struct
in sysram data. Which of these IDs are DSP→CM4 reports vs CM4-internal
re-uses of the same handler cannot be separated from this function
alone (**inferred** boundary).

## 4. Shared memory map (CM4 view)

**Headline: the only CM4↔DSP shared RAM the app code demonstrably
touches is the CCNI window at `0x0428FC5C–0x0428FCDC` (inside the
1 KiB `private_memory` region). The DSP sysram clusters
(`0x045xxxxx/0x046xxxxx`) are never referenced by CM4 app code as
data addresses — the CM4 reaches DSP memory only through CCNI and
through the fault-dump context mechanism.**

| Region | Range | Direction / purpose (CM4 evidence) | Status |
|---|---|---|---|
| CCNI TX payloads | `0x0428FC5C–0x0428FC9C` (8×8 B) | CM4 writes 2-word msgs for ch 0–7, then doorbells | proven |
| CCNI RX payloads | `0x0428FC9C–0x0428FCDC` (8×8 B) | CM4 ISR reads 2-word msgs for ch 0–7 | proven |
| CCNI registration words | `0x0428FCDC–0x0428FD5C` (32×u32) | CM4 bookkeeping per channel | proven |
| `private_memory` region | `0x0428F000–0x04290000` (1 KiB) | region-table name for the window containing the three arrays above | proven (table) |
| `share_rwdata` / `share_zidata` | `0x0424B058` (size 0) / `0x0424B058–0x0425CA70` (0x11A18) | linker-named shared sections in the noncached sysram alias; one proven CCNI payload struct lives at `0x0425B7CC` inside `share_zidata` (the `0x01020005` send, §3) | proven (table + one user) |
| `noncached_sysram_data` | `0x04249340–0x0424B058` | CM4 noncached data (scatter-copied) | proven |
| `cached_sysram_text/data` | `0x14200000–0x14206D20` / `0x14206D20–0x14249324` | CM4 sysram code+data (the `ccni_send` body and CCNI state bytes live here) | proven |
| `sysram_bt` | `0x04290000–0x0429A2D8` | BT-shared sysram (name only; no DSP link shown) | proven (table) |
| DSP register context | struct ptr at sysram `0x142412AC` | CM4 fault-dump code (`0x082694A4`, 4,894 B) reads the DSP register context (ar0–63, windowbase, epc1–6, HiFi AE regs — format strings at `0x0832AAFC–0x0832B941`) and the DSP region list (`DSP%d Regions Information/Data`, `preloader_pic_iram`, `iram` names at `0x0832B988+`) from this context | proven reads; **who fills the context (DSP itself vs CM4 debug access) not shown in app code — inferred DSP-filled on fault** |
| DSP sysram `0x045xxxxx` cluster | DSP-side ANC state at `0x04561E7C/0x04562B30/0x04562E20` (from `anc-control-path.md`) | **No CM4 app reference to any of these addresses exists** (aligned-literal scan: the only `0x045/0x046xxxxx` hits in the segment are unaligned byte noise inside code/data, none in a literal pool feeding an access) | proven negative |

### ANC control, CM4 end (**proven pieces; chain inferred**)

* The CM4 app contains its own `anc_control` compilation unit:
  assert path string
  `../../../../../middleware/airoha/audio/anc_control_protected/src/anc_control.c`
  at `0x08337439`, referenced from literal pools at `0x082F9A2C`,
  `0x082FB334`, `0x082FC828`, `0x082FCA2C` (the CM4 ANC control
  cluster, ~`0x082F9000–0x082FD000`), plus `[ANC_API]Not allow control
  sequence.` (`0x083374E6`) and the `anc_on` / ramp-capability
  NVDM-flash helpers (`audio_anc_control_set/get_ramp_capability_*`,
  `0x0833813F/0x08338170`). **Proven.**
* `audio_common_ANC_handler RESUME/SUSPEND` strings (`0x0833775C/
  0x08337791`) are referenced from the big audio-common function at
  `0x082FDC7C` (6,268 B). **Proven.**
* **No shared ANC struct is written by CM4 code into DSP sysram**
  (previous row's negative scan covers the DSP ANC state addresses).
  Therefore CM4→DSP ANC control (mode set, including the YFY ANC-mode
  setting) necessarily travels as **CCNI messages on channel 0** into
  the DSP's AUDIO CCNI dispatch (DSP-side: `anc-control-path.md` §5),
  with any bulk data staged through the 2-word message + the CCNI RAM
  window — there is no other CM4→DSP data path in the app. **Inferred
  from the two proven negatives + the proven CCNI path;** the exact
  ANC msgid inside the `0x8xxx` space was **not** isolated in this
  pass (the channel-0 handler's tree mixes ANC with the rest of the
  audio command space).

## 5. Clock tree (CM4-programmed parts)

**Headline: the clock blocks and their register fields are proven;
a 399 MHz reference constant is proven in the CM4 clock-report code;
the actual PLL programming sequence that clocks the DSP was not
isolated in the app — it is sysram-resident and table-driven.**

* Blocks (**proven**, region table §Key addresses): `cksys`
  `0xA2020000` (field regs +0x230/+0x280/+0x304), `cksys_xo_clk`
  `0xA2030B00/B30/B60`, `mixedsys_d` `0xA2040100/0200`, `xpll_ctrl`
  `0xA2050004/0028/0038`, `dcxo_pwr_ctrl` `0xA2060014`,
  `cksys_bus_clk` `0xA2220300`. The region table's granularity (only
  these offsets are dump-worthy) is itself evidence these are the
  live control registers.
* The clock-report fn `0x081CD8EC` (2,030 B) reads `cksys+0x230` and
  extracts three 3-bit fields — bits [2:0], [10:8], [18:16] — i.e.
  three mux/divider selectors packed in one register, and converts
  using the constant **`0x17C841C0` = 399,000,000** (and `0x61698` =
  399,000) passed to its divider helper at `0x081CD90E`. **Proven:**
  399 MHz is a real reference frequency in this firmware's clock
  arithmetic. **Inferred:** 399 MHz is the DSP/system PLL output the
  three selectors divide down from (the helper's other inputs are
  clock-index codes 6, 0xF, 0x12, 0x1E, 0x1F, 0xA, 0x21, 0x24 with
  scale constants 9999/5756/832/10832 — a per-clock reporting table,
  not a programming table).
* `mixedsys_d+0x200` field layout (**proven**, fn `0x081CD770`):
  bits [29:24] (6-bit) and bits [20:16] (5-bit) are read/modified as
  divider/mux fields of one clock control register.
* The programming side lives in sysram-resident code: literals
  `0xA2050000` (xpll) appear at sysram `0x1420014C/0x142001A0/
  0x14200878`-area pools, and the sysram fn around `0x14200702–
  0x142008E8` performs long table-driven write sequences into
  `mixedsys` (`0xA2040000` +0x118/+0x11C/+0x128/+0x200/+0x204/+0x504,
  values incl. `0x743/0x74C/0x754`). **Proven writes;** mapping those
  values to named clocks/frequencies is **not** possible from the
  CM4 side alone (no string names accompany them).
* DSP-specific clock gating visible in the app is only the AT+SM
  power path of §2 (`0xA211xxxx` writes + `AUDIO/DSP MTCMOS On/Off`
  strings): MTCMOS power for the AUDIO/DSP domain is a single
  CM4-controlled switch in that path. **Proven strings/pokes;
  MTCMOS = power-domain gating, inferred.**

**Not determinable from the CM4 side:** the XPLL multiplier/divider
values programmed at boot, the resulting DSP core frequency as a
proven number (399 MHz is a proven *reference constant*, not a proven
DSP clock), and which cksys selector field belongs to the DSP.

## What is not determinable from the CM4 side (summary)

1. DSP image loading and DSP reset release — done before the app
   runs (ROM/preloader + FOTA mover table); no CM4 code participates.
2. DSP entry/vector address — never programmed by the app.
3. Any boot-time shared-memory magic/handshake word — none exists in
   app code; the first CM4-visible DSP signal is CCNI channel 8.
4. The exact ANC message ID(s) within the channel-0 `0x8xxx` space.
5. The full CCNI sender census (most senders bypass the flash veneer).
6. Who fills the DSP fault-dump context at `0x142412AC`.
7. XPLL programming values and a proven DSP clock frequency.
8. Semantics of `0xA2090000` / `0xA2230000` beyond the proven write
   sequences quoted above.

## Emulator integration notes

* Model CCNI as: two register blocks (`0xA2200000`, `0xA2210000`,
  regs +0x00/+0x04/+0x08/+0x0C as §3), IRQ 19 on the CM4, payload
  RAM window `0x0428FC5C–0x0428FD5C`, 2-word messages, msgid in
  word0[31:16]. Doorbell = OR into `ccni_cm4+0x04`; busy = bit in
  `ccni_cm4+0x0C`; RX pending = bits in `ccni_dsp0+0x0C`.
* Model DSP boot as a ROM step (mover dst `0x14000`), then emit the
  channel-8 CCNI event to signal DSP-up to the CM4.
* Do **not** model a CM4→DSP shared-ANC-struct write path: none
  exists in this firmware. ANC mode reaches the DSP as channel-0
  CCNI messages only.
