/**
 * Task BA — dynamic verification of upstream's Xtensa MagicPairing beta
 * (AB1562AE tree, S505 .190) in our Xtensa core.
 *
 * Background: upstream v1.8.0 shipped these packages with host/static
 * verification only; v1.10.1 then delisted the two AB1562AE builds after
 * a live hardware report of instability and loss of the YFY 0x2100/0x0A
 * settings channel (docs/upstream-v180-v182-inventory.md §3 + §17.4).
 * The byte catalogue (§3.3) proved WHAT the packages contain; this suite
 * proves what the catalogued bytes DO when executed: the hooks land on
 * instruction boundaries, the relay trampolines reach the module, the
 * module's entry points run, and the L2CAP/signaling surface the module
 * interposes on behaves — or fails to behave — as its C source
 * (scripts/magicpairing_xtensa_1562ae/magicpairing_1562ae.c) intends.
 *
 * Method: the beta image and its stock-code sibling (ultra_chimes, same
 * stock base, no code patches) are loaded at the AB1562 runtime base
 * (flash 0x08015000 ↔ VMA 0x28015000; the module is linked at VMA
 * 0x28167000). Every firmware/mask-ROM callee the module or the stock
 * wrappers name (targets_1562ae.h) is intercepted with a recording stub
 * at its exact address, so execution runs the REAL compiled bytes end
 * to end — wrapper → trampoline → relay bank → module → stubbed
 * ROM/firmware service → back — with no reimplementation in between.
 *
 * Fixtures: segment/raw dumps of the two public/firmware packages,
 * produced by scripts/unpack_tb.py into the local corpus
 * (~/workspace/airreps/firmware/ab1562_s505_190_*), skip-if-absent like
 * the other real-image suites.
 */
import { describe, it, expect } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { XtensaCore } from "./xtensa";
import { parseFotaPackageEmu } from "./fotaPackage";
import { loadAb1562Image } from "./ab1562";
import { MemoryMap } from "./cpu";

const CORPUS = resolve(process.cwd(), "..", "firmware");
const PKG_DIR = resolve(process.cwd(), "public", "firmware");
// Upstream v1.10.5 (#23) withdrew the S505/H25 iCloud beta packages from
// public/firmware/ into scripts/magicpairing_xtensa_1562ae/withdrawn/
// (byte-identical rename); upstream v1.16.2 brought the S505 pair back as a
// tester build in public/firmware/ (again a byte-identical rename), so the
// loader test reads the beta from there again. The H25 pair stays withdrawn.
const BETA_PKG = resolve(PKG_DIR, "S505_V310.6.505.190_icloud_beta_L_fota.bin");
const STOCK_PKG = resolve(PKG_DIR, "S505_V310.6.505.190_ultra_chimes_L_fota.bin");
const BETA_SEG1 = resolve(CORPUS, "ab1562_s505_190_beta_L_seg1.bin");
const STOCK_SEG1 = resolve(CORPUS, "ab1562_s505_190_stock_L_seg1.bin");
const BETA_SEG0 = resolve(CORPUS, "ab1562_s505_190_beta_L_seg0.bin");
const STOCK_SEG0 = resolve(CORPUS, "ab1562_s505_190_stock_L_seg0.bin");
const BETA_RAW = resolve(CORPUS, "unpacked_S505_V310.6.505.190_icloud_beta_L_fota.bin.raw");
const STOCK_RAW = resolve(CORPUS, "unpacked_S505_V310.6.505.190_ultra_chimes_L_fota.bin.raw");
const haveFixtures = [BETA_SEG1, STOCK_SEG1, BETA_SEG0, STOCK_SEG0, BETA_RAW, STOCK_RAW].every(existsSync);

const betaSeg = haveFixtures ? new Uint8Array(readFileSync(BETA_SEG1)) : new Uint8Array(0);
const stockSeg = haveFixtures ? new Uint8Array(readFileSync(STOCK_SEG1)) : new Uint8Array(0);
const betaSeg0 = haveFixtures ? new Uint8Array(readFileSync(BETA_SEG0)) : new Uint8Array(0);
const stockSeg0 = haveFixtures ? new Uint8Array(readFileSync(STOCK_SEG0)) : new Uint8Array(0);

// ---- address map (targets_1562ae.h TARGET_S505 + build_ab1562ae_icloud.py) ----
const SEG_VMA = 0x28015000; // main segment runtime base (flash 0x08015000)
const MOD_BASE = 0x28167000; // module link VMA = SEG_VMA + stock seg len 0x152000
const MOD_LEN = 0x1524; // from the beta seg0 partition table (asserted below)
const STATE_SLOT = 0x0450707c; // MP_STATE_PTR_ADDR (after the bss-literal patch)
const WRAP = {
  src: 0x280a474c, snk: 0x280a47c0, remcid: 0x280a4bd0, mtu: 0x280a4714, rxlock: 0x280a4a8c,
};
const RELAY = { // entry PCs (slot + 4) of the three relay banks
  aacpTx: 0x280151c4, aacpRx: 0x280151d0, bleEnc: 0x280151dc,
  src: 0x280a4760, snk: 0x280a476c, remcid: 0x280a4778, mtu: 0x280a4784, rxlock: 0x280a4790,
  lk: 0x280a47d4, aws: 0x280a47e0,
};
const MP = { // module entry points, read from the relay-bank literal words
  src: 0x28167f18, snk: 0x28167fa8, remcid: 0x28168000, mtu: 0x2816803c, rxlock: 0x2816807c,
  aacpTx: 0x281680bc, aacpRx: 0x281680f0, aws: 0x281682a8, lk: 0x28168334, bleEnc: 0x281683cc,
};
const SITE = { // inline hook sites (VMA)
  aacpTxCall: 0x2803464e, aacpTxOrig: 0x2803433c,
  aacpRxBlock: 0x28034cee, aacpRxDrop: 0x280351ce, aacpRxEnd: 0x28034d09,
  lkCall: 0x2809c748, lkOrig: 0x2809e200,
  awsBlock: 0x280dba5f, awsDrop: 0x280db9ce, awsEnd: 0x280dba85,
  bleHook: 0x280356ef, bleLit: 0x280355fc,
  bssLit: 0x28122490,
};
// mask-ROM + firmware callees (targets_1562ae.h, TARGET_S505)
const ROM = {
  src: 0x0430b9a4, snk: 0x0430ba80, rxlock: 0x0430bd30, remcid: 0x0430be64, mtu: 0x0430bf74,
  advEn: 0x04309ef8,
};
const FW = {
  malloc: 0x0459577c, nvkeyRead: 0x280f7474, nvkeyWrite: 0x280f72dc, trng: 0x280ed784,
  newtonSend: 0x2803433c, sinkClaim: 0x280c858c, sinkMap: 0x2811fbd8, sinkFlush: 0x2811fbf0,
  srcSize: 0x2811fb40, srcMap: 0x2811fb58, srcDrop: 0x2811fb70, sinkFromSrc: 0x280c8ad4,
  aclIdx: 0x28098934, remoteBdaddr: 0x28098a50, hciCmd: 0x280a3570, bleEncReq: 0x280ac3c4,
  origLk: 0x2809e200, awsSend: 0x280db5ec,
};
const ORIG_CID1_FN = 0x0430d001; // stub standing in for the ROM CID1 handler fn
const OPS_FN = 0x0430d100; // stub for the registered L2CAP ops callback (below)
const OPS_TABLE = 0x04506810; // stock wrappers' ops-table base (literal at 0x280a3b1c)
// fake-object addresses in the core's zero-mapped 0x04xxxxxx window
const A = {
  handlerStruct: 0x04550000, snkHandler: 0x04550010, lockPtr: 0x04550100,
  pktBuf: 0x04551000, txBuf: 0x04552000, sinkHandle: 0x04553000, bdaddrBuf: 0x04554000,
  connBuf: 0x04555800, srcHandle: 0x04556000, msgBuf: 0x04557000, outId: 0x04558000,
  recBuf: 0x04559000, mallocBase: 0x04560000,
};
const DYN = { // AB1562AE dynamic-CID (79..81) L2CAP tables (TARGET_S505)
  srcTbl: 0x04503bfc, sinkTbl: 0x04504b70, remcidTbl: 0x04503ce4, mtuTbl: 0x04503ce8,
};
const STATE_MAGIC = 0x31504d41; // 'AMP1'
const MORE_DATA = 0x0601; // MP_MSG_MORE_DATA

