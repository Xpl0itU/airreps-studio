/**
 * Boot-region dump (Lab tab's dedicated button) — proof that it does
 * exactly what its label says:
 *
 *   - `dumpBootRegion` (the handler the button calls) issues ONLY
 *     STORAGE_PAGE_READ (0x0403) requests — no program, no erase, nothing
 *     else — recorded verbatim off the wire by a tap transport.
 *   - The reads cover flash phys [0, 0x14000) exactly: first read at
 *     address 0, contiguous 256-byte pages, last page at 0x13F00, total
 *     exactly 0x14000 bytes, no read outside the range.
 *   - The returned bytes match, byte-for-byte, an address-derived pattern
 *     seeded into the virtual device's flash through the device's own
 *     erase/program protocol path (so the check runs against the same
 *     flash model a real dump exercises).
 *   - The WIRE layout of every 0x0403 response is pinned byte-for-byte:
 *     real hardware returns an 8-byte header — [status, storageType,
 *     pageCount, addr(4 LE), 0x00, data(256)] — not the 7-byte header
 *     this library and the virtual device originally modelled together
 *     (the shared mistake hid the defect from the round-trip; see
 *     docs/boot-region-dossier.md §2.5). The raw response frames are
 *     asserted header-included, so a regression on EITHER side (parser
 *     or device model) fails loudly instead of cancelling out.
 */
import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import {
  RACE_CMD,
  RACE_TYPE_INDICATION,
  RACE_TYPE_RESPONSE,
  RaceClient,
  RaceStreamParser,
  buildRaceFrame,
  type ByteTransport,
  type PeerDestination,
} from "./race";
import { crc8Airoha } from "./race";
import {
  BOOT_REGION_FILE_NAME,
  buildDualCupDumpFilename,
  DUMP_PRESETS_AB1562F,
  FlashDumpError,
  getDumpPresetsForDevice,
  MAX_CUSTOM_DUMP_END,
  parseCustomDumpRange,
  planDualCupDump,
  RACE_STORAGE_READ_PAGE,
  BOOT_REGION_LENGTH,
  BOOT_REGION_START_ADDR,
  EVIDENCE_BUNDLE_FILE_NAME,
  EVIDENCE_MANIFEST_FILE_NAME,
  NVDM_AREA_FILE_NAME,
  NVDM_AREA_LENGTH,
  NVDM_AREA_START_ADDR,
  NVDM_AREA0_FILE_NAME,
  NVDM_AREA0_LENGTH,
  NVDM_AREA0_START_ADDR,
  SECURITY_REGISTERS_FILE_NAME,
  classifyFirmwareVariant,
  dumpBootRegion,
  dumpEmulatorEvidence,
  dumpFlashRegion,
  dumpNvdmArea,
  dumpNvdmArea0,
  type DumpProgress,
  type EvidenceManifest,
} from "./dumper";
import { readZip } from "./zipStore";
import { VirtualTbDevice } from "../../emulator/virtualDevice";

/** ByteTransport wrapper that records every chunk verbatim, both ways. */
class TapTransport implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name = "tap";
  readonly tx: Uint8Array[] = [];
  readonly rx: Uint8Array[] = [];
  constructor(private readonly inner: VirtualTbDevice) {}
  get connected() {
    return this.inner.connected;
  }
  onData(cb: (c: Uint8Array) => void) {
    return this.inner.onData((c) => {
      this.rx.push(c.slice());
      cb(c);
    });
  }
  onDisconnect(cb: () => void) {
    return this.inner.onDisconnect(cb);
  }
  async write(data: Uint8Array): Promise<void> {
    this.tx.push(data.slice());
    return this.inner.write(data);
  }
  async close(): Promise<void> {
    return this.inner.close();
  }
}

/** Recognisable address-derived pattern: every byte is a function of its address. */
const patternByte = (addr: number): number =>
  (addr * 7 + (addr >> 8) * 13 + 0x3c) & 0xff;

function bootRegionPattern(): Uint8Array {
  const out = new Uint8Array(BOOT_REGION_LENGTH);
  for (let a = 0; a < out.length; a++) out[a] = patternByte(a);
  return out;
}

/**
 * Seed `bytes` into the device's flash at [0, bytes.length) using only the
 * real protocol path a FOTA would use: STORAGE_DUAL_ERASE per 4 KB sector,
 * then STORAGE_PAGE_PROGRAM per 256-byte page (CRC-8 checked by the device).
 */
async function seedFlash(device: VirtualTbDevice, bytes: Uint8Array): Promise<void> {
  return seedFlashAt(device, 0, bytes);
}

/** As {@link seedFlash}, but at an absolute flash base address. */
async function seedFlashAt(device: VirtualTbDevice, baseAddr: number, bytes: Uint8Array): Promise<void> {
  const race = new RaceClient(device);
  for (let off = 0; off < bytes.length; off += 4096) {
    const payload = new Uint8Array(18);
    const dv = new DataView(payload.buffer);
    payload[0] = 0; // storage type
    dv.setUint32(1, 4096, true); // agent erase length
    dv.setUint32(5, baseAddr + off, true); // agent sector address
    payload[9] = 0;
    dv.setUint32(10, 0, true); // partner: erase nothing
    dv.setUint32(14, 0, true);
    await race.request(
      buildRaceFrame(RACE_CMD.STORAGE_DUAL_ERASE, payload),
      (f) => f.cmd === RACE_CMD.STORAGE_DUAL_ERASE && f.type === RACE_TYPE_INDICATION,
      5000,
    );
  }
  for (let off = 0; off < bytes.length; off += 256) {
    const addr = baseAddr + off;
    const data = bytes.subarray(off, off + 256);
    const payload = new Uint8Array(2 + 261);
    const dv = new DataView(payload.buffer);
    payload[0] = 0; // storage type
    payload[1] = 1; // one page
    payload[2] = crc8Airoha(data);
    dv.setUint32(3, addr, true);
    payload.set(data, 7);
    const resp = await race.request(
      buildRaceFrame(RACE_CMD.STORAGE_PAGE_PROGRAM, payload),
      (f) => f.cmd === RACE_CMD.STORAGE_PAGE_PROGRAM && f.type === RACE_TYPE_RESPONSE,
      5000,
    );
    expect(resp.payload[0]).toBe(0); // program status OK
  }
}

