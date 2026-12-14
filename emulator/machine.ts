/**
 * AB1571AM machine: memory map + peripheral stubs + timers + fault plumbing
 * for the cycle-counting Cortex-M4 core (cm4.ts).
 *
 * This is the local firmware emulator's SoC. It loads a plaintext FOTA image
 * (or a verified FOTA package), maps it at the XIP base, models the RAM
 * windows and PPB (SCB/NVIC/SysTick) the firmware's boot path touches, logs
 * every other MMIO access (the honest "peripheral wall" report), and raises
 * bus faults for unmapped/XN accesses so failures match hardware
 * (docs/fault-model.md). Timing per docs/timing-model.md.
 */
import { Cm4Core, BusFault, type Bus } from "./cm4";
import { parseFotaPackageEmu, type EmuFotaPackage } from "./fotaPackage";
import { loadAb157xImage, type Ab157xImage } from "./ab157x";
import { Cm4Peripherals, CCNI_IRQ, CCNI_RX_BASE, CCNI_TX_BASE } from "./peripherals";

// Region geometry (docs/timing-model.md §2)
export const FLASH_XIP_BASE = 0x08000000;
export const IMAGE_XIP_BASE = 0x08122000; // S865/S705 layout: raw image offset 0 maps here (see imageXipBase)
export const FLASH_SIZE = 0x800000;
export const SYSRAM_BASE = 0x04000000;
export const SYSRAM_SIZE = 0x30000; // 192 KiB
export const RAM2_PHYS = 0x04200000;
export const RAM2_SIZE = 0xc0000; // modelled 768 KiB (>= 0x9A300 proven used)
export const DSP_SYSRAM_PHYS = 0x04500000;
export const DSP_SYSRAM_SIZE = 0x200000; // modelled 2 MiB
export const CM4_ENTRY = 0x081ca000;
export const CM4_INITIAL_SP = 0x04030000;
// The writable NVDM area (NVDM "area 1"): flash phys
// [0x408000, 0x428000) — the FOTA image's NVDM segment lands
// here (mover destination 0x408000), and a provisioned bud's
// live contents of the area live here too (see setNvdmArea).
export const NVDM_AREA_PHYS = 0x408000;
export const NVDM_AREA_LENGTH = 0x20000;
// The second writable NVDM area (NVDM "area 0", registry
// region 7): flash phys [0x7F0000, 0x800000). No FOTA segment
// lands here — on the emulator's blank part host-init formats
// it during boot (Task BM) — but on a provisioned bud it is a
// live area in its own right: the 2026-12-14 evidence capture
// (docs/evidence-arrival-report.md) holds 138 records there,
// among them AB15 "20F5"/"20F6", the state-restore loader's
// two items, which live in this area and not in area 1.
export const NVDM_AREA0_PHYS = 0x7f0000;
export const NVDM_AREA0_LENGTH = 0x10000;
// The flash part's security registers: three 256-byte OTP pages
// in a space separate from the main array (see the
// securityRegisters store and setSecurityRegisters).
export const SECURITY_REGISTERS_LENGTH = 0x300;

export interface MmioAccess {
  addr: number;
  size: number;
  write: boolean;
  count: number;
  firstCycle: number;
}

export interface FaultEvent {
  cycle: number;
  exc: number;
  addr: number;
  info: string;
  pc?: number;
}

export interface DspEvent {
  cycle: number;
  addr: number;
  value: number;
}

/**
 * One recorded watchpoint hit (debug tooling, see addWatch). `regs` is a
 * snapshot [r0..r12, sp, lr] at the moment of the access. `pc` is the
 * core's pc at access time: the core advances pc past the instruction
 * before executing it, so for a plain load/store this reads as the
 * FOLLOWING instruction's address (accessing instruction = pc - 2 or
 * pc - 4 by encoding width); for a multi-word store, every element
 * store reports the same pc.
 */
export interface WatchHit {
  cycle: number;
  instructions: number;
  pc: number;
  addr: number;
  size: number;
  write: boolean;
  value: number;
  regs: number[];
}

export interface WatchSpec {
  lo: number;
  hi: number; // exclusive
  reads: boolean;
  writes: boolean;
  /** Max hits recorded for this spec (further hits are counted, not stored). */
  limit: number;
  count: number;
  recorded: number;
}

/** One recorded breakpoint hit: the core was about to execute `pc`. */
export interface BreakHit {
  cycle: number;
  instructions: number;
  pc: number;
  regs: number[];
  /** Stack pointers and current exception number at the hit. */
  msp: number;
  psp: number;
  ipsr: number;
}

export class BootRejected extends Error {}

// Region codes (Task BE: region() runs on every bus access; returning
// a small int instead of a fresh { kind } object removes a per-access
// allocation from the interpreter hot loop. Same classification.)
const R_FLASH = 0, R_SYSRAM = 1, R_RAM2 = 2, R_DSP = 3,
  R_PPB = 4, R_CACHECTL = 5, R_MMIO = 6, R_UNMAPPED = 7;

