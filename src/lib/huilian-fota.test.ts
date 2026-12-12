import { describe, expect, it } from "vitest";
import {
  HuilianClient,
  HuilianDemoTransport,
  crc16Ccitt,
  crc8Maxim,
} from "./huilian";
import {
  HUILIAN_OTA_CMD,
  HUILIAN_OTA_SIDE,
  HuilianOtaStreamParser,
  buildDemoHuilianUpPackage,
  buildHuilianOtaChunkFrame,
  buildHuilianOtaControlFrame,
  buildHuilianOtaMetadataFrame,
  checkHuilianOtaPreflight,
  flashHuilianOta,
  packHuilianOtaChunks,
  parseHuilianUpPackage,
  type HuilianOtaProgress,
} from "./huilianFota";

async function demoUpBytes(opts?: {
  version?: number;
  firmwareKb?: number;
}): Promise<Uint8Array> {
  const file = await buildDemoHuilianUpPackage(opts);
  return new Uint8Array(await file.arrayBuffer());
}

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
    expect(pkg.dataRegionLength).toBe(4096 + 512 + 512);
    expect(pkg.transferRegionLength).toBe(80 + 4096 + 512 + 512);
    // 5120 / 512 = 10 firmware/tone/eq chunks + 1 trailing index chunk
    expect(pkg.chunkCount).toBe(11);
    expect(pkg.crc16Ccitt).toBe(crc16Ccitt(0xffff, pkg.withIndexBytes));
    expect(pkg.sha256).toMatch(/^[0-9a-f]{64}$/);
  });

  it("rejects truncated files, wrong magic headers, and corrupted partition tables", async () => {
    await expect(parseHuilianUpPackage(new Uint8Array(100))).rejects.toThrow(
      /too small/i,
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
      expect(pre.reasons.join(" ")).toMatch(/Battery too low/i);
      const raw = await demoUpBytes({ firmwareKb: 1 });
      await expect(flashHuilianOta(c, raw)).rejects.toThrow(/Battery too low/i);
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
      expect(pre.reasons.join(" ")).toMatch(/Right bud not detected/i);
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
      expect(pre.reasons.join(" ")).toMatch(/charging case/i);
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
      await expect(flashHuilianOta(c, raw)).rejects.toThrow(/OTA unsupported/i);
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
    expect(res.sideLabel).toBe("Left bud");
    expect(res.version).toBe("261212");
    expect(res.rebooted).toBe(true);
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
    expect(res.rebooted).toBe(true);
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
      await expect(flashHuilianOta(c, raw)).rejects.toThrow(/multipoint/i);
      await c.close();
    }

    // On-bud CRC verification failure on 55 AA 84
    {
      const t = new HuilianDemoTransport();
      t.otaStatusOverride = { [HUILIAN_OTA_CMD.VERIFY]: 0x02 };
      const c = new HuilianClient(t);
      await c.handshakeAndRead();
      const raw = await demoUpBytes({ firmwareKb: 1 });
      await expect(flashHuilianOta(c, raw)).rejects.toThrow(
        /CRC-16 verification failed/i,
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
    ).rejects.toThrow(/aborted|cancelled/i);

    // Ensure the index table chunk (at indexPosition) was never written
    expect(
      t.otaWrittenChunks.some((ch) => ch.offset === pkg.indexPosition),
    ).toBe(false);
    await c.close();
  });
});
