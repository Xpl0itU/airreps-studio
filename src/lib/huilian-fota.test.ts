import { describe, expect, it } from "vitest";
import fs from "node:fs";
import path from "node:path";
import { HuilianClient, crc16Ccitt, crc8Maxim, normalizeHuilianProductMode } from "./huilian";
import { HuilianDemoTransport } from "./demo/huilian";
import {
  HUILIAN_MIN_BATTERY_PERCENT,
  HUILIAN_OTA_CMD,
  HUILIAN_OTA_SIDE,
  HuilianOtaStreamParser,
  buildDemoHuilianUpPackage,
  buildHuilianOtaChunkFrame,
  buildHuilianOtaControlFrame,
  buildHuilianOtaMetadataFrame,
  buildHuilianReadFlashFrame,
  checkHuilianOtaPreflight,
  checkHuilianSafetyGates,
  dumpHuilianFirmware,
  flashHuilianOta,
  isHuilianVersionDateOk,
  packHuilianOtaChunks,
  parseHuilianUpPackage,
  patchHuilianUpPartition,
  readHuilianFlashRange,
  readHuilianLivePartitionTable,
  type HuilianOtaProgress,
} from "./huilianFota";
import { saying } from "./testing/flashLines";
import { isCatalogEntryCompatible } from "./fota";
import type { Refusal } from "./flashText";
import { COMMUNITY_FIRMWARES } from "./models";

async function demoUpBytes(opts?: {
  version?: number;
  firmwareKb?: number;
}): Promise<Uint8Array> {
  const file = await buildDemoHuilianUpPackage(opts);
  return new Uint8Array(await file.arrayBuffer());
}

const keysOf = (pre: { refusals: Refusal[] }) => pre.refusals.map((r) => r.text.key);

describe("Huilian (StarFun) .up package parser & validator", () => {
  it("parses a valid .up image with partitions, CRC-16/CCITT, and SHA-256", async () => {
    const raw = await demoUpBytes({ version: 261212, firmwareKb: 4 });
    const pkg = await parseHuilianUpPackage(raw);

    expect(pkg.magic).toBe("CONFIG");
    expect(pkg.version).toBe("261212");
    expect(pkg.partitionCount).toBe(4);
    expect(pkg.partitions.map((p) => p.tag)).toEqual([
      "FIRM",
      "TONE",
      "EQ2P",
      "OTAP",
    ]);
    expect(pkg.indexPosition).toBe(0x3000);
    expect(pkg.indexLength).toBe(80);
    expect(pkg.firmwareLength).toBe(4096);
    // Padded to the smallest region that an update may announce: 0xD000 bytes from the index on.
    expect(pkg.transferRegionLength).toBe(0xd000);
    expect(pkg.dataRegionLength).toBe(0xd000 - 80);
    // 103 whole chunks, one shorter one and the trailing index chunk
    expect(pkg.chunkCount).toBe(105);
    expect(pkg.crc16Ccitt).toBe(crc16Ccitt(0xffff, pkg.withIndexBytes));
    expect(pkg.sha256).toMatch(/^[0-9a-f]{64}$/);
  });

  it("rejects truncated files, wrong magic headers, and corrupted partition tables", async () => {
    await expect(parseHuilianUpPackage(new Uint8Array(100))).rejects.toEqual(
      saying("flash.hl.notAnUpFile", "100 bytes"),
    );

    const badMagic = await demoUpBytes({ firmwareKb: 2 });
    badMagic.set(new TextEncoder().encode("AIROHA"), 0);
    await expect(parseHuilianUpPackage(badMagic)).rejects.toThrow(/CONFIG/i);

    // Corrupt partition count to 0
    const badCount = await demoUpBytes({ firmwareKb: 2 });
    const dv = new DataView(badCount.buffer);
    dv.setUint32(256 + 0x3000, 0, true);
    await expect(parseHuilianUpPackage(badCount)).rejects.toThrow(
      /partition count/i,
    );

    // Rename OTAP partition so it's missing
    const missingOtap = await demoUpBytes({ firmwareKb: 2 });
    missingOtap.set(new TextEncoder().encode("XXXX"), 256 + 0x3000 + 4 * 16);
    await expect(parseHuilianUpPackage(missingOtap)).rejects.toThrow(/OTAP/i);

    // Rename FIRM partition so it's missing
    const missingFirm = await demoUpBytes({ firmwareKb: 2 });
    missingFirm.set(new TextEncoder().encode("XXXX"), 256 + 0x3000 + 1 * 16);
    await expect(parseHuilianUpPackage(missingFirm)).rejects.toThrow(/FIRM/i);
  });
});