describe("boot region constants", () => {
  it("pin the region to flash phys [0, 0x14000) and the self-describing file name", () => {
    expect(BOOT_REGION_START_ADDR).toBe(0x00000000);
    expect(BOOT_REGION_LENGTH).toBe(0x00014000);
    expect(BOOT_REGION_FILE_NAME).toBe("flash-boot-region_0x00000-0x14000.bin");
  });
});

describe("dumpBootRegion — the Lab tab boot-region button's handler", () => {
  it(
    "reads exactly [0, 0x14000) with read commands only, returning the seeded bytes verbatim",
    async () => {
      const expected = bootRegionPattern();
      const device = new VirtualTbDevice();
      await seedFlash(device, expected);
      // Sanity: the pattern really landed in the device's flash model.
      expect(device.readFlash(0, 0, BOOT_REGION_LENGTH)).toEqual(expected);

      const tap = new TapTransport(device);
      const race = new RaceClient(tap);
      const progress: DumpProgress[] = [];
      const out = await dumpBootRegion(race, {
        onProgress: (p) => progress.push(p),
      });

      // Decode every host→device frame the handler emitted.
      const parser = new RaceStreamParser();
      const frames = tap.tx.flatMap((chunk) => parser.feed(chunk));

      // (2) Read-only: every single frame is a STORAGE_PAGE_READ — so no
      // program (0x0402), erase (0x0432), or any other command was issued.
      expect(frames.length).toBe(BOOT_REGION_LENGTH / 256);
      for (const f of frames) {
        expect(f.cmd).toBe(RACE_CMD.STORAGE_PAGE_READ);
        expect(f.cmd).not.toBe(RACE_CMD.STORAGE_PAGE_PROGRAM);
        expect(f.cmd).not.toBe(RACE_CMD.STORAGE_DUAL_ERASE);
      }

      // (1) Exact coverage of [0, 0x14000): first read at 0, one page per
      // request, contiguous, last page at 0x13F00 (final byte 0x13FFF),
      // and — by construction of this list — no read outside the range.
      const addrs = frames.map((f) => {
        expect(f.payload[0]).toBe(0); // storage type 0
        expect(f.payload[1]).toBe(1); // exactly one page per request
        return new DataView(f.payload.buffer, f.payload.byteOffset).getUint32(2, true);
      });
      expect(addrs[0]).toBe(0);
      expect(addrs[addrs.length - 1]).toBe(BOOT_REGION_LENGTH - 256);
      for (let i = 1; i < addrs.length; i++) {
        expect(addrs[i]).toBe(addrs[i - 1] + 256);
      }
      expect(Math.min(...addrs)).toBeGreaterThanOrEqual(0);
      expect(Math.max(...addrs) + 256).toBe(BOOT_REGION_LENGTH);

      // (2b) The wire layout of every response, header included — this is
      // the pin the old round-trip could not provide. Real hardware's
      // 0x0403 response payload is 264 bytes: [status(1), storageType(1),
      // pageCount(1), addr(4 LE), 0x00, data(256)]. A device model that
      // regresses to the old 7-byte header fails here even if the parser
      // were changed back to match it.
      const rxParser = new RaceStreamParser();
      const rxFrames = tap.rx.flatMap((chunk) => rxParser.feed(chunk));
      const responses = rxFrames.filter(
        (f) =>
          f.cmd === RACE_CMD.STORAGE_PAGE_READ &&
          f.type === RACE_TYPE_RESPONSE,
      );
      expect(responses.length).toBe(BOOT_REGION_LENGTH / 256);
      for (let i = 0; i < responses.length; i++) {
        const f = responses[i];
        const addr = i * 256;
        // RACE frame envelope: head, response type, length = 2 + payload.
        expect(f.raw[0]).toBe(0x05);
        expect(f.raw[1]).toBe(RACE_TYPE_RESPONSE);
        expect(f.raw[2] | (f.raw[3] << 8)).toBe(2 + 264);
        expect(f.raw.length).toBe(6 + 264);
        // Header, byte by byte.
        expect(f.payload.length).toBe(264);
        expect(f.payload[0]).toBe(0); // status OK
        expect(f.payload[1]).toBe(0); // storage type echo
        expect(f.payload[2]).toBe(1); // one page
        expect(
          new DataView(
            f.payload.buffer,
            f.payload.byteOffset,
          ).getUint32(3, true),
        ).toBe(addr);
        expect(f.payload[7]).toBe(0x00); // the extra header byte hardware sends
        // Data starts at payload offset 8 — not 7.
        expect(f.payload.subarray(8)).toEqual(expected.subarray(addr, addr + 256));
      }

      // Progress reported the full region as the total.
      expect(progress[progress.length - 1].bytesTotal).toBe(BOOT_REGION_LENGTH);
      expect(progress[progress.length - 1].percent).toBe(100);

      // (3) The produced file: exactly 0x14000 bytes, byte-for-byte the
      // seeded pattern, first and last 16 bytes checked explicitly.
      expect(out.length).toBe(BOOT_REGION_LENGTH);
      expect(out).toEqual(expected);
      expect(Array.from(out.subarray(0, 16))).toEqual(
        Array.from(expected.subarray(0, 16)),
      );
      expect(Array.from(out.subarray(BOOT_REGION_LENGTH - 16))).toEqual(
        Array.from(expected.subarray(BOOT_REGION_LENGTH - 16)),
      );
      // Spot-check the pattern function itself at the boundaries.
      expect(out[0]).toBe(patternByte(0));
      expect(out[0x13fff]).toBe(patternByte(0x13fff));
    },
    60_000,
  );
});

/**
 * Minimal transport that answers STORAGE_PAGE_READ with hand-built frames
 * in a chosen header layout, serving `patternByte` flash content. It
 * shares no code with either device model, so it pins the PARSER side of
 * the wire format on its own.
 */
