/**
 * The minimal stored-ZIP writer/reader behind the emulator evidence
 * bundle: round-trip fidelity (including binary and empty entries),
 * the standard CRC-32 check value, and loud rejection of archives
 * outside the subset this project writes.
 */
import { describe, expect, it } from "vitest";
import { createZip, crc32, readZip } from "./zipStore";

describe("crc32", () => {
  it("matches the standard check value", () => {
    // The canonical CRC-32 check: crc32("123456789") = 0xCBF43926.
    expect(crc32(new TextEncoder().encode("123456789"))).toBe(0xcbf43926);
    expect(crc32(new Uint8Array(0))).toBe(0);
  });
});

describe("createZip / readZip", () => {
  it("round-trips stored entries byte-for-byte, in order", () => {
    const binary = new Uint8Array(1024);
    for (let i = 0; i < binary.length; i++) binary[i] = (i * 31 + 7) & 0xff;
    const zip = createZip([
      { name: "a.bin", data: binary },
      { name: "empty.bin", data: new Uint8Array(0) },
      { name: "manifest.json", data: new TextEncoder().encode('{"ok":true}') },
    ]);
    // ZIP local-header magic.
    expect(Array.from(zip.subarray(0, 4))).toEqual([0x50, 0x4b, 0x03, 0x04]);
    const entries = readZip(zip);
    expect([...entries.keys()]).toEqual(["a.bin", "empty.bin", "manifest.json"]);
    expect(entries.get("a.bin")).toEqual(binary);
    expect(entries.get("empty.bin")!.length).toBe(0);
    expect(new TextDecoder().decode(entries.get("manifest.json")!)).toBe('{"ok":true}');
  });

  it("rejects non-ZIP input and corrupted entries", () => {
    expect(() => readZip(new TextEncoder().encode("not a zip at all"))).toThrow(/not a ZIP/);
    const zip = createZip([{ name: "x.bin", data: new Uint8Array([1, 2, 3, 4]) }]);
    const corrupted = zip.slice();
    corrupted[corrupted.length - 30] ^= 0xff; // inside the stored data / directory area
    expect(() => readZip(corrupted)).toThrow();
  });
});
