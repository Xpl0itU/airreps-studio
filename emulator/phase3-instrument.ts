/**
 * Phase 3 instrumentation runner (Task AH4, Step 3).
 *
 * Arms the permanent breakpoint tooling (machine.ts) on the three
 * RHOS/AWS suspects the double-connection investigation will
 * interrogate once a virtual-host connection lifecycle can run,
 * plus the lifecycle milestones already characterised:
 *
 *   rhos_retry_check              flash 0x081FA390
 *     Consults AWS partner state only when the RHOS context byte
 *     (0x142318B0 + 0x14) == 0x60; re-arms the retry timer (delay
 *     100) on return 0x03FFFFFA. Entry capture includes that byte.
 *   aws_mce_role_scan             flash 0x082966B8
 *     Calls bt_hci_rho_release_rx_queue directly on a matching
 *     peer record.
 *   aws_mce_partner_state_update  flash 0x082954DC
 *     Writes the AWS partner byte +8 (0x40 = link up). Entry
 *     capture includes r0 (the state being folded in).
 *
 * Milestones: the sysram host-init entry (0x04000120) and the
 * flash channel-send wrapper (0x081D10BC).
 *
 * STATE (2026-12-13, Task BK): the corpus gap is closed — the
 * maintainer's dump of flash phys [0, 0x14000) was taken, the
 * region was rebuilt from source (decomp/src/boot/ +
 * decomp/src/data/bootregion-registry.json), and this runner now
 * maps the BUILD OUTPUT (decomp/build/bootregion/bootregion.bin)
 * when it exists. The registry fault is gone: the index builds,
 * the searches succeed, and the sysram status poll that parked
 * the boot in Task AU (MMIO 0xA0070044) is crossed — the
 * operation block is peripheral model 7 and the second GPT
 * block's counter is modelled with model 1 (docs/fault-model.md,
 * Task AZ addendum). Bring-up reaches the host-init task
 * (milestone count 1, log level 4 armed). The UsageFault from
 * a fetch at address 0x50 that then stopped host-init was an
 * emulator defect (dpLogic omitted CMN from the Rd=1111
 * discard set; calloc's `cmn.w r0, #81` wrote to the PC) —
 * fixed in Task BI, and calloc plus the heap allocator's
 * first-call path now complete. The bounded-read wall behind
 * it (Task BI) is also gone: the descriptor's initialiser is
 * the flash driver's own probe (gate at flash 0x081CF1F4 →
 * constructor at 0x081CEF64), which reads the SPI flash's
 * JEDEC ID through the operation block's transfer engine and
 * populates the descriptor from the matched chip-table
 * geometry (limit 0x800000). It aborted in emulation because
 * the engine's data path was store-and-return; model 7 now
 * carries the transfer contract and the modelled flash
 * answers RDID with its JEDEC ID (docs/fault-model.md, Task
 * BK addendum). The region-7 read succeeds and the boot runs
 * to instruction 2,849,804, where an NVDM read (wrapper at
 * flash 0x081E843C via the read entry at 0x081E9326) asserts
 * at line 452 and the handler parks the core.
 *
 * STATE (2026-12-14, Task BN): the line-501 wall is fully
 * characterised, and it is not in the NVDM scan — the scan
 * completes (the stock segment parses cleanly under the
 * scanner's rules: 14 data units, state byte 0xE0; 18 free
 * units, state byte 0xFE). Host-init continues into a
 * factory-configuration init chain whose fourth reader
 * (flash 0x081D1EE0) asserts because the byte at storage
 * offset 0x1A3 is 0xFF — and that offset addresses the
 * flash part's security registers (Read Security
 * Register, opcode 0x48; register 2, byte 0xA3), a
 * factory-programmed configuration/calibration space no
 * corpus artefact holds and no firmware path creates.
 * Model 7 now implements 0x48 against the machine's
 * (blank) security-register store, so the byte is
 * genuinely 0xFF and the assert is the firmware's
 * designed response to an unprogrammed module: the boot
 * still parks at instruction 9,935,675 and every suspect
 * count remains 0. The settling evidence is a hardware
 * capture of the part's security registers (768 bytes);
 * with it loaded into the machine's store, this boot
 * proceeds on genuine state (docs/fault-model.md,
 * Task BN addendum).
 *
 * STATE (2026-12-13, Task BM): the BK wall was mislabelled —
 * the "read" is host-init's format of the blank NVDM area at
 * region 7, and the failing operation is its checked Page
 * Program of the "NVDM" magic at phys 0x7F0000, whose
 * data-polling verify failed because model 7's data path
 * never mutated the flash array. Model 7 now carries the
 * write side (WREN/WRDI latch; Page Program and the erase
 * commands applying to the machine's flash store at the
 * finalise commit posting — which also replaces the
 * acknowledge posting as the response deposit's execution
 * point, both transfer-function families staging after
 * their start request) and RDSR/RDSR2 answer the modelled
 * status registers the program path polls (docs/fault-
 * model.md, Task BM addendum). The format completes, the
 * firmware scans the stock NVDM segment (region 1, 32
 * units), and the boot runs to instruction 9,935,675,
 * where a fatal assert at line 501 in that scan parks the
 * core in the same handler WFI — still before any
 * connection lifecycle exists, so every suspect count
 * remains 0 for now. The runner prints the counts either
 * way: extend the milestone set with the connection-lifecycle
 * functions as they are characterised, and the suspects'
 * first hits become the reproduction evidence.
 *
 * STATE (2026-12-14, Task BP): the genuine furthest point
 * was RE-PINNED to instruction 9,936,039 (cycle 21,668,516)
 * after a decoder fix: the core had executed the `bls.w`
 * at flash 0x08261BD8 in main's registry loop (F240 8085,
 * whose hw0 matches the MOVW template) as a MOVW into r0,
 * so the loop back-edge never fired. The wall itself is
 * unchanged (same line-501 assert, entered at instruction
 * 9,925,169; same crash park). Milestone correction: this
 * instrument's host_init_entry hit (0x04000120, count 1)
 * fires at instruction 9,925,467 with LR 0x040002B3 — it
 * is the fatal-assert handler RE-DISPATCHING host-init on
 * a fresh stack, not a bring-up entry; the milestone never
 * fires during bring-up in either the genuine or the
 * synthetic-factory-state configuration. The Task BP
 * synthetic-state survey (EXPLORATORY, docs/fault-
 * model.md) passes the calibration readers, reaches 11
 * channel sends, and parks on a second line-501 assert
 * (the AB15/"2000" factory-item verify) at instruction
 * 9,996,503; suspects remain 0 throughout.
 *
 * STATE (2026-12-14, Tasks CH/CM): the GPT counters run at
 * their firmware-proven 32.768 kHz rate (peripherals.ts
 * model 1) and the A208 commit busy bit posts for its
 * modelled latency (model 9), superseding the BP/BR-era
 * indices above: the genuine mapped trajectory (Task BR's
 * shape) reaches the line-501 assert at instruction
 * 17,307,263 and is budget-bound at 63,814,595 instructions
 * in the handler poll loop; the synthetic trajectory's
 * verify-assert wall
 * sits at 21,102,645 (nvdmDump.test.ts). Suspects remain 0
 * throughout — no connection lifecycle exists yet. The
 * rate correction is the precondition for trusting any
 * timed measurement this instrument will make: the
 * phenomenon under reproduction is a ~1 s timed
 * disconnect, and the old microsecond-rate model would
 * have compressed it 30.5x.
 *
 * Usage: node phase3-instrument.mjs [budgetCycles]
 * (bundle with esbuild like the other emulator tools).
 */
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Machine } from "./machine";

