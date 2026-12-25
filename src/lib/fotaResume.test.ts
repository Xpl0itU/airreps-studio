import { afterEach, describe, expect, it } from "vitest";
import { flashSingleFota, flashTwsFota } from "./fota";
import {
  acceptStagedCopy,
  buildStagedPages,
  countStagedPages,
  mayContinueFrom,
  mayResume,
  planResume,
  rejectStagedCopy,
} from "./fotaResume";
import { DemoHrRaceTransport, flashHr1562TwsFota } from "./hrFota";
import {
  type ByteTransport,
  RACE_CMD,
  RACE_TYPE_INDICATION,
  RACE_TYPE_RESPONSE,
  RaceClient,
  buildRaceFrame,
} from "./race";
import { lineOf, saying } from "./testing/flashLines";
import { DemoTransport } from "./demo/airoha";

const BASE = 0x08300000;

/** A valid package whose data pages all differ, so a page in the wrong place is noticed. */
async function makePackage(
  sectors: number,
  seed: number,
  opts: { chip?: string; version?: string; tail?: number } = {},
): Promise<Uint8Array> {
  const pkg = new Uint8Array(sectors * 4096 - (opts.tail ?? 0)).fill(0xff);
  const dv = new DataView(pkg.buffer);
  let off = 0x100;
  for (const [type, text] of [
    [0x0013, opts.version ?? "V310.1.865.10"],
    [0x0020, opts.chip ?? "AB1571AM_Earbuds"],
  ] as const) {
    const value = new TextEncoder().encode(text);
    dv.setUint16(off, type, true);
    dv.setUint16(off + 2, value.length, true);
    pkg.set(value, off + 4);
    off += 4 + value.length;
  }
  for (let i = 0x1000; i < pkg.length; i++) {
    pkg[i] = (seed * 31 + (i >> 8) * 17 + (i & 0xff) * 7) & 0xff;
  }
  // One blank page inside the data, like real images have.
  if (sectors > 2) pkg.fill(0xff, 0x2300, 0x2400);
  pkg.set(new Uint8Array(await crypto.subtle.digest("SHA-256", pkg.slice(0x100))), 0);
  return pkg;
}

function stagedImage(flash: Map<number, Uint8Array>, length: number): Uint8Array {
  const out = new Uint8Array(length).fill(0xff);
  for (const [addr, page] of flash) {
    const off = addr - BASE;
    if (off >= 0 && off < length) out.set(page.subarray(0, Math.min(256, length - off)), off);
  }
  return out;
}
const same = (a: Uint8Array, b: Uint8Array) => Buffer.from(a).equals(Buffer.from(b));

