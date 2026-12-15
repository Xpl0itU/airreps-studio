/**
 * Emulator tests — Layer A (package parser, golden/binary-matched against the
 * original Studio parser on every bundled firmware), Layer B (virtual TB device:
 * RACE round-trip, NVKEY persistence, YFY settings, full FOTA via Studio's own
 * flashTwsFota), Layer C (loader/vector-table scaffold).
 */
import { describe, expect, it } from "vitest";
import * as fs from "node:fs";
import * as path from "node:path";
import {
  RACE_CMD, RaceClient, RaceStreamParser, buildRaceFrame, RACE_HEAD_FOTA,
} from "../src/lib/race";
import { parseFotaPackage, flashTwsFota, checkFotaProjectMatch } from "../src/lib/fota";
import { YfyDevice } from "../src/lib/yfy";
import { parseFotaPackageEmu, partitionTable } from "./fotaPackage";
import { VirtualTbDevice } from "./virtualDevice";
import { MemoryMap, StubCm4Core, UnimplementedExecution, decodeVectorTable } from "./cpu";

const FW_DIR = path.resolve(process.cwd(), "public", "firmware");
const load = (name: string) => new Uint8Array(fs.readFileSync(path.join(FW_DIR, name)));

const GOLDEN: Record<string, { version: string; cm4Sha: string; movers: Array<[number, number, number]> }> = {
  "V310.1.705.59_fota.bin": { version: "V310.1.705.59.CC", cm4Sha: "540a8375b143df90c20f73570c557b97065af79c15a837b00eda770687cd1afe", movers: [[0x1000, 0xa8000, 0x14000], [0xa9000, 0x195000, 0x1ca000], [0x23e000, 0x20000, 0x408000], [0x25e000, 0x32000, 0x46f000]] },
  "V310.1.705.59_ultra_fota.bin": { version: "V310.1.705.59.ULTRA.v1.5.0", cm4Sha: "9ee2c4efb55f0269c81ef31e15faa5b3a2e019127e40b119e9122167ab5e98da", movers: [[0x1000, 0xa8000, 0x14000], [0xa9000, 0x195000, 0x1ca000], [0x23e000, 0x20000, 0x408000], [0x25e000, 0x32000, 0x46f000]] },
  "V310.1.865.10_fota.bin": { version: "V310.1.865.10.CC", cm4Sha: "cc95be57057c00970c665756c29eb94c9d071a2f4734bdf1f289ededecb10f20", movers: [[0x1000, 0xa8000, 0x14000], [0xa9000, 0x19d000, 0x1ca000], [0x246000, 0x20000, 0x408000], [0x266000, 0x32000, 0x46f000]] },
  "V310.1.865.10_ultra_fota.bin": { version: "V310.1.865.10.ULTRA.v1.5.0", cm4Sha: "3b9599afaa52ee55b763e5a5cda70655aa6c5ebd516bb3c7a18e71ad71ac93f6", movers: [[0x1000, 0xa8000, 0x14000], [0xa9000, 0x19d000, 0x1ca000], [0x246000, 0x20000, 0x408000], [0x266000, 0x32000, 0x46f000]] },
  "V310.1.865.10_popup_patched_fota.bin": { version: "V310.1.865.10.PATCH", cm4Sha: "bb65f5cd0e0ed47b92d31c84538b4197b8f36dcd93b8029d7fc3ba495b78a381", movers: [[0x1000, 0xa8000, 0x14000], [0xa9000, 0x19d000, 0x1ca000], [0x246000, 0x20000, 0x408000], [0x266000, 0x32000, 0x46f000]] },
  "V310.1.865.10_arcade_fota.bin": { version: "V310.1.865.10.ARCADE", cm4Sha: "bb65f5cd0e0ed47b92d31c84538b4197b8f36dcd93b8029d7fc3ba495b78a381", movers: [[0x1000, 0xa8000, 0x14000], [0xa9000, 0x19d000, 0x1ca000], [0x246000, 0x20000, 0x408000], [0x266000, 0x32000, 0x46f000]] },
};

