/**
 * Core-side helper for the CM4 decoder differential
 * (emulator/tools/cm4_decode_check.py, Task CL).
 *
 * Two modes:
 *
 * 1. Classify (default): read "hw0 hw1" hex pairs on stdin, one
 *    encoding per line; for each, execute exactly one instruction
 *    on a sandbox Cm4Core (flat bus, sentinel registers, all reads
 *    return a fixed odd word, writes discarded) and print
 *    "<class> <lastDecode>". The class is "ok" when the core
 *    dispatched the encoding, "undefined" when it threw
 *    UndefinedInstruction, "busfault:<kind>" / "halt:<reason>" when
 *    it dispatched and then faulted/halted on operand state (still
 *    a decode), and "other:<...>" for anything else (a defect
 *    candidate). lastDecode is the mnemonic the dispatch leaf
 *    recorded (Cm4Core.lastDecode), "-" when none was recorded.
 *    Classification is a property of the encoding: the sandbox PC
 *    and register state are fixed, and no decode path in the core
 *    branches on operand values before naming the instruction.
 *
 * 2. RAM trace (--ram-trace): run the S865 mapped boot (package +
 *    raw image + source-built boot region, the bootregion.test.ts
 *    configuration) and record every executed instruction whose PC
 *    lies in the sysram or RAM2 windows, as JSON lines
 *    {"pc":..,"hw0":..,"hw1":..,"count":..} on stdout, with a
 *    summary JSON object on stderr. The run stops 2M instructions
 *    past the fatal-assert entry (the genuine furthest point's
 *    handler poll loop is budget-bound; the RAM code it spins in
 *    is recorded long before) or at a 25M-instruction cap.
 *
 * Built by cm4_decode_check.py via esbuild; not part of the suite.
 */
import { readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Cm4Core, UndefinedInstruction, BusFault, type Bus } from "../cm4";
import { Ab1571Machine } from "../machine";

function classifyMode(): void {
  let hw0 = 0, hw1 = 0;
  const bus: Bus = {
    fetch16: (a) => (a === 0x1000 ? hw0 : a === 0x1002 ? hw1 : 0xbf00),
    // Odd sentinel: BX/BLX/pop-pc to a loaded value stays in Thumb
    // state instead of halting on the interworking check, which is
    // operand state, not decode.
    read: () => ({ value: 0x20004001, wait: 0 }),
    write: () => ({ wait: 0 }),
  };
  const core = new Cm4Core(bus);
  const input = readFileSync(0, "utf8").trim().split("\n");
  const out: string[] = [];
  for (const line of input) {
    if (!line.trim()) continue;
    const [a, b] = line.split(" ");
    hw0 = parseInt(a, 16); hw1 = parseInt(b, 16);
    core.resetAt(0x1000, 0x20008000);
    for (let i = 0; i < 13; i++) core.r[i] = (0x20001001 + i * 0x100) >>> 0;
    core.lr = 0x20009001;
    core.vtor = 0x20000000;
    core.faultsAsExceptions = false;
    let cls: string;
    try {
      core.step();
      cls = core.halted ? `halt:${core.halted}` : "ok";
    } catch (e) {
      if (e instanceof UndefinedInstruction) cls = "undefined";
      else if (e instanceof BusFault) cls = `busfault:${e.kind}`;
      else cls = `other:${(e as Error).constructor.name}:${(e as Error).message}`;
    }
    out.push(`${cls} ${core.lastDecode || "-"}`);
  }
  process.stdout.write(out.join("\n") + "\n");
}

function ramTraceMode(): void {
  const root = process.cwd();
  const corpus = resolve(root, "..", "firmware");
  const m = new Ab1571Machine();
  m.loadImage(
    new Uint8Array(readFileSync(resolve(root, "public", "firmware", "V310.1.865.10_fota.bin"))),
    new Uint8Array(readFileSync(resolve(corpus, "unpacked_V310.1.865.10_fota.bin.raw"))),
  );
  m.setBootRegion(new Uint8Array(readFileSync(resolve(root, "decomp", "build", "bootregion", "bootregion.bin"))));
  m.boot();
  const seen = new Map<string, { pc: number; hw0: number; hw1: number; count: number }>();
  let ramSteps = 0;
  let assertAt = -1;
  const ASSERT_ENTRY = 0x08267e20; // fatal assert entry (bootregion.test.ts)
  while (!m.core.halted && m.core.instructions < 25_000_000) {
    const pc = m.core.pc;
    const phys = pc & 0x0fffffff;
    if ((phys >= 0x04000000 && phys < 0x04030000) || (phys >= 0x04200000 && phys < 0x042c0000)) {
      const hw0 = m.fetch16(pc);
      const is32 = (hw0 >> 13) === 0x7 && ((hw0 >> 11) & 0x3) !== 0;
      const hw1 = is32 ? m.fetch16(pc + 2) : 0;
      const key = `${pc} ${hw0} ${hw1}`;
      const e = seen.get(key);
      if (e) e.count++;
      else seen.set(key, { pc, hw0, hw1, count: 1 });
      ramSteps++;
    }
    if (pc === ASSERT_ENTRY && assertAt < 0) assertAt = m.core.instructions;
    if (assertAt > 0 && m.core.instructions > assertAt + 2_000_000) break;
    m.runCycles(1);
  }
  for (const e of seen.values()) process.stdout.write(JSON.stringify(e) + "\n");
  process.stderr.write(JSON.stringify({
    instructions: m.core.instructions, cycles: m.core.cycles,
    assertAt, ramSteps, unique: seen.size, halted: m.core.halted,
  }) + "\n");
}

if (process.argv.includes("--ram-trace")) ramTraceMode();
else classifyMode();