describe("Huilian 55 AA OTA wire framing & stream parser", () => {
  it("builds verified StarFun control, metadata, and chunk frames with CRC-8/MAXIM", async () => {
    const enter = buildHuilianOtaControlFrame(
      HUILIAN_OTA_CMD.ENTER,
      HUILIAN_OTA_SIDE.LEFT,
    );
    expect(Array.from(enter.subarray(0, 5))).toEqual([
      0x55, 0xaa, 0x80, 0x11, 0x00,
    ]);
    expect(enter[5]).toBe(crc8Maxim(enter.subarray(0, 5)));

    const meta = buildHuilianOtaMetadataFrame(
      0x1a2b,
      0x00010203,
      HUILIAN_OTA_SIDE.RIGHT,
    );
    expect(meta.length).toBe(14);
    expect(Array.from(meta.subarray(0, 5))).toEqual([
      0x55, 0xaa, 0x82, 0x22, 0x08,
    ]);
    const mdv = new DataView(meta.buffer);
    expect(mdv.getUint32(5, true)).toBe(0x1a2b);
    expect(mdv.getUint32(9, true)).toBe(0x00010203);
    expect(meta[13]).toBe(crc8Maxim(meta.subarray(0, 13)));

    const payload = new Uint8Array([1, 2, 3, 4, 5]);
    const chunk = buildHuilianOtaChunkFrame(0x3050, payload);
    expect(chunk.length).toBe(13 + 5 + 1);
    const cdv = new DataView(chunk.buffer);
    expect(chunk[0]).toBe(0x55);
    expect(chunk[1]).toBe(0xaa);
    expect(chunk[2]).toBe(0x83);
    expect(cdv.getUint16(3, true)).toBe(5 + 8);
    expect(cdv.getUint32(5, true)).toBe(0x3050);
    expect(cdv.getUint32(9, true)).toBe(5);
    expect(Array.from(chunk.subarray(13, 18))).toEqual([1, 2, 3, 4, 5]);
    expect(chunk[18]).toBe(crc8Maxim(chunk.subarray(0, 18)));
  });

  it("packs firmware chunks first and places the partition index table LAST", async () => {
    const raw = await demoUpBytes({ firmwareKb: 2 });
    const pkg = await parseHuilianUpPackage(raw);
    const chunks = packHuilianOtaChunks(pkg);

    expect(chunks.length).toBe(pkg.chunkCount);
    expect(chunks.slice(0, -1).every((c) => !c.isIndexChunk)).toBe(true);
    const last = chunks[chunks.length - 1];
    expect(last.isIndexChunk).toBe(true);
    expect(last.offset).toBe(pkg.indexPosition);
    expect(last.length).toBe(pkg.indexLength);
  });

  it("reassembles fragmented 55 AA responses and ignores 0xC0 frames", () => {
    const parser = new HuilianOtaStreamParser();
    const ack83 = new Uint8Array(15);
    ack83.set([0x55, 0xaa, 0x83, 0x11, 0x09, 0x00], 0);
    const dv = new DataView(ack83.buffer);
    dv.setUint32(6, 0x3050, true);
    dv.setUint32(10, 512, true);
    ack83[14] = crc8Maxim(ack83.subarray(0, 14));

    const noise = new Uint8Array([0xc0, 0x09, 0x03, 90, 90, 80]);
    expect(parser.feed(noise)).toEqual([]);
    expect(parser.feed(ack83.subarray(0, 5))).toEqual([]);
    const parsed = parser.feed(ack83.subarray(5));
    expect(parsed).toHaveLength(1);
    expect(parsed[0].cmd).toBe(0x83);
    expect(parsed[0].side).toBe(0x11);
    expect(parsed[0].status).toBe(0x00);
    expect(parsed[0].echoedOffset).toBe(0x3050);
    expect(parsed[0].echoedLength).toBe(512);
    expect(parsed[0].crcValid).toBe(true);
  });
});

