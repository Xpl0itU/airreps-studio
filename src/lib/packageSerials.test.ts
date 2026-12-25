import { spawnSync } from "node:child_process";
import { readdirSync, readFileSync } from "node:fs";
import { afterAll, beforeAll, describe, expect, it, vi } from "vitest";
import { identityDrift, type IdentitySession, loadIdentity, rememberIdentity } from "./identityGuard";

/**
 * The settings template of a package can hold a serial number of its own (NVKEY 0xFB01). It
 * replaces the one of the pair, and looks just as real. This reads it out of the packages
 * themselves. They are packed with LZMA, which Node can't open.
 */
const DIR = new URL("../../public/firmware/", import.meta.url);
const RECORD = Buffer.from([0x0f, 0x0c, 0x00, 0x01, 0xfb, 0xff]);

function serialIn(file: string): string | null {
  const packed = readFileSync(new URL(file, DIR)).subarray(0x1000);
  const { stdout } = spawnSync("xz", ["--format=lzma", "-dc"], { input: packed, maxBuffer: 32 << 20 });
  const at = stdout.indexOf(RECORD);
  return at < 0 ? null : stdout.toString("latin1", at + RECORD.length, at + RECORD.length + 12);
}

const canUnpack = spawnSync("xz", ["--version"]).status === 0;

describe.skipIf(!canUnpack)("a package that brings its own serial number", () => {
  const brought = new Map<string, string>();
  beforeAll(() => {
    for (const file of readdirSync(DIR)) {
      const serial = file.endsWith("_fota.bin") ? serialIn(file) : null;
      if (serial) brought.set(file, serial);
    }
  }, 120_000);

  const store = new Map<string, string>();
  vi.stubGlobal("localStorage", {
    getItem: (k: string) => store.get(k) ?? null,
    setItem: (k: string, v: string) => void store.set(k, v),
    removeItem: (k: string) => void store.delete(k),
  });
  afterAll(() => vi.unstubAllGlobals());

  let id = 1;
  const headset = (bluetoothName: string, serial: string, firmwareVersion: string): IdentitySession => ({
    id: id++,
    kind: "webserial",
    info: { bluetoothName, serial, firmwareVersion, modelNumber: "A2096", fotaCompany: null },
  });

  it("is known, for every package Studio installs", () => {
    expect([...brought.keys()].filter((f) => /^H2[02]_/.test(f))).toHaveLength(brought.size);
    expect(brought.size).toBeGreaterThan(0);
    for (const [file, serial] of brought) {
      const version = file.slice(file.indexOf("V"), file.indexOf("_", 5));
      store.clear();
      rememberIdentity(headset("My Max", "TESTSERIAL01", version));
      const after = headset("AirPods Max", serial, version);
      const offer = loadIdentity(after);
      // Whose headset it is, only the owner knows. Without the question both would be lost.
      expect(offer, file).toMatchObject({ samePair: false });
      expect(identityDrift(offer, "AirPods Max", serial), file).toEqual({ name: "My Max", serial: "TESTSERIAL01" });
    }
  });

  it("does not replace the owner's own in the copy, when the next update follows", () => {
    const serial = [...brought.values()][0];
    store.clear();
    rememberIdentity(headset("My Max", "TESTSERIAL01", "V152.6.20.125"));
    const after = headset("AirPods Max", serial, "V152.6.20.125");
    loadIdentity(after);
    rememberIdentity(after);
    const again = headset("AirPods Max", serial, "V152.6.20.126");
    expect(identityDrift(loadIdentity(again), "AirPods Max", serial)).toEqual({ name: "My Max", serial: "TESTSERIAL01" });
  });
});