describe("finding where an interrupted transfer stopped", () => {
  it("finds every possible break", async () => {
    const data = await makePackage(4, 1);
    const pages = buildStagedPages(data, BASE);
    for (let k = 0; k <= pages.length; k++) {
      const flash = new Map(pages.slice(0, k).map((p) => [p.addr, p.data]));
      const got = await countStagedPages(
        pages,
        async (a) => flash.get(a) ?? new Uint8Array(256).fill(0xff),
      );
      expect(got).toBe(k);
    }
  });

  it("starts over for another file, an unreadable first page or a gap before the break", async () => {
    const pages = buildStagedPages(await makePackage(4, 1), BASE);
    const other = buildStagedPages(await makePackage(4, 2), BASE);
    const from = (list: typeof pages) => {
      const m = new Map(list.map((p) => [p.addr, p.data]));
      return async (a: number) => m.get(a) ?? new Uint8Array(256).fill(0xff);
    };
    expect(await countStagedPages(pages, from(other))).toBe(0);
    expect(await countStagedPages(pages, async () => null)).toBe(0);
    const full = from(pages);
    const gap = from(pages.slice(0, 30).filter((_, i) => i !== 25));
    expect(await countStagedPages(pages, gap)).toBe(0);
    expect(await countStagedPages([], full)).toBe(0);
  });

  it("keeps what is before a page that can't be read", async () => {
    const pages = buildStagedPages(await makePackage(4, 1), BASE);
    const flash = new Map(pages.map((p) => [p.addr, p.data]));
    for (let bad = 1; bad < pages.length; bad++) {
      const got = await countStagedPages(pages, async (a) =>
        a === pages[bad].addr ? null : (flash.get(a) ?? null),
      );
      // Never counts the unreadable page itself, unless it was not among the sampled ones.
      expect(got === pages.length || got <= bad).toBe(true);
      expect(got).toBeGreaterThan(0);
    }
  });

  it("goes back to the start of the half-written sector", async () => {
    const pages = buildStagedPages(await makePackage(4, 1), BASE);
    const at = pages.findIndex((p) => p.addr === BASE + 0x2800);
    const plan = planResume(pages, BASE, 4, at);
    expect(plan.firstSector).toBe(2);
    expect(pages[plan.firstPage].addr).toBe(BASE + 0x2000);
    expect(planResume(pages, BASE, 4, 0)).toEqual({ firstSector: 0, firstPage: 0, keptPercent: 0 });
    // Even a complete copy gets its last sector written again before the unit checks it.
    const done = planResume(pages, BASE, 4, pages.length);
    expect(done.firstSector).toBe(3);
    expect(pages[done.firstPage].addr).toBe(BASE + 0x3000);
    // One sector of a large file is under 1%, and is still a continued transfer.
    const large = Array.from({ length: 8192 }, (_, i) => ({
      addr: BASE + i * 256,
      data: new Uint8Array(256),
    }));
    expect(planResume(large, BASE, 512, 20)).toEqual({
      firstSector: 1,
      firstPage: 16,
      keptPercent: 1,
    });
  });

  it("writes in full when attempts keep starting from the same place", () => {
    const data = new Uint8Array(64).fill(7);
    expect(mayContinueFrom(data, "left", 100)).toBe(true);
    expect(mayContinueFrom(data, "left", 100)).toBe(true);
    // The other bud has its own record, even with the same file.
    expect(mayContinueFrom(data, "right", 100)).toBe(true);
    expect(mayContinueFrom(data, "left", 90)).toBe(false);
    expect(mayContinueFrom(data, "left", 50)).toBe(true);
    // Moving forward is never held back.
    for (let from = 60; from < 200; from += 10) {
      expect(mayContinueFrom(data, "left", from)).toBe(true);
    }
    rejectStagedCopy(data, "left");
    expect(mayResume(data, "left")).toBe(false);
    expect(mayResume(data, "right")).toBe(true);
    acceptStagedCopy(data, "left");
    acceptStagedCopy(data, "right");
    expect(mayResume(data, "left")).toBe(true);
  });
});