class StubReadTransport implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name = "stub-read";
  private readonly parser = new RaceStreamParser();
  private readonly dataCbs = new Set<(c: Uint8Array) => void>();
  private readonly discCbs = new Set<() => void>();
  constructor(private readonly headerLength: number) {}
  get connected() {
    return true;
  }
  onData(cb: (c: Uint8Array) => void) {
    this.dataCbs.add(cb);
    return () => this.dataCbs.delete(cb);
  }
  onDisconnect(cb: () => void) {
    this.discCbs.add(cb);
    return () => this.discCbs.delete(cb);
  }
  async write(data: Uint8Array): Promise<void> {
    for (const f of this.parser.feed(data)) {
      if (f.cmd !== RACE_CMD.STORAGE_PAGE_READ) continue;
      const addr = new DataView(
        f.payload.buffer,
        f.payload.byteOffset,
      ).getUint32(2, true);
      const payload = new Uint8Array(this.headerLength + 256);
      const dv = new DataView(payload.buffer);
      payload[0] = 0; // status OK
      payload[1] = f.payload[0]; // storage type echo
      payload[2] = 1; // one page
      dv.setUint32(3, addr, true);
      // payload[7] stays 0x00 when present: the extra header byte.
      for (let i = 0; i < 256; i++) {
        payload[this.headerLength + i] = patternByte(addr + i);
      }
      const frame = buildRaceFrame(
        RACE_CMD.STORAGE_PAGE_READ,
        payload,
        RACE_TYPE_RESPONSE,
      );
      queueMicrotask(() => {
        for (const cb of this.dataCbs) cb(frame);
      });
    }
  }
  async close(): Promise<void> {}
}

describe("NVDM area constants", () => {
  it("pin the area to flash phys [0x408000, 0x428000) and the self-describing file name", () => {
    expect(NVDM_AREA_START_ADDR).toBe(0x00408000);
    expect(NVDM_AREA_LENGTH).toBe(0x00020000);
    expect(NVDM_AREA_FILE_NAME).toBe("flash-nvdm-area_0x408000-0x428000.bin");
  });
});

function nvdmAreaPattern(): Uint8Array {
  const out = new Uint8Array(NVDM_AREA_LENGTH);
  for (let a = 0; a < out.length; a++) out[a] = patternByte(NVDM_AREA_START_ADDR + a);
  return out;
}

function nvdmArea0Pattern(): Uint8Array {
  const out = new Uint8Array(NVDM_AREA0_LENGTH);
  for (let a = 0; a < out.length; a++) out[a] = patternByte(NVDM_AREA0_START_ADDR + a);
  return out;
}

describe("dumpNvdmArea — the Lab tab NVDM-area button's handler", () => {
  it(
    "reads exactly [0x408000, 0x428000) with read commands only, returning the seeded bytes verbatim",
    async () => {
      const expected = nvdmAreaPattern();
      const device = new VirtualTbDevice();
      await seedFlashAt(device, NVDM_AREA_START_ADDR, expected);
      // Sanity: the pattern really landed in the device's flash model.
      expect(device.readFlash(0, NVDM_AREA_START_ADDR, NVDM_AREA_LENGTH)).toEqual(expected);

      const tap = new TapTransport(device);
      const race = new RaceClient(tap);
      const progress: DumpProgress[] = [];
      const out = await dumpNvdmArea(race, {
        onProgress: (p) => progress.push(p),
      });

      // Every host→device frame is a STORAGE_PAGE_READ — read-only,
      // exactly 512 of them (one per page of the 128 KB area).
      const parser = new RaceStreamParser();
      const frames = tap.tx.flatMap((chunk) => parser.feed(chunk));
      expect(frames.length).toBe(NVDM_AREA_LENGTH / 256);
      for (const f of frames) {
        expect(f.cmd).toBe(RACE_CMD.STORAGE_PAGE_READ);
        expect(f.cmd).not.toBe(RACE_CMD.STORAGE_PAGE_PROGRAM);
        expect(f.cmd).not.toBe(RACE_CMD.STORAGE_DUAL_ERASE);
      }

      // Exact coverage of [0x408000, 0x428000): first read at
      // 0x408000, contiguous, last page at 0x427F00, none outside.
      const addrs = frames.map((f) => {
        expect(f.payload[0]).toBe(0); // storage type 0
        expect(f.payload[1]).toBe(1); // exactly one page per request
        return new DataView(f.payload.buffer, f.payload.byteOffset).getUint32(2, true);
      });
      expect(addrs[0]).toBe(NVDM_AREA_START_ADDR);
      expect(addrs[addrs.length - 1]).toBe(NVDM_AREA_START_ADDR + NVDM_AREA_LENGTH - 256);
      for (let i = 1; i < addrs.length; i++) {
        expect(addrs[i]).toBe(addrs[i - 1] + 256);
      }
      expect(Math.min(...addrs)).toBe(NVDM_AREA_START_ADDR);
      expect(Math.max(...addrs) + 256).toBe(NVDM_AREA_START_ADDR + NVDM_AREA_LENGTH);

      // The wire layout of every response, header included — the
      // same hardware-true 8-byte header the boot-region test pins:
      // [status, storageType, pageCount, addr(4 LE), 0x00, data(256)].
      const rxParser = new RaceStreamParser();
      const rxFrames = tap.rx.flatMap((chunk) => rxParser.feed(chunk));
      const responses = rxFrames.filter(
        (f) =>
          f.cmd === RACE_CMD.STORAGE_PAGE_READ &&
          f.type === RACE_TYPE_RESPONSE,
      );
      expect(responses.length).toBe(NVDM_AREA_LENGTH / 256);
      for (let i = 0; i < responses.length; i++) {
        const f = responses[i];
        const addr = NVDM_AREA_START_ADDR + i * 256;
        expect(f.raw[0]).toBe(0x05);
        expect(f.raw[1]).toBe(RACE_TYPE_RESPONSE);
        expect(f.raw[2] | (f.raw[3] << 8)).toBe(2 + 264);
        expect(f.payload.length).toBe(264);
        expect(f.payload[0]).toBe(0); // status OK
        expect(f.payload[1]).toBe(0); // storage type echo
        expect(f.payload[2]).toBe(1); // one page
        expect(
          new DataView(
            f.payload.buffer,
            f.payload.byteOffset,
          ).getUint32(3, true),
        ).toBe(addr);
        expect(f.payload[7]).toBe(0x00); // the extra header byte hardware sends
        expect(f.payload.subarray(8)).toEqual(expected.subarray(i * 256, i * 256 + 256));
      }

      expect(progress[progress.length - 1].bytesTotal).toBe(NVDM_AREA_LENGTH);
      expect(progress[progress.length - 1].percent).toBe(100);

      // The produced file: exactly 0x20000 bytes, byte-for-byte the
      // seeded pattern.
      expect(out.length).toBe(NVDM_AREA_LENGTH);
      expect(out).toEqual(expected);
      expect(out[0]).toBe(patternByte(NVDM_AREA_START_ADDR));
      expect(out[NVDM_AREA_LENGTH - 1]).toBe(
        patternByte(NVDM_AREA_START_ADDR + NVDM_AREA_LENGTH - 1),
      );
    },
    120_000,
  );

  it("round-trips the virtual device's own seeded NVDM segment", async () => {
    const seed = nvdmAreaPattern();
    const device = new VirtualTbDevice({ nvdmArea: seed });
    // The device model itself presents the seed at 0x408000…
    expect(device.readFlash(0, NVDM_AREA_START_ADDR, NVDM_AREA_LENGTH)).toEqual(seed);
    // …and the dump returns exactly those bytes.
    const race = new RaceClient(device);
    const out = await dumpNvdmArea(race, { onProgress: () => {} });
    expect(out).toEqual(seed);
    await race.close();
  }, 120_000);

  it("rejects a wrong-length NVDM seed on the virtual device", () => {
    expect(() => new VirtualTbDevice({ nvdmArea: new Uint8Array(0x1000) })).toThrow(/0x20000/);
  });

  it("dumpNvdmArea0 round-trips the virtual device's seeded area 0 at [0x7F0000, 0x800000)", async () => {
    const seed0 = nvdmArea0Pattern();
    const device = new VirtualTbDevice({ nvdmArea0: seed0 });
    expect(device.readFlash(0, NVDM_AREA0_START_ADDR, NVDM_AREA0_LENGTH)).toEqual(seed0);
    const race = new RaceClient(device);
    const out = await dumpNvdmArea0(race, { onProgress: () => {} });
    expect(out.length).toBe(NVDM_AREA0_LENGTH);
    expect(out).toEqual(seed0);
    await race.close();
  }, 120_000);

  it("rejects a wrong-length NVDM area 0 seed on the virtual device", () => {
    expect(() => new VirtualTbDevice({ nvdmArea0: new Uint8Array(0x1000) })).toThrow(/0x10000/);
  });
});

