import { beforeEach, describe, expect, it, vi } from "vitest";
import type { RaceFrame } from "../lib/race";
import type { Session } from "../session";
import { ATTACHMENT_KINDS } from "./schema";

// What was read stays until the page is closed, so every test opens it anew.
let form: typeof import("./bootDump");
beforeEach(async () => {
  vi.resetModules();
  form = await import("./bootDump");
});

/** Answers every page read with its own address, and keeps what was asked. From `dropsAt` on the headset is gone. */
function max(info: Record<string, unknown> = {}, dropsAt = Infinity) {
  const pages: number[] = [];
  const race = {
    transport: { connected: true },
    async request(frame: Uint8Array): Promise<RaceFrame> {
      const at = new DataView(frame.buffer, frame.byteOffset + 8, 4).getUint32(0, true);
      if (at >= dropsAt) throw new Error("The link dropped.");
      pages.push(at);
      const payload = new Uint8Array(8 + 256).fill((at >> 8) & 0xff);
      payload.set([0, 0, 0, 0]);
      new DataView(payload.buffer).setUint32(4, at, true);
      return { cmd: 0x0403, type: 0x5b, payload } as RaceFrame;
    },
  };
  const session = {
    chipset: "yfy",
    race,
    info: {
      sdkVersion: null,
      buildInfo: ["AB1562_SDK_V1.5.2"],
      fotaCompany: "H22_cc pro max",
      fotaModule: "AB1561M",
      firmwareVersion: "152.6.22.33",
      serial: "TESTSERIAL01",
      ...info,
    },
  } as unknown as Session;
  return { session, pages };
}

describe("what a report can read from the earbuds", () => {
  it("asks for the firmware of the one version nobody has a file of", () => {
    const wanted = form.bootDumpPreset(max().session)!;
    expect(wanted).toEqual({ part: "firmware", startAddr: 0, length: 0x131000 });
    // Header, code and nothing of the settings behind it, which hold the serial number.
    expect(wanted.length).toBe(0x013000 + 0x11e000);
    expect(wanted.length).toBeLessThan(0x1e0000);
    expect(wanted.length).toBeLessThanOrEqual(ATTACHMENT_KINDS.bootdump.maxBytes);
  });

  it.each([
    ["the version that has a fix", { firmwareVersion: "152.6.22.131" }],
    ["the same number on another board", { fotaCompany: "H20_cc pro max" }],
    ["no board name", { fotaCompany: null }],
    ["no version", { firmwareVersion: null }],
  ])("reads only the start-up area with %s", (_, info) => {
    expect(form.bootDumpPreset(max(info).session)).toMatchObject({ part: "startup", startAddr: 0, length: 0x13000 });
  });

  it("reads nothing from other chips", () => {
    expect(form.bootDumpPreset(null)).toBeNull();
    expect(form.bootDumpPreset({ ...max().session, chipset: "hr" } as unknown as Session)).toBeNull();
  });

  it("sends exactly that range", async () => {
    const { session, pages } = max();
    const seen: number[] = [];
    const file = (await form.readBootDump(session, new AbortController().signal, (p) => seen.push(p)))!;
    expect([pages[0], pages.at(-1), pages.length]).toEqual([0, 0x130f00, 0x1310]);
    expect(file).toMatchObject({ kind: "bootdump", note: "0x000000-0x131000" });
    expect(file.blob.size).toBe(0x131000);
    expect(new Uint8Array(await file.blob.arrayBuffer()).at(-1)).toBe(0x0f);
    expect(seen.at(-1)).toBe(100);
    expect(form.bootDumpNote({ startAddr: 0, length: 0x13000 })).toBe("0x000000-0x013000");
  });

  it("goes on where a dropped connection stopped it, and keeps it all until it has arrived", async () => {
    const { signal } = new AbortController();
    const first = max({}, 0x40000);
    await expect(form.readBootDump(first.session, signal, () => {})).rejects.toThrow("0x40000");
    const second = max();
    const seen: number[] = [];
    const file = (await form.readBootDump(second.session, signal, (p) => seen.push(p)))!;
    expect([second.pages[0], second.pages.length]).toEqual([0x40000, 0x1310 - 0x400]);
    expect(seen[0]).toBe(21);
    const bytes = new Uint8Array(await file.blob.arrayBuffer());
    expect(bytes.length).toBe(0x131000);
    expect(bytes.every((b, i) => b === ((i >> 8) & 0xff))).toBe(true);
    // The server did not answer: nothing is read again.
    const third = max();
    expect((await form.readBootDump(third.session, signal, () => {}))!.blob.size).toBe(0x131000);
    expect(third.pages).toEqual([]);
    // Another headset, or one that does not say which it is, is read from the start.
    for (const serial of ["TESTSERIAL02", null]) {
      const next = max({ serial });
      await form.readBootDump(next.session, signal, () => {});
      expect([next.pages[0], next.pages.length], String(serial)).toEqual([0, 0x1310]);
    }
    // Another version starts at the beginning and has no use for it.
    const other = max({ firmwareVersion: "152.6.22.131" });
    expect((await form.readBootDump(other.session, signal, () => {}))!.blob.size).toBe(0x13000);
    expect(other.pages[0]).toBe(0);
  });
});