interface Env {
  romCalls: { name: string; args: number[] }[];
  mallocs: number[];
  nvReads: number[];
  nvWrites: { id: number; bytes: Uint8Array }[];
  trngCalls: number;
  newtonSends: { ctx: number; bytes: Uint8Array }[];
  txChunks: Uint8Array[];
  drops: number[];
  hciCmds: { opcode: number; bytes: Uint8Array }[];
  advEn: { handler: number; enable: number }[];
  bleEncKeys: Uint8Array[];
  awsSends: { opcode: number; bytes: Uint8Array }[];
  origCid1Calls: { args: number[] }[];
  origLkCalls: number[][];
  pktLen: number;
  mallocTop: number;
}

function newEnv(): Env {
  return {
    romCalls: [], mallocs: [], nvReads: [], nvWrites: [], trngCalls: 0, newtonSends: [],
    txChunks: [], drops: [], hciCmds: [], advEn: [], bleEncKeys: [], awsSends: [],
    origCid1Calls: [], origLkCalls: [], pktLen: 0, mallocTop: A.mallocBase,
  };
}

/** Install recording stubs for every ROM/firmware callee the module or
 *  the stock wrappers can name. ROM accessors return distinctive
 *  sentinels so pass-through is distinguishable from module answers. */
function installStubs(core: XtensaCore, env: Env): void {
  const mem = core.memory;
  const rec = (name: string, args: number[]) => env.romCalls.push({ name, args: [...args] });
  core.registerCallStub(ROM.src, (_c, args) => { rec("rom_src", args); mem.write(args[1], 4, 0x11110001); return A.handlerStruct; });
  core.registerCallStub(ROM.snk, (_c, args) => { rec("rom_snk", args); mem.write(args[1], 4, 0x11110002); return args[0] === 0x9999 ? 0 : A.snkHandler; });
  core.registerCallStub(ROM.rxlock, (_c, args) => { rec("rom_rxlock", args); return A.lockPtr; });
  core.registerCallStub(ROM.remcid, (_c, args) => { rec("rom_remcid", args); return (0x5000 + args[0]) & 0xffff; });
  core.registerCallStub(ROM.mtu, (_c, args) => { rec("rom_mtu", args); return (0x0600 + args[0]) & 0xffff; });
  core.registerCallStub(ROM.advEn, (_c, args) => { env.advEn.push({ handler: args[0], enable: args[1] }); return 0; });
  core.registerCallStub(ORIG_CID1_FN, (_c, args) => { env.origCid1Calls.push({ args: [...args] }); return 0xc1d1; });
  core.registerCallStub(FW.malloc, (_c, args) => {
    env.mallocs.push(args[0]);
    const p = env.mallocTop;
    env.mallocTop += (args[0] + 15) & ~15;
    return p;
  });
  // NVKEY 0xFC20 absent -> return 0 (not the record size): the module
  // takes its first-boot generation path, which is the interesting one.
  core.registerCallStub(FW.nvkeyRead, (_c, args) => { env.nvReads.push(args[0]); return 0; });
  core.registerCallStub(FW.nvkeyWrite, (c, args) => {
    env.nvWrites.push({ id: args[0], bytes: c.memory.readBytes(args[1], args[2]) });
    return args[2];
  });
  core.registerCallStub(FW.trng, (c, args) => {
    const k = env.trngCalls++;
    for (let i = 0; i < args[1]; i++) c.memory.write(args[0] + i, 1, (0x21 + k * 16 + i) & 0xff);
    return 0;
  });
  core.registerCallStub(FW.newtonSend, (c, args) => {
    env.newtonSends.push({ ctx: args[0], bytes: c.memory.readBytes(args[2], args[1]) });
    return 0;
  });
  core.registerCallStub(FW.sinkClaim, (_c, args) => args[1]); // success: != 0xFFFFFFFF
  core.registerCallStub(FW.sinkMap, () => A.txBuf);
  core.registerCallStub(FW.sinkFlush, (c, args) => { env.txChunks.push(c.memory.readBytes(A.txBuf, args[1])); return 0; });
  core.registerCallStub(FW.srcSize, () => env.pktLen);
  core.registerCallStub(FW.srcMap, () => A.pktBuf);
  core.registerCallStub(FW.srcDrop, (_c, args) => { env.drops.push(args[1]); return 0; });
  core.registerCallStub(FW.sinkFromSrc, () => A.sinkHandle);
  core.registerCallStub(FW.aclIdx, () => 0);
  core.registerCallStub(FW.remoteBdaddr, () => A.bdaddrBuf);
  core.registerCallStub(FW.hciCmd, (c, args) => {
    env.hciCmds.push({ opcode: args[1], bytes: c.memory.readBytes(args[3], args[2]) });
    return 0;
  });
  core.registerCallStub(FW.bleEncReq, (c, args) => { env.bleEncKeys.push(c.memory.readBytes(args[1], 16)); return 0xa5; });
  core.registerCallStub(FW.origLk, (_c, args) => { env.origLkCalls.push([...args]); return 0x77; });
  core.registerCallStub(FW.awsSend, (c, args) => {
    env.awsSends.push({ opcode: args[0], bytes: c.memory.readBytes(args[2], args[1]) });
    return 0;
  });
  // The stock source/sink wrappers do NOT call the ROM accessors first:
  // they callx8 through a registered ops callback at *(0x04506810 + 24)
  // (args: table base, 1, a per-wrapper ROM descriptor 0x06062A40 /
  // 0x06062B00, 1, cid — no out_id), and only later call the ROM
  // accessor directly with (cid, out_id). On hardware the BT stack
  // registers that callback at init; the package alone cannot name it,
  // so the harness registers this stub, which answers like the ROM
  // getter for the wrapper identified by its descriptor argument.
  core.registerCallStub(OPS_FN, (_c, args) => {
    rec("ops_table", args);
    return args[2] === 0x06062b00 ? A.snkHandler : A.handlerStruct;
  });
  mem.write(OPS_TABLE + 24, 4, OPS_FN);
  mem.write(A.handlerStruct, 4, ORIG_CID1_FN); // ROM CID1 HandlerData: first word = handler fn
  mem.loadBytes(A.bdaddrBuf, new Uint8Array([0x11, 0x22, 0x33, 0x44, 0x55, 0x66]));
}