describe("Layer A — golden / binary-matched FOTA parser reimplementation", () => {
  for (const [name, golden] of Object.entries(GOLDEN)) {
    it(`matches the original parser byte-for-byte on ${name}`, async () => {
      const data = load(name);
      const emu = parseFotaPackageEmu(data);
      const orig = await parseFotaPackage(data);
      expect(emu.headerSha256).toBe(orig.headerSha256);
      expect(emu.computedSha256).toBe(orig.computedSha256);
      expect(emu.sha256Valid).toBe(true);
      expect(emu.version).toBe(golden.version);
      expect(emu.version).toBe(orig.version);
      expect(emu.targetChip).toBe("AB1571AM_Earbuds");
      expect(emu.targetBoard).toBe("earbuds_ref_design");
      expect(emu.compressionType).toBe(2);
      expect(emu.nvdmIncompatible).toBe(true);
      expect(emu.isAB1571Compatible).toBe(true);
      expect(emu.movers.map((m) => [m.srcOffset, m.length, m.dstAddress])).toEqual(golden.movers);
      expect(emu.movers).toEqual(orig.movers);
      expect(emu.regionShas).toEqual(orig.regionShas);
      expect(emu.regionShas[1]).toBe(golden.cm4Sha);
      expect(emu.payloadOffset).toBe(0x1000);
      expect(emu.payloadLength).toBe(data.length - 0x1000);
      const parts = partitionTable(emu);
      expect(parts.map((p) => p.name)).toEqual(["bootloader/fota-mover region", "CM4 application", "NVDM", "ROFS (chimes & voice prompts)"]);
      expect(parts[1].dstAddress).toBe(0x1ca000);
      expect(parts[1].unpackedOffset).toBe(0xa8000);
    });
  }

  it("rejects corrupt and wrong-chip packages like the original parser", async () => {
    const data = load("V310.1.865.10_fota.bin");
    const corrupt = data.slice(); corrupt[0x5000] ^= 0xff;
    expect(parseFotaPackageEmu(corrupt).sha256Valid).toBe(false);
    expect((await parseFotaPackage(corrupt)).sha256Valid).toBe(false);
    expect(() => parseFotaPackageEmu(new Uint8Array(100))).toThrow(/too small/i);
    // Cross-project guard (S865 package onto S705 device) — Studio's safety check.
    expect(checkFotaProjectMatch("V310.1.705.59", "V310.1.865.10").ok).toBe(false);
    expect(checkFotaProjectMatch("V310.1.865.10", "V310.1.865.10.ULTRA").ok).toBe(true);
  });
});

