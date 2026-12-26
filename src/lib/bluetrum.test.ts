import { describe, expect, it } from "vitest";
import {
  BLUETRUM_FOT_AUTH_MAGIC,
  BluetrumClient,
  appendBluetrumCrc16,
  bluetrumCrc16,
  buildBluetrumAecFrame,
  buildBluetrumAncFrame,
  buildBluetrumEqFrame,
  encodeBluetrumBiquad,
  formatBluetrumVersion,
  parseBluetrumAecParams,
  parseBluetrumAncAck,
  parseBluetrumDrcCaps,
  parseBluetrumEqAck,
  parseBluetrumEqCaps,
  verifyBluetrumCrc16,
} from "./bluetrum";
import { BluetrumDemoTransport } from "./demo/bluetrum";
import {
  flashBluetrumFot,
  parseBluetrumFotPackage,
} from "./bluetrumFota";
import { saying } from "./testing/flashLines";
import { DEFAULT_FREQUENCIES, type EqBand } from "./peq";

const hex = (s: string) =>
  new Uint8Array(s.replace(/\s+/g, "").match(/.{2}/g)!.map((b) => parseInt(b, 16)));

function makeTestFot(opts: {
  chipMagic?: string;
  payloadSize?: number;
  corruptHeaderCrc?: boolean;
  macTable?: boolean;
} = {}): Uint8Array {
  const payloadSize = opts.payloadSize ?? 1024;
  const buf = new Uint8Array(512 + payloadSize);
  const v = new DataView(buf.buffer);
  // Magic "FOT\0"
  buf.set([0x46, 0x4f, 0x54, 0x00], 0);
  v.setUint32(4, 512 + payloadSize - 8, true);

  // INFO TLV (tag 0xCFC6CEC9, len 48)
  let off = 8;
  v.setUint32(off, 0xcfc6cec9, true);
  v.setUint32(off + 4, 48, true);
  const magic = opts.chipMagic ?? "ZOOM";
  for (let i = 0; i < 4; i++) buf[off + 8 + i] = magic.charCodeAt(i);
  v.setUint32(off + 8 + 16, 0, true); // default user key
  off += 8 + 48;

  // DATA TLV (tag 0xC1D4C1C4, len 24)
  v.setUint32(off, 0xc1d4c1c4, true);
  v.setUint32(off + 4, 24, true);
  v.setUint32(off + 8 + 0, 512, true); // data_offset
  v.setUint32(off + 8 + 4, payloadSize, true); // data_len
  v.setUint32(off + 8 + 12, 512 + payloadSize, true); // first4k_offset
  v.setUint32(off + 8 + 20, opts.macTable ? 1 : 0, true); // mac_en

  const crc = bluetrumCrc16(buf.subarray(0, 254), 0xffff);
  const stored = opts.corruptHeaderCrc ? crc ^ 0x0001 : crc;
  buf[254] = stored & 0xff;
  buf[255] = (stored >> 8) & 0xff;

  if (opts.macTable) {
    // Valid 1-entry MAC preserve table with checksum summing to 0 mod 256
    buf[256] = 1; // mac_cnt = 1
    buf[256 + 2] = 0x10;
    let sum = 0;
    for (let i = 0; i < 82; i++) if (i !== 1) sum = (sum + buf[256 + i]) & 0xff;
    buf[257] = (-sum) & 0xff;
  }

  for (let i = 0; i < payloadSize; i++) buf[512 + i] = (i * 31 + 7) & 0xff;
  return buf;
}