function makeCore(seg: Uint8Array): { core: XtensaCore; env: Env } {
  const core = new XtensaCore();
  core.memory.loadBytes(SEG_VMA, seg);
  const env = newEnv();
  installStubs(core, env);
  return { core, env };
}

const u32 = (seg: Uint8Array, off: number) =>
  (seg[off] | (seg[off + 1] << 8) | (seg[off + 2] << 16) | (seg[off + 3] << 24)) >>> 0;
const segOff = (vma: number) => vma - SEG_VMA;
const statePtr = (core: XtensaCore) => core.memory.read(STATE_SLOT, 4);

/** Decode a linear instruction run starting at `vma`; returns the list. */
function decodeRun(core: XtensaCore, vma: number, bytes: number) {
  const out: { addr: number; size: number; mnemonic: string; target: number; literalAddress: number }[] = [];
  let pc = vma;
  let covered = 0;
  while (covered < bytes) {
    const ins = core.decodeAt(pc);
    out.push({ addr: ins.addr, size: ins.size, mnemonic: ins.mnemonic, target: ins.target, literalAddress: ins.literalAddress });
    covered += ins.size;
    pc += ins.size;
  }
  return out;
}

describe.skipIf(!haveFixtures)("catalogue cross-checks (static, §3.3 re-measured)", () => {
  it("segment sizes and the partition table pin the module extent", () => {
    expect(stockSeg.length).toBe(0x152000);
    expect(betaSeg.length).toBe(0x154000); // stock + 0x2000 expansion
    const ptSize = (seg0: Uint8Array) => u32(seg0, 3 + 10 + 6); // PT[1].size
    expect(ptSize(stockSeg0)).toBe(0x151f38);
    expect(ptSize(betaSeg0)).toBe(0x153524);
    expect(ptSize(betaSeg0) - 0x152000).toBe(MOD_LEN);
    // CRC16-CCITT over seg0[0..0x3F) stored at 0x3F (builder step 2).
    const crc = (seg0: Uint8Array) => {
      let c = 0xffff;
      for (let i = 0; i < 0x3f; i++) {
        c ^= seg0[i] << 8;
        for (let b = 0; b < 8; b++) c = (c & 0x8000 ? ((c << 1) ^ 0x1021) : c << 1) & 0xffff;
      }
      return c;
    };
    expect(crc(betaSeg0)).toBe(betaSeg0[0x3f] | (betaSeg0[0x40] << 8));
    expect(crc(stockSeg0)).toBe(stockSeg0[0x3f] | (stockSeg0[0x40] << 8));
  });

  it("the shared-prefix diff is exactly the builder's patch sites (230 bytes)", () => {
    // builder patch sites as [seg offset, length]
    const sites: [number, number][] = [
      [0x0001c0, 36], // low relay bank (3 entries x 12 B) in boot-stub zero padding
      [0x01f64e, 3], // AACP TX call8 retarget
      [0x01fcee, 27], // AACP RX hook block
      [0x0206ef, 6], // BLE ADV encrypt hook
      [0x087748, 3], // link-key call8 retarget
      [0x08f717, 9], // GetChannelMtu trampoline
      [0x08f74f, 11], // GetSourceHandler trampoline
      [0x08f75c, 60], // mid relay bank A (5 entries)
      [0x08f7c3, 11], // GetSinkHandler trampoline
      [0x08f7d0, 24], // mid relay bank B (2 entries)
      [0x08fa8f, 9], // GetRxLock trampoline
      [0x08fbd3, 9], // GetRemoteCid trampoline
      [0x0c6a5f, 38], // AWS RX hook block
      [0x10d490, 4], // stage-1 .bss-start literal
    ];
    const inSite = (off: number) => sites.some(([s, l]) => off >= s && off < s + l);
    let diffBytes = 0;
    for (let i = 0; i < stockSeg.length; i++) {
      if (betaSeg[i] !== stockSeg[i]) {
        diffBytes++;
        expect(inSite(i), `diff byte at seg 0x${i.toString(16)} outside every patch site`).toBe(true);
      }
    }
    expect(diffBytes).toBe(230); // §3.3's measured S505 figure, reproduced
    // the relay low bank overwrote ZEROS (boot-stub padding), nothing else
    for (let i = 0x1b4; i < 0x401; i++) {
      if (i >= 0x1c0 && i < 0x1c0 + 36) continue;
      expect(stockSeg[i]).toBe(0);
      expect(betaSeg[i]).toBe(0);
    }
    // module body then 0xFF padding to the end of the expansion
    expect(betaSeg.subarray(0x152000, 0x152000 + MOD_LEN).some((b) => b !== 0xff)).toBe(true);
    expect(betaSeg.subarray(0x152000 + MOD_LEN).every((b) => b === 0xff)).toBe(true);
  });

  it("the .bss-start literal moved by exactly the state-slot word (4 bytes)", () => {
    expect(u32(stockSeg, segOff(SITE.bssLit))).toBe(0x04507080);
    expect(u32(betaSeg, segOff(SITE.bssLit))).toBe(0x0450707c);
  });
});