export class Ab1571Machine implements Bus {
  core: Cm4Core;
  /**
   * Modelled CM4 clock for the functional peripheral models
   * (peripherals.ts). Defaults to the 208 MHz top operating point
   * (timing-model.md); the SoC may override it from its ClockTree.
   */
  clockHz = 208_000_000;
  readonly peripherals = new Cm4Peripherals(() => this.clockHz);
  image: Ab157xImage | null = null;
  pkg: EmuFotaPackage | null = null;
  rawImage: Uint8Array | null = null;
  /**
   * XIP address the loaded raw image's offset 0 maps to. Derived in
   * loadImage() from the package's own mover table — the CM4 segment
   * must land at its mover destination (0x081CA000 on every corpus
   * model): base = CM4 dst − CM4 unpacked offset. On the S865/S705
   * layout (CM4 at raw 0xA8000) this reproduces IMAGE_XIP_BASE
   * exactly; on S605 (DSP0 segment 0xBE000 long, so CM4 sits at raw
   * 0xBE000) it is 0x0810C000. Before this derivation the constant
   * alone was used, so an S605 boot fetched DSP0-segment bytes at
   * the CM4 entry and slid through them as Thumb until an undefined
   * halfword stopped it at instruction 473 (Task BL; see
   * docs/fault-model.md). bootRawFlat() restores the constant: the
   * flat bench path is defined on the S865-layout image it uses.
   */
  private imageXipBase = IMAGE_XIP_BASE;
  /**
   * Segment-accurate flash placement (Task BR, defect 1): when an
   * image is loaded through loadImage(), each segment's bytes are
   * served at the segment's own mover destination — the layout
   * loadAb157xImage / cpu.ts's EVIDENCED_REGIONS already document —
   * instead of the flat raw-offset mapping the byte path used
   * before, which lined up only the CM4 segment (base chosen for
   * it) and left NVDM ~0xA9000 below the address the firmware
   * addresses it at (0x08408000) and ROFS likewise shifted, so
   * both read back erased (docs/fault-model.md, Task BQ). Null on
   * the flat paths (bootRawFlat / a directly assigned rawImage —
   * the function-bench mode), which keep the flat mapping they are
   * defined on. Phys offsets not covered by any segment read as
   * erased flash. The masked-alias addresses below FLASH_XIP_BASE
   * serve the same bytes as their XIP form (Task CS: the genuine
   * boot's printf core measures a %s argument addressed in alias
   * form — 0x0000012C, the boot region's zero word — and the
   * historical erased read sent that scan the length of the
   * array; see docs/fault-model.md, Task CS addendum).
   */
  private flashSegments: { phys: number; length: number; rawOff: number }[] | null = null;
  private flashOverlay = new Map<number, Uint8Array>(); // phys page index -> 4 KiB
  // Flash phys [0, 0x14000): the registry page + first-stage
  // bootloader. No FOTA package contains it (every mover destination
  // is >= 0x14000), so by default it reads back as erased flash —
  // the corpus gap that parked the AH4 boot. setBootRegion() maps
  // the source-built region (decomp/tools/bootregion_build.py
  // output); the region is reconstruction-only and is never a
  // flash target. Null = erased (pre-dump behaviour).
  bootRegionImage: Uint8Array | null = null;
  // Flash phys [0x408000, 0x428000): the writable NVDM area
  // (area 1). By default the byte path serves the loaded
  // image's NVDM segment here — the FOTA *template* of the
  // area. setNvdmArea() replaces those bytes with a captured
  // live area (a provisioned bud's, via the Studio dumper's
  // RACE 0x0403 read — main-array flash, so unlike the
  // security registers this genuine state IS host-reachable;
  // Task BS, docs/fault-model.md). Program writes still land
  // in the page overlay above this image, exactly as they do
  // above the segment. Null = the template (default).
  nvdmAreaImage: Uint8Array | null = null;
  // Flash phys [0x7F0000, 0x800000): the second writable NVDM
  // area (area 0). By default nothing backs it — reads fall
  // through to the segment store, which has no segment there,
  // so the area reads as erased flash and host-init formats
  // it (Task BM). setNvdmArea0() replaces those bytes with a
  // captured live area (a provisioned bud's, from a full-flash
  // evidence read — the area is main-array flash, host-
  // reachable by the same RACE 0x0403 route as area 1).
  // Program writes still land in the page overlay above this
  // image. Null = erased (default).
  nvdmArea0Image: Uint8Array | null = null;
  // The modelled flash part's security registers (model 7,
  // Task BN): three 256-byte pages in one 0x300-byte store, a
  // space separate from the main array — not XIP-visible and
  // not part of any firmware package. On real hardware the
  // module factory programs the buds' configuration and
  // calibration data there, and host-init reads it during
  // boot through the Read Security Register command (0x48);
  // no corpus artefact holds a capture of it, so the model
  // starts from a blank part (the erased state, all 0xFF).
  // A hardware capture of the registers, when one exists,
  // loads into this store.
  securityRegisters = new Uint8Array(0x300).fill(0xff);
  // True only when the store above holds SYNTHETIC factory
  // state (see useSyntheticFactoryState). Read it to label any
  // run's output: a trajectory produced with this flag set is
  // exploratory and is not evidence about the genuine boot.
  syntheticFactoryState = false;

  /**
   * DEVELOPMENT AFFORDANCE — exploration only, NOT genuine
   * state. Fills the security-register store with a fixed,
   * recognisable synthetic pattern (the ASCII string
   * "SYNTHETIC-FACTORY-STATE!" repeated) so post-wall boot
   * exploration can continue while the genuine capture is
   * outstanding (Task BO established that the firmware
   * exposes no host route to the real registers: the RACE
   * 0x0403 read serves the main array only, storage types
   * other than 0 are rejected, and the checked storage
   * dispatch that reaches the security registers has no
   * host-visible caller — see the Task BO addendum in
   * docs/fault-model.md). The pattern's bytes are invented
   * and meaningless as calibration data; the factory-config
   * reader accepts them only because its rule is "not
   * 0xFF". Rules: off by default; never enable in a pinned
   * test, a gate, or the custom-firmware build; any report
   * from a run with this on must say so.
   */
  useSyntheticFactoryState(): void {
    const pattern = "SYNTHETIC-FACTORY-STATE!";
    for (let i = 0; i < this.securityRegisters.length; i++) {
      this.securityRegisters[i] = pattern.charCodeAt(i % pattern.length);
    }
    this.syntheticFactoryState = true;
  }
  private sysram = new Uint8Array(SYSRAM_SIZE);
  private ram2 = new Uint8Array(RAM2_SIZE);
  private dspRam = new Uint8Array(DSP_SYSRAM_SIZE);
  private mmioStore = new Map<number, number>();
  mmioLog = new Map<number, MmioAccess>();
  mmioOrder: number[] = [];
  faultEvents: FaultEvent[] = [];
  dspEvents: DspEvent[] = [];
  // ---- debug tooling: watchpoints + breakpoints ---------------------------
  // Watchpoints are serviced inside read()/write() (any driver); breakpoints
  // are serviced by runCycles() before each step. Both are inert (zero
  // per-access cost beyond a length check) until a spec is registered.
  watchHits: WatchHit[] = [];
  breakHits: BreakHit[] = [];
  private watches: WatchSpec[] = [];
  private breaks = new Map<number, {
    limit: number; count: number; recorded: number;
    when: ((core: Cm4Core) => boolean) | null;
  }>();

  /** Watch all accesses whose byte range intersects [lo, hi). */
  addWatch(lo: number, hi: number, opts: { reads?: boolean; writes?: boolean; limit?: number } = {}): WatchSpec {
    const spec: WatchSpec = {
      lo: lo >>> 0, hi: hi >>> 0,
      reads: opts.reads ?? true, writes: opts.writes ?? true,
      limit: opts.limit ?? 4096, count: 0, recorded: 0,
    };
    this.watches.push(spec);
    return spec;
  }

