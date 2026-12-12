import { afterEach, describe, expect, it, vi } from "vitest";
import {
  EMULATOR_STORE_KEY,
  createEmulatorTransport,
  readEmulatorEnabled,
  selectConnectKind,
  writeEmulatorEnabled,
} from "./emulator";
import { RaceClient } from "./race";

/** Minimal in-memory localStorage behind the `window` global util.ts expects. */
function stubLocalStorage() {
  const map = new Map<string, string>();
  vi.stubGlobal("window", {
    localStorage: {
      getItem: (k: string) => map.get(k) ?? null,
      setItem: (k: string, v: string) => void map.set(k, v),
      removeItem: (k: string) => void map.delete(k),
    },
  });
  return map;
}

afterEach(() => {
  vi.unstubAllGlobals();
});

describe("emulator toggle persistence", () => {
  it("is OFF by default (nothing stored, or storage unavailable)", () => {
    stubLocalStorage();
    expect(readEmulatorEnabled()).toBe(false);
    vi.unstubAllGlobals();
    // No window at all (SSR/node): guarded storage reads as off.
    expect(readEmulatorEnabled()).toBe(false);
  });

  it("round-trips through localStorage under the studio key", () => {
    const map = stubLocalStorage();
    writeEmulatorEnabled(true);
    expect(map.get(EMULATOR_STORE_KEY)).toBe("1");
    expect(readEmulatorEnabled()).toBe(true);
    writeEmulatorEnabled(false);
    expect(map.get(EMULATOR_STORE_KEY)).toBe("0");
    expect(readEmulatorEnabled()).toBe(false);
  });

  it("treats any stored value other than '1' as off", () => {
    const map = stubLocalStorage();
    map.set(EMULATOR_STORE_KEY, "true");
    expect(readEmulatorEnabled()).toBe(false);
  });
});

describe("selectConnectKind", () => {
  it("uses the real transport when the emulator is off (default)", () => {
    expect(selectConnectKind("webserial", false)).toBe("webserial");
    expect(selectConnectKind("webbluetooth", false)).toBe("webbluetooth");
  });

  it("reroutes real connect requests to the emulator when on", () => {
    expect(selectConnectKind("webserial", true)).toBe("emulator");
    expect(selectConnectKind("webbluetooth", true)).toBe("emulator");
  });

  it("never reroutes the ?demo= QA flow", () => {
    expect(selectConnectKind("demo", true)).toBe("demo");
    expect(selectConnectKind("demo", false)).toBe("demo");
  });
});

describe("createEmulatorTransport", () => {
  it("returns a connected virtual TigerBuilder ByteTransport", () => {
    const t = createEmulatorTransport();
    expect(t.connected).toBe(true);
    expect(t.name).toContain("Virtual");
    expect(typeof t.write).toBe("function");
    expect(typeof t.onData).toBe("function");
    expect(typeof t.onDisconnect).toBe("function");
  });

  it("answers Studio's RaceClient like the emulator UI wiring does", async () => {
    const transport = createEmulatorTransport();
    const race = new RaceClient(transport);
    const version = await race.readNvkey(0xfc06);
    expect(version).not.toBeNull();
    expect(new TextDecoder().decode(version!)).toBe("V310.1.865.10");
    const name = await race.readNvkey(0xf203);
    expect(new TextDecoder().decode(name!)).toBe("AirPods Pro 3");
    await race.close();
    expect(transport.connected).toBe(false);
  });
});