describe("per-bud flasher (AB1562 family)", () => {
  const peer = { type: 0x05, id: 0x06 };
  const flash = (race: RaceClient, a: Uint8Array, b: Uint8Array, messages: string[] = []) =>
    flashHr1562TwsFota(race, a, b, peer, { onProgress: (p) => messages.push(lineOf(p)) });

  it("finishes with both buds correct wherever the link dropped", async () => {
    const left = await makePackage(6, 3, { chip: "AB1562AE", tail: 100 });
    const right = await makePackage(6, 4, { chip: "AB1562AE", tail: 100 });
    const perBud = buildStagedPages(left, BASE).length;
    for (const drop of [1, 2, 17, 40, perBud - 1, perBud, perBud + 1, perBud + 50, 2 * perBud - 1]) {
      const t = new DemoHrRaceTransport();
      // An older image is still sitting in the staging flash.
      for (let a = BASE; a < BASE + 6 * 4096; a += 256) {
        t.agentFlash.set(a, new Uint8Array(256).fill(0x11));
        t.partnerFlash.set(a, new Uint8Array(256).fill(0x22));
      }
      t.dropAfterWrites = drop;
      await expect(flash(new RaceClient(t), left, right)).rejects.toEqual(saying("flash.linkDropped"));
      t.pageWrites.agent = t.pageWrites.partner = 0;
      t.reopen();
      await flash(new RaceClient(t), left, right);
      expect(same(stagedImage(t.agentFlash, left.length), left)).toBe(true);
      expect(same(stagedImage(t.partnerFlash, right.length), right)).toBe(true);
      // Never more than the missing pages, the sector that was cut in half, the last sector
      // of a bud that was already done, and the first sector of both.
      expect(t.pageWrites.agent + t.pageWrites.partner).toBeLessThanOrEqual(
        2 * perBud - drop + 64,
      );
    }
  });

  it("copes with the other bud answering after the reconnect", async () => {
    const data = await makePackage(6, 5, { chip: "AB1562AE" });
    const t = new DemoHrRaceTransport();
    t.dropAfterWrites = 60;
    await expect(flash(new RaceClient(t), data, data)).rejects.toThrow();
    const was = [...t.agentFlash];
    t.agentFlash.clear();
    for (const [a, p] of t.partnerFlash) t.agentFlash.set(a, p);
    t.partnerFlash.clear();
    for (const [a, p] of was) t.partnerFlash.set(a, p);
    t.reopen();
    const messages: string[] = [];
    await flash(new RaceClient(t), data, data, messages);
    expect(messages.some((m) => /^flash\.resume\.second/.test(m))).toBe(true);
    expect(same(stagedImage(t.agentFlash, data.length), data)).toBe(true);
    expect(same(stagedImage(t.partnerFlash, data.length), data)).toBe(true);
  });

  it("writes everything when a different build is chosen after the drop", async () => {
    const a = await makePackage(5, 6, { chip: "AB1562AE" });
    const b = await makePackage(5, 7, { chip: "AB1562AE" });
    const t = new DemoHrRaceTransport();
    t.dropAfterWrites = 50;
    await expect(flash(new RaceClient(t), a, a)).rejects.toThrow();
    t.pageWrites.agent = t.pageWrites.partner = 0;
    t.agentErased.length = 0;
    t.reopen();
    await flash(new RaceClient(t), b, b);
    expect(t.agentErased.length).toBe(5);
    expect(t.pageWrites.agent).toBe(buildStagedPages(b, BASE).length);
    expect(same(stagedImage(t.agentFlash, b.length), b)).toBe(true);
  });

  it("writes the file again from the start when the continued copy fails its check", async () => {
    const data = await makePackage(5, 8, { chip: "AB1562AE" });
    const pages = buildStagedPages(data, BASE).length;
    const t = new DemoHrRaceTransport();
    t.dropAfterWrites = 50;
    await expect(flash(new RaceClient(t), data, data)).rejects.toThrow();
    t.pageWrites.agent = 0;
    t.failIntegrityChecks = 1;
    t.reopen();
    const messages: string[] = [];
    await flash(new RaceClient(t), data, data, messages);
    expect(messages.some((m) => /^flash\.again\.first/.test(m))).toBe(true);
    expect(t.pageWrites.agent).toBeGreaterThanOrEqual(pages + (pages - 50));
    expect(same(stagedImage(t.agentFlash, data.length), data)).toBe(true);
  });

  it("stops with an error, uncommitted, when a full copy fails too, and does not resume it", async () => {
    const data = await makePackage(5, 9, { chip: "AB1562AE" });
    const t = new DemoHrRaceTransport();
    t.dropAfterWrites = 50;
    await expect(flash(new RaceClient(t), data, data)).rejects.toThrow();
    t.failIntegrityChecks = 2;
    t.reopen();
    await expect(flash(new RaceClient(t), data, data)).rejects.toEqual(saying("flash.checkFailed.first"));
    expect(t.committedAgent || t.committedPartner).toBe(false);
    t.agentErased.length = 0;
    await flash(new RaceClient(t), data, data);
    expect(t.agentErased.length).toBe(5);
    acceptStagedCopy(data, "first bud");
  });
});