describe("Huilian OTA preflight safety checks", () => {
  it("rejects low battery, disconnected bud, charging bud, single-bud status, and OTA unsupported", async () => {
    // Low battery (< 40%)
    {
      const t = new HuilianDemoTransport();
      t.setState(0x09, new Uint8Array([80, 35, 70])); // R=80, L=35
      const c = new HuilianClient(t);
      await c.handshakeAndRead();
      const pre = await checkHuilianOtaPreflight(c);
      expect(pre.ok).toBe(false);
      expect(keysOf(pre)).toEqual(["flash.batteryLow.both"]);
      const raw = await demoUpBytes({ firmwareKb: 1 });
      await expect(flashHuilianOta(c, raw)).rejects.toEqual(saying("flash.batteryLow.both", "L: 35%, R: 80%"));
      await c.close();
    }

    // Disconnected right bud (0xFF)
    {
      const t = new HuilianDemoTransport();
      t.setState(0x09, new Uint8Array([0xff, 88, 70]));
      const c = new HuilianClient(t);
      await c.handshakeAndRead();
      const pre = await checkHuilianOtaPreflight(c);
      expect(pre.ok).toBe(false);
      expect(pre.rightConnected).toBe(false);
      expect(keysOf(pre)).toEqual(["flash.hl.missing.right"]);
      await c.close();
    }

    // Charging bud (high bit 0x80 set)
    {
      const t = new HuilianDemoTransport();
      t.setState(0x09, new Uint8Array([0x80 | 85, 88, 70]));
      const c = new HuilianClient(t);
      await c.handshakeAndRead();
      const pre = await checkHuilianOtaPreflight(c);
      expect(pre.ok).toBe(false);
      expect(pre.rightCharging).toBe(true);
      expect(keysOf(pre)).toEqual(["flash.hl.inCase"]);
      await c.close();
    }

    // Single-bud mode (C012 = 0x02)
    {
      const t = new HuilianDemoTransport();
      t.setState(0x12, new Uint8Array([0x02]));
      const c = new HuilianClient(t);
      await c.handshakeAndRead();
      const pre = await checkHuilianOtaPreflight(c);
      expect(pre.ok).toBe(false);
      expect(pre.singleBudOnly).toBe(true);
      await c.close();
    }

    // OTA unsupported (C013 = 0x00)
    {
      const t = new HuilianDemoTransport();
      t.setState(0x13, new Uint8Array([0x00]));
      const c = new HuilianClient(t);
      await c.handshakeAndRead();
      const pre = await checkHuilianOtaPreflight(c);
      expect(pre.ok).toBe(false);
      expect(pre.otaSupported).toBe(false);
      const raw = await demoUpBytes({ firmwareKb: 1 });
      await expect(flashHuilianOta(c, raw)).rejects.toEqual(saying("flash.hl.noUpdates", "status 0x0"));
      await c.close();
    }

    // C013 = 0x03 (accepted by StarFun) + C012 = 0x01 (version mismatch warning allowed for recovery)
    {
      const t = new HuilianDemoTransport();
      t.setState(0x13, new Uint8Array([0x03]));
      t.setState(0x12, new Uint8Array([0x01]));
      const c = new HuilianClient(t);
      await c.handshakeAndRead();
      const pre = await checkHuilianOtaPreflight(c);
      expect(pre.ok).toBe(true);
      expect(pre.otaSupported).toBe(true);
      expect(pre.versionMismatch).toBe(true);
      await c.close();
    }
  });
});