  clearWatches(): void {
    this.watches = [];
    this.watchHits = [];
  }

  /** Total accesses (recorded + over-limit) counted by specs
   *  overlapping [lo, hi). Zero once the specs are cleared. */
  watchCount(lo: number, hi: number): number {
    let n = 0;
    for (const w of this.watches) if (w.lo < hi && lo < w.hi) n += w.count;
    return n;
  }

  /** Record a hit each time the core is about to execute `pc` (via runCycles).
   *  `limit` caps the hits recorded FOR THIS breakpoint (count keeps going).
   *  `when`, if given, gates BOTH counting and recording on a core-state
   *  predicate (e.g. a stack-pointer window) — the tool for catching the
   *  one anomalous invocation in a sea of periodic ones. */
  addBreak(pc: number, limit = 4096, when: ((core: Cm4Core) => boolean) | null = null): void {
    this.breaks.set(pc >>> 0, { limit, count: 0, recorded: 0, when });
  }

  /** Total times a breakpoint fired (recorded + over-limit). */
  breakCount(pc: number): number {
    return this.breaks.get(pc >>> 0)?.count ?? 0;
  }

  clearBreaks(): void {
    this.breaks.clear();
    this.breakHits = [];
  }

  private regSnapshot(): number[] {
    const c = this.core;
    return [...c.r, c.sp, c.lr];
  }

  private noteAccess(addr: number, size: number, write: boolean, value: number): void {
    for (const w of this.watches) {
      if (write ? !w.writes : !w.reads) continue;
      if (addr + size <= w.lo || addr >= w.hi) continue;
      w.count++;
      if (w.recorded < w.limit) {
        w.recorded++;
        this.watchHits.push({
          cycle: this.core.cycles, instructions: this.core.instructions,
          pc: this.core.pc, addr, size, write, value: value >>> 0,
          regs: this.regSnapshot(),
        });
      }
    }
  }
  resetRequested = false;
  resetCount = 0;
  // SysTick
  private systickCtrl = 0;
  private systickLoad = 0;
  private systickVal = 0;
  private systickCountFlag = false;
  private systickPending = false;
  private pendsvPending = false;
  // NVIC
  private nvicEnable = new Uint32Array(8);
  private nvicPending = new Uint32Array(8);
  private nvicPrio = new Uint8Array(240);
  // SCB fault/shadow registers
  private cfsr = 0;
  private hfsr = 0;
  private mmfar = 0;
  private bfar = 0;
  private shcsr = 0;
  private aircrReset = false;
  // Watchdog mechanism (register base UNKNOWN — see docs/fault-model.md;
  // armed only by explicit test/CLI request, never by default).
  watchdog: { deadlineCycles: number; lastPetCycle: number; petAddrs: Set<number>; fired: boolean } | null = null;

  constructor() {
    this.core = new Cm4Core(this);
    this.core.faultsAsExceptions = true;
    this.core.onFault = (exc, addr, info) => {
      this.faultEvents.push({ cycle: this.core.cycles, exc, addr, info, pc: this.core.pc });
      if (exc === 4) { this.mmfar = addr; this.cfsr |= 0x82; /* MMARVALID|MemFault */ }
      if (exc === 5) { this.bfar = addr; this.cfsr |= 0x8200; /* BFARVALID|BusFault */ }
      if (exc === 3) { this.hfsr |= 0x40000000; /* FORCED */ }
    };
    this.core.pollException = () => this.selectPendingException();
    // Model 7's write side (Task BM): the operation block's SPI
    // flash is this machine's XIP flash store — a byte the
    // modelled device programs is the byte later XIP reads
    // (including the flash driver's data-polling verify) see.
    // Program goes through the overlay with NOR semantics (the
    // stored byte can only lose bits); erase restores 0xFF.
    this.peripherals.flashDevice = {
      size: FLASH_SIZE,
      program: (phys, data) => {
        const a = (FLASH_XIP_BASE + phys) >>> 0;
        this.flashWriteByte(a, this.flashByte(a) & data);
      },
      erase: (phys, len) => {
        for (let i = 0; i < len; i++) {
          this.flashWriteByte((FLASH_XIP_BASE + phys + i) >>> 0, 0xff);
        }
      },
      readSecurityRegister: (reg, offset) => this.securityRegisters[reg * 0x100 + offset],
    };
    // Model 8's link (Task CG): the CCNI payload windows are
    // this machine's RAM2 (shared sysram), and a DSP-side post
    // pends the dispatcher's IRQ on this machine's NVIC.
    this.peripherals.ccniLink = {
      readTxPayload: (ch) => [
        this.read((CCNI_TX_BASE + ch * 8) >>> 0, 4).value >>> 0,
        this.read((CCNI_TX_BASE + ch * 8 + 4) >>> 0, 4).value >>> 0,
      ],
      writeRxPayload: (ch, w0, w1) => {
        this.write((CCNI_RX_BASE + ch * 8) >>> 0, 4, w0);
        this.write((CCNI_RX_BASE + ch * 8 + 4) >>> 0, 4, w1);
      },
      pendIrq: () => this.pendIrq(CCNI_IRQ),
    };
  }

  // ---- image loading (fail-faithful: verify before boot) ------------------

  loadImage(pkgBytes: Uint8Array, raw: Uint8Array): Ab157xImage {
    // loadAb157xImage throws on bad header SHA / non-AB157x layout / size
    // mismatch — the same rejections the verified loader path performs.
    const img = loadAb157xImage(pkgBytes, raw);
    if (!img.pkg.targetChip || !/AB157/i.test(img.pkg.targetChip)) {
      throw new BootRejected(`Package rejected: target chip "${img.pkg.targetChip}" is not an AB157x part this emulator models.`);
    }
    const bad = img.segments.filter((s) => s.shaOk === false);
    if (bad.length > 0) {
      throw new BootRejected(
        `Image rejected: ${bad.length} segment(s) fail SHA-256 verification (indices ${bad.map((s) => s.index).join(",")}) — the on-device parser/mover rejects this image.`,
      );
    }
    this.image = img;
    this.pkg = img.pkg;
    this.rawImage = raw;
    // loadAb157xImage guarantees segments[1] is the CM4 application.
    const cm4Seg = img.segments[1];
    this.imageXipBase = (FLASH_XIP_BASE + cm4Seg.dstAddress - cm4Seg.unpackedOffset) >>> 0;
    // Segment-accurate placement for the byte path (Task BR):
    // every segment served at its own mover destination.
    this.flashSegments = img.segments.map((s) => ({
      phys: s.dstAddress >>> 0, length: s.length, rawOff: s.unpackedOffset,
    }));
    this.flashOverlay.clear();
    return img;
  }