describe("dumpFlashRegion — 0x0403 response wire layout", () => {
  it("parses the hardware-true 8-byte header: data begins at payload offset 8", async () => {
    const race = new RaceClient(new StubReadTransport(8));
    const out = await dumpFlashRegion(race, 0, 512, { onProgress: () => {} });
    expect(out.length).toBe(512);
    for (let a = 0; a < 512; a++) expect(out[a]).toBe(patternByte(a));
    await race.close();
  });

  it("rejects the old 7-byte header loudly instead of returning shifted pages", async () => {
    const race = new RaceClient(new StubReadTransport(7));
    await expect(
      dumpFlashRegion(race, 0, 256, { onProgress: () => {} }),
    ).rejects.toThrow(/refused to read this part/);
    await race.close();
  });
});

describe("classifyFirmwareVariant — the manifest's documented rule", () => {
  it("classifies from the reported version string, never guessing", () => {
    expect(classifyFirmwareVariant(null)).toBe("unknown");
    expect(classifyFirmwareVariant("")).toBe("unknown");
    expect(classifyFirmwareVariant("V310.1.865.10")).toBe("stock");
    expect(classifyFirmwareVariant("V310.1.865.10.ULTRA.v1.5.0")).toBe("ultra");
    expect(classifyFirmwareVariant("V310.1.705.59.ULTRA")).toBe("ultra");
    expect(classifyFirmwareVariant("V310.1.865.10.CUSTOM.v2")).toBe("custom");
    expect(classifyFirmwareVariant("V310.1.865.10.PATCH")).toBe("other");
    expect(classifyFirmwareVariant("V310.1.865.10.ARCADE")).toBe("other");
  });
});

async function sha256Hex(bytes: Uint8Array): Promise<string> {
  const digest = await crypto.subtle.digest("SHA-256", bytes as BufferSource);
  return Array.from(new Uint8Array(digest), (b) => b.toString(16).padStart(2, "0")).join("");
}