describe.skipIf(!haveFixtures)("placement verification (decode level)", () => {
  const beta = haveFixtures ? makeCore(betaSeg) : null;
  const stock = haveFixtures ? makeCore(stockSeg) : null;

  it("each getter trampoline sits exactly at fn+3, after the intact entry, and resyncs", () => {
    const cases = [
      { fn: WRAP.src, len: 11, relay: RELAY.src, seq: ["mov.n", "mov.n", "call8", "mov.n", "retw.n"] },
      { fn: WRAP.snk, len: 11, relay: RELAY.snk, seq: ["mov.n", "mov.n", "call8", "mov.n", "retw.n"] },
      { fn: WRAP.remcid, len: 9, relay: RELAY.remcid, seq: ["mov.n", "call8", "mov.n", "retw.n"] },
      { fn: WRAP.mtu, len: 9, relay: RELAY.mtu, seq: ["mov.n", "call8", "mov.n", "retw.n"] },
      { fn: WRAP.rxlock, len: 9, relay: RELAY.rxlock, seq: ["mov.n", "call8", "mov.n", "retw.n"] },
    ];
    for (const c of cases) {
      // function entry intact in both images
      expect(beta!.core.decodeAt(c.fn).mnemonic).toBe("entry");
      expect(stock!.core.decodeAt(c.fn).mnemonic).toBe("entry");
      // trampoline: exact mnemonic stream, exact total length, call8 -> relay entry
      const run = decodeRun(beta!.core, c.fn + 3, c.len);
      expect(run.map((i) => i.mnemonic)).toEqual(c.seq);
      expect(run.reduce((a, i) => a + i.size, 0)).toBe(c.len);
      expect(run.find((i) => i.mnemonic === "call8")!.target).toBe(c.relay);
      if (c.len === 9) {
        // the 9-byte hooks replaced whole stock instructions, and both
        // decoders resync identically on the first untouched instruction
        const stockRun = decodeRun(stock!.core, c.fn + 3, c.len);
        expect(stockRun.reduce((a, i) => a + i.size, 0)).toBe(c.len);
        const after = c.fn + 3 + c.len;
        expect(beta!.core.decodeAt(after).mnemonic).toBe(stock!.core.decodeAt(after).mnemonic);
        expect(beta!.core.decodeAt(after).size).toBe(stock!.core.decodeAt(after).size);
      } else {
        // the 11-byte hooks are TERMINAL (they end in retw.n — control
        // never falls through), so no stock boundary alignment is needed
        // inside the replaced span: the stock stream there (movi.n/l32r
        // prologue loads, no side effects) is simply never executed.
        // The two bytes between the trampoline and the relay bank at
        // fn+0x10 are the dead tail of the replaced stock stream and
        // remain byte-identical to stock.
        expect(run[run.length - 1].mnemonic).toBe("retw.n");
        const dead = segOff(c.fn) + 14;
        expect(betaSeg.subarray(dead, dead + 2)).toEqual(stockSeg.subarray(dead, dead + 2));
        expect(beta!.core.decodeAt(c.fn + 0x14).mnemonic).toBe("l32r"); // first relay entry's code (bank word at fn+0x10)
      }
    }
  });

  it("all ten relay-bank entries point into the module and decode as l32r/jx stubs", () => {
    const entries: [number, number][] = [ // [slot VMA, expected module target]
      [0x280151c0, MP.aacpTx], [0x280151cc, MP.aacpRx], [0x280151d8, MP.bleEnc],
      [0x280a475c, MP.src], [0x280a4768, MP.snk], [0x280a4774, MP.remcid],
      [0x280a4780, MP.mtu], [0x280a478c, MP.rxlock],
      [0x280a47d0, MP.lk], [0x280a47dc, MP.aws],
    ];
    for (const [slot, target] of entries) {
      expect(beta!.core.memory.read(slot, 4)).toBe(target);
      expect(target).toBeGreaterThanOrEqual(MOD_BASE);
      expect(target).toBeLessThan(MOD_BASE + MOD_LEN);
      const run = decodeRun(beta!.core, slot + 4, 8); // 4B word + 8B code = the 12B slot
      expect(run.map((i) => i.mnemonic)).toEqual(["l32r", "jx", "nop.n"]);
      expect(run[0].literalAddress).toBe(slot); // l32r loads its own slot word
      // the module target is a function entry
      expect(beta!.core.decodeAt(target).mnemonic).toBe("entry");
    }
  });

  it("the three call-site retargets point at relay entries; stock points at the originals", () => {
    const tx = beta!.core.decodeAt(SITE.aacpTxCall);
    expect(tx.mnemonic).toBe("call8");
    expect(tx.target).toBe(RELAY.aacpTx);
    expect(stock!.core.decodeAt(SITE.aacpTxCall).target).toBe(SITE.aacpTxOrig);
    const lk = beta!.core.decodeAt(SITE.lkCall);
    expect(lk.mnemonic).toBe("call8");
    expect(lk.target).toBe(RELAY.lk);
    expect(stock!.core.decodeAt(SITE.lkCall).target).toBe(SITE.lkOrig);
    // BLE ADV hook: 6-byte l32r+callx8 replaced by call8+nop
    const ble = decodeRun(beta!.core, SITE.bleHook, 6);
    expect(ble.map((i) => i.mnemonic)).toEqual(["call8", "nop"]);
    expect(ble[0].target).toBe(RELAY.bleEnc);
    const bleStock = decodeRun(stock!.core, SITE.bleHook, 6);
    expect(bleStock.map((i) => i.mnemonic)).toEqual(["l32r", "callx8"]);
    expect(bleStock[0].literalAddress).toBe(SITE.bleLit);
  });

  it("the AACP RX and AWS RX inline blocks decode as the builder's sequences", () => {
    const aacp = decodeRun(beta!.core, SITE.aacpRxBlock, 27);
    expect(aacp.map((i) => i.mnemonic)).toEqual(
      ["l8ui", "addi.n", "s8i", "mov.n", "mov.n", "mov.n", "call8", "bnez", "nop", "nop.n", "nop.n"]);
    expect(aacp.find((i) => i.mnemonic === "call8")!.target).toBe(RELAY.aacpRx);
    expect(aacp.find((i) => i.mnemonic === "bnez")!.target).toBe(SITE.aacpRxDrop);
    const aws = decodeRun(beta!.core, SITE.awsBlock, 38);
    expect(aws.slice(0, 4).map((i) => i.mnemonic)).toEqual(["mov.n", "mov.n", "call8", "bnez"]);
    expect(aws.reduce((a, i) => a + i.size, 0)).toBe(38);
    expect(aws.find((i) => i.mnemonic === "call8")!.target).toBe(RELAY.aws);
    expect(aws.find((i) => i.mnemonic === "bnez")!.target).toBe(SITE.awsDrop);
    // stock bytes at both blocks are whole instructions too (the blocks
    // replaced aligned debug-log code, not mid-instruction bytes)
    for (const [addr, len] of [[SITE.aacpRxBlock, 27], [SITE.awsBlock, 38]] as const) {
      expect(decodeRun(stock!.core, addr, len).reduce((a, i) => a + i.size, 0)).toBe(len);
    }
  });
});