  /** Reset the core at the CM4 entry with the firmware-proven initial SP. */
  boot(): void {
    if (!this.image) throw new Error("no image loaded");
    this.core.resetAt(CM4_ENTRY, CM4_INITIAL_SP);
    this.core.vtor = 0; // firmware sets VTOR=0x04000000 itself in pre-main
    this.resetRequested = false;
  }

  /**
   * Function-bench mode: map a raw image flat (no package verification —
   * verification is the boot path's job, loadImage) and reset at the CM4
   * entry so the caller can run the real boot init (scatter copy included)
   * before calling functions whose veneers target scatter-loaded RAM code.
   */
  bootRawFlat(raw: Uint8Array): void {
    this.rawImage = raw;
    this.imageXipBase = IMAGE_XIP_BASE; // flat path: the S865-layout assumption it is defined on
    this.flashSegments = null; // flat path: no segment placement (see flashSegments)
    this.flashOverlay.clear();
    this.core.resetAt(CM4_ENTRY, CM4_INITIAL_SP);
    this.core.vtor = 0;
    this.resetRequested = false;
  }

  // ---- region decode -------------------------------------------------------

  private region(addr: number): number {
    if (addr >= FLASH_XIP_BASE && addr < FLASH_XIP_BASE + FLASH_SIZE) return R_FLASH;
    if (addr < FLASH_SIZE) return R_FLASH; // masked alias 0x00000000..
    const phys = addr & 0x0fffffff;
    if (phys >= 0x04000000 && phys < 0x04030000) return R_SYSRAM;
    if (phys >= RAM2_PHYS && phys < RAM2_PHYS + RAM2_SIZE) return R_RAM2;
    if (phys >= DSP_SYSRAM_PHYS && phys < DSP_SYSRAM_PHYS + DSP_SYSRAM_SIZE) return R_DSP;
    // PPB span including DWT (0xE0001000), FPB and ITM: Task CM
    // found the DWT watchpoint setter (flash 0x081CECDC) and the
    // crash-dump path (0x082681EC) referencing 0xE0001000, which
    // previously fell through to unmapped and BusFaulted — the
    // audit's "handled as generic PPB store" was wrong.
    if (addr >= 0xe0001000 && addr < 0xe000f000) return R_PPB;
    // Vendor PPB words at 0xE0101000/+0x04 (Task CW): the one
    // referencing function in the image (flash 0x081E5678, a
    // diagnostic dump) reads both words and passes the values
    // only to its log calls — no branch, no store, no writer
    // anywhere in the app or boot-region images. READ-ONLY HW
    // STATE, read as 0 (the values carry nothing any code acts
    // on; same disposition as the GPT status-page words). Only
    // these two words are mapped; the rest of the vendor page
    // stays unmapped, as no site references it.
    if (addr >= 0xe0101000 && addr < 0xe0101008) return R_PPB;
    if (addr >= 0xe0180000 && addr < 0xe01a0000) return R_CACHECTL;
    if ((addr >= 0x40000000 && addr < 0x60000000) || (addr >= 0xa0000000 && addr < 0xb0000000)) return R_MMIO;
    return R_UNMAPPED;
  }

  /** Map the source-built boot region (exactly 0x14000 bytes) at
   * flash phys [0, 0x14000). Pass null to restore erased reads. */
  setBootRegion(bytes: Uint8Array | null): void {
    if (bytes !== null && bytes.length !== 0x14000) {
      throw new Error(`boot region must be exactly 0x14000 bytes, got 0x${bytes.length.toString(16)}`);
    }
    this.bootRegionImage = bytes;
  }

  /** Map a captured live NVDM area (exactly 0x20000 bytes) at
   * flash phys [0x408000, 0x428000), in place of the loaded
   * image's NVDM template segment. The capture is a plain
   * main-array dump (the Studio dumper's "Dump NVDM area"
   * button, RACE 0x0403), so the bytes drop in verbatim — no
   * transform. Pass null to restore the template. */
  setNvdmArea(bytes: Uint8Array | null): void {
    if (bytes !== null && bytes.length !== NVDM_AREA_LENGTH) {
      throw new Error(`NVDM area must be exactly 0x20000 bytes, got 0x${bytes.length.toString(16)}`);
    }
    this.nvdmAreaImage = bytes;
  }

  /** Map a captured live NVDM area 0 (exactly 0x10000 bytes) at
   * flash phys [0x7F0000, 0x800000), in place of the erased
   * state the boot would otherwise format. The capture is a
   * plain main-array dump (a full-flash evidence read), so the
   * bytes drop in verbatim — no transform. Pass null to
   * restore the erased default. */
  setNvdmArea0(bytes: Uint8Array | null): void {
    if (bytes !== null && bytes.length !== NVDM_AREA0_LENGTH) {
      throw new Error(`NVDM area 0 must be exactly 0x10000 bytes, got 0x${bytes.length.toString(16)}`);
    }
    this.nvdmArea0Image = bytes;
  }

  /** Load a captured security-register image (exactly 0x300 bytes:
   * the flash part's three OTP pages) into the register store, in
   * place of the blank part's all-0xFF state. This is the intake
   * counterpart to {@link setNvdmArea} for the Studio evidence
   * bundle (src/lib/dumper.ts, `dumpEmulatorEvidence`): the bundle's
   * register entry, when one exists, drops in verbatim — no
   * transform. Task BO/CJ established that no host route reaches
   * these bytes (they can only come from an external SPI read of
   * the physical part), so today the setter serves a future
   * capture; loading genuine bytes also clears the synthetic-state
   * flag, since the store then holds real state, not the labelled
   * exploration fill. Pass null to restore the blank part. */
  setSecurityRegisters(bytes: Uint8Array | null): void {
    if (bytes !== null && bytes.length !== SECURITY_REGISTERS_LENGTH) {
      throw new Error(`security registers must be exactly 0x300 bytes, got 0x${bytes.length.toString(16)}`);
    }
    if (bytes === null) {
      this.securityRegisters.fill(0xff);
    } else {
      this.securityRegisters.set(bytes);
    }
    this.syntheticFactoryState = false;
  }