describe("Huilian OTA full flash state machine", () => {
  it("completes full simulated flash, verifies on-bud CRC-16, and reboots", async () => {
    const t = new HuilianDemoTransport();
    t.otaSide = HUILIAN_OTA_SIDE.LEFT;
    const c = new HuilianClient(t);
    await c.handshakeAndRead();

    const raw = await demoUpBytes({ version: 261212, firmwareKb: 3 });
    const stages: HuilianOtaProgress["stage"][] = [];
    const res = await flashHuilianOta(c, raw, {
      onProgress: (p) => {
        if (stages[stages.length - 1] !== p.stage) stages.push(p.stage);
      },
    });

    expect(res.activeSide).toBe(HUILIAN_OTA_SIDE.LEFT);
    expect(res.earbud).toBe("left");
    expect(res.version).toBe("261212");
    expect(res.restart).toBe("acknowledged");
    expect(res.needsSecondBudPass).toBe(true);
    expect(stages).toEqual([
      "preflight",
      "enter-ota",
      "prepare",
      "metadata",
      "transfer",
      "verify",
      "reboot",
      "complete",
    ]);

    // Simulated bud updated its reported version to 261212
    const verResp = await c.sendHex("C005");
    const verStr = new TextDecoder()
      .decode(verResp.subarray(3, verResp.length - 1))
      .trim();
    expect(verStr).toBe("261212");

    // Verify dual-sync side 0x33 reports needsSecondBudPass = false
    t.otaSide = HUILIAN_OTA_SIDE.BOTH;
    const resBoth = await flashHuilianOta(c, raw);
    expect(resBoth.needsSecondBudPass).toBe(false);

    await c.close();
  });

  it("retries automatically on chunk echo mismatch and transient timeouts", async () => {
    const t = new HuilianDemoTransport();
    t.corruptNextChunkEchoCount = 2;
    t.dropNextOtaReplies = 1;
    const c = new HuilianClient(t);
    await c.handshakeAndRead();

    const raw = await demoUpBytes({ version: 261215, firmwareKb: 2 });
    const res = await flashHuilianOta(c, raw, {
      timeoutMs: 80,
      maxRetries: 6,
    });

    expect(res.version).toBe("261215");
    expect(res.restart).toBe("acknowledged");
    // 2 extra retries on chunk 0 echo mismatch + original writes
    expect(t.otaWrittenChunks.length).toBe(res.chunksSent + 2);
    await c.close();
  });

  it("reports multipoint rejection (status 0x03) and CRC-16 verification failure cleanly", async () => {
    // Multipoint active on 55 AA 80
    {
      const t = new HuilianDemoTransport();
      t.otaStatusOverride = { [HUILIAN_OTA_CMD.ENTER]: 0x03 };
      const c = new HuilianClient(t);
      await c.handshakeAndRead();
      const raw = await demoUpBytes({ firmwareKb: 1 });
      await expect(flashHuilianOta(c, raw)).rejects.toEqual(saying("flash.hl.otherDevice"));
      await c.close();
    }

    // On-bud CRC verification failure on 55 AA 84
    {
      const t = new HuilianDemoTransport();
      t.otaStatusOverride = { [HUILIAN_OTA_CMD.VERIFY]: 0x02 };
      const c = new HuilianClient(t);
      await c.handshakeAndRead();
      const raw = await demoUpBytes({ firmwareKb: 1 });
      await expect(flashHuilianOta(c, raw)).rejects.toEqual(
        saying("flash.hl.checkFailed.left", "status 0x2"),
      );
      await c.close();
    }
  });

  it("aborts cleanly via AbortSignal before writing the trailing index table", async () => {
    const t = new HuilianDemoTransport();
    const c = new HuilianClient(t);
    await c.handshakeAndRead();

    const raw = await demoUpBytes({ firmwareKb: 4 });
    const pkg = await parseHuilianUpPackage(raw);
    const ctrl = new AbortController();

    await expect(
      flashHuilianOta(c, pkg, {
        signal: ctrl.signal,
        onProgress: (p) => {
          if (p.stage === "transfer" && (p.chunksSent ?? 0) >= 2) {
            ctrl.abort();
          }
        },
      }),
    ).rejects.toEqual(saying("flash.hl.partway.left"));

    // Ensure the index table chunk (at indexPosition) was never written
    expect(
      t.otaWrittenChunks.some((ch) => ch.offset === pkg.indexPosition),
    ).toBe(false);
    await c.close();
  });
});

