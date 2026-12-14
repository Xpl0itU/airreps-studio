# AB1571AM timing model — clocks, memory, and what "1:1" can mean

Date: 2026-12-12. Purpose: the parameter set the local firmware emulator
(`emulator/cm4.ts`, `emulator/machine.ts`) times against, so that
before/after benchmarks of recompiled firmware code are comparable. Every
parameter is graded:

- **FIRMWARE-PROVEN** — decoded from the S865 plaintext
  (`unpacked_V310.1.865.10_fota.bin.raw`, cross-checked S705) by
  disassembly or by a constant/table in the image.
- **PUBLIC-DOC** — public product/distributor documentation for the
  AB1571 family; not yet confirmed against this firmware.
- **UNKNOWN** — no evidence yet; the emulator uses a stated placeholder
  and flags results that depend on it.

No personal names are used; "the maintainer" is the project owner.

## 1. Clock tree

| Parameter | Value | Grade | Evidence |
|---|---|---|---|
| XO / DCXO reference | 26 MHz | FIRMWARE-PROVEN | Literal `0x18CBA80` in the CKSYS rate table (flash `0x0833985C`) and at `0x081CC198`; register-field name strings `cksys_xo_clk_B00/B30/B60`, `dcxo_cfg_008` in rodata |
| CKSYS register base | `0xA2020000` | FIRMWARE-PROVEN | Literal pools at `0x081CD8E8`, `0x081CDC78`, `0x081CE42C`, `0x08339570`…; field-name strings `cksys_230`, `cksys_280`, `cksys_304`, `cksys_bus_clk_300` match offsets used by the code (e.g. clock-gate set/clear at `+0x280/+0x284/+0x288`, a rate helper reads divider field `+0x230` bits [10:8] and returns freq/1, /2, /3) |
| Clock-rate table (one mux domain) | 26 MHz, 24.938 MHz*, 199.5 MHz, 133 MHz, 99.75 MHz, 79.8 MHz, 156 MHz, 104 MHz | FIRMWARE-PROVEN (constants), domain attribution tentative | Literal table at `0x0833985C–0x0833987C`. 199.5/133/99.75/79.8 are exactly 399 MHz ÷ 2/3/4/5, i.e. a 399 MHz PLL post-divider family; 156/104 are 312 MHz ÷ 2/3. *0x17C841C = 24,938,524 Hz — an odd rate, possibly a fractional-divider audio-related source; identity unconfirmed |
| CM4 maximum clock | 208 MHz | PUBLIC-DOC | Distributor project spec for AB1571D/AM-based solutions: "maximum speed of the main processor is 208 MHz" (= 26 MHz × 8, a clean XO multiple). The firmware's own DVFS operating-point table has **not** been isolated yet, so which rates the CM4 actually runs at in this build (and when it switches) is UNKNOWN |
| CM4 boot clock | XO-derived (pre-PLL) | UNKNOWN (rate) | Boot code runs before any CKSYS programming we have traced; benchmarks therefore report cycles first and seconds at an explicitly stated clock (CLI `--clock`, default 208 MHz) |
| DSP (HiFi Mini) maximum clock | 416 MHz | PUBLIC-DOC | Same distributor spec: "maximum speed of the DSP processor is 416 MHz" |
| DSP operating clock in this firmware | — | UNKNOWN | No frequency constants in the DSP0 image (only 26 MHz XO references at seg0 `+0xABEC`, `+0xB380…`); the DSP clock is programmed by the CM4-side loader/clock driver, whose DSP branch has not been traced |
| Audio PLL (APLL) | exists, rates audio-derived | FIRMWARE-PROVEN (existence only) | ATCI `AT+EAUDIO=TurnOnAPLL/TurnOffAPLL/QUERY_APLL`; audio-rate constants 98.304 / 49.152 / 24.576 MHz in rodata (48 kHz family ×2048/1024/512) |
| DVFS | present | FIRMWARE-PROVEN (existence only) | ATCI `AT+DVFSDBG`, `AT+CPUFSET=(<freq_in_kHz>,…)`; operating points UNKNOWN (see CM4 max) |

**Emulator consequence:** the core counts *cycles*, which are
clock-independent. Cycle→time conversion uses the clock the user selects
(default: 208 MHz for CM4 application code — the documented maximum and
the rate performance work targets). A benchmark that runs under DVFS on
hardware would need the operating point for its phase; until the DVFS
table is isolated, treat absolute microseconds as "at 208 MHz" and trust
the cycle deltas, which are exact under the model in §3.

## 2. Memory map and sizes