  private flashByte(addr: number): number {
    // Phys offset: the XIP form (0x08000000 + phys) and the masked
    // alias form (phys itself) name the same byte (Task CS).
    const phys = (addr >= FLASH_XIP_BASE ? addr - FLASH_XIP_BASE : addr) >>> 0;
    if (this.bootRegionImage && phys < 0x14000) {
      return this.bootRegionImage[phys];
    }
    // Fast path (Task BE): with no overlay pages the Map lookup can
    // only miss, so go straight to the backing store. Same result.
    if (this.flashOverlay.size !== 0) {
      const ov = this.flashOverlay.get(phys >>> 12);
      if (ov) return ov[phys & 0xfff];
    }
    // A captured live NVDM area (setNvdmArea) replaces the
    // template segment's bytes; the page overlay above has
    // already had its say, so program writes win over it.
    if (
      this.nvdmAreaImage &&
      phys >= NVDM_AREA_PHYS &&
      phys < NVDM_AREA_PHYS + NVDM_AREA_LENGTH
    ) {
      return this.nvdmAreaImage[phys - NVDM_AREA_PHYS];
    }
    if (
      this.nvdmArea0Image &&
      phys >= NVDM_AREA0_PHYS &&
      phys < NVDM_AREA0_PHYS + NVDM_AREA0_LENGTH
    ) {
      return this.nvdmArea0Image[phys - NVDM_AREA0_PHYS];
    }
    const raw = this.rawImage;
    if (!raw) return 0xff;
    if (this.flashSegments) {
      // Segment-accurate placement (Task BR): the byte at its
      // segment's mover destination; a phys offset no segment
      // covers reads as erased flash.
      for (const s of this.flashSegments) {
        if (phys >= s.phys && phys < s.phys + s.length) return raw[s.rawOff + (phys - s.phys)];
      }
      return 0xff;
    }
    const off = (FLASH_XIP_BASE + phys - this.imageXipBase) >>> 0;
    if (off >= raw.length) return 0xff;
    return raw[off];
  }

  /**
   * Multi-byte flash read (Task BE fast path): when no overlay page
   * exists and the whole range sits inside one backing store (the
   * boot region or the raw image), read it directly; anything else
   * (overlay present, a range straddling a store boundary or the end
   * of the raw image) falls back to the per-byte path, byte for byte
   * identical.
   */
  private flashRead(addr: number, size: number): number {
    const phys = (addr >= FLASH_XIP_BASE ? addr - FLASH_XIP_BASE : addr) >>> 0; // XIP and alias forms (Task CS)
    if (this.flashOverlay.size === 0) {
      if (this.bootRegionImage && phys + size <= 0x14000) {
        let v = 0;
        for (let i = 0; i < size; i++) v |= this.bootRegionImage[phys + i] << (8 * i);
        return v >>> 0;
      }
      if (
        this.nvdmAreaImage &&
        phys >= NVDM_AREA_PHYS &&
        phys + size <= NVDM_AREA_PHYS + NVDM_AREA_LENGTH
      ) {
        let v = 0;
        const o = phys - NVDM_AREA_PHYS;
        for (let i = 0; i < size; i++) v |= this.nvdmAreaImage[o + i] << (8 * i);
        return v >>> 0;
      }
      if (
        this.nvdmArea0Image &&
        phys >= NVDM_AREA0_PHYS &&
        phys + size <= NVDM_AREA0_PHYS + NVDM_AREA0_LENGTH
      ) {
        let v = 0;
        const o = phys - NVDM_AREA0_PHYS;
        for (let i = 0; i < size; i++) v |= this.nvdmArea0Image[o + i] << (8 * i);
        return v >>> 0;
      }
      const raw = this.rawImage;
      if (raw && this.flashSegments) {
        // Segment-accurate placement (Task BR): a range wholly
        // inside one segment reads from that segment's raw slice;
        // anything else falls back to the per-byte path.
        for (const s of this.flashSegments) {
          if (phys >= s.phys && phys + size <= s.phys + s.length) {
            const o = s.rawOff + (phys - s.phys);
            let v = 0;
            for (let i = 0; i < size; i++) v |= raw[o + i] << (8 * i);
            return v >>> 0;
          }
        }
      } else if (raw) {
        const off = (FLASH_XIP_BASE + phys - this.imageXipBase) >>> 0;
        if (off + size <= raw.length) {
          let v = 0;
          for (let i = 0; i < size; i++) v |= raw[off + i] << (8 * i);
          return v >>> 0;
        }
      }
    }
    let v = 0;
    for (let i = 0; i < size; i++) v |= this.flashByte(addr + i) << (8 * i);
    return v >>> 0;
  }
  private flashWriteByte(addr: number, v: number): void {
    const phys = (addr >= FLASH_XIP_BASE ? addr - FLASH_XIP_BASE : addr) >>> 0; // XIP and alias forms (Task CS)
    const page = phys >>> 12;
    let ov = this.flashOverlay.get(page);
    if (!ov) {
      ov = new Uint8Array(4096);
      for (let i = 0; i < 4096; i++) ov[i] = this.flashByte((FLASH_XIP_BASE + page * 4096 + i) >>> 0);
      this.flashOverlay.set(page, ov);
    }
    ov[phys & 0xfff] = v & 0xff;
  }

  private ramRead(buf: Uint8Array, off: number, size: 1 | 2 | 4): number {
    if (size === 1) return buf[off];
    if (size === 2) return buf[off] | (buf[off + 1] << 8);
    return (buf[off] | (buf[off + 1] << 8) | (buf[off + 2] << 16) | (buf[off + 3] << 24)) >>> 0;
  }
  private ramWrite(buf: Uint8Array, off: number, size: 1 | 2 | 4, v: number): void {
    buf[off] = v & 0xff;
    if (size >= 2) buf[off + 1] = (v >> 8) & 0xff;
    if (size === 4) { buf[off + 2] = (v >> 16) & 0xff; buf[off + 3] = (v >> 24) & 0xff; }
  }