describe.skipIf(!haveFixtures)("loader revival + stock image execution (scope 1)", () => {
  it("loadAb1562Image loads both .190 packages at the mover destinations", () => {
    for (const [pkgPath, rawPath] of [[BETA_PKG, BETA_RAW], [STOCK_PKG, STOCK_RAW]] as const) {
      const pkg = parseFotaPackageEmu(new Uint8Array(readFileSync(pkgPath)));
      const raw = new Uint8Array(readFileSync(rawPath));
      const mem = new MemoryMap(0x200000);
      const loaded = loadAb1562Image(mem, pkg, raw);
      expect(loaded.segments.map((s) => s.dstAddress)).toEqual([0x14000, 0x15000, 0x19b000, 0x1a6000]);
      expect(mem.isLoaded(0x15000)).toBe(true);
      // still honestly not an ARM image: vector probes must not claim a table
      for (const p of loaded.vectorProbes) {
        if ("plausible" in p.probe) expect(p.probe.plausible).toBe(false);
      }
    }
  });

  it("the five stock L2CAP wrappers execute to completion on the current core", () => {
    const { core } = makeCore(stockSeg);
    const outId = A.outId;
    const src = core.runFunction(WRAP.src, [0x0040, outId]);
    expect(src.status).toBe("returned");
    expect(src.returnValue).toBe(A.handlerStruct); // ROM's answer, passed through
    expect(core.memory.read(outId, 4)).toBe(0x11110001);
    const snk = core.runFunction(WRAP.snk, [0x0040, outId]);
    expect(snk.status).toBe("returned");
    expect(snk.returnValue).toBe(A.snkHandler);
    const rem = core.runFunction(WRAP.remcid, [0x0040]);
    expect(rem.status).toBe("returned");
    expect(rem.returnValue).toBe(0x5040);
    const mtu = core.runFunction(WRAP.mtu, [0x0040]);
    expect(mtu.status).toBe("returned");
    expect(mtu.returnValue).toBe(0x0640);
    const lck = core.runFunction(WRAP.rxlock, [0x0040]);
    expect(lck.status).toBe("returned");
    expect(lck.returnValue).toBe(A.lockPtr);
  });

  it("the stage-1 boot stub at the segment base runs 403 instructions and stops at the core's TLB limit", () => {
    // seg1 DOES start with code: a small stage-1 stub (the relay bank's
    // "boot-stub zero padding" is its tail). It programs region 0
    // (PTE 0x4, accepted) and then, at 0x2801513B, region 1 -> physical
    // 0x0 — the mapping that puts flash phys 0x15000 at VMA 0x28015000.
    // Our sparse memory represents only identity + the region-4 cached
    // alias, so the boot honestly stops there on BOTH images; the
    // module's presence does not perturb the stub's executed prefix.
    // This is the stock boot's furthest point on the current core and
    // the named core gap (see dsp-emu/docs/xtensa-execution.md).
    for (const seg of [stockSeg, betaSeg]) {
      const core = new XtensaCore();
      core.memory.loadBytes(SEG_VMA, seg);
      core.reset();
      core.pc = SEG_VMA;
      core.setA(1, 0x045ff000);
      let n = 0;
      while (!core.halted && n < 100000) {
        if (core.stepOne() === 0) break;
        n++;
      }
      expect(core.instructions).toBe(403);
      expect(core.halted).toBe("fault");
      expect(core.faultInfo).toContain("witlb");
      expect(core.faultInfo).toContain("0x2801513b");
      expect(core.tlbWriteLog.map((t) => [t.side, t.region, t.pte])).toEqual([["i", 0, 4], ["d", 0, 4]]);
    }
  });
});