| Region | Address | Size | Grade | Evidence |
|---|---|---|---|---|
| Internal SPI flash | XIP `0x08000000–0x08800000`, masked alias `0x00000000–0x00800000` | 8 MiB | FIRMWARE-PROVEN | Dumper full-8mb preset; mover layout in every FOTA package |
| CM4 app segment | XIP `0x081CA000`, len `0x19D000` (S865) | — | FIRMWARE-PROVEN | FOTA mover[1] |
| CM4 SYSRAM | `0x04000000–0x04030000` | 192 KiB | FIRMWARE-PROVEN | Initial SP `0x04030000` (reset literal); scatter map in `decomp/s865-app-map.md` |
| Second RAM window | `0x14200000…`, alias view `0x04200000…` | ≥ `0x9A300` used; modelled 768 KiB | FIRMWARE-PROVEN (use), size UNKNOWN | Scatter copies/zeroes up to `0x1429A2D8`; interleaved `0x042/0x142` ranges covering adjacent extents ⇒ the two views alias one physical RAM (cacheable vs non-cacheable, tentative) |
| DSP shared/sysram window | `0x045xxxxx–0x046xxxxx` | modelled 2 MiB at `0x04500000` | FIRMWARE-PROVEN (existence), bounds UNKNOWN | DSP0 header table at seg0 `+0x48`: addresses `0x04540FF0`, `0x04680000`, `0x04691E70`, `0x04691F60`, `0x04691EF4` |
| NVDM | flash `0x00408000` (masked), len `0x20000` | 128 KiB | FIRMWARE-PROVEN | FOTA mover[2]; sector format verified by decomp track (320 records) |
| Chip-config block | `0xA2090000` | — | FIRMWARE-PROVEN | Reset writes `0x110`@+0x00, `0x02000012`@+0x04, `0x01260125`@+0x84, unlock `0x1456789A`@+0x0C |
| Flash/cache controller | `0xE0180000`, `0xE0190000`, regs at `0xE0181000` | — | FIRMWARE-PROVEN | Reset calls setup at `0x08266298` keyed on version constant `0x00030000`; programs an 8 MiB flash window region. Consequence: the chip has an instruction/data cache over the flash window — see §4 |

## 3. Cycle model (Cortex-M4 core, `emulator/cm4.ts`)

Per-instruction base costs follow the ARM Cortex-M4 Technical Reference
Manual instruction-timing table (integer core). The ones benchmarks lean
on:

| Instruction class | Cycles |
|---|---|
| ALU/MOV/shift-by-immediate, CMP/TST | 1 |
| MUL, MLA/MLS, DSP multiplies (SMLAD etc.), long multiplies | 1 |
| SDIV/UDIV | 2–12, data-dependent early termination (modelled approximation, §4) |
| LDR/LDRB/LDRH/LDRS* | 2 + region wait |
| STR/STRB/STRH | 2 + region wait |
| LDRD/STRD | 3 + region waits |
| LDM/STM/PUSH/POP | 1 + N transfers (+2 if PC loaded) |
| Branch not taken | 1 |
| Branch taken, BL, BX, BLX | 3 (includes 2-cycle pipeline refill) |
| Load to PC | 4 (2 + refill) |
| IT, NOP, MRS/MSR, CPS, barriers | 1 |
| Exception entry / exit | 12 / 10 (ARM-documented stacking costs) |

Region wait states added per data access (instruction fetch is charged
through the base costs, which assume the documented zero-wait-state /
cache-hit case):

| Region | Extra wait/access | Grade |
|---|---|---|
| SYSRAM, 2nd RAM window, DSP sysram | 0 | assumption (on-chip SRAM, single-cycle fabric access is the platform norm) |
| Flash XIP data read | +1 | UNKNOWN — placeholder; the cache (§2) makes most reads hits on hardware |
| Flash write (NVDM/FOTA overlay) | +10 | UNKNOWN — placeholder; real NOR program times are µs-scale and driver-mediated, so any benchmark dominated by flash writes is measuring the placeholder, not the chip |
| MMIO (peripheral buses) | +1 | UNKNOWN — placeholder for the AHB/APB bridge |

## 4. Accuracy ceiling — what "1:1" cannot mean here (yet)

Stated plainly, so benchmark results are never over-trusted:

1. **Cycle counts are exact for the modelled core**, i.e. for straight-line
   and branching integer code whose timing the TRM table determines.
   They are the right basis for before/after optimisation deltas.
2. **Flash behaviour is the biggest unknown.** The chip caches the flash
   window (reset configures the controller). Cache hit/miss patterns,
   prefetch, and the flash array's raw wait states are undocumented
   (UNKNOWN above). Code that fits the cache times like SRAM on hardware
   and in this model; code that thrashes it will run slower on hardware
   than the model says. Data reads from flash carry a +1 placeholder.
3. **Pipeline interlocks beyond the TRM table** (load-use stalls in
   specific sequences, write-buffer effects on STR, bus contention with
   the DSP and the BT controller sharing the fabric) are not modelled.
   These are second-order (a cycle here and there), not systematic bias.
4. **SDIV/UDIV early termination** is approximated from operand bit
   lengths; exact divider stepping is not public. Divide-heavy code gets
   approximately-right, not exact, counts.