  /**
   * Lane-accurate stored-word read (Task CM): a sub-word read
   * returns the addressed bytes of the stored word, shifted and
   * masked. The previous generic path returned the whole word
   * for any size, so an LDRB could observe bits above its width.
   */
  private storedRead(addr: number, size: 1 | 2 | 4): number {
    const word = this.mmioStore.get((addr & ~3) >>> 0) ?? 0;
    if (size === 4) return word >>> 0;
    return (word >>> (8 * (addr & 3))) & (size === 1 ? 0xff : 0xffff);
  }

  /**
   * Lane-accurate stored-word write (Task CM): a sub-word write
   * splices into the addressed lane and preserves sibling
   * bytes. The previous generic path stored the bare sub-word
   * value at the aligned key, wiping the rest of the word —
   * reached sites (0xA2030C50 byte toggle, 0xA212056A byte,
   * GPT channel-page byte RMW) happened to touch words whose
   * other bytes were 0, but any byte/halfword RMW on a
   * configured register would silently corrupt it.
   */
  private storedWrite(addr: number, size: 1 | 2 | 4, value: number): void {
    const key = (addr & ~3) >>> 0;
    if (size === 4) { this.mmioStore.set(key, value >>> 0); return; }
    const shift = 8 * (addr & 3);
    const mask = ((size === 1 ? 0xff : 0xffff) << shift) >>> 0;
    const old = this.mmioStore.get(key) ?? 0;
    this.mmioStore.set(key, ((old & ~mask) | ((value << shift) & mask)) >>> 0);
  }

  private logMmio(addr: number, size: number, write: boolean): void {
    const key = (addr & ~3) >>> 0;
    const e = this.mmioLog.get(key);
    if (e) e.count++;
    else {
      this.mmioLog.set(key, { addr: key, size, write, count: 1, firstCycle: this.core.cycles });
      this.mmioOrder.push(key);
    }
    if (this.watchdog && write && this.watchdog.petAddrs.has(key)) {
      this.watchdog.lastPetCycle = this.core.cycles;
    }
  }

  // ---- Bus -----------------------------------------------------------------

  fetch16(addr: number): number {
    addr = addr >>> 0;
    switch (this.region(addr)) {
      case R_FLASH: return this.flashRead(addr, 2);
      case R_SYSRAM: return this.ramRead(this.sysram, (addr & 0x0fffffff) - SYSRAM_BASE, 2);
      case R_RAM2: return this.ramRead(this.ram2, (addr & 0x0fffffff) - RAM2_PHYS, 2);
      case R_DSP: return this.ramRead(this.dspRam, (addr & 0x0fffffff) - DSP_SYSRAM_PHYS, 2);
      default:
        throw new BusFault("mem", addr, `Instruction fetch from non-executable/unmapped address 0x${addr.toString(16)}`);
    }
  }

  read(addr: number, size: 1 | 2 | 4): { value: number; wait: number } {
    addr = addr >>> 0;
    // Watchpoint note, inlined at each return (Task BE: the previous
    // per-call `note` closure allocated on every bus read).
    const watched = this.watches.length !== 0;
    switch (this.region(addr)) {
      case R_FLASH: {
        const v = this.flashRead(addr, size);
        if (watched) this.noteAccess(addr, size, false, v);
        return { value: v, wait: 1 }; // flash data-read wait (timing-model §3)
      }
      case R_SYSRAM: { const v = this.ramRead(this.sysram, (addr & 0x0fffffff) - SYSRAM_BASE, size); if (watched) this.noteAccess(addr, size, false, v); return { value: v, wait: 0 }; }
      case R_RAM2: { const v = this.ramRead(this.ram2, (addr & 0x0fffffff) - RAM2_PHYS, size); if (watched) this.noteAccess(addr, size, false, v); return { value: v, wait: 0 }; }
      case R_DSP: { const v = this.ramRead(this.dspRam, (addr & 0x0fffffff) - DSP_SYSRAM_PHYS, size); if (watched) this.noteAccess(addr, size, false, v); return { value: v, wait: 0 }; }
      case R_PPB: { this.logMmio(addr, size, false); const v = this.ppbRead(addr, size); if (watched) this.noteAccess(addr, size, false, v); return { value: v, wait: 0 }; }
      case R_CACHECTL: { this.logMmio(addr, size, false); const v = this.storedRead(addr, size); if (watched) this.noteAccess(addr, size, false, v); return { value: v, wait: 0 }; }
      case R_MMIO: {
        this.logMmio(addr, size, false);
        const modelled = this.peripherals.read(addr, this.core.cycles, size);
        const v = modelled ?? this.storedRead(addr, size);
        if (watched) this.noteAccess(addr, size, false, v);
        return { value: v, wait: 1 };
      }
      default:
        throw new BusFault("bus", addr, `Read from unmapped address 0x${addr.toString(16)}`);
    }
  }

  write(addr: number, size: 1 | 2 | 4, value: number): { wait: number } {
    addr = addr >>> 0;
    if (this.watches.length) this.noteAccess(addr, size, true, value);
    switch (this.region(addr)) {
      case R_FLASH: {
        for (let i = 0; i < size; i++) this.flashWriteByte(addr + i, value >> (8 * i));
        return { wait: 10 }; // flash program wait placeholder (timing-model §3)
      }
      case R_SYSRAM: this.ramWrite(this.sysram, (addr & 0x0fffffff) - SYSRAM_BASE, size, value); return { wait: 0 };
      case R_RAM2: this.ramWrite(this.ram2, (addr & 0x0fffffff) - RAM2_PHYS, size, value); return { wait: 0 };
      case R_DSP:
        this.ramWrite(this.dspRam, (addr & 0x0fffffff) - DSP_SYSRAM_PHYS, size, value);
        if (this.dspEvents.length < 10000) this.dspEvents.push({ cycle: this.core.cycles, addr, value });
        return { wait: 0 };
      case R_PPB: this.logMmio(addr, size, true); this.ppbWrite(addr, size, value); return { wait: 0 };
      case R_CACHECTL: this.logMmio(addr, size, true); this.storedWrite(addr, size, value); return { wait: 0 };
      case R_MMIO:
        this.logMmio(addr, size, true);
        if (!this.peripherals.write(addr, size, value, this.core.cycles)) {
          this.storedWrite(addr, size, value);
        }
        return { wait: 1 };
      default:
        throw new BusFault("bus", addr, `Write to unmapped address 0x${addr.toString(16)}`);
    }
  }