const PKG = resolve(process.cwd(), "public", "firmware", "V310.1.865.10_fota.bin");
const RAW = resolve(process.cwd(), "..", "firmware", "unpacked_V310.1.865.10_fota.bin.raw");
const BOOTREGION = resolve(process.cwd(), "decomp", "build", "bootregion", "bootregion.bin");

export const SUSPECTS = {
  rhos_retry_check: 0x081fa390,
  aws_mce_role_scan: 0x082966b8,
  aws_mce_partner_state_update: 0x082954dc,
} as const;
export const RHOS_CONTEXT_BYTE = 0x142318b0 + 0x14;

export function runPhase3Instrument(budgetCycles = 120_000_000): {
  instructions: number;
  cycles: number;
  counts: Record<string, number>;
  faults: string[];
} {
  const m = new Ab1571Machine();
  m.loadImage(new Uint8Array(readFileSync(PKG)), new Uint8Array(readFileSync(RAW)));
  if (existsSync(BOOTREGION)) {
    m.setBootRegion(new Uint8Array(readFileSync(BOOTREGION)));
    console.log("phase3 instrument: source-built boot region mapped");
  } else {
    console.log("phase3 instrument: no boot-region build output; region reads erased");
  }
  m.boot();
  const hx = (n: number) => "0x" + (n >>> 0).toString(16);
  m.addBreak(SUSPECTS.rhos_retry_check, 64);
  m.addBreak(SUSPECTS.aws_mce_role_scan, 64);
  m.addBreak(SUSPECTS.aws_mce_partner_state_update, 64);
  m.addBreak(0x04000120, 4); // host-init entry (milestone)
  m.addBreak(0x081d10bc, 256); // channel-send wrapper (milestone)
  while (!m.core.halted && m.core.cycles < budgetCycles) m.runCycles(5_000_000);
  const counts: Record<string, number> = {};
  for (const [name, pc] of Object.entries(SUSPECTS)) counts[name] = m.breakCount(pc);
  counts["host_init_entry"] = m.breakCount(0x04000120);
  counts["channel_send_wrapper"] = m.breakCount(0x081d10bc);
  for (const h of m.breakHits) {
    const tag = Object.entries(SUSPECTS).find(([, pc]) => pc === h.pc)?.[0];
    if (!tag) continue;
    const extra = tag === "rhos_retry_check"
      ? ` rhos_ctx_byte=${hx(m.read(RHOS_CONTEXT_BYTE, 1).value)}`
      : tag === "aws_mce_partner_state_update"
        ? ` r0=${hx(h.regs[0])}`
        : "";
    console.log(`suspect hit: ${tag} insn=${h.instructions} cyc=${h.cycle} lr=${hx(h.regs[14])}${extra}`);
  }
  return {
    instructions: m.core.instructions,
    cycles: m.core.cycles,
    counts,
    faults: m.faultEvents.map((f) => `${f.info} @cyc ${f.cycle}`),
  };
}

if (import.meta.url === `file://${process.argv[1]}`) {
  const budget = Number(process.argv[2] ?? 120_000_000);
  const r = runPhase3Instrument(budget);
  console.log(`\nphase3 instrument: insns=${r.instructions} cycles=${r.cycles}`);
  for (const [k, v] of Object.entries(r.counts)) console.log(`  ${k}: ${v}`);
  for (const f of r.faults) console.log(`  fault: ${f}`);
}