describe("single-unit flashers", () => {
  it("continues on an AB1561M headset", async () => {
    const data = await makePackage(6, 10, { chip: "AB1561M", version: "V152.6.23.50" });
    const t = new DemoHrRaceTransport();
    const run = (messages: string[] = []) =>
      flashSingleFota(new RaceClient(t), data, 90, {
        allowNonAB1571: true,
        singleProtocol: "ab1562",
        expectedDeviceVersion: "V152.6.23.43",
        onProgress: (p) => messages.push(lineOf(p)),
      });
    t.dropAfterWrites = 60;
    // A dropped link is reported at once, not after four "headset busy" retries.
    const started = Date.now();
    await expect(run()).rejects.toEqual(saying("flash.linkDropped"));
    expect(Date.now() - started).toBeLessThan(8000);
    t.pageWrites.agent = 0;
    t.reopen();
    const messages: string[] = [];
    await run(messages);
    expect(messages.some((m) => /^flash\.resume\.headset/.test(m))).toBe(true);
    expect(t.pageWrites.agent).toBeLessThanOrEqual(buildStagedPages(data, BASE).length - 60 + 16);
    expect(same(stagedImage(t.agentFlash, data.length), data)).toBe(true);
  }, 15_000);

  it("continues on an AB1568-style headset", async () => {
    const data = await makePackage(6, 11, { version: "V310.1.901.9" });
    const flash = new Map<number, Uint8Array>();
    let writes = 0;
    const erased: number[] = [];
    const cbs = new Set<(c: Uint8Array) => void>();
    const transport: ByteTransport = {
      kind: "demo",
      name: "Mock headset",
      connected: true,
      onData: (cb) => (cbs.add(cb), () => cbs.delete(cb)),
      onDisconnect: () => () => {},
      async close() {},
      async write(frame) {
        const cmd = frame[4] | (frame[5] << 8);
        const p = frame.slice(6);
        const dv = new DataView(p.buffer);
        const reply = (out: Uint8Array, type: number) =>
          queueMicrotask(() => cbs.forEach((cb) => cb(buildRaceFrame(cmd, out, type))));
        if (cmd === RACE_CMD.FOTA_PARTITION_INFO) {
          const out = new Uint8Array(11);
          new DataView(out.buffer).setUint32(3, BASE, true);
          new DataView(out.buffer).setUint32(7, 0x100000, true);
          reply(out, RACE_TYPE_INDICATION);
        } else if (cmd === RACE_CMD.STORAGE_PAGE_READ) {
          const addr = dv.getUint32(2, true);
          const out = new Uint8Array(264).fill(0xff);
          out.fill(0, 0, 4);
          new DataView(out.buffer).setUint32(4, addr, true);
          const page = flash.get((0x08000000 | addr) >>> 0);
          if (page) out.set(page, 8);
          reply(out, RACE_TYPE_RESPONSE);
        } else if (cmd === RACE_CMD.STORAGE_PARTITION_ERASE) {
          const addr = dv.getUint32(5, true);
          erased.push(addr);
          for (let a = addr; a < addr + 4096; a += 256) flash.delete(a);
          const out = new Uint8Array(10);
          new DataView(out.buffer).setUint32(6, addr, true);
          reply(out, RACE_TYPE_INDICATION);
        } else if (cmd === RACE_CMD.STORAGE_PAGE_PROGRAM) {
          const out = new Uint8Array(3 + p[1] * 4);
          out[2] = p[1];
          for (let i = 0; i < p[1]; i++) {
            const o = 2 + i * 261;
            flash.set(dv.getUint32(o + 1, true), p.slice(o + 5, o + 261));
            new DataView(out.buffer).setUint32(3 + i * 4, dv.getUint32(o + 1, true), true);
            writes++;
          }
          reply(out, RACE_TYPE_RESPONSE);
        } else {
          reply(
            new Uint8Array([0]),
            cmd === RACE_CMD.FOTA_START || cmd === RACE_CMD.FOTA_INTEGRITY_CHECK
              ? RACE_TYPE_INDICATION
              : RACE_TYPE_RESPONSE,
          );
        }
      },
    };
    const race = new RaceClient(transport);
    const run = (signal?: AbortSignal, onPages?: (n: number) => void) =>
      flashSingleFota(race, data, 90, {
        singleProtocol: "ab1568",
        expectedDeviceVersion: "V310.1.901.8",
        signal,
        onProgress: (p) => p.pagesWritten !== undefined && onPages?.(p.pagesWritten),
      });
    const ctrl = new AbortController();
    await expect(run(ctrl.signal, (n) => n >= 48 && ctrl.abort())).rejects.toEqual(saying("flash.cancelled"));
    const kept = writes;
    writes = 0;
    erased.length = 0;
    await run();
    expect(kept).toBeGreaterThanOrEqual(48);
    expect(writes).toBeLessThanOrEqual(buildStagedPages(data, BASE).length - kept + 16);
    expect(erased.length).toBeLessThan(6);
    expect(same(stagedImage(flash, data.length), data)).toBe(true);
    await race.close();
  });
});