describe.skipIf(!haveFixtures)("dynamic hook verification — the five L2CAP getters", () => {
  it("CID 0x0030 resolves to the module's own handlers, with the state anchor created", () => {
    const { core, env } = makeCore(betaSeg);
    const res = core.runFunction(WRAP.src, [0x0030, A.outId]);
    expect(res.status).toBe("returned");
    const st = statePtr(core);
    expect(st).not.toBe(0);
    expect(env.mallocs.length).toBeGreaterThan(0); // mp_ensure_anchor ran
    expect(core.memory.read(st + 20, 4)).toBe(STATE_MAGIC);
    expect(res.returnValue).toBe(st); // &st->cid30_handler_fn (offset 0)
    expect(core.memory.read(st, 4)).toBeGreaterThanOrEqual(MOD_BASE); // fn ptr into the module
    expect(core.memory.read(A.outId, 4)).toBe(0);
    const snk = core.runFunction(WRAP.snk, [0x0030, A.outId]);
    expect(snk.status).toBe("returned");
    expect(snk.returnValue).toBe(st);
    // MTU / remote CID / rx lock special cases from the module source
    expect(core.runFunction(WRAP.mtu, [0x0030]).returnValue).toBe(672);
    expect(core.runFunction(WRAP.remcid, [0x0030]).returnValue).toBe(0x0030);
    const lock = core.runFunction(WRAP.rxlock, [0x0030]);
    expect(lock.returnValue).toBe(st + 16); // &st->cid30_rx_lock
    expect(core.memory.read(st + 16, 2)).toBe(0); // always-zero lock
  });

  it("CID 0x0001 source lookup captures the ROM handler and returns the module wrapper slot", () => {
    const { core } = makeCore(betaSeg);
    const res = core.runFunction(WRAP.src, [0x0001, A.outId]);
    expect(res.status).toBe("returned");
    const st = statePtr(core);
    expect(res.returnValue).toBe(st + 4); // &st->cid1_handler_fn
    expect(core.memory.read(A.outId, 4)).toBe(0x11110001); // ROM's id, passed through
    expect(core.memory.read(st + 8, 4)).toBe(A.handlerStruct); // captured orig handler struct
    expect(core.memory.read(st + 12, 4)).toBe(0x11110001); // captured orig id
    expect(core.memory.read(st + 4, 4)).toBeGreaterThanOrEqual(MOD_BASE); // wrapper fn in module
  });

  it("unclaimed CIDs pass through byte-for-byte like stock (all five getters)", () => {
    const beta = makeCore(betaSeg);
    const stock = makeCore(stockSeg);
    for (const cid of [0x0002, 0x0040, 0x1234]) {
      for (const fn of [WRAP.src, WRAP.snk]) {
        beta.core.memory.write(A.outId, 4, 0xdeadbeef);
        stock.core.memory.write(A.outId, 4, 0xdeadbeef);
        const b = beta.core.runFunction(fn, [cid, A.outId]);
        const s = stock.core.runFunction(fn, [cid, A.outId]);
        expect(b.status).toBe("returned");
        expect(b.returnValue).toBe(s.returnValue);
        expect(beta.core.memory.read(A.outId, 4)).toBe(stock.core.memory.read(A.outId, 4));
      }
      for (const fn of [WRAP.remcid, WRAP.mtu, WRAP.rxlock]) {
        const b = beta.core.runFunction(fn, [cid]);
        const s = stock.core.runFunction(fn, [cid]);
        expect(b.status).toBe("returned");
        expect(b.returnValue).toBe(s.returnValue);
      }
    }
  });

  it("dynamic CIDs 79..81 resolve through the RAM tables on both images", () => {
    const beta = makeCore(betaSeg);
    const stock = makeCore(stockSeg);
    for (const { core } of [beta, stock]) {
      for (const cid of [79, 80, 81]) {
        core.memory.write(DYN.srcTbl + cid * 44 + 0x1fc, 4, 0x04550020);
        core.memory.write(DYN.remcidTbl + cid * 44 + 254, 2, 0x6000 + cid);
        core.memory.write(DYN.mtuTbl + cid * 44 + 254, 2, 0x0700 + cid);
      }
    }
    for (const cid of [79, 80, 81]) {
      const b = beta.core.runFunction(WRAP.src, [cid, A.outId]);
      expect(b.status).toBe("returned");
      expect(b.returnValue).toBe(0x04550020); // seeded handler word
      expect(beta.core.runFunction(WRAP.remcid, [cid]).returnValue).toBe(0x6000 + cid);
      expect(beta.core.runFunction(WRAP.mtu, [cid]).returnValue).toBe(0x0700 + cid);
      // rx lock for dynamic CIDs: sink-table base + cid*44 - 0xD7A (module formula)
      expect(beta.core.runFunction(WRAP.rxlock, [cid]).returnValue)
        .toBe((DYN.sinkTbl + cid * 44 - 0xd7a) >>> 0);
    }
  });

  it("sink getter falls back to the dynamic sink table when ROM has no handler", () => {
    const { core } = makeCore(betaSeg);
    // sink table entry i=1: cid field at +6, handler at +28
    const e = DYN.sinkTbl + 44;
    core.memory.write(e + 6, 2, 0x9999);
    core.memory.write(e + 28, 4, 0x04550060);
    const res = core.runFunction(WRAP.snk, [0x9999, A.outId]);
    expect(res.status).toBe("returned");
    expect(res.returnValue).toBe(0x04550060);
  });
});