describe("Bluetrum SPP protocol (hardware-verified against AirPods Pro 3 SE)", () => {
  it("matches exact CRC-16/CCITT-FALSE against live hardware EQ?# and DR?# replies", () => {
    const eqReply = hex("45 51 31 2a 06 00 0c 04 05 01 27 db");
    const drReply = hex("44 52 30 2a 06 00 04 00 00 01 03 78");

    expect(bluetrumCrc16(eqReply.subarray(0, 10), 0xffff)).toBe(0xdb27);
    expect(bluetrumCrc16(drReply.subarray(0, 10), 0xffff)).toBe(0x7803);
    expect(verifyBluetrumCrc16(eqReply)).toBe(true);
    expect(verifyBluetrumCrc16(drReply)).toBe(true);

    expect(parseBluetrumEqCaps(eqReply)).toEqual({
      protocolVersion: 1,
      maxBands: 12,
      flags: 0x01,
      ancEqSupported: true,
    });
    expect(parseBluetrumDrcCaps(drReply)).toEqual({
      protocolVersion: 0,
      bands: 4,
      flags: 0x01,
    });
    expect(formatBluetrumVersion(0x0010)).toBe("v0.16 (0x0010)");
  });

  it("encodes Q27 biquads in Bluetrum's [+b0, +b2, -a1, +b1, -a2] layout with Q23 pre-gain", () => {
    const flat: EqBand = {
      freq: 1000,
      gain: 0,
      q: 1.4,
      type: "peaking",
      enabled: true,
    };
    expect(Array.from(encodeBluetrumBiquad(flat, 44100, 1))).toEqual([
      0x08000000, 0, 0, 0, 0,
    ]);
    expect(Array.from(encodeBluetrumBiquad(flat, 44100, 0))).toEqual([
      0x00800000, 0, 0, 0, 0,
    ]);

    const boost: EqBand = {
      freq: 1000,
      gain: 6,
      q: 1.4,
      type: "peaking",
      enabled: true,
    };
    const w = encodeBluetrumBiquad(boost, 44100, 1);
    // b0 > 1.0, -a1 > 0 (since a1 < 0 for 1 kHz peaking), -a2 < 0 (since a2 > 0)
    expect(w[0]).toBeGreaterThan(0x08000000);
    expect(w[2]).toBeGreaterThan(0);
    expect(w[4]).toBeLessThan(0);

    const bands10: EqBand[] = DEFAULT_FREQUENCIES.map((freq) => ({
      freq,
      gain: 0,
      q: 1.4,
      type: "peaking",
      enabled: true,
    }));
    const frame = buildBluetrumEqFrame(bands10, { protocolVersion: 1, maxBands: 12 });
    expect(frame.length).toBe(220); // 4 + (14 + 10*20) + 2
    expect(verifyBluetrumCrc16(frame)).toBe(true);
    const dv = new DataView(frame.buffer);
    expect(dv.getUint32(14, true)).toBe(0x00800000); // 0 dB Q23
    expect(parseBluetrumEqAck(hex("41 00 00 bf"))).toEqual({
      kind: "eq",
      bandNum: 0,
      ok: true,
      errorCode: 0,
    });
  });

  it("builds RAM-only ANC frames that never set flash save_flag (BIT 1)", () => {
    for (const mode of ["off", "anc", "transparency"] as const) {
      const f = buildBluetrumAncFrame({ mode, channel: 3, ffTrimSteps: 5, fbTrimSteps: -5 });
      expect(f.length).toBe(16);
      expect(verifyBluetrumCrc16(f)).toBe(true);
      expect(f[6] & 0x02).toBe(0); // save_flag MUST ALWAYS be 0
    }
    expect(buildBluetrumAncFrame({ mode: "off" })[6]).toBe(0x00);
    expect(buildBluetrumAncFrame({ mode: "anc" })[6]).toBe(0x01);
    expect(buildBluetrumAncFrame({ mode: "transparency" })[6]).toBe(0x21);
    expect(parseBluetrumAncAck(hex("59 00 00 a7"))).toEqual({ ok: true, errorCode: 0 });
  });

  it("decodes live hardware aec? response and builds clamped 10-byte writes", () => {
    const hw = hex("61 65 63 08 14 08 00 00 00 00 00");
    const parsed = parseBluetrumAecParams(hw)!;
    expect(parsed).toEqual({
      micAnalogGain: 8,
      micDigitalGain: 20,
      micPostGain: 8,
      noiseThreshold: 0,
      echoLevel: 0,
      farOffset: 0,
    });
    const out = buildBluetrumAecFrame(parsed);
    expect(Array.from(out)).toEqual([0x61, 0x65, 0x63, 8, 20, 8, 0, 0, 0, 0]);
  });

  it("completes handshake without entering FOT mode so ANC, 12-band EQ, and AEC all work live", async () => {
    const t = new BluetrumDemoTransport();
    const client = new BluetrumClient(t);
    const { info, settings } = await client.handshakeAndRead();

    expect(info.eqCaps.maxBands).toBe(12);
    expect(info.ancSupported).toBe(true);
    expect(info.aecSupported).toBe(true);
    // Handshake must NOT unlock FOT mode (entering FOT hijacks ANC/EQ on real Bluetrum firmware).
    expect(client.isFotUnlocked()).toBe(false);
    expect(info.fot).toBeNull();
    expect(info.twsConnected).toBe(true);
    expect(settings.aec?.micDigitalGain).toBe(20);

    // 12-band EQ (260 B > 256 B MTU) chunks cleanly and passes CRC
    const bands12: EqBand[] = Array.from({ length: 12 }, (_, i) => ({
      freq: 60 * (i + 1),
      gain: i === 0 ? 3 : 0,
      q: 1.4,
      type: "peaking",
      enabled: true,
    }));
    await client.applyLiveEq(bands12);
    expect(t.lastEqFrame?.length).toBe(260);
    expect(verifyBluetrumCrc16(t.lastEqFrame!)).toBe(true);

    // ANC mode + trim (RAM-only) succeeds cleanly before FOT is unlocked
    await client.setAnc({ mode: "anc" });
    expect(t.lastAncFrame?.[6]).toBe(0x01);
    await client.setAnc({ mode: "transparency", ffTrimSteps: 10, fbTrimSteps: -4 });
    expect(t.lastAncFrame?.[6]).toBe(0x21);
    expect(t.lastAncFrame?.[8]).toBe(10);
    await client.setAnc({ mode: "off" });
    expect(t.lastAncFrame?.[6]).toBe(0x00);

    // AEC update + readback
    const updatedAec = await client.writeAec({
      ...settings.aec!,
      micAnalogGain: 10,
      echoLevel: 4,
    });
    expect(updatedAec.micAnalogGain).toBe(10);
    expect(updatedAec.echoLevel).toBe(4);

    // Explicit on-demand FOT probe reads version/features/TWS state and switches link to FOT mode
    const fot = await client.probeFotInfo();
    expect(fot.versionCode).toBe(0x0010);
    expect(fot.superTws).toBe(true);
    expect(fot.twsConnected).toBe(true);
    expect(client.isFotUnlocked()).toBe(true);
    // Once FOT mode is entered, setAnc refuses cleanly with reconnect guidance instead of timing out
    await expect(client.setAnc({ mode: "anc" })).rejects.toThrow(/FOT \(OTA\) mode/i);
    await client.close();

    // Write failure must clear waiter with zero unhandled rejections
    const unhandled: unknown[] = [];
    const onUnhandled = (e: unknown) => unhandled.push(e);
    process.on("unhandledRejection", onUnhandled);
    try {
      const broken = new BluetrumClient({
        kind: "demo",
        name: "broken",
        connected: true,
        write: async () => {
          throw new Error("write boom");
        },
        onData: () => () => {},
        onDisconnect: () => () => {},
        close: async () => {},
      });
      await expect(
        broken.request(BLUETRUM_FOT_AUTH_MAGIC, "test", () => 1, 30),
      ).rejects.toThrow("write boom");
      await new Promise((r) => setTimeout(r, 80));
      expect(unhandled).toEqual([]);
      await broken.close();
    } finally {
      process.off("unhandledRejection", onUnhandled);
    }
  });

  it("parses and flashes valid .fot packages over FOT_SUPER_TWS and rejects corrupt files", async () => {
    const validFot = makeTestFot({ chipMagic: "ZOOM", payloadSize: 1024, macTable: true });
    const parsed = await parseBluetrumFotPackage(validFot);
    expect(parsed.valid).toBe(true);
    expect(parsed.chipMagic).toBe("ZOOM");
    expect(parsed.headerCrcValid).toBe(true);
    expect(parsed.macChecksumValid).toBe(true);
    expect(parsed.macCount).toBe(1);

    const badCrc = makeTestFot({ corruptHeaderCrc: true });
    const parsedBad = await parseBluetrumFotPackage(badCrc);
    expect(parsedBad.valid).toBe(false);
    expect(parsedBad.headerCrcValid).toBe(false);

    const t = new BluetrumDemoTransport();
    t.fotSimulatedFileSize = validFot.length;
    const client = new BluetrumClient(t);
    await client.handshakeAndRead();

    const stages: string[] = [];
    const res = await flashBluetrumFot(client, validFot, {
      onProgress: (p) => stages.push(p.phase),
    });
    expect(res.rebooting).toBe(true);
    expect(res.bytesWritten).toBe(validFot.length);
    expect(stages).toContain("done");

    // Refuses when TWS partner is disconnected
    t.twsConnected = false;
    await expect(flashBluetrumFot(client, validFot)).rejects.toEqual(saying("flash.needBoth"));
    await client.close();
  });

  it("appendBluetrumCrc16 round-trips cleanly and rejects truncated .fot / oversized EQ / masks EDR_ADDR", async () => {
    const f = appendBluetrumCrc16(new Uint8Array([1, 2, 3, 4]));
    expect(verifyBluetrumCrc16(f)).toBe(true);

    // Truncated .fot (declared 1024B payload, file cut to 512B header only) must fail!
    const fullFot = makeTestFot({ chipMagic: "ZOOM", payloadSize: 1024 });
    const truncated = await parseBluetrumFotPackage(fullFot.subarray(0, 512));
    expect(truncated.valid).toBe(false);
    expect(truncated.errors.some((e) => /exceeds file size/i.test(e))).toBe(true);
    expect(truncated.refusal?.text.key).toBe("flash.file.damaged");
    const notFot = await parseBluetrumFotPackage(new Uint8Array(600));
    expect(notFot.refusal?.text.key).toBe("flash.bt.notAFotFile");

    // Oversized curve (> advertised maxBands) must reject instead of silently truncating
    const t = new BluetrumDemoTransport();
    const client = new BluetrumClient(t);
    await client.handshakeAndRead();
    client.lastInfo!.eqCaps.maxBands = 5;
    const bands10: EqBand[] = DEFAULT_FREQUENCIES.map((freq) => ({
      freq,
      gain: 0,
      q: 1.4,
      type: "peaking",
      enabled: true,
    }));
    await expect(client.applyLiveEq(bands10)).rejects.toThrow(/maximum of 5 bands/i);
    await client.close();

    // Reassembled FOT 0x92 RX masks TLV 0x05 EDR_ADDR bytes before logging
    const { redactBluetrumRxForLog } = await import("./bluetrum");
    const withAddr = hex("92 00 01 02 10 00 05 06 11 22 33 44 55 66");
    const masked = redactBluetrumRxForLog(withAddr);
    expect(Array.from(masked.subarray(8, 14))).toEqual([0, 0, 0, 0, 0, 0]);
    expect(Array.from(masked.subarray(0, 8))).toEqual([0x92, 0x00, 0x01, 0x02, 0x10, 0x00, 0x05, 0x06]);
  });
});