  // ---- PPB: SCB / NVIC / SysTick -------------------------------------------

  private ppbRead(addr: number, size: 1 | 2 | 4): number {
    if (addr >= 0xe0001000 && addr < 0xe0002000) {
      // DWT (Task CM): CTRL (+0x00) reports NUMCOMP=4 in bits
      // [31:28] — the watchpoint setter (flash 0x081CECA8)
      // reads CTRL>>28 and gates comparator programming on it;
      // CYCCNT (+0x04) counts core cycles; COMP/MASK/FUNCTION
      // and the rest store-and-return. The exact comparator
      // count is MODELLED (4 is the common M4 configuration and
      // the setter's table use is within it); what is proven is
      // that the block exists and CTRL's top nibble is nonzero.
      const aligned = (addr & ~3) >>> 0;
      let word: number;
      if (aligned === 0xe0001000) word = ((this.mmioStore.get(aligned) ?? 0) & 0x0fffffff) | 0x40000000;
      else if (aligned === 0xe0001004) word = this.core.cycles >>> 0;
      else word = this.mmioStore.get(aligned) ?? 0;
      if (size === 4) return word >>> 0;
      return (word >>> (8 * (addr & 3))) & (size === 1 ? 0xff : 0xffff);
    }
    if (size < 4 && !(addr >= 0xe000e400 && addr < 0xe000e4f0)) {
      const word = this.ppbRead((addr & ~3) >>> 0, 4);
      return (word >>> (8 * (addr & 3))) & (size === 1 ? 0xff : 0xffff);
    }
    if (addr === 0xe000e010) return (this.systickCtrl | (this.systickCountFlag ? 1 << 16 : 0)) >>> 0;
    if (addr === 0xe000e014) return this.systickLoad;
    if (addr === 0xe000e018) { const v = this.systickVal; this.systickCountFlag = false; return v; }
    if (addr === 0xe000e01c) return 0; // CALIB
    if (addr >= 0xe000e100 && addr < 0xe000e120) return this.nvicEnable[(addr - 0xe000e100) / 4];
    if (addr >= 0xe000e200 && addr < 0xe000e220) return this.nvicPending[(addr - 0xe000e200) / 4];
    if (addr >= 0xe000e400 && addr < 0xe000e4f0) {
      const i = addr - 0xe000e400;
      return (this.nvicPrio[i] | (this.nvicPrio[i + 1] << 8) | (this.nvicPrio[i + 2] << 16) | (this.nvicPrio[i + 3] << 24)) >>> 0;
    }
    if (addr === 0xe0101000 || addr === 0xe0101004) return 0; // vendor PPB state words: log-only readers (Task CW)
    if (addr === 0xe000ed00) return 0x410fc241; // CPUID: Cortex-M4 r0p1 (ARM public doc)
    if (addr === 0xe000ed04) { // ICSR
      return ((this.systickPending ? 1 << 26 : 0) | (this.pendsvPending ? 1 << 28 : 0) | (this.core.ipsr & 0x1ff)) >>> 0;
    }
    if (addr === 0xe000ed08) return this.core.vtor;
    if (addr === 0xe000ed14) return (this.core.unalignTrp ? 8 : 0) | (this.core.div0Trp ? 16 : 0);
    if (addr === 0xe000ed24) return this.shcsr;
    if (addr === 0xe000ed28) return this.cfsr;
    if (addr === 0xe000ed2c) return this.hfsr;
    if (addr === 0xe000ed34) return this.mmfar;
    if (addr === 0xe000ed38) return this.bfar;
    return this.storedRead(addr, size);
  }

  private ppbWrite(addr: number, size: 1 | 2 | 4, value: number): void {
    if (addr >= 0xe0001000 && addr < 0xe0002000) {
      // DWT (Task CM): store-and-return, lane-accurate; CTRL's
      // NUMCOMP nibble is hardware-owned and masked on read.
      this.storedWrite(addr, size, value);
      return;
    }
    if (size < 4 && !(addr >= 0xe000e400 && addr < 0xe000e4f0)) {
      // Sub-word PPB writes (Task CM): set/clear and W1C
      // registers take the shifted lane as their operand;
      // plain registers merge against the current word.
      const aligned = (addr & ~3) >>> 0;
      const operand = (value << (8 * (addr & 3))) >>> 0;
      const w1cOrSetClear =
        (aligned >= 0xe000e100 && aligned < 0xe000e2a0) ||
        aligned === 0xe000ed28 || aligned === 0xe000ed2c;
      if (w1cOrSetClear) { this.ppbWrite(aligned, 4, operand); return; }
      const current = this.ppbRead(aligned, 4);
      const shift = 8 * (addr & 3);
      const mask = ((size === 1 ? 0xff : 0xffff) << shift) >>> 0;
      this.ppbWrite(aligned, 4, ((current & ~mask) | (operand & mask)) >>> 0);
      return;
    }
    if (addr === 0xe000e010) { this.systickCtrl = value & 0x7; if (value & 1) this.systickVal = this.systickLoad; return; }
    if (addr === 0xe000e014) { this.systickLoad = value & 0xffffff; return; }
    if (addr === 0xe000e018) { this.systickVal = 0; this.systickCountFlag = false; return; }
    if (addr >= 0xe000e100 && addr < 0xe000e120) { const i = (addr - 0xe000e100) / 4; this.nvicEnable[i] = (this.nvicEnable[i] | value) >>> 0; return; }
    if (addr >= 0xe000e180 && addr < 0xe000e1a0) { const i = (addr - 0xe000e180) / 4; this.nvicEnable[i] = (this.nvicEnable[i] & ~value) >>> 0; return; }
    if (addr >= 0xe000e200 && addr < 0xe000e220) { const i = (addr - 0xe000e200) / 4; this.nvicPending[i] = (this.nvicPending[i] | value) >>> 0; return; }
    if (addr >= 0xe000e280 && addr < 0xe000e2a0) { const i = (addr - 0xe000e280) / 4; this.nvicPending[i] = (this.nvicPending[i] & ~value) >>> 0; return; }
    if (addr >= 0xe000e400 && addr < 0xe000e4f0) {
      const i = addr - 0xe000e400;
      for (let k = 0; k < size; k++) this.nvicPrio[i + k] = (value >> (8 * k)) & 0xff;
      return;
    }
    if (addr === 0xe000ed04) { // ICSR: PENDST/PENDSV set+clear bits
      if (value & (1 << 25)) this.systickPending = false;
      if (value & (1 << 26)) this.systickPending = true;
      if (value & (1 << 27)) this.pendsvPending = false;
      if (value & (1 << 28)) this.pendsvPending = true;
      return;
    }
    if (addr === 0xe000ed08) { this.core.vtor = value & ~0x3f; return; }
    if (addr === 0xe000ed0c) { // AIRCR
      if ((value >>> 16) === 0x05fa && (value & (1 << 2))) { this.aircrReset = true; this.resetRequested = true; }
      return;
    }
    if (addr === 0xe000ed14) { this.core.unalignTrp = (value & 8) !== 0; this.core.div0Trp = (value & 16) !== 0; return; }
    if (addr === 0xe000ed24) { this.shcsr = value; return; }
    if (addr === 0xe000ed28) { this.cfsr &= ~value; return; }
    if (addr === 0xe000ed2c) { this.hfsr &= ~value; return; }
    this.storedWrite(addr, size, value);
  }