describe("dumpEmulatorEvidence — the Lab tab evidence-bundle button's handler", () => {
  it(
    "produces one bundle: both seeded NVDM areas byte-faithful + a manifest with the stock identity and the honest no-route register leg",
    async () => {
      const seed = nvdmAreaPattern();
      const seed0 = nvdmArea0Pattern();
      const device = new VirtualTbDevice({ nvdmArea: seed, nvdmArea0: seed0 });
      const tap = new TapTransport(device);
      const race = new RaceClient(tap);
      const progress: DumpProgress[] = [];
      const result = await dumpEmulatorEvidence(race, {
        onProgress: (p) => progress.push(p),
      });

      expect(result.fileName).toBe(EVIDENCE_BUNDLE_FILE_NAME);
      expect(result.securityRegisters).toBeNull();
      expect(result.nvdmArea).toEqual(seed);
      expect(result.nvdmArea0).toEqual(seed0);

      // Read-only on the wire: the identity read (NVKEY_READ of FC06)
      // and both NVDM areas' page reads — nothing else, in particular
      // no program or erase command.
      const parser = new RaceStreamParser();
      const frames = tap.tx.flatMap((chunk) => parser.feed(chunk));
      const cmds = frames.map((f) => f.cmd);
      expect(cmds.filter((c) => c === RACE_CMD.NVKEY_READ).length).toBe(1);
      const pageFrames = frames.filter((c) => c.cmd === RACE_CMD.STORAGE_PAGE_READ);
      expect(pageFrames.length).toBe((NVDM_AREA_LENGTH + NVDM_AREA0_LENGTH) / 256);
      for (const c of cmds) {
        expect([RACE_CMD.NVKEY_READ, RACE_CMD.STORAGE_PAGE_READ]).toContain(c);
      }
      const idFrame = frames.find((f) => f.cmd === RACE_CMD.NVKEY_READ)!;
      expect(idFrame.payload[0] | (idFrame.payload[1] << 8)).toBe(0xfc06);

      // The page reads cover exactly the two areas, in order, with
      // absolute addresses: area 1 [0x408000, 0x428000) first, then
      // area 0 [0x7F0000, 0x800000) — the 0x0403 request carries the
      // uint32 address, so nothing is renumbered at the boundary.
      const addrs = pageFrames.map((f) =>
        new DataView(f.payload.buffer, f.payload.byteOffset).getUint32(2, true),
      );
      const expectedAddrs = [
        ...Array.from({ length: NVDM_AREA_LENGTH / 256 }, (_, i) => NVDM_AREA_START_ADDR + i * 256),
        ...Array.from({ length: NVDM_AREA0_LENGTH / 256 }, (_, i) => NVDM_AREA0_START_ADDR + i * 256),
      ];
      expect(addrs).toEqual(expectedAddrs);

      // The bundle itself: exactly the two NVDM entries (under their
      // file names, byte-faithful) and the manifest — no register entry.
      const entries = readZip(result.bundle);
      expect([...entries.keys()]).toEqual([
        NVDM_AREA_FILE_NAME,
        NVDM_AREA0_FILE_NAME,
        EVIDENCE_MANIFEST_FILE_NAME,
      ]);
      expect(entries.get(NVDM_AREA_FILE_NAME)).toEqual(seed);
      expect(entries.get(NVDM_AREA0_FILE_NAME)).toEqual(seed0);

      const manifest = JSON.parse(
        new TextDecoder().decode(entries.get(EVIDENCE_MANIFEST_FILE_NAME)!),
      ) as EvidenceManifest;
      expect(manifest).toEqual(result.manifest);
      expect(manifest.format).toBe("airreps-emulator-evidence-v1");
      expect(Number.isNaN(Date.parse(manifest.createdAt))).toBe(false);
      expect(manifest.firmware.reportedVersion).toBe("V310.1.865.10");
      expect(manifest.firmware.variant).toBe("stock");
      expect(manifest.legs.nvdmArea.status).toBe("ok");
      expect(manifest.legs.nvdmArea.file).toBe(NVDM_AREA_FILE_NAME);
      expect(manifest.legs.nvdmArea.startAddr).toBe(NVDM_AREA_START_ADDR);
      expect(manifest.legs.nvdmArea.length).toBe(NVDM_AREA_LENGTH);
      expect(manifest.legs.nvdmArea.sha256).toBe(await sha256Hex(seed));
      expect(manifest.legs.nvdmArea0).toEqual({
        status: "ok",
        file: NVDM_AREA0_FILE_NAME,
        startAddr: NVDM_AREA0_START_ADDR,
        length: NVDM_AREA0_LENGTH,
        sha256: await sha256Hex(seed0),
      });
      // The register leg: the precise no-route record, not an error
      // and not fabricated bytes.
      expect(manifest.legs.securityRegisters.status).toBe("no-host-route");
      expect(manifest.legs.securityRegisters.obtained).toBe(false);
      expect(manifest.legs.securityRegisters.file).toBeNull();
      expect(manifest.legs.securityRegisters.sha256).toBeNull();
      expect(manifest.legs.securityRegisters.detail).toContain("No host route");
      expect(entries.has(SECURITY_REGISTERS_FILE_NAME)).toBe(false);

      expect(progress[progress.length - 1].percent).toBe(100);
      await race.close();
    },
    60_000,
  );

  it(
    "records an ULTRA-reported identity verbatim, classifies it ultra, and still dumps the NVDM area byte-faithfully",
    async () => {
      const seed = nvdmAreaPattern();
      const device = new VirtualTbDevice({
        version: "V310.1.865.10.ULTRA.v1.5.0",
        nvdmArea: seed,
      });
      const race = new RaceClient(device);
      const result = await dumpEmulatorEvidence(race, { onProgress: () => {} });
      expect(result.manifest.firmware.reportedVersion).toBe("V310.1.865.10.ULTRA.v1.5.0");
      expect(result.manifest.firmware.variant).toBe("ultra");
      const entries = readZip(result.bundle);
      expect(entries.get(NVDM_AREA_FILE_NAME)).toEqual(seed);
      expect(result.manifest.legs.nvdmArea.sha256).toBe(await sha256Hex(seed));
      await race.close();
    },
    60_000,
  );

  it(
    "classifies a CUSTOM-reported identity as custom",
    async () => {
      const device = new VirtualTbDevice({
        version: "V310.1.865.10.CUSTOM.v2",
        nvdmArea: nvdmAreaPattern(),
      });
      const race = new RaceClient(device);
      const result = await dumpEmulatorEvidence(race, { onProgress: () => {} });
      expect(result.manifest.firmware.reportedVersion).toBe("V310.1.865.10.CUSTOM.v2");
      expect(result.manifest.firmware.variant).toBe("custom");
      await race.close();
    },
    60_000,
  );

  it(
    "falls back to the caller's connect-time identity when the fresh FC06 read yields nothing",
    async () => {
      // StubReadTransport answers page reads only; the NVKEY_READ is
      // never answered, so the identity read times out (bounded by
      // identityTimeoutMs) and the hint must be used instead.
      const race = new RaceClient(new StubReadTransport(8));
      const result = await dumpEmulatorEvidence(race, {
        identity: { firmwareVersion: "V310.1.705.59", sdkVersion: "sdk-x", buildInfo: ["b1"] },
        identityTimeoutMs: 50,
        onProgress: () => {},
      });
      expect(result.manifest.firmware.reportedVersion).toBe("V310.1.705.59");
      expect(result.manifest.firmware.variant).toBe("stock");
      expect(result.manifest.firmware.sdkVersion).toBe("sdk-x");
      expect(result.manifest.firmware.buildInfo).toEqual(["b1"]);
      expect(result.manifest.legs.nvdmArea.status).toBe("ok");
      await race.close();
    },
    60_000,
  );
});