describe("Huilian brick-proof container CRC, safety gates, C0 83 reader & dumper", () => {
  it("detects bit-flips in CONFIG trailer/CRC, HLKJ header/boot, FIRM 48B bootstrap, and partitions", async () => {
    const clean = await demoUpBytes({ version: 261212, firmwareKb: 4 });
    const parsed = await parseHuilianUpPackage(clean);
    expect(parsed.chipId).toBe("SL6801");
    expect(parsed.productMode).toBe("H2S Ultra");
    expect(parsed.integrity.ok).toBe(true);
    expect(parsed.integrity.allPartitionCrcsValid).toBe(true);
    expect(parsed.integrity.configBodyCrcValid).toBe(true);
    expect(parsed.integrity.hlkjHeaderCrcValid).toBe(true);
    expect(parsed.integrity.hlkjBootCrcValid).toBe(true);
    expect(parsed.integrity.firmBoot4kCrcValid).toBe(true);
    expect(parsed.integrity.otapBoot4kCrcValid).toBe(true);

    // 1. Corrupt CONFIG trailer 0xFE
    const badTrailer = clean.slice();
    badTrailer[0xfe] ^= 0xff;
    await expect(parseHuilianUpPackage(badTrailer)).rejects.toThrow(/trailer/i);

    // 2. Corrupt HLKJ header byte (without updating HLKJ CRC)
    const badHlkjHdr = clean.slice();
    badHlkjHdr[256 + 0x08] ^= 0x01;
    await expect(parseHuilianUpPackage(badHlkjHdr)).rejects.toThrow(/HLKJ boot header CRC/i);

    // 3. Corrupt HLKJ bootloader payload byte
    const badHlkjBoot = clean.slice();
    badHlkjBoot[256 + 0x70] ^= 0x80;
    await expect(parseHuilianUpPackage(badHlkjBoot)).rejects.toThrow(/HLKJ bootloader CRC/i);

    // 4. Corrupt FIRM 48B bootstrap payload byte
    const badFirm48 = clean.slice();
    badFirm48[256 + parsed.firmwarePosition + 0x40] ^= 0x01;
    await expect(parseHuilianUpPackage(badFirm48)).rejects.toThrow(/FIRM 48-byte bootstrap CRC/i);

    // 5. Corrupt TONE partition byte
    const tonePart = parsed.partitions.find((p) => p.tag === "TONE")!;
    const badTone = clean.slice();
    badTone[256 + tonePart.offset + 10] ^= 0x55;
    await expect(parseHuilianUpPackage(badTone)).rejects.toThrow(/CRC-16 mismatch on TONE/i);

    // 6. Corrupt outer CONFIG@0x14 CRC only
    const badOuterCrc = clean.slice();
    badOuterCrc[0x14] ^= 0x01;
    await expect(parseHuilianUpPackage(badOuterCrc)).rejects.toThrow(/CONFIG CRC-16 mismatch/i);
  });

  it("enforces StarFun 50% battery floor and isVersionDateOk() date floor", async () => {
    expect(HUILIAN_MIN_BATTERY_PERCENT).toBe(50);
    // 45% must fail default 50% floor; 50% must pass
    {
      const t = new HuilianDemoTransport();
      t.setState(0x09, new Uint8Array([50, 45, 80]));
      const c = new HuilianClient(t);
      await c.handshakeAndRead();
      const pre = await checkHuilianOtaPreflight(c);
      expect(pre.ok).toBe(false);
      expect(pre.refusals[0].text).toEqual({
        key: "flash.batteryLow.both",
        params: { lowest: 45, needed: 50 },
      });
      t.setState(0x09, new Uint8Array([50, 50, 80]));
      const preOk = await checkHuilianOtaPreflight(c);
      expect(preOk.ok).toBe(true);
      await c.close();
    }

    // StarFun BtOtaHelper.isVersionDateOk()
    expect(isHuilianVersionDateOk("2312191611", "H2S Ultra")).toBe(true);
    expect(isHuilianVersionDateOk("2204090000", "H2S Ultra")).toBe(true);
    expect(isHuilianVersionDateOk("2204082359", "H2S Ultra")).toBe(false);
    expect(isHuilianVersionDateOk("2204112359", "A10")).toBe(false);
    expect(isHuilianVersionDateOk("2204120000", "A10")).toBe(true);
    expect(isHuilianVersionDateOk("2204100000", "A8")).toBe(true);
    expect(isHuilianVersionDateOk("", "H2S Ultra")).toBe(false);
    expect(isHuilianVersionDateOk("1.0.0", "H2S Ultra")).toBe(false);
  });

  it("reads flash via C0 83, parses live partition table, and dumps firmware cleanly", async () => {
    const cmd = buildHuilianReadFlashFrame(0x3000, 200);
    expect(cmd.length).toBe(20);
    expect(cmd[0]).toBe(0xc0);
    expect(cmd[1]).toBe(0x83);
    const cdv = new DataView(cmd.buffer);
    expect(cdv.getUint32(2, true)).toBe(0x3000);
    expect(cdv.getUint32(6, true)).toBe(200);

    const t = new HuilianDemoTransport();
    const pattern = new Uint8Array(256);
    for (let i = 0; i < pattern.length; i++) pattern[i] = (i * 7 + 13) & 0xff;
    t.setDemoFlashBytes(0x6000, pattern);

    const c = new HuilianClient(t);
    await c.handshakeAndRead();

    // Multi-chunk C0 83 range read
    const readBack = await readHuilianFlashRange(c, 0x6000, 256, {
      chunkSize: 100,
    });
    expect(readBack).toEqual(pattern);

    // Live partition table at 0x3000 (200 B)
    const table = await readHuilianLivePartitionTable(c);
    expect(table.partitionCount).toBe(5);
    expect(table.otap?.offset).toBe(0x1d2000);
    expect(table.psmp?.offset).toBe(0x1fc000);
    expect(table.flashSizeMb).toBe(2);

    // Partition-table dump
    const dumpPt = await dumpHuilianFirmware(c, {
      mode: "partition-table",
      chipModel: "377H3",
      productModel: "Pro 3 V7 HL",
      firmwareVersion: "261118",
    });
    expect(dumpPt.bytes.length).toBe((table.partitionCount + 1) * 16);
    expect(dumpPt.suggestedFileName).toMatch(/huilian_377h3_pro_3_v7_hl_261118_parttable\.bin/);
    expect(dumpPt.sha256).toMatch(/^[0-9a-f]{64}$/);

    // TONE + EQ2P dump
    const dumpToneEq = await dumpHuilianFirmware(c, {
      mode: "tone-eq",
      chipModel: "377H3",
      productModel: "Pro 3 V7 HL",
      firmwareVersion: "261118",
    });
    expect(dumpToneEq.startAddr).toBe(table.tone!.offset);
    expect(dumpToneEq.bytes.subarray(0, 256)).toEqual(pattern);
    await c.close();
  });

  it("deterministically blocks 2 MB <-> 1 MB OTAP/PSMP mismatches, product_mode mismatches, and non-SL6801 chips", async () => {
    const file2mb = await buildDemoHuilianUpPackage({
      version: 2312191611,
      firmwareKb: 4,
      chipId: "SL6801",
      productMode: "H2S Ultra",
      includePsmp: true,
      otaPosition: 0x1d2000,
      psmpPosition: 0x1fc000,
    });
    const pkg2mb = await parseHuilianUpPackage(
      new Uint8Array(await file2mb.arrayBuffer()),
    );

    const t = new HuilianDemoTransport();
    t.setState(0x03, new TextEncoder().encode("SL6801\0"));
    t.setState(0x04, new TextEncoder().encode("H2S Ultra\0"));
    t.setState(0x05, new TextEncoder().encode("2312191611\0"));
    // Configure live device as 1 MB flash (OTAP=0x0D2000, PSMP=0x0FC000)
    t.setDemoPartitionTable({
      version: 2311090955,
      partitions: [
        { tag: "FIRM", offset: 0x4000, length: 0x2000, crc: 0 },
        { tag: "TONE", offset: 0x6000, length: 0x200, crc: 0 },
        { tag: "EQ2P", offset: 0x7000, length: 0x200, crc: 0 },
        { tag: "OTAP", offset: 0x0d2000, length: 0x28d50, crc: 0 },
        { tag: "PSMP", offset: 0x0fc000, length: 0x4000, crc: 0 },
      ],
    });

    const c = new HuilianClient(t);
    await c.handshakeAndRead();
    const live1mb = await readHuilianLivePartitionTable(c);

    // 1. 2 MB image onto 1 MB device MUST be blocked
    const mismatchGates = checkHuilianSafetyGates({
      pkg: pkg2mb,
      livePartitionTable: live1mb,
      deviceProductModel: "H2S Ultra",
      deviceChipModel: "SL6801",
      deviceFirmwareVersion: "2312191611",
    });
    expect(mismatchGates.ok).toBe(false);
    expect(mismatchGates.partitionLockOk).toBe(false);
    expect(mismatchGates.partitionLockDetail).toMatch(/0xD2000.*0x1D2000/i);

    await expect(
      flashHuilianOta(c, pkg2mb, {
        enforceLivePartitionLock: true,
        expectedProductModel: "H2S Ultra",
        expectedChipModel: "SL6801",
        expectedDeviceVersion: "2312191611",
      }),
    ).rejects.toEqual(saying("flash.hl.layout.other"));

    // 2. Switch live table to matching 2 MB layout, test product_mode & 377H3 chip lock
    t.setDemoPartitionTable({
      version: 2312191611,
      partitions: [
        { tag: "FIRM", offset: 0x4000, length: 0x2000, crc: 0 },
        { tag: "TONE", offset: 0x6000, length: 0x200, crc: 0 },
        { tag: "EQ2P", offset: 0x7000, length: 0x200, crc: 0 },
        { tag: "OTAP", offset: 0x1d2000, length: 0x28d50, crc: 0 },
        { tag: "PSMP", offset: 0x1fc000, length: 0x4000, crc: 0 },
      ],
    });
    const live2mb = await readHuilianLivePartitionTable(c);

    // Product mode mismatch (H2SPro vs H2S Ultra)
    const badMode = checkHuilianSafetyGates({
      pkg: pkg2mb,
      livePartitionTable: live2mb,
      deviceProductModel: "H2SPro",
      deviceChipModel: "SL6801",
      deviceFirmwareVersion: "2311131723",
    });
    expect(badMode.ok).toBe(false);
    expect(badMode.productModeOk).toBe(false);
    expect(badMode.gates.productMode.text).toEqual({
      key: "flash.model.wrong",
      params: { file: "H2S Ultra", device: "H2SPro" },
    });

    // 377H3 chip lock blocked
    const badChip377 = checkHuilianSafetyGates({
      pkg: pkg2mb,
      livePartitionTable: live2mb,
      deviceProductModel: "H2S Ultra",
      deviceChipModel: "377H3",
      deviceFirmwareVersion: "261118",
    });
    expect(badChip377.ok).toBe(false);
    expect(badChip377.chipLockOk).toBe(false);
    expect(badChip377.gates.chipLock.text.key).toBe("flash.file.wrongChip");

    // Matching 2 MB + H2S Ultra + SL6801 + valid date passes all gates!
    const allGood = checkHuilianSafetyGates({
      pkg: pkg2mb,
      livePartitionTable: live2mb,
      deviceProductModel: "H2S Ultra",
      deviceChipModel: "SL6801",
      deviceFirmwareVersion: "2312191611",
    });
    expect(allGood.ok).toBe(true);
    expect(allGood.partitionLockOk).toBe(true);
    expect(allGood.productModeOk).toBe(true);
    expect(allGood.chipLockOk).toBe(true);
    expect(allGood.versionDateOk).toBe(true);
    expect(allGood.crcIntegrityOk).toBe(true);

    await c.close();
  });

  it("preserves live EQ2P calibration via C0 83 before flashing without moving OTAP/PSMP", async () => {
    const raw = await demoUpBytes({ version: 261214, firmwareKb: 2 });
    const origPkg = await parseHuilianUpPackage(raw);
    const origOtap = origPkg.otaPosition;

    const customEq = new Uint8Array(512);
    customEq.set(new TextEncoder().encode("SLEQ_CUSTOM_LIVE_EQ2P"), 0);
    for (let i = 24; i < customEq.length; i++) customEq[i] = (i * 11) & 0xff;

    // Direct patch helper check
    const patched = await patchHuilianUpPartition(origPkg.rawBytes, "EQ2P", customEq);
    expect(patched.otaPosition).toBe(origOtap);
    expect(patched.integrity.ok).toBe(true);
    const eqPart = patched.partitions.find((p) => p.tag === "EQ2P")!;
    expect(eqPart.crc).toBe(crc16Ccitt(0xffff, customEq));

    // End-to-end preserveLiveEq2p inside flashHuilianOta
    const t = new HuilianDemoTransport();
    t.setDemoPartitionTable({
      version: 261118,
      partitions: [
        { tag: "FIRM", offset: origPkg.firmwarePosition, length: origPkg.firmwareLength, crc: 0 },
        { tag: "TONE", offset: origPkg.partitions[1].offset, length: origPkg.partitions[1].length, crc: 0 },
        { tag: "EQ2P", offset: 0x7000, length: customEq.length, crc: crc16Ccitt(0xffff, customEq) },
        { tag: "OTAP", offset: origOtap, length: 256, crc: 0 },
      ],
    });
    t.setDemoFlashBytes(0x7000, customEq);

    const c = new HuilianClient(t);
    await c.handshakeAndRead();

    const res = await flashHuilianOta(c, origPkg, {
      preserveLiveEq2p: true,
      enforceLivePartitionLock: true,
      expectedProductModel: "H2S Ultra",
      expectedChipModel: "SL6801",
      expectedDeviceVersion: "2312191611",
    });
    expect(res.eq2pPreserved).toBe(true);
    expect(res.crc16Ccitt).toBe(patched.crc16Ccitt);
    await c.close();
  });

  it("enforces strict huilianProductMode catalog compatibility", () => {
    expect(
      isCatalogEntryCompatible({
        sessionChipset: "huilian",
        connectedProject: null,
        connectedHuilianProductMode: "H2S Ultra",
        entryChipset: "huilian",
        entryProject: undefined,
        entryHuilianProductMode: "H2S Ultra",
      }),
    ).toBe(true);
    expect(
      isCatalogEntryCompatible({
        sessionChipset: "huilian",
        connectedProject: null,
        connectedHuilianProductMode: "h2s_ultra",
        entryChipset: "huilian",
        entryProject: undefined,
        entryHuilianProductMode: "H2S Ultra",
      }),
    ).toBe(true);
    expect(
      isCatalogEntryCompatible({
        sessionChipset: "huilian",
        connectedProject: null,
        connectedHuilianProductMode: "H2SPro",
        entryChipset: "huilian",
        entryProject: undefined,
        entryHuilianProductMode: "H2S Ultra",
      }),
    ).toBe(false);
    expect(
      isCatalogEntryCompatible({
        sessionChipset: "huilian",
        connectedProject: null,
        connectedHuilianProductMode: "AirPods Pro 3 V7 HL",
        entryChipset: "huilian",
        entryProject: undefined,
        entryHuilianProductMode: "H2S Ultra",
      }),
    ).toBe(false);
  });

  it("verifies all 10 bundled Huilian stock & 48 kHz chime .up images end-to-end", async () => {
    const expected: Array<{
      id: string;
      file: string;
      mode: string;
      flashMb: 1 | 2;
      otap: number;
      psmp: number;
      experimental: boolean;
      pairStockId?: string;
    }> = [
      { id: "huilian-h2sultra-stock", file: "huilian_h2sultra_stock.up", mode: "H2S Ultra", flashMb: 2, otap: 0x1d2000, psmp: 0x1fc000, experimental: false },
      { id: "huilian-h2sultra-ultra-chimes", file: "huilian_h2sultra_ultra_chimes.up", mode: "H2S Ultra", flashMb: 2, otap: 0x1d2000, psmp: 0x1fc000, experimental: true, pairStockId: "huilian-h2sultra-stock" },
      { id: "huilian-h2spro-stock", file: "huilian_h2spro_stock.up", mode: "H2SPro", flashMb: 2, otap: 0x1d2000, psmp: 0x1fc000, experimental: false },
      { id: "huilian-h2spro-ultra-chimes", file: "huilian_h2spro_ultra_chimes.up", mode: "H2SPro", flashMb: 2, otap: 0x1d2000, psmp: 0x1fc000, experimental: true, pairStockId: "huilian-h2spro-stock" },
      { id: "huilian-a10-stock", file: "huilian_a10_stock.up", mode: "A10", flashMb: 1, otap: 0x0d2000, psmp: 0x0fc000, experimental: false },
      { id: "huilian-a10-ultra-chimes", file: "huilian_a10_ultra_chimes.up", mode: "A10", flashMb: 1, otap: 0x0d2000, psmp: 0x0fc000, experimental: true, pairStockId: "huilian-a10-stock" },
      { id: "huilian-a8-stock", file: "huilian_a8_stock.up", mode: "A8", flashMb: 1, otap: 0x0d2000, psmp: 0x0fc000, experimental: false },
      { id: "huilian-a8-ultra-chimes", file: "huilian_a8_ultra_chimes.up", mode: "A8", flashMb: 1, otap: 0x0d2000, psmp: 0x0fc000, experimental: true, pairStockId: "huilian-a8-stock" },
      { id: "huilian-a6pro-stock", file: "huilian_a6pro_stock.up", mode: "A6 Pro", flashMb: 1, otap: 0x0d2000, psmp: 0x0fc000, experimental: false },
      { id: "huilian-a6pro-ultra-chimes", file: "huilian_a6pro_ultra_chimes.up", mode: "A6 Pro", flashMb: 1, otap: 0x0d2000, psmp: 0x0fc000, experimental: true, pairStockId: "huilian-a6pro-stock" },
    ];

    const parsedById = new Map<string, Awaited<ReturnType<typeof parseHuilianUpPackage>>>();

    for (const item of expected) {
      const entry = COMMUNITY_FIRMWARES.find((f) => f.id === item.id);
      expect(entry, `Missing catalog entry ${item.id}`).toBeDefined();
      expect(entry!.huilianProductMode).toBe(item.mode);
      expect(Boolean(entry!.experimental)).toBe(item.experimental);

      const fullPath = path.resolve(process.cwd(), "public", "firmware", item.file);
      const raw = new Uint8Array(fs.readFileSync(fullPath));
      const pkg = await parseHuilianUpPackage(raw);
      parsedById.set(item.id, pkg);

      expect(pkg.magic).toBe("CONFIG");
      expect(pkg.chipId).toBe("SL6801");
      expect(normalizeHuilianProductMode(pkg.productMode)).toBe(
        normalizeHuilianProductMode(item.mode),
      );
      expect(pkg.flashSizeMb).toBe(item.flashMb);
      expect(pkg.otaPosition).toBe(item.otap);
      expect(pkg.psmpPosition).toBe(item.psmp);
      expect(pkg.integrity.ok).toBe(true);
      expect(pkg.integrity.hlkjHeaderCrcValid).toBe(true);
      expect(pkg.integrity.hlkjBootCrcValid).toBe(true);
      expect(pkg.integrity.firmBoot4kCrcValid).toBe(true);
      expect(pkg.integrity.otapBoot4kCrcValid).toBe(true);
      expect(pkg.sha256).toBe(entry!.sha256);
      expect(pkg.crc16Ccitt).toBe(crc16Ccitt(0xffff, pkg.withIndexBytes));

      // All 5 chime-pack builds must have 100% clean CRCs with zero drift and untouched FIRM/OTAP
      if (item.pairStockId) {
        expect(pkg.integrity.allPartitionCrcsValid).toBe(true);
        expect(pkg.integrity.configBodyCrcValid).toBe(true);
        expect(pkg.integrity.firmCrcDrift).toBe(false);
        const stock = parsedById.get(item.pairStockId)!;
        expect(pkg.fileSize).toBe(stock.fileSize);
        expect(pkg.firmwarePosition).toBe(stock.firmwarePosition);
        expect(pkg.firmwareLength).toBe(stock.firmwareLength);
        expect(pkg.otaPosition).toBe(stock.otaPosition);
        expect(pkg.psmpPosition).toBe(stock.psmpPosition);
        // Zero-code-edit guarantee: FIRM bytes must be 100% bit-identical to stock
        const modFirm = pkg.rawBytes.subarray(
          256 + pkg.firmwarePosition,
          256 + pkg.firmwarePosition + pkg.firmwareLength,
        );
        const stockFirm = stock.rawBytes.subarray(
          256 + stock.firmwarePosition,
          256 + stock.firmwarePosition + stock.firmwareLength,
        );
        expect(crc16Ccitt(0xffff, modFirm)).toBe(crc16Ccitt(0xffff, stockFirm));
        expect(modFirm.length).toBe(stockFirm.length);
      }
    }
  }, 120000);
});