describe.skipIf(!haveFixtures)("dynamic hook verification — module entry points", () => {
  it("AACP SendKeys hook: first call generates keys, persists them and answers with them", () => {
    const { core, env } = makeCore(betaSeg);
    const res = core.runFunction(MP.aacpTx, [A.connBuf, 0, 0]);
    expect(res.status).toBe("returned");
    // first-boot provisioning path: NVKEY read (absent) -> TRNG -> NVKEY write -> AWS sync
    expect(env.nvReads).toEqual([0xfc20]);
    expect(env.nvWrites.length).toBe(1);
    expect(env.nvWrites[0].id).toBe(0xfc20);
    expect(env.nvWrites[0].bytes.length).toBe(100);
    expect(env.nvWrites[0].bytes.subarray(0, 4)).toEqual(new Uint8Array([0x41, 0x4d, 0x50, 0x31])); // 'AMP1'
    expect(env.awsSends.length).toBeGreaterThan(0);
    expect(env.awsSends[0].opcode).toBe(0x85);
    expect(env.awsSends[0].bytes[0]).toBe(0x5a); // partner-sync sub-opcode
    // the SendKeys answer carries exactly the generated IRK/EncKey (self-consistent)
    expect(env.newtonSends.length).toBe(1);
    const pkt = env.newtonSends[0].bytes;
    expect([...pkt.subarray(0, 6)]).toEqual([0x04, 0x00, 0x04, 0x00, 0x31, 0x00]);
    expect(pkt[6]).toBe(2); // two TLVs: IRK + EncKey
    const nv = env.nvWrites[0].bytes;
    expect(pkt.subarray(11, 27)).toEqual(nv.subarray(12, 28)); // acc_irk
    expect(pkt.subarray(31, 47)).toEqual(nv.subarray(28, 44)); // acc_enc_key
  });

  it("link-key hook: cache miss falls through to the stock lookup; seeded hit injects", () => {
    const { core, env } = makeCore(betaSeg);
    // create the anchor via a getter, then run the hook cold (empty cache)
    core.runFunction(WRAP.src, [0x0030, A.outId]);
    const st = statePtr(core);
    const miss = core.runFunction(MP.lk, [0xa1b2c300, 0x00e4f5d6, A.recBuf]);
    expect(miss.status).toBe("returned");
    expect(miss.returnValue).toBe(0x77); // stock lookup's answer, untouched
    expect(env.origLkCalls.length).toBe(1);
    // seed lk_cache[0] (state + 225; sizeof(mp_state_t) = 320 per the
    // anchor's malloc, cache = 4 slots x 23 B at the tail): valid, bdaddr
    // derived per the source's decode of (addr_lo, addr_hi), key at +7
    const slot = st + 225;
    const bd = [0xc3, 0xb2, 0xa1, 0xd6, 0xf5, 0xe4];
    const lk = Array.from({ length: 16 }, (_, i) => 0x90 + i);
    core.memory.write(slot, 1, 1);
    core.memory.loadBytes(slot + 1, new Uint8Array(bd));
    core.memory.loadBytes(slot + 7, new Uint8Array(lk));
    const hit = core.runFunction(MP.lk, [0xa1b2c300, 0x00e4f5d6, A.recBuf]);
    expect(hit.returnValue).toBe(1);
    expect(env.origLkCalls.length).toBe(1); // NOT consulted again
    expect(core.memory.readBytes(A.recBuf + 14, 16)).toEqual(new Uint8Array(lk));
  });

  it("BLE ADV encrypt hook: lazy init runs once, then the reversed EncKey reaches the crypto stub", () => {
    const { core, env } = makeCore(betaSeg);
    const keyBuf = 0x0455a000, ptBuf = 0x0455a100;
    core.memory.loadBytes(ptBuf, new Uint8Array(16).fill(0x3c));
    const res = core.runFunction(MP.bleEnc, [A.connBuf, keyBuf, ptBuf, 0]);
    expect(res.status).toBe("returned");
    expect(res.returnValue).toBe(0xa5); // crypto stub's answer passes through
    // lazy init inside the hook: RPA rotation paused ADV, sent HCI 0x2005, resumed
    expect(env.advEn.map((a) => a.enable)).toEqual([0, 1]);
    expect(env.hciCmds.length).toBe(1);
    expect(env.hciCmds[0].opcode).toBe(0x2005);
    expect(env.hciCmds[0].bytes.length).toBe(6);
    expect(env.hciCmds[0].bytes[5] & 0xc0).toBe(0x40); // RPA form: top bits 01
    // the key handed to the crypto is the generated EncKey, byte-reversed
    const st = statePtr(core);
    const enc = core.memory.readBytes(st + 24 + 28, 16);
    expect(env.bleEncKeys.length).toBe(1);
    expect(env.bleEncKeys[0]).toEqual(new Uint8Array([...enc].reverse()));
  });

  it("AACP RX hook function: foreign packets pass, a RequestKeys is consumed and answered", () => {
    const { core, env } = makeCore(betaSeg);
    const put = (bytes: number[]) => {
      core.memory.loadBytes(A.pktBuf, new Uint8Array(bytes));
      return bytes.length;
    };
    // not an AACP frame at all
    expect(core.runFunction(MP.aacpRx, [A.connBuf, A.pktBuf, put([1, 2, 3, 4, 5, 6])]).returnValue).toBe(0);
    // AACP frame, unrelated opcode (0x09) -> not consumed, stock path continues
    expect(core.runFunction(MP.aacpRx, [A.connBuf, A.pktBuf, put([4, 0, 4, 0, 0x09, 0, 0, 0])]).returnValue).toBe(0);
    expect(env.newtonSends.length).toBe(0);
    // AACP RequestKeys (op 0x30, default mask) -> consumed, keys answered
    const req = put([4, 0, 4, 0, 0x30, 0, 0x05, 0x00]);
    const res = core.runFunction(MP.aacpRx, [A.connBuf, A.pktBuf, req]);
    expect(res.status).toBe("returned");
    expect(res.returnValue).toBe(1);
    expect(env.newtonSends.length).toBe(1);
    expect(env.newtonSends[0].bytes[4]).toBe(0x31); // SendKeys
  });
});

/** Drive an inline hook block from its first byte with a hand-built
 *  register state (the block lives mid-function in a stock dispatcher,
 *  so there is no entry to runFunction through). Stops at either of the
 *  two exits: the drop label (packet consumed) or the first byte after
 *  the block (packet falls through to stock code). */
function driveBlock(
  core: XtensaCore, start: number, regs: Record<number, number>, stopA: number, stopB: number,
): number {
  core.reset();
  core.setA(1, 0x045ff000);
  for (const [r, v] of Object.entries(regs)) core.setA(Number(r), v);
  core.pc = start;
  for (let i = 0; i < 300000; i++) {
    if (core.pc === stopA || core.pc === stopB) return core.pc;
    if (core.stepOne() === 0) break;
  }
  return core.pc;
}

describe.skipIf(!haveFixtures)("inline hook blocks, driven in situ", () => {
  it("AACP RX block: counter bumps, MP packet branches to the drop label, foreign packet falls through", () => {
    const { core, env } = makeCore(betaSeg);
    const drive = (pkt: number[]) => {
      core.memory.loadBytes(A.connBuf, new Uint8Array(64)); // conn+26 counter = 0
      core.memory.loadBytes(A.pktBuf, new Uint8Array(pkt));
      const end = driveBlock(core, SITE.aacpRxBlock,
        { 2: A.connBuf, 3: A.pktBuf, 5: pkt.length }, SITE.aacpRxDrop, SITE.aacpRxEnd);
      return { end, counter: core.memory.read(A.connBuf + 26, 1) };
    };
    const foreign = drive([4, 0, 4, 0, 0x09, 0, 0, 0]); // AACP battery op
    expect(foreign.end).toBe(SITE.aacpRxEnd); // fell through to stock code
    expect(foreign.counter).toBe(1); // the block's counter bump still ran
    expect(env.newtonSends.length).toBe(0);
    const mp = drive([4, 0, 4, 0, 0x30, 0, 0x05, 0x00]); // RequestKeys
    expect(mp.end).toBe(SITE.aacpRxDrop); // consumed: stock packet dropped
    expect(mp.counter).toBe(1);
    expect(env.newtonSends.length).toBe(1); // and the module answered it
  });

  it("AWS RX block: sub-op 0x5A record is consumed, other AWS events fall through", () => {
    const { core } = makeCore(betaSeg);
    const drive = (pkt: Uint8Array) => {
      core.memory.loadBytes(A.pktBuf, pkt);
      return driveBlock(core, SITE.awsBlock, { 4: A.pktBuf, 5: pkt.length }, SITE.awsDrop, SITE.awsEnd);
    };
    const other = new Uint8Array(16);
    other[0] = 0x85; other[4] = 0x10; // AWS app opcode, foreign sub-op
    expect(drive(other)).toBe(SITE.awsEnd);
    // a full partner-sync record: 0x85, sub-op 0x5A at +4, AMP1 record at +5
    const rec = new Uint8Array(5 + 100);
    rec[0] = 0x85; rec[4] = 0x5a;
    rec.set([0x41, 0x4d, 0x50, 0x31], 5); // 'AMP1'
    expect(drive(rec)).toBe(SITE.awsDrop);
  });
});