/** Minimal in-memory transport for scripting wire-level RACE direct & relay replies. */
class ScriptedTransport implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name = "scripted";
  readonly sent: Uint8Array[] = [];
  private dataCbs = new Set<(chunk: Uint8Array) => void>();
  private discCbs = new Set<() => void>();
  connected = true;

  onData(cb: (chunk: Uint8Array) => void) {
    this.dataCbs.add(cb);
    return () => this.dataCbs.delete(cb);
  }
  onDisconnect(cb: () => void) {
    this.discCbs.add(cb);
    return () => this.discCbs.delete(cb);
  }
  async write(data: Uint8Array) {
    this.sent.push(new Uint8Array(data));
  }
  async close() {
    this.connected = false;
    for (const cb of this.discCbs) cb();
  }
  deliver(frame: Uint8Array) {
    for (const cb of this.dataCbs) cb(frame);
  }
}

const flush = async () => {
  for (let i = 0; i < 6; i++) await Promise.resolve();
};

/** Build a hardware-true 0x0403 reply: [status, storage, meta0, meta1, addrLE(4), data(256*pages)]. */
function pageFrame(
  addr: number,
  fillByte: number,
  options: { storage?: number; pages?: number; status?: number; meta?: [number, number] } = {},
): Uint8Array {
  const storage = options.storage ?? 0;
  const pages = options.pages ?? 1;
  const status = options.status ?? 0;
  const [m0, m1] = options.meta ?? [0x00, 0xea];
  const payload = new Uint8Array(8 + 256 * pages);
  payload.set([status, storage, m0, m1]);
  new DataView(payload.buffer).setUint32(4, addr, true);
  payload.fill(fillByte, 8);
  return buildRaceFrame(RACE_STORAGE_READ_PAGE, payload, RACE_TYPE_RESPONSE);
}

/** Wrap an inner RACE frame as a relayed partner indication (`0x0D01`). */
function relayedFrame(peer: PeerDestination, innerFrame: Uint8Array): Uint8Array {
  const out = new Uint8Array(2 + innerFrame.length);
  out[0] = peer.type & 0xff;
  out[1] = peer.id & 0xff;
  out.set(innerFrame, 2);
  return buildRaceFrame(RACE_CMD.RELAY_PASS_TO_DST, out, RACE_TYPE_INDICATION);
}