5. **Interrupt latency and exception timing** use the ARM-documented
   stacking numbers; FPU lazy stacking on real silicon adds variance we
   do not model (the core stacks eagerly).
6. **Peripherals are functional models, not timing models** (SysTick
   and NVIC are cycle-stepped because RTOS timing depends on them;
   completion latencies below are MODELLED at 10 µs where the code
   proves the contract but not the duration). Every register family
   the firmware reaches or references has been triaged (Task CM,
   docs/emulator-completeness-audit.md §4): contract families are
   modelled below (models 1–15 in `emulator/peripherals.ts`, full
   evidence in its header), store-only families use the lane-accurate
   generic store, and read-only hardware inputs read 0 (or a
   code-proven constant) with the risk recorded — a future poll on an
   unmodelled bit spins visibly in the first-touch MMIO log rather
   than silently succeeding. The models:
   - **GPT counter at 0xA2130218** — a getter in the RAM segment
     (`ldr r0,[r0,#24]; bx lr` with r0 = 0xA2130200) proves it is the
     free-running time source the firmware's wait loops compare
     against (FIRMWARE-PROVEN as a time source). Its rate is
     FIRMWARE-PROVEN to be 32.768 kHz (the wait services' own
     conversion helpers scale millisecond arguments by
     32768/1000 — see the second-GPT bullet) and is MODELLED at
     that rate since Task CH: ticks = core cycles × 32768 /
     core clock Hz, the same formula on the DSP endpoint's model
     of this register (against its own cycle base). It previously
     ran as microseconds at the core clock (≈30.5× fast).
   - **Second GPT block counter at 0xA2130418** (Task AZ) — the
     sibling block at 0xA2130400 runs the same contract: the host
     stack has one wait service per block (sysram 0x040009BC for
     block 0, 0x04000988 for block 1) over a shared delay loop
     (sysram 0x04000A66) that spins until (counter − start)
     exceeds the requested ticks, so even a zero-tick delay needs
     the counter to advance once. Unmodelled, this counter read
     back as 0 and parked both the mapped boot (host-init start,
     via block 1's service) and the erased boot (the MemManage
     handler's delay). MODELLED with the same counter function as
     block 0. The counters' unit domain is now FIRMWARE-PROVEN to
     be 32.768 kHz — block 1's service converts its millisecond
     argument to ticks with the helper at sysram 0x040009F0
     (arg × 32768/1000, in float), the same scaling as block 0's
     conversion helper. The modelled rate was microseconds at
     the core clock (a known ≈30.5×-fast approximation) until
     Task CH implemented the proven rate and re-pinned: the
     approximation was safe on the boot path — no boot wait is
     rate-gated, verified again under the corrected rate (every
     wait still exits on its success poll; delay and wait
     service entry counts are unchanged on all pinned
     trajectories) — but it compressed every firmware delay
     the wait services mediate by 30.5×, which would have
     corrupted any timed lifecycle measurement (Phase 3's
     phenomenon is itself a ~1 s timed disconnect). The
     residual approximation is now only the cycle base's: the
     counters derive from the cores' modelled cycle counts
     (TRM-table costs on the CM4; per-class estimates on the
     DSP) at their stated clocks, and the two cores keep
     separate cycle bases, so a GPT value read on one core is
     not cycle-synchronised with the other core's. Task CM
     generalised the counter overlay to every channel page
     (0xA2130000 + ch*0x100 + 0x18, ch 0..4 — the setup helper
     at sysram 0x04000AC4 computes exactly that base; the DSP
     image's 0xA2130418 read previously returned a frozen 0)
     and modelled the common status page 0xA2130C00:
     +0x20/+0x24 are hardware-owned status words the setup
     helper polls until the channel bit reads clear, reading
     0 until a GPT expiry source exists; +0x04/+0x14 ack/mask
     words store-and-return.
   - **Engine block at 0xA21E0000, busy bit +0x38 bit 0** — the
     block's driver configures it and writes 1 to +0x38 to start an
     operation; the shared register-wait (flash 0x081D0BFC, selector
     2 = this register) polls bit 0 until it reads 0, returning 0 on
     success and −1 on timeout (FIRMWARE-PROVEN contract). The
     completion latency is MODELLED at 10 µs of modelled time — far
     below the wait's timeout, so the success path taken is the one
     hardware takes; an unmodelled busy bit elsewhere now degrades
     to the firmware's own timeout path instead of an emulator spin.
     The block's identity is not asserted (no name is guessed from
     the register shape alone).
   - **Engine command/status register +0x0C** (Task AH4) — the
     completion half of the same block's contract: the channel
     dispatcher writes the command 0x00010101 (its op 1) before
     setting the busy bit, and the flash credit check (0x081D08B4)
     afterwards requires the register to read exactly 1 (bit 8 →
     −3, bit 16 → −2, anything else → −4). A full-boot census
     shows no firmware write ever posts the 1: it is the engine's
     own completion status, posted by the same completion event
     that clears the busy bit (FIRMWARE-PROVEN contract; latency
     MODELLED 10 µs as above). Without it the type-2 channel send
     could never succeed in the model — that, not wait duration,
     was the AH3 wall (see fault-model.md, Task AH4).
   - **CKSYS clock-switch busy bits at 0xA2020250** (Task AH4) —
     four sibling switch functions (one per mux field of +0x230)
     each set their domain's bit in +0x250 (bits 0/8/16/24) and
     poll until hardware clears it, then poll the same-position
     status bit in +0x260 (FIRMWARE-PROVEN contract from the
     functions' own code; completion MODELLED at 10 µs). +0x260
     itself needs no model: its stored 0 already satisfies the
     second poll.
   - **Subsystem block family at 0xA0040000/0xA0050000/0xA0060000**
     (Task AH4) — a generic commit helper (flash 0x081CC1CA)
     polls status +0x28 bit 5 before writing the block's +0x04
     register; +0x28 is never written by firmware (census-proven),
     so bit 5 is the block's own ready status, posted after its
     configuration settles (MODELLED: any write to the block's
     register span restarts a 10 µs settle timer).
   - **Upload/control block at 0xA2110000** (Task AH4) — the boot
     uploads a program through its address/data ports (+0x330/
     +0x334), issues command words at +0x318, then polls status
     +0x9E4 bit 9 (read only by that poll, never written —
     census-proven), MODELLED with the same settle mechanism
     (10 µs after the last write).
   - **Operation block at 0xA0070000** (Task AZ) — the RAM-resident
     BT host stack's engine driver runs operations through this
     block (data window at +0x800, length at +0x10, operation
     selector at +0x14). Its start helper (sysram 0x0400168C)
     writes the request field of the control/status register
     +0x44 (bits [25:24]) and polls until the acknowledge field
     (bits [28:27]) reads back equal, then polls +0x44 bit 13 and
     status register +0x08 bit 8; its stop counterpart (sysram
     0x040016CC) withdraws the request and polls the acknowledge
     back to zero, and a finalise helper (sysram 0x04001714)
     commits control register +0x00 bits 2+3 and polls +0x00
     bit 1 set / bit 0 clear. A census of all 46 literal pools
     referencing the block base across the bootloader, flash
     app, sysram and RAM2 images classifies every user: no
     firmware write ever posts the acknowledge field, +0x44
     bit 13, +0x08 bit 8, or +0x00 bit 1 — they are the block's
     own completion status (FIRMWARE-PROVEN contract; the only
     other +0x44 writer, a flash configuration function, owns
     field [20:18] and starts no request). MODELLED: the
     acknowledge follows the request state, the two done bits
     latch with the first acknowledge, and +0x00 bit 1 follows
     the commit bit, all with the 10 µs MODELLED latency of the
     other completion models; hardware-owned positions are
     masked out of the stored value so firmware read-modify-
     writes cannot latch them. The block's identity is not
     asserted (no name is guessed from the register shape
     alone). This was the Task AU furthest point (the poll at
     sysram 0x04001696); with it modelled, both operations the
     boot issues complete, twice over, in the trace.
   - **Operation block data path** (Task BK) — the same block's
     window (+0x800) and length registers (+0x10 transmit,
     +0x14 receive) are the transfer contract of the RAM2 flash
     layer's transfer function (RAM2 0x14200F2C): it stages a
     transmit stream in the window, writes both lengths, runs
     start/finalise/stop, then copies the receive bytes out of
     the window at +0x800+txLen — an operation is a bus
     exchange with the SPI flash behind the block. MODELLED:
     the window is byte-accurate, the lengths are stored and
     observed, and when a start's acknowledge posts, the
     modelled flash's response is deposited at +0x800+txLen
     (no extra latency beyond the acknowledge's own 10 µs
     MODELLED posting — the transfer's data is ready when its
     completion is). The JEDEC RDID command (0x9F) answers
     with the modelled chip's ID repeated cyclically; any
     other opcode answers 0xFF (no data driven). The modelled
     chip is the corpus device's 8 MiB part: the firmware's
     chip table (flash 0x0830C6C0) holds three 8 MiB entries
     (EF 60 17 / C8 60 17 / 20 41 17) whose geometry records
     are identical apart from the ID bytes, so the choice is
     unobservable in derived state; the model uses the first,
     EF 60 17. This was the Task BI furthest point (the
     storage probe aborted on the store-and-return ID); with
     the data path modelled the probe completes and the
     descriptor populates (limit 0x800000).
   - **Operation block write side + execution point**
     (Task BM) — two corrections to the BK data-path entry,
     both forced by the mapped boot's window-write log.
     (1) The transfer's execution point is the finalise
     helper's +0x00 commit posting, not the start's
     acknowledge posting: both transfer-function families
     (RAM2 0x14200F2C; sysram 0x040017E8) stage their stream
     after the +0x44 start request and before the commit —
     the NVDM format's WREN is staged ~1,063 instructions
     after its start, past the acknowledge latency — so the
     response deposit and any state effect are computed
     from the window as it stands when the commit posts
     (no extra latency beyond the commit's own 10 µs
     MODELLED posting). BK's acknowledge-time deposit only
     appeared to work because the sysram function's staging
     word overwrote the deposit with the byte its consumer
     needed. (2) A completed transfer now also applies its
     command's effect to the modelled flash array (bound to
     the machine's XIP store): WREN/WRDI move the
     write-enable latch; Page Program (latch-gated, NOR
     semantics, 256-byte page wrap) and the erase commands
     (Sector 0x20 / Block 0xD8 / Chip 0xC7) mutate the
     array, so the driver's data-polling verify reads back
     what it programmed. Status reads answer to the same
     completion contract: RDSR (0x05) returns the modelled
     SR1 (WIP bit 0 always 0 — the transfer has completed
     before a response can be observed; WEL bit 1 follows
     the latch) and RDSR2 (0x35) returns 0x00 — exactly the
     bits the driver's program-status function gates on
     (masks 0x01 / 0x80 from its chip-info struct). The
     WREN/PP sequence is trajectory-observed (the NVDM
     format at phys 0x7F0000); the erase opcodes are the
     chip-table parts' published command set, the weaker
     grade, recorded as such in peripherals.ts.
   - **Operation block security-register read** (Task BN) —
     the data path gains its second data-bearing read
     command, on the same completion contract (response
     computed from the window at the finalise commit
     posting, deposited at +0x800+txLen): Read Security
     Register (0x48, the firmware chip-info record's opcode
     byte at +0x15) answers a dummy byte (no data driven,
     0xFF) followed by bytes from the modelled part's
     security-register space — three 256-byte pages the
     24-bit address selects in bits [15:12] (1..3) with the
     byte offset in [7:0], streaming with wrap within the
     page. Host-init's factory-config reads issue it one
     byte per exchange (txLen 4, rxLen 2). The space is
     genuine state no corpus artefact holds (factory-
     programmed configuration/calibration, outside the main
     array); the modelled part starts blank (all 0xFF), so
     the command is modelled but its data is not — see
     docs/fault-model.md, Task BN addendum.

   - **MMIO triage models 9–15 + DWT + DSP windows** (Task CM) —
     A208 commit busy bit (+0x74 bit 8, posted 10 µs per commit
     write); A21F interrupt status/set/clear banks (exact
     W1S/W1C, verified by the helpers' read-back) and DSP
     pending banks; A224 power handshake (+0x44/+0x4C:
     write 1 → 0x101, write saved → 0, 10 µs); A00C settle
     status (+0x80); A002 busy bit (+0x04 bit 4 self-clears);
     A001/A00A interrupt-status bases hardware-owned 0 and
     A205 identity registers at their code-proven constants;
     CCNI symmetry (DSP doorbell 0xA2210004 posts pending +
     IRQ 19; in-service retires pending both ways) with the
     DSP core's whole 0xA0000000 aperture routed to the
     machine in the SoC (previously a private shadow store —
     DSP-initiated sends silently vanished). The DWT block
     0xE0001000 is mapped (CTRL NUMCOMP=4 MODELLED, CYCCNT
     counts core cycles, comparators store-and-return; it
     previously BusFaulted). On the DSP, 0xC0000000 and the
     C900/C902–C905 sibling instances are bounded
     store-and-return windows (the C000 +0x11F8 == 241 status
     poll and the C000 counter rates are named gaps, not
     invented values), the rest of C-space faults on read and
     write, and both cores keep non-saturating first-touch
     MMIO summaries. Generic MMIO/PPB/cache sub-word accesses
     are lane-accurate (previously clobbering/full-word).
     Full family register: docs/emulator-completeness-audit.md
     §4.2/§4.3.

   **Wait characterisation on the BT bring-up path (Task AH4).**
   The register-wait (flash 0x081D0BFC) takes its timeout in
   GPT-counter units: it chunks elapsed time by 100 units
   (refreshing its start stamp from the get-time service, RAM
   0x04000920) and fails when the chunk count exceeds
   timeout/100, so the total timeout is the argument in counter
   units. The channel send's two waits per attempt both use
   timeout 10000. Measured under the AH3 model state: one failed
   send attempt cost 2,364 instructions / 4,899 cycles (≈23.6 µs
   at 208 MHz), of which the second wait's polling on the engine
   busy bit is the modelled 10 µs completion; the first wait
   exits on its first poll (bit already clear). The send
   wrapper's retry loop contains NO delay — a failed attempt
   retries immediately — so AH3's "61 attempts × 10 ms-class
   waits" framing is not supported by the code: the 61 attempts
   together consumed ≈1.44 ms of modelled time, and the loop
   could only ever exit via the credit check, never via timing. Each register-wait
   poll iteration also runs inside a critical-section pair
   (RAM 0x040005B0/0x040005F4) whose exit half flags sections
   longer than 70 counter units — never approached on this path.
   The GPT counters' unit domain is 32.768 kHz (Task AZ, see
   the second-GPT bullet above) and the model implements
   that rate since Task CH; under it the waits' 10000-unit
   timeout is ≈305 ms of modelled time (it was 10 ms under
   the old microsecond rate), still far above the modelled
   10 µs completion, and the re-pinned boots confirm no wait
   on this path times out under the corrected rate either —
   the waits exit on their success polls, exactly as the
   code specifies, so the rate never gated any boot wall.
   (The AH3-era measurements above were taken under the old
   rate and stand as recorded; the retry-loop conclusion —
   the loop can only exit via the credit check, never via
   timing — is rate-independent.)
7. **DVFS**: if the firmware changes the core clock at runtime, one
   wall-clock number cannot describe a long run. The emulator reports
   cycles; conversion is per-benchmark at a stated clock.

## 5. DSP timing (Xtensa) — Route E execution core (phase 1 + tranche 8)

- Clock: 416 MHz maximum (PUBLIC-DOC); operating point in this firmware
  UNKNOWN (programmed from the CM4 side; not yet traced). DSP RAM
  windows are in §2.
- **The census changed the feasibility picture.** The DSP census
  (dsp-emu/census/CENSUS.md) proved the firmware contains **zero HiFi
  AE instructions**: the execution surface is the base Xtensa ISA
  (228 mnemonics), so a hand-written interpreter is practical after
  all — no AE register file to replicate. Route E is that
  interpreter: `emulator/xtensa.ts`, behind the `EmulatorCore`
  interface, wired into `DspEndpoint` (dspCore.ts) and `Ab1571Soc`.
- **What executes now (verified):** tranches 1–7 and 9–10 of
  dsp-emu/census/tables/tranches.tsv — the windowed ABI
  (ENTRY/CALLn/CALLXn/RETW with WindowBase rotation), control flow,
  loads/stores + L32R, the density `.n` forms, integer ALU/shifts,
  zero-overhead loops, multiply/divide + MAC16, the FP coprocessor,
  boolean registers, and the SR subset the firmware uses (SAR, BR,
  LBEG/LEND/LCOUNT, ACC/M regs, WindowBase/WindowStart, PS, CCOUNT).
  The ANC control path executes end-to-end with runtime callees
  stubbed at their literal-pool targets (anc_init, the four
  coefficient setters, the OMIX switch, the CCNI pool init — see
  emulator/xtensa.test.ts).
- **Tranche 8 (system behaviour) — implemented in this pass:**
  the region TLB (firmware writes recorded; translation modelled as
  identity plus the region-4 cached alias of physical 0 — the only
  two forms the firmware writes; anything else faults in
  `writeTlb`), window overflow/underflow exceptions with the
  firmware-proven vector layout and RFWO/RFWU/RFE/RFI/RFUE, WAITI
  as an honest idle halt, RER/WER as a stored-and-read-back
  external-register file with an access log, and the
  0xA0000000–0xB0000000 MMIO window (store-and-return + log; the
  0xA2130218 word is the GPT free-running counter, rate
  FIRMWARE-PROVEN 32.768 kHz — the same block as §4 — modelled
  at that rate against the DSP cycle base since Task CH). **The stock DSP reset boot runs
  from image offset 0 through TLB programming and scatter copy,
  and since the Task BF PS_WOE correction stops fail-loud on
  the unidentified density-group word at
  XIP 0x0804A7D2** (at instruction 399,892 under the old
  timer rate; 463,036 since Task CH put the shared GPT
  counter on its proven 32.768 kHz rate — the boot path's
  delay loop spins ~30.5× more polls before the same fault;
  the earlier "RTOS steady state at 12M, zero
  faults" pin depended on the PS_WOE defect and is superseded;
  phase 1 stopped at instruction 966 on the reset path's WITLB). The stream-function
  table at 0x045451F0 turns out to be initialised image data copied
  by the boot itself; streams are created on demand, not at boot.
  `XtensaCore.callLive` invokes entry points on the booted core;
  anc_init and stream_init then run thousands of instructions of
  real framework code and stop at the two localised points in the
  next bullet (pinned by tests; dsp-emu/docs/xtensa-execution.md).
- **What remains stubbed (fail-loud, never NOP):** tranche 11
  residue — SYSCALL, FLIX, CUST0/CUST1 (the
  anc_get_device_by_mic_enum error tail reaches one CUST0 and
  faults there, as modelled), the unidentified density encodings
  (`dens?`: decoded at their architectural length 2 and faulted on
  execution — one sits inside stream_init's framework string layer
  at RAM 0x0468CE78 and inside the ANC process entry's first callee
  at 0x04684B30; see dsp-emu/docs/anc-audio-interface.md §1.2), an
  undecoded instruction in the OS-glue region at RAM 0x0427AE38
  (anc_init's furthest point), and DIVN.S/MADDN.S (decoded from
  Capstone's patterns; Ghidra's language defines no semantics for
  them, so they fault rather than guess). Cache/sync instructions
  (MEMW, ISYNC, DHI/IPF family) execute as no-ops, matching their
  Sleigh pcodeop treatment.
- **Verification:** the decoder agrees with Ghidra's census decode on
  85,182/85,183 main-image instructions (100% on size; the single
  mismatch is a Ghidra naming quirk — its `mula.da.ll.ldinc`
  constructor implements dd semantics, which is what this core
  executes) and 99.0–99.7% per audio DSO (residual mismatches are
  Ghidra force-decodes of ELF header/data bytes). All 2,587
  main-image death sites decode without throwing. Differential
  execution vs Ghidra P-code (dsp-emu/tools/pcode-diff/): the
  coefficient setters w1/w4 agree on stub arguments, stub hit
  counts/order, and return-value propagation in all 3 cases (the
  harness needed a custom window-userop library — stock Ghidra
  11.4.2's PcodeEmulator cannot execute Xtensa ENTRY at all; see
  dsp-emu/tools/pcode-diff/README.md).
- **Cycle model: MODELLED, not silicon.** Per-mnemonic-class costs in
  the DSP's own clock domain (`XTENSA_CYCLE_MODEL` in xtensa.ts):
  1 cycle for ALU/control, 2 for loads/stores/L32R, multiply and
  MAC16, a flat 14 for the iterative divide/remainder, 2 for
  ENTRY/RETW window rotation, 3 for FP arithmetic/conversion/
  comparison. These are engineering estimates for a single-issue
  in-order Xtensa with single-cycle SRAM — usable for relative
  comparisons and deadline accounting against §7's budgets, NOT
  measurements. XT-ISS remains the only cycle-faithful route and is
  commercial; do not quote these numbers as hardware timing. Per the
  maintainer's safety rule, ANC gain work stays inside the
  documented caps regardless of what any emulator says.

## 6. AB1562 comparison (brief)

The AB1562 (V5.2/V4.9/V1E models) plaintext shows the same architecture
family (CKSYS-style clock block, CM4 + Xtensa DSP, NVDM). Its public
ceiling is lower (the part predates AB1571), but no parameter from it
was needed to time AB1571 code, and none is asserted here; if AB1562
benchmarks are wanted later, its clock table should be extracted from
its own image the same way §1 was, not borrowed from this document.

## 7. Audio latency and the ANC deliverability deadline

ANC is a race against acoustics: the anti-noise must be computed and
emitted before the original sound travels from the feedforward (FF)
microphone to the eardrum. Every term of the chain's latency spends
from a fixed acoustic budget, and per-frame compute has a hard cycle
deadline. This section grades each parameter as before
(FIRMWARE-PROVEN / PUBLIC-DOC / MODELLED / UNKNOWN).

### 7.1 The budget

| Term | Value | Grade |
|---|---|---|
| Acoustic path, FF mic → eardrum (bud geometry) | ≈ 30–60 µs (a few mm of air path plus ear-canal propagation) | MODELLED (parameter of the test environment, not a chip property) |
| ADC group delay (mic + decimation) | UNKNOWN — no firmware-visible constant found; the audio bridge takes it as a test parameter | UNKNOWN |
| Frame/block buffering | one frame period (see 7.2) | MODELLED from the frame size below |
| DSP compute per frame | measured by the emulator once DSP execution lands; budgeted in 7.2 | — |
| DAC group delay | UNKNOWN — same status as ADC | UNKNOWN |
| APLL audio clocks present in firmware | 98.304 / 49.152 / 24.576 MHz constants in rodata (FIRMWARE-PROVEN as constants; which one drives the ANC path is UNKNOWN) | FIRMWARE-PROVEN / UNKNOWN |

End-to-end modelled latency = ADC delay + frame period + compute time
+ DAC delay. It must stay below the acoustic path delay or the
anti-noise arrives after the sound it is meant to cancel at the
eardrum; the feedback (FB) path still corrects the residual, which is
why real ANC degrades gracefully rather than switching off — but the
FF path's wideband cancellation is what the deadline buys.

### 7.2 Frame size, sample rate, per-frame cycle budget

The DSP image contains an enumerated sample-rate table (16 000,
48 000, 96 000, 192 000 Hz adjacent constants, seg0 0x9D3B0–0x9D42C —
FIRMWARE-PROVEN as a table; which rate the ANC path runs at is
UNKNOWN; 48 kHz and 192 kHz are the candidates). ANC block/frame size
is UNKNOWN from firmware evidence so far (frame-size strings exist for
other audio features, e.g. compander 120/8, not for ANC). The bridge
therefore treats frame size as a swept parameter:

| Sample rate | Frame | Frame period | DSP cycle budget @ 416 MHz (PUBLIC-DOC max) | @ 208 MHz |
|---|---|---|---|---|
| 48 kHz | 32 | 666.7 µs | 277,333 cycles | 138,667 |
| 48 kHz | 16 | 333.3 µs | 138,667 | 69,333 |
| 192 kHz | 32 | 166.7 µs | 69,333 | 34,667 |
| 192 kHz | 16 | 83.3 µs | 34,667 | 17,333 |

Headroom = budget − measured compute; an optimisation is only a win
if it holds or improves BOTH attenuation and headroom. Benchmark and
bridge outputs report, per configuration: frames processed on time,
overruns in modelled cycles, and the margin distribution — not just
attenuation (docs/audio-bridge.md).

### 7.3 Transient leakage

A transient's leading edge passes the FF mic and reaches the eardrum
before any frame containing it has been processed: the leak window is
the end-to-end latency of §7.1, and adaptive filters additionally
cannot converge on a one-shot event. The audio test set therefore
includes transient cases (impulse, click train, door slam, keyboard
strikes) and reports leakage = residual energy in the first N ms
after onset relative to input energy in the same window, swept over
frame size / modelled latency, so optimisations can be judged on the
leak as well as on steady-state attenuation. The ANC lab
(dsp-emu/anc_lab) carries these cases at model fidelity today; the
bridge carries them at firmware fidelity in Phase 2.

## 8. Integrated emulator architecture (one SoC, both cores)

Both firmwares live in the same FOTA file and run on the same
physical target — one bud is a CM4 application processor plus a HiFi
DSP on one SoC, sharing the clock tree, SYSRAM and the CCNI/IPC
boundary. The emulator mirrors that structure (emulator/soc.ts):

- **One image in.** `Ab1571Soc.loadImage(pkg, raw)` runs the same
  verified load as the CM4-only path (header SHA, segment SHAs, chip
  match — rejection behaviour in docs/fault-model.md).
- **One shared memory map.** The bus in machine.ts is the SoC fabric:
  flash XIP, SYSRAM, the aliased RAM window, the DSP SYSRAM window,
  PPB and MMIO stubs are the same storage for both cores. The DSP
  image (mover segment 0) is visible to the CM4 exactly as on
  hardware, and CM4 writes into the DSP window are timestamped events
  the DSP endpoint consumes.
- **One clock tree.** §1's tree (XO 26 MHz FIRMWARE-PROVEN; CM4
  208 MHz / DSP 416 MHz PUBLIC-DOC maxima, operating points UNKNOWN)
  is a single `ClockTree` value both cores derive from (core.ts).
- **One time base, lockstep quanta.** The master time base is CM4
  cycles. The scheduler advances cores in quanta of Q CM4 cycles
  (default Q = 1024, ≈ 4.9 µs at 208 MHz); per quantum the DSP
  advances Q × (dspHz/cm4Hz) of its own cycles. Cross-core effects
  are visible to the peer at quantum boundaries, so measured
  cross-core latency has a resolution of one quantum — shrink Q when
  measuring IPC latency; the ANC deadline accounting (§7) uses the
  same quantum accounting, so a frame posted by the CM4 is timestamped
  in both domains (IpcEvent carries cm4Cycle + dspCycle stamps).
- **Clean core interface.** `EmulatorCore` (core.ts): step(budget in
  own-domain cycles) → consumed cycles, status(), reset(). The CM4
  core implements it now (Cm4Adapter over machine.ts). The DSP side
  is `DspEndpoint` (dspCore.ts): it implements the IPC/timing
  contract — held-in-reset until released through the modelled CCNI
  doorbell, mailbox service after a modelled latency (200 DSP cycles,
  MODELLED — the real CCNI register map and service time are UNKNOWN),
  completion doorbell + optional CM4 IRQ, and audio-frame deadline
  accounting (on-time/overrun counts). Since Route E (§5) it also
  carries the real Xtensa core: `loadImage` attaches the DSP0
  segment, the doorbell release boots the core at the image base,
  and `runDspFunction` executes firmware functions on real code
  against the shared DSP SYSRAM window. The CM4 side needed no
  changes — and the stock CM4 boot trace is bit-identical with the
  DSP core attached (test-covered in emulator/xtensa.test.ts),
  because the stock boot never releases the DSP.
- **CLI.** `emulator/run.sh --soc` boots the integrated SoC (one
  image in, both cores up) and reports both cores' state, modelled
  time on the master base, and the IPC event log.

Integration status: CM4 fully executing (boot to main() and into the
runtime, §4 caveats); DSP endpoint contract live and test-covered
(mailbox round-trip, deadline accounting); DSP internal execution
live per §5 (reset path + ANC control path on real code; the
per-frame filtering callback behind the runtime vtable is still not
statically enumerable, and the real CCNI release registers remain
UNKNOWN, so in the stock boot run the DSP stays held-in-reset —
identifying the release registers from the CM4 init code is the next
evidence step, and until then the DSP core is exercised through the
SoC test plumbing and runDspFunction rather than by the stock boot.