describe.skipIf(!haveFixtures)("CID 0x0001 wrapper + the settings-channel exercise (scope 3)", () => {
  /** Capture the ROM CID1 handler (via the source getter), then return
   *  the module's CID1/CID30 handler function addresses from state. */
  function capturedHandlers(core: XtensaCore): { cid1: number; cid30: number } {
    core.runFunction(WRAP.src, [0x0001, A.outId]);
    const st = statePtr(core);
    return { cid30: core.memory.read(st, 4), cid1: core.memory.read(st + 4, 4) };
  }

  function feedSignaling(core: XtensaCore, env: Env, handler: number, pkt: number[]) {
    core.memory.loadBytes(A.pktBuf, new Uint8Array(pkt));
    env.pktLen = pkt.length;
    core.memory.write(A.msgBuf, 4, A.srcHandle);
    core.memory.write(A.srcHandle + 54, 2, 0x0041); // ACL handle read by the CID30 path
    return core.runFunction(handler, [0, MORE_DATA, A.msgBuf, 0]);
  }

  it("InfoReq ExtFeatures is answered by the module (Fixed-Channels bit set), not forwarded", () => {
    const { core, env } = makeCore(betaSeg);
    const { cid1 } = capturedHandlers(core);
    const res = feedSignaling(core, env, cid1, [0x0a, 0x42, 0x02, 0x00, 0x02, 0x00]);
    expect(res.status).toBe("returned");
    expect(res.returnValue).toBe(0);
    expect(env.origCid1Calls.length).toBe(0); // ROM handler NOT involved
    expect(env.txChunks.length).toBe(1);
    expect([...env.txChunks[0]]).toEqual(
      [0x0b, 0x42, 0x08, 0x00, 0x02, 0x00, 0x00, 0x00, 0x80, 0x02, 0x00, 0x00]);
    expect(env.drops).toEqual([6]); // exactly the InfoReq command consumed
  });

  it("InfoReq FixedChannels is answered with CID 0x0030 advertised (bit 48)", () => {
    const { core, env } = makeCore(betaSeg);
    const { cid1 } = capturedHandlers(core);
    const res = feedSignaling(core, env, cid1, [0x0a, 0x43, 0x02, 0x00, 0x03, 0x00]);
    expect(res.returnValue).toBe(0);
    expect(env.txChunks.length).toBe(1);
    expect([...env.txChunks[0]]).toEqual(
      [0x0b, 0x43, 0x0c, 0x00, 0x03, 0x00, 0x00, 0x00,
       0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00]); // bit 1 (CID1) + bit 48 (CID 0x0030)
    expect(env.origCid1Calls.length).toBe(0);
  });

  it("other signaling PDUs forward transparently to the captured ROM handler", () => {
    const { core, env } = makeCore(betaSeg);
    const { cid1 } = capturedHandlers(core);
    // an InfoReq for a type the module does not claim (0x0001)
    let res = feedSignaling(core, env, cid1, [0x0a, 0x44, 0x02, 0x00, 0x01, 0x00]);
    expect(res.returnValue).toBe(0xc1d1); // ROM handler's answer, passed through
    expect(env.origCid1Calls.length).toBe(1);
    expect(env.origCid1Calls[0].args[0]).toBe(A.handlerStruct); // called as orig(struct, ...)
    expect(env.origCid1Calls[0].args[3]).toBe(0x11110001); // with the captured id
    expect(env.txChunks.length).toBe(0);
    // a Connection Request — the PDU class that establishes every other
    // L2CAP channel, including the bearer the RACE/YFY settings channel
    // rides on — forwards untouched once the capture has happened
    res = feedSignaling(core, env, cid1,
      [0x02, 0x45, 0x08, 0x00, 0x40, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00]);
    expect(res.returnValue).toBe(0xc1d1);
    expect(env.origCid1Calls.length).toBe(2);
    expect(env.txChunks.length).toBe(0);
    expect(env.drops).toEqual([]);
  });

  it("PRE-CAPTURE: on a fresh state the same Connection Request is silently dropped", () => {
    // learn the handler addresses from a captured core, then run on a
    // fresh core where no getter has captured the ROM handler yet
    const probe = makeCore(betaSeg);
    const { cid1 } = capturedHandlers(probe.core);
    const fresh = makeCore(betaSeg);
    const res = feedSignaling(fresh.core, fresh.env, cid1,
      [0x02, 0x45, 0x08, 0x00, 0x40, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00]);
    expect(res.status).toBe("returned");
    expect(res.returnValue).toBe(0); // "handled" — but nothing was forwarded
    expect(fresh.env.origCid1Calls.length).toBe(0);
    expect(fresh.env.txChunks.length).toBe(0);
    // the handler did create its anchor state — with the orig fields empty
    const st = statePtr(fresh.core);
    expect(st).not.toBe(0);
    expect(fresh.core.memory.read(st + 8, 4)).toBe(0); // orig_cid1_hdlr never captured
    // InfoReq answering does NOT depend on the capture and still works
    const res2 = feedSignaling(fresh.core, fresh.env, cid1, [0x0a, 0x46, 0x02, 0x00, 0x02, 0x00]);
    expect(res2.returnValue).toBe(0);
    expect(fresh.env.txChunks.length).toBe(1);
  });

  it("CID30 handler executes its dispatch: unprovisioned Msg1 gets KEY_NOT_FOUND", () => {
    const { core, env } = makeCore(betaSeg);
    const { cid30 } = capturedHandlers(core);
    const res = feedSignaling(core, env, cid30, [0x01, 0x01, 0x00]); // Msg1, version 1
    expect(res.status).toBe("returned");
    expect(res.returnValue).toBe(0);
    expect(env.txChunks.length).toBe(1);
    expect([...env.txChunks[0]]).toEqual([0xff, 0x01, 0x02]); // STATUS, KEY_NOT_FOUND
    expect(env.drops).toEqual([3]); // the message was consumed from the source
  });
});