describe("firmware dumper", () => {
  beforeEach(() => {
    vi.useFakeTimers();
  });
  afterEach(() => {
    vi.useRealTimers();
  });

  it("selects the 4 MB preset for H25", () => {
    const presets = getDumpPresetsForDevice(
      "H25_cc ultra max AB1562AE",
      "V310.6.25.13",
    );
    expect(presets.find((p) => p.id === "full-4mb")?.length).toBe(0x400000);
  });

  it("reads the agent chip directly and ignores stale/wrong replies including relayed partner pages", async () => {
    const transport = new ScriptedTransport();
    const race = new RaceClient(transport);
    const partnerPeer: PeerDestination = { type: 5, id: 6 };
    const progress: number[] = [];

    const dump = dumpFlashRegion(race, 0x1000, 512, {
      onProgress: (p) => progress.push(p.percent),
    });

    await flush();
    // Stale page from partner cup over relay, wrong address, wrong storage, wrong length
    transport.deliver(relayedFrame(partnerPeer, pageFrame(0x1000, 0xaa)));
    transport.deliver(pageFrame(0x0f00, 0xbb));
    transport.deliver(pageFrame(0x1000, 0xcc, { storage: 1 }));
    transport.deliver(pageFrame(0x1000, 0xdd, { pages: 2 }));
    // Matching first page
    transport.deliver(pageFrame(0x1000, 0x11, { meta: [0x01, 0x00] }));

    await flush();
    // Duplicate of first page before second page arrives
    transport.deliver(pageFrame(0x1000, 0xee));
    transport.deliver(pageFrame(0x1100, 0x22, { meta: [0x00, 0xc7] }));

    const out = await dump;
    expect(out).toEqual(new Uint8Array(512).fill(0x11, 0, 256).fill(0x22, 256));
    expect(transport.sent).toHaveLength(2);
    expect(progress.at(-1)).toBe(100);
    await race.close();
  });

  it("reads the partner chip via 0x0D01 relay and rejects stale pages from the agent, another peer, or wrong address/storage/length", async () => {
    const transport = new ScriptedTransport();
    const race = new RaceClient(transport);
    const partnerPeer: PeerDestination = { type: 5, id: 6 };
    const otherPeer: PeerDestination = { type: 5, id: 9 };

    const dump = dumpFlashRegion(race, 0x2000, 512, {
      peer: partnerPeer,
      onProgress: () => {},
    });

    await flush();
    // Stale direct reply from the agent cup for the same address
    transport.deliver(pageFrame(0x2000, 0x99));
    // Stale relayed reply from a different peer destination
    transport.deliver(relayedFrame(otherPeer, pageFrame(0x2000, 0x88)));
    // Stale relayed replies from the right peer with wrong address, storage, or length
    transport.deliver(relayedFrame(partnerPeer, pageFrame(0x1f00, 0x77)));
    transport.deliver(relayedFrame(partnerPeer, pageFrame(0x2000, 0x66, { storage: 1 })));
    transport.deliver(relayedFrame(partnerPeer, pageFrame(0x2000, 0x55, { pages: 2 })));
    // Matching partner first page
    transport.deliver(relayedFrame(partnerPeer, pageFrame(0x2000, 0x33)));

    await flush();
    // Stale duplicate of 0x2000, stale direct reply for 0x2100, then matching partner second page
    transport.deliver(relayedFrame(partnerPeer, pageFrame(0x2000, 0xee)));
    transport.deliver(pageFrame(0x2100, 0xdd));
    transport.deliver(relayedFrame(partnerPeer, pageFrame(0x2100, 0x44)));

    const out = await dump;
    expect(out).toEqual(new Uint8Array(512).fill(0x33, 0, 256).fill(0x44, 256));
    expect(transport.sent).toHaveLength(2);
    await race.close();
  });

  it("reports a partner relay rejection without hanging", async () => {
    const transport = new ScriptedTransport();
    const race = new RaceClient(transport);
    const peer: PeerDestination = { type: 5, id: 6 };

    const dump = dumpFlashRegion(race, 0x2000, 256, {
      peer,
      onProgress: () => {},
    });
    await flush();
    transport.deliver(
      buildRaceFrame(RACE_CMD.RELAY_PASS_TO_DST, Uint8Array.of(0x01), RACE_TYPE_RESPONSE),
    );
    await expect(dump).rejects.toThrow(/Partner relay rejected/i);
    await race.close();
  });

  it("does not re-ask after an explicit partner relay rejection", async () => {
    const transport = new ScriptedTransport();
    const race = new RaceClient(transport);
    const peer: PeerDestination = { type: 5, id: 6 };

    const dump = dumpFlashRegion(race, 0x2000, 256, {
      peer,
      onProgress: () => {},
    });
    await flush();
    transport.deliver(
      buildRaceFrame(RACE_CMD.RELAY_PASS_TO_DST, Uint8Array.of(0x01), RACE_TYPE_RESPONSE),
    );
    await expect(dump).rejects.toThrow(/Partner relay rejected/i);
    // A refusal is an answer: the page was asked exactly once.
    expect(transport.sent).toHaveLength(1);
    await race.close();
  });

  it("re-asks a page whose read goes unanswered instead of failing the dump", async () => {
    const transport = new ScriptedTransport();
    const race = new RaceClient(transport);

    const dump = dumpFlashRegion(race, 0x1000, 256, {
      pageTimeoutMs: 1000,
      onProgress: () => {},
    });
    await flush();
    expect(transport.sent).toHaveLength(1);
    // The first read is never answered (a lost frame on a real link):
    // the page timeout fires and the same page is asked again.
    await vi.advanceTimersByTimeAsync(1000);
    await flush();
    expect(transport.sent).toHaveLength(2);
    transport.deliver(pageFrame(0x1000, 0x5a));
    await expect(dump).resolves.toEqual(new Uint8Array(256).fill(0x5a));
    await race.close();
  });

  it("surfaces a short non-zero status on both direct and relayed reads without copying data", async () => {
    const transport = new ScriptedTransport();
    const race = new RaceClient(transport);
    const peer: PeerDestination = { type: 5, id: 6 };

    const directDump = dumpFlashRegion(race, 0x400000, 256, { onProgress: () => {} });
    await flush();
    transport.deliver(
      buildRaceFrame(RACE_STORAGE_READ_PAGE, Uint8Array.of(0xfd), RACE_TYPE_RESPONSE),
    );
    await expect(directDump).rejects.toThrow(/0x400000.*0xFD.*4 MB/i);

    const partnerDump = dumpFlashRegion(race, 0x400000, 256, {
      peer,
      targetLabel: "right chip",
      onProgress: () => {},
    });
    await flush();
    transport.deliver(
      relayedFrame(
        peer,
        buildRaceFrame(RACE_STORAGE_READ_PAGE, Uint8Array.of(0xfd), RACE_TYPE_RESPONSE),
      ),
    );
    await expect(partnerDump).rejects.toThrow(/right chip.*0x400000.*0xFD.*4 MB/i);
    await race.close();
  });

  it("rejects with cancellation when aborted while the final page read is in flight", async () => {
    const transport = new ScriptedTransport();
    const race = new RaceClient(transport);
    const controller = new AbortController();

    const dump = dumpFlashRegion(race, 0x1000, 256, {
      signal: controller.signal,
      onProgress: () => {},
    });
    await flush();
    controller.abort();
    transport.deliver(pageFrame(0x1000, 0x55));

    await expect(dump).rejects.toThrow(/cancelled/i);
    await race.close();
  });
});

describe("dual-cup H25 dump planning and filenames", () => {
  const peer: PeerDestination = { type: 5, id: 6 };

  it("refuses to dump when the connected cup side is unknown", () => {
    expect(
      planDualCupDump({
        agentSide: null,
        partnerPeer: peer,
        dumpLeft: true,
        dumpRight: true,
      }),
    ).toEqual({ ok: false, reason: "unknown-side" });
  });

  it("refuses when no side is selected", () => {
    expect(
      planDualCupDump({
        agentSide: "left",
        partnerPeer: peer,
        dumpLeft: false,
        dumpRight: false,
      }),
    ).toEqual({ ok: false, reason: "no-selection" });
  });

  it("refuses when the partner side is selected without a linked partner, but allows dumping the connected cup alone", () => {
    expect(
      planDualCupDump({
        agentSide: "left",
        partnerPeer: null,
        dumpLeft: true,
        dumpRight: true,
      }),
    ).toEqual({ ok: false, reason: "missing-partner", missingSide: "right" });

    expect(
      planDualCupDump({
        agentSide: "left",
        partnerPeer: null,
        dumpLeft: false,
        dumpRight: true,
      }),
    ).toEqual({ ok: false, reason: "missing-partner", missingSide: "right" });

    expect(
      planDualCupDump({
        agentSide: "left",
        partnerPeer: null,
        dumpLeft: true,
        dumpRight: false,
      }),
    ).toEqual({
      ok: true,
      steps: [{ side: "left", isPartner: false }],
    });
  });

  it("maps agent directly and opposite side over relay for both left and right agents", () => {
    expect(
      planDualCupDump({
        agentSide: "left",
        partnerPeer: peer,
        dumpLeft: true,
        dumpRight: true,
      }),
    ).toEqual({
      ok: true,
      steps: [
        { side: "left", isPartner: false },
        { side: "right", isPartner: true, peer },
      ],
    });

    expect(
      planDualCupDump({
        agentSide: "right",
        partnerPeer: peer,
        dumpLeft: true,
        dumpRight: true,
      }),
    ).toEqual({
      ok: true,
      steps: [
        { side: "left", isPartner: true, peer },
        { side: "right", isPartner: false },
      ],
    });
  });

  it("formats FOTA-style side-aware dump filenames with a _dump marker", () => {
    expect(
      buildDualCupDumpFilename({
        fotaCompany: "H25_cc ultra max",
        fotaModule: "AB1562AE_H25",
        firmwareVersion: "V310.6.25.13",
        side: "left",
        presetId: "full-4mb",
      }),
    ).toBe("H25_cc ultra max_AB1562AE_V310.6.25.13_left_full-4mb_dump.bin");

    expect(
      buildDualCupDumpFilename({
        fotaCompany: null,
        fotaModule: null,
        firmwareVersion: null,
        side: "right",
        presetId: "nvdm-config",
      }),
    ).toBe("H25_AB1562AE_unknown_right_nvdm-config_dump.bin");
  });
});