  /** Priority of a system exception from SHPR bytes in mmioStore (default 0). */
  private sysPrio(exc: number): number {
    // SHPR1 0xE000ED18 (exc 4,5,6), SHPR2 0xE000ED1C (exc 11), SHPR3 0xE000ED20 (exc 12,14,15)
    const map: Record<number, [number, number]> = {
      4: [0xe000ed18, 0], 5: [0xe000ed18, 1], 6: [0xe000ed18, 2],
      11: [0xe000ed1c, 3], 12: [0xe000ed20, 0], 14: [0xe000ed20, 2], 15: [0xe000ed20, 3],
    };
    const m = map[exc];
    if (!m) return 0;
    const word = this.mmioStore.get(m[0]) ?? 0;
    return (word >> (8 * m[1])) & 0xff;
  }

  private selectPendingException(): number | null {
    // Fast path (Task BE): Cm4Core.run() polls this before every
    // instruction. When nothing is pending anywhere — the overwhelming
    // common case — the full scan below can only return null, so say
    // so after an 8-word check instead of walking all 240 IRQ lines
    // and allocating the candidate list per instruction.
    if (!this.systickPending && !this.pendsvPending) {
      let any = 0;
      for (let w = 0; w < 8; w++) any |= this.nvicPending[w] & this.nvicEnable[w];
      if (any === 0) return null;
    }
    const cur = this.core.ipsr;
    const curPrio = cur === 0 ? 256 : cur === 2 ? -2 : cur === 3 ? -1 : cur >= 16 ? this.nvicPrio[cur - 16] : this.sysPrio(cur);
    const candidates: { exc: number; prio: number }[] = [];
    if (this.systickPending) candidates.push({ exc: 15, prio: this.sysPrio(15) });
    if (this.pendsvPending) candidates.push({ exc: 14, prio: this.sysPrio(14) });
    for (let i = 0; i < 240; i++) {
      const w = i >> 5, bit = i & 31;
      if ((this.nvicPending[w] & (1 << bit)) !== 0 && (this.nvicEnable[w] & (1 << bit)) !== 0) {
        candidates.push({ exc: 16 + i, prio: this.nvicPrio[i] });
      }
    }
    let best: { exc: number; prio: number } | null = null;
    for (const c of candidates) {
      if (this.core.primask && c.prio >= 0) continue;
      if (this.core.basepri !== 0 && c.prio >= this.core.basepri) continue;
      if (c.prio < curPrio && (best === null || c.prio < best.prio)) best = c;
    }
    if (best) {
      if (best.exc === 15) this.systickPending = false;
      if (best.exc === 14) this.pendsvPending = false;
      if (best.exc >= 16) { const i = best.exc - 16; this.nvicPending[i >> 5] &= ~(1 << (i & 31)); }
    }
    return best ? best.exc : null;
  }

  // ---- running ---------------------------------------------------------------

  /** Advance SysTick + watchdog by elapsed core cycles. */
  private advanceTimers(fromCycle: number): void {
    const delta = this.core.cycles - fromCycle;
    if (delta <= 0) return;
    if ((this.systickCtrl & 1) !== 0 && this.systickLoad > 0) {
      let v = this.systickVal - delta;
      while (v < 0) {
        v += this.systickLoad + 1;
        this.systickCountFlag = true;
        if ((this.systickCtrl & 2) !== 0) this.systickPending = true;
      }
      this.systickVal = v;
    }
    if (this.watchdog && !this.watchdog.fired) {
      if (this.core.cycles - this.watchdog.lastPetCycle > this.watchdog.deadlineCycles) {
        this.watchdog.fired = true;
        this.resetRequested = true; // watchdog expiry = system reset on hardware
        this.faultEvents.push({ cycle: this.core.cycles, exc: 0, addr: 0, info: "Watchdog expiry: firmware did not service the watchdog within the deadline — system reset" });
      }
    }
  }

  /** Step the machine for up to maxCycles; returns the core halt reason or "budget". */
  runCycles(maxCycles: number): string {
    const end = this.core.cycles + maxCycles;
    while (this.core.cycles < end) {
      if (this.core.halted) return this.core.halted;
      if (this.resetRequested) return "reset";
      if (this.breaks.size) {
        const b = this.breaks.get(this.core.pc);
        if (b && (b.when === null || b.when(this.core))) {
          b.count++;
          if (b.recorded < b.limit) {
            b.recorded++;
            this.breakHits.push({
              cycle: this.core.cycles, instructions: this.core.instructions,
              pc: this.core.pc, regs: this.regSnapshot(),
              msp: this.core.msp, psp: this.core.psp, ipsr: this.core.ipsr,
            });
          }
        }
      }
      const before = this.core.cycles;
      this.core.step();
      this.advanceTimers(before);
      if (this.core.lockup) return "fault";
    }
    return this.core.halted ?? "budget";
  }

  /** Pend an NVIC interrupt (used by the SoC for DSP->CM4 IPC completion). */
  pendIrq(n: number): void {
    if (n >= 0 && n < 240) this.nvicPending[n >> 5] |= 1 << (n & 31);
  }

  /** Summary of first-touch MMIO addresses (the peripheral wall report). */
  mmioSummary(): { addr: number; count: number; write: boolean }[] {
    return this.mmioOrder.map((a) => {
      const e = this.mmioLog.get(a)!;
      return { addr: a, count: e.count, write: e.write };
    });
  }
}
