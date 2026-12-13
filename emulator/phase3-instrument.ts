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
 * STATE (2026-12-13): the stock boot parks at the phys-0 resource
 * table fault (see docs/fault-model.md, Task AH4 section) before
 * any connection lifecycle exists, so today every suspect count
 * is 0 and the run ends with that fault. The runner prints the
 * counts either way — when the corpus gap is closed (a dump of
 * flash phys [0, 0x14000) from real hardware), this same runner
 * is the Phase 3 entry point: extend the milestone set with the
 * connection-lifecycle functions as they are characterised, and
 * the suspects' first hits become the reproduction evidence.
 *
 * Usage: node phase3-instrument.mjs [budgetCycles]
 * (bundle with esbuild like the other emulator tools).
 */
import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Machine } from "./machine";

const PKG = resolve(process.cwd(), "public", "firmware", "V310.1.865.10_fota.bin");
const RAW = resolve(process.cwd(), "..", "firmware", "unpacked_V310.1.865.10_fota.bin.raw");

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