describe("Layer B — VirtualTbDevice (RACE endpoint)", () => {
  it("round-trips RACE frames, fragmented and with the 0x15 FOTA head", () => {
    const parser = new RaceStreamParser();
    const frame = buildRaceFrame(RACE_CMD.NVKEY_READ, new Uint8Array([0x06, 0xfc, 0xe8, 0x03]));
    let frames = parser.feed(new Uint8Array([0x00, 0x99])); // junk
    expect(frames).toEqual([]);
    for (const b of frame) frames = frames.concat(parser.feed(new Uint8Array([b])));
    expect(frames.length).toBe(1);
    expect(frames[0].cmd).toBe(RACE_CMD.NVKEY_READ);
    const fotaFrame = frame.slice(); fotaFrame[0] = RACE_HEAD_FOTA;
    const parsed = new RaceStreamParser().feed(fotaFrame);
    expect(parsed.length).toBe(1);
    expect(parsed[0].payload).toEqual(frame.subarray(6));
  });

  it("NVKEY write/read persists across a simulated reboot", async () => {
    const device = new VirtualTbDevice();
    const race = new RaceClient(device);
    expect(await race.writeNvkey(0xf300, new TextEncoder().encode("persist-me"))).toBe(true);
    const before = await race.readNvkey(0xf300);
    expect(new TextDecoder().decode(before!)).toBe("persist-me");
    await race.close(); // device reboots: link drops, state must survive
    device.reconnect();
    const race2 = new RaceClient(device);
    const after = await race2.readNvkey(0xf300);
    expect(new TextDecoder().decode(after!)).toBe("persist-me");
    expect(device.firmwareVersion).toBe("V310.1.865.10");
    await race2.close();
  });

  it("serves YFY handshake and ANC/EQ-relevant settings through Studio's YfyDevice", async () => {
    const device = new VirtualTbDevice();
    const race = new RaceClient(device);
    const yfy = new YfyDevice(race);
    const { info, settings } = await yfy.handshakeAndRead();
    expect(info.compatible).toBe(true);
    expect(info.firmwareVersion).toBe("V310.1.865.10");
    expect(info.serial).toBe("D499MQFGQ1");
    expect(settings.ancMode).toBe("anc");
    const updated = await yfy.setAncMode("transparency");
    expect(updated.ancMode).toBe("transparency");
    const again = await yfy.readSettings();
    expect(again?.ancMode).toBe("transparency");
    await race.close();
  });

  it("runs Studio's real flashTwsFota end-to-end and reboots into the new version", async () => {
    // Synthetic structurally-valid package (same construction as protocol.test.ts).
    const pkg = new Uint8Array(0x1200).fill(0xff);
    const dv = new DataView(pkg.buffer);
    let off = 0x100;
    dv.setUint16(off, 0x0011, true); dv.setUint16(off + 2, 10, true); pkg[off + 4] = 2; off += 14;
    const ver = new TextEncoder().encode("V310.1.865.10.PATCH");
    dv.setUint16(off, 0x0013, true); dv.setUint16(off + 2, ver.length, true); pkg.set(ver, off + 4); off += 4 + ver.length;
    const chip = new TextEncoder().encode("AB1571AM_Earbuds");
    dv.setUint16(off, 0x0020, true); dv.setUint16(off + 2, chip.length, true); pkg.set(chip, off + 4);
    pkg[0x1000] = 0x42; pkg[0x1100] = 0x99;
    pkg.set(new Uint8Array(await crypto.subtle.digest("SHA-256", pkg.slice(0x100))), 0);

    const device = new VirtualTbDevice();
    const race = new RaceClient(device);
    const stages: string[] = [];
    const { commit } = await flashTwsFota(race, pkg, 90, 90, { onProgress: (p) => stages.push(p.stage), expectedDeviceVersion: device.firmwareVersion });
    expect(stages).toContain("ready-to-commit");
    await commit();
    expect(stages).toContain("complete");
    // Commit rebooted the buds: link is down, version has changed.
    expect(device.connected).toBe(false);
    expect(device.firmwareVersion).toBe("V310.1.865.10.PATCH");
    device.reconnect();
    const race2 = new RaceClient(device);
    const fw = await race2.readNvkey(0xfc06);
    expect(new TextDecoder().decode(fw!)).toBe("V310.1.865.10.PATCH");
    await race2.close();
  }, 60_000);

  it("rejects a corrupt package in flashTwsFota preflight (SHA mismatch)", async () => {
    const pkg = load("V310.1.865.10_fota.bin").slice(0, 0x2000);
    pkg[0x1800] ^= 0xff; // payload damage -> header SHA no longer matches
    const device = new VirtualTbDevice();
    const race = new RaceClient(device);
    await expect(flashTwsFota(race, pkg, 90, 90, { onProgress: () => {} })).rejects.toThrow(/SHA-256/);
    await race.close();
  });
});

describe("Layer C — loader / stub CPU scaffold", () => {
  it("decodes an ARM vector table from a loaded CM4 image and refuses to fake execution", () => {
    const mem = new MemoryMap();
    const img = new Uint8Array(0x1000).fill(0xff);
    const dv = new DataView(img.buffer);
    dv.setUint32(0, 0x20008000, true); // initial SP in SRAM, 8-aligned
    dv.setUint32(4, 0x001ca001, true); // reset handler, Thumb bit set
    mem.load(0x001ca000, img);
    const vt = decodeVectorTable(mem, 0x001ca000);
    expect(vt.plausible).toBe(true);
    const cpu = new StubCm4Core();
    cpu.reset(mem, 0x001ca000);
    expect(cpu.sp).toBe(0x20008000);
    expect(cpu.pc).toBe(0x001ca000);
    expect(() => cpu.step()).toThrow(UnimplementedExecution);
  });
});