describe("why a Bluetrum update stopped", () => {
  /** Simulated earbuds that answer one block (512 bytes) in their own way. */
  class Earbuds extends BluetrumDemoTransport {
    blocks = 0;
    answers: Record<number, number | "leave"> = {};
    /** Where they ask the file to go on, after an update that was cut off. */
    continueAt = 0;

    override onData(cb: (chunk: Uint8Array) => void) {
      return super.onData((chunk) => {
        if (chunk[0] === 0x91 && chunk[2] === 0x02) {
          const answer = chunk.slice();
          new DataView(answer.buffer).setUint32(3, this.continueAt, true);
          return cb(answer);
        }
        if (chunk[0] !== 0x90) return cb(chunk);
        const answer = this.answers[++this.blocks];
        if (answer === "leave") return void this.close();
        cb(answer === undefined ? chunk : new Uint8Array([0x90, chunk[1], answer]));
      });
    }
  }

  async function run(prepare: (earbuds: Earbuds, stop: AbortController) => void) {
    const file = makeTestFot({ payloadSize: 1024 }); // three blocks
    const earbuds = new Earbuds();
    earbuds.fotSimulatedFileSize = file.length;
    const client = new BluetrumClient(earbuds);
    await client.handshakeAndRead();
    const stop = new AbortController();
    prepare(earbuds, stop);
    try {
      return await flashBluetrumFot(client, file, {
        signal: stop.signal,
        onProgress: (p) => p.phase === "writing" && earbuds.answers[0] === 0 && stop.abort(),
      });
    } finally {
      await client.close();
    }
  }

  it.each([
    [0x02, "flash.bt.wrongFile", "status 0x2, user key"],
    [0x0c, "flash.bt.badFile", "status 0xc, partition size"],
    [0x80, "flash.bt.partnerLost", "status 0x80"],
    [0xfd, "flash.bt.paused", "status 0xfd"],
    [0x77, "flash.bt.stopped", "status 0x77, unknown"],
  ] as const)("status 0x%s names the block that failed", async (status, key, detail) => {
    const stopped = run((earbuds) => (earbuds.answers = { 2: status }));
    await expect(stopped).rejects.toEqual(saying(key, `block at 0x200: ${detail}`));
  });

  it("a link that drops partway, or after the last block", async () => {
    await expect(run((earbuds) => (earbuds.answers = { 1: "leave" }))).rejects.toEqual(
      saying("flash.bt.linkDropped", "block at 0x0"),
    );
    await expect(run((earbuds) => (earbuds.answers = { 3: "leave" }))).rejects.toEqual(
      saying("flash.bt.unsure", "block at 0x400"),
    );
  });

  it("a cancel says nothing was written only when that is true", async () => {
    await expect(run((_, stop) => stop.abort())).rejects.toEqual(saying("flash.cancelledEarly"));
    // Cancelled from the first progress line, with one block already on the earbuds.
    await expect(run((earbuds) => (earbuds.answers = { 0: 0 }))).rejects.toEqual(
      saying("flash.bt.cancelled", "block at 0x200"),
    );
    // Cancelled before the first block, but an earlier attempt already wrote one.
    await expect(
      run((earbuds, stop) => {
        earbuds.continueAt = 0x200;
        stop.abort();
      }),
    ).rejects.toEqual(saying("flash.bt.cancelled", "block at 0x200"));
  });
});