describe("2 MiB AB1562F presets, custom dump range, and partial dump recovery", () => {
  it("selects 2 MiB presets for AB1562F / S52 devices instead of 4 MiB", () => {
    for (const [chip, ver] of [
      ["AB1562F_R", "130.6.52.128"],
      ["AB1562F", "130.6.52.29"],
      [undefined, "S52_cc pro"],
      [undefined, "V130.6.52.29"],
    ] as const) {
      const presets = getDumpPresetsForDevice(chip, ver);
      expect(presets).toBe(DUMP_PRESETS_AB1562F);
      expect(presets.find((p) => p.id === "full-2mb")?.length).toBe(0x00200000);
      expect(presets.find((p) => p.id === "rofs-chimes")).toMatchObject({
        startAddr: 0x001a6000,
        length: 0x0005a000,
      });
    }
    expect(getDumpPresetsForDevice("AB1562AE", "31.6.505.190").find((p) => p.id === "full-4mb")?.length).toBe(
      0x00400000,
    );
    expect(getDumpPresetsForDevice("AB1563E", "31.6.82.8").find((p) => p.id === "full-4mb")?.length).toBe(
      0x00400000,
    );
  });

  it("validates custom hex start address and length strictly (256-byte aligned, <= 16 MB)", () => {
    expect(parseCustomDumpRange("0x1A6000", "0x5A000")).toEqual({
      ok: true,
      startAddr: 0x1a6000,
      length: 0x5a000,
      pages: 0x5a0,
      endAddr: 0x200000,
    });
    expect(parseCustomDumpRange("1a6000", "100")).toEqual({
      ok: true,
      startAddr: 0x1a6000,
      length: 0x100,
      pages: 1,
      endAddr: 0x1a6100,
    });
    expect(parseCustomDumpRange("0x1A6001", "0x100")).toMatchObject({
      ok: false,
      text: { key: "flash.read.range.startStep" },
    });
    expect(parseCustomDumpRange("0x1A6000", "0x123").ok).toBe(false);
    expect(parseCustomDumpRange("0x1A6000", "0").ok).toBe(false);
    expect(parseCustomDumpRange("not-hex", "0x100").ok).toBe(false);
    expect(parseCustomDumpRange("0x000000", `0x${(MAX_CUSTOM_DUMP_END + 0x100).toString(16)}`).ok).toBe(false);
  });

  it("retains partialBytes in FlashDumpError when hitting a 2 MB flash boundary (0xFD at 0x200000)", async () => {
    const transport = new ScriptedTransport();
    const race = new RaceClient(transport);
    const dump = dumpFlashRegion(race, 0x001ffe00, 0x300, { onProgress: () => {} });

    await flush();
    transport.deliver(pageFrame(0x001ffe00, 0xfe));
    await flush();
    transport.deliver(pageFrame(0x001fff00, 0xff));
    await flush();
    transport.deliver(pageFrame(0x00200000, 0x00, { status: 0xfd }));

    let caught: unknown;
    try {
      await dump;
    } catch (e) {
      caught = e;
    }
    expect(caught).toBeInstanceOf(FlashDumpError);
    const err = caught as FlashDumpError;
    expect(err.message).toContain("reached end of 2 MB flash");
    expect(err.text).toEqual({ key: "flash.read.end", params: { size: "2 MB" } });
    expect(err.cancelled).toBe(false);
    expect(err.pagesRead).toBe(2);
    expect(err.pagesTotal).toBe(3);
    expect(err.failedAddr).toBe(0x00200000);
    expect(err.partialBytes?.length).toBe(512);
    expect(err.partialBytes?.[0]).toBe(0xfe);
    expect(err.partialBytes?.[256]).toBe(0xff);
  });

  it("retains partialBytes when cancelled mid-dump via AbortSignal", async () => {
    const controller = new AbortController();
    const transport = new ScriptedTransport();
    const race = new RaceClient(transport);
    const dump = dumpFlashRegion(race, 0, 0x400, {
      signal: controller.signal,
      onProgress: (p) => {
        if (p.pagesRead >= 1) controller.abort();
      },
    });

    await flush();
    transport.deliver(pageFrame(0x00000000, 0x5a));

    let caught: unknown;
    try {
      await dump;
    } catch (e) {
      caught = e;
    }
    expect(caught).toBeInstanceOf(FlashDumpError);
    const err = caught as FlashDumpError;
    expect(err.cancelled).toBe(true);
    expect(err.text?.key).toBe("flash.read.cancelled");
    expect(err.pagesRead).toBe(1);
    expect(err.partialBytes?.length).toBe(256);
    expect(err.partialBytes?.[0]).toBe(0x5a);
  });
});