describe("paired flasher (AB157x)", () => {
  const START = 0x4a0000;
  const imageOf = (t: DemoTransport, role: 0 | 1, length: number) => {
    const out = new Uint8Array(length);
    for (let o = 0; o < length; o += 4096) {
      const sec = t.flash[role].get(START + o) ?? new Uint8Array(4096);
      out.set(sec.subarray(0, Math.min(4096, length - o)), o);
    }
    return out;
  };
  const counter = (race: RaceClient) => {
    const n: Record<string, number> = { erase: 0, agent: 0, partner: 0 };
    race.onLog((e) => {
      if (e.dir !== "tx") return;
      const h = e.hex.replace(/\s/g, "");
      const cmd = h.slice(10, 12) + h.slice(8, 10);
      if (cmd === "0432") n.erase++;
      if (cmd === "0402") n.agent++;
      if (cmd === "0d01") n.partner++;
    });
    return n;
  };
  const run = (race: RaceClient, data: Uint8Array, stop?: { at: number; phase: "agent" | "partner" }) => {
    const ctrl = new AbortController();
    const messages: string[] = [];
    const result = flashTwsFota(race, data, 90, 90, {
      expectedDeviceVersion: "V310.1.865.8",
      signal: ctrl.signal,
      onProgress: (p) => {
        messages.push(lineOf(p));
        const partner = p.percent >= 56;
        if (stop && p.pagesWritten !== undefined && partner === (stop.phase === "partner")) {
          if (p.pagesWritten >= stop.at) ctrl.abort();
        }
      },
    });
    return { result, messages };
  };
  const races: RaceClient[] = [];
  afterEach(async () => {
    for (const r of races.splice(0)) await r.close();
  });
  const client = (t: DemoTransport) => {
    const r = new RaceClient(t);
    races.push(r);
    return r;
  };

  it.each([
    { phase: "agent" as const, at: 16 },
    { phase: "agent" as const, at: 40 },
    { phase: "partner" as const, at: 32 },
  ])("continues after a stop in the $phase stage at page $at", async (stop) => {
    const data = await makePackage(5, 12, { tail: 300 });
    const batches = Math.ceil(buildStagedPages(data, START).length / 2);
    const first = new DemoTransport("865.8");
    await expect(run(client(first), data, stop).result).rejects.toEqual(saying("flash.cancelled"));
    // Reconnect: a new link to the same buds.
    const t = new DemoTransport("865.8");
    t.flash = first.flash;
    t.erased = first.erased;
    const race = client(t);
    const n = counter(race);
    const second = run(race, data);
    await second.result;
    expect(same(imageOf(t, 0, data.length), data)).toBe(true);
    expect(same(imageOf(t, 1, data.length), data)).toBe(true);
    expect(second.messages.some((m) => /^flash\.resume\.both/.test(m))).toBe(true);
    if (stop.phase === "partner") {
      expect(n.erase).toBeLessThan(5);
      expect(n.agent).toBe(0);
      expect(n.partner).toBeLessThan(batches);
    } else {
      // The second bud only takes writes to sectors erased in this session: all of them.
      expect(n.erase).toBe(5);
      expect(n.agent).toBeLessThan(batches);
    }
  }, 20_000);

  it("rewrites a sector whose writes were all lost and that reads back blank", async () => {
    const data = await makePackage(4, 13);
    const t = new DemoTransport("865.8");
    for (let a = START + 0x3000; a < START + 0x4000; a += 256) t.dropWrites.add(a);
    const { result, messages } = run(client(t), data);
    await result;
    expect(messages.some((m) => /\(pass 2/.test(m))).toBe(true);
    expect(same(imageOf(t, 0, data.length), data)).toBe(true);
    expect(same(imageOf(t, 1, data.length), data)).toBe(true);
  }, 20_000);

  it("writes both buds in full when another build was left behind", async () => {
    const data = await makePackage(4, 14);
    const other = await makePackage(4, 15);
    const t = new DemoTransport("865.8");
    for (const role of [0, 1] as const) {
      for (let o = 0; o < other.length; o += 4096) {
        t.flash[role].set(START + o, other.slice(o, o + 4096));
      }
    }
    const race = client(t);
    const n = counter(race);
    await run(race, data).result;
    expect(n.erase).toBe(4);
    expect(same(imageOf(t, 0, data.length), data)).toBe(true);
    expect(same(imageOf(t, 1, data.length), data)).toBe(true);
  }, 20_000);
});
