/**
 * ANC end-to-end at protocol level, with byte-exact assertions.
 *
 * Path: Studio's unmodified YfyDevice.setAncMode() → RACE 0x2100 SET_SETTING
 * frame → VirtualTbDevice settings state → protocol read-back.
 *
 * Framing, honestly: on the TigerBuilder/YFY firmware path ANC mode is NOT an
 * NVKEY. Studio's code (src/lib/yfy.ts) encodes it as YFY setting id 9
 * (ANC_MODE) with codes off=1, anc=2, transparency=3, adaptive=4
 * (encodeAncMode/decodeAncMode), written with the 0x2100/0x0F SET_SETTING
 * frame. The persistent device-side state is the 38-byte YFY settings array
 * (index 9). These tests pin the exact frame bytes Studio computes, the exact
 * device-side settings bytes after each mode, and the read-back — and assert
 * that no NVKEY write (0x0A01) is involved at all.
 */
import { describe, expect, it } from "vitest";
import {
  RACE_CMD, RaceClient, toHex, type ByteTransport,
} from "../src/lib/race";
import {
  YfyDevice, buildSetSettingFrame, encodeAncMode, decodeAncMode,
  YFY_SETTING_ID, type AncMode,
} from "../src/lib/yfy";
import { VirtualTbDevice } from "./virtualDevice";

/** ByteTransport wrapper that records every host→device chunk verbatim. */
class TapTransport implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name = "tap";
  readonly tx: Uint8Array[] = [];
  constructor(private readonly inner: VirtualTbDevice) {}
  get connected() { return this.inner.connected; }
  onData(cb: (c: Uint8Array) => void) { return this.inner.onData(cb); }
  onDisconnect(cb: () => void) { return this.inner.onDisconnect(cb); }
  async write(data: Uint8Array): Promise<void> {
    this.tx.push(data.slice());
    return this.inner.write(data);
  }
  async close(): Promise<void> { return this.inner.close(); }
}

/** The virtual device's factory settings array (virtualDevice.ts), index 9 = ANC mode code. */
const FACTORY_SETTINGS = [
  0x0a, 0x01, 0x00, 0x00, 0x02, 0x01, 0x02, 0x02, 0x01, 0x02, 0x50, 0x00,
  0x01, 0x01, 0x01, 0x01, 0x01, 0x4b, 0x4b, 0x20, 0x01, 0x00, 0x01, 0x01,
  0x00, 0x00, 0x00, 0xff, 0x01, 0x01, 0x00, 0x28, 0x28, 0x01, 0x10, 0x00,
  0x01, 0x00,
];

const MODES: Array<{ mode: AncMode; code: number; frameHex: string }> = [
  { mode: "off", code: 1, frameHex: "055a080000210f0900000100" },
  { mode: "anc", code: 2, frameHex: "055a080000210f0900000200" },
  { mode: "transparency", code: 3, frameHex: "055a080000210f0900000300" },
  { mode: "adaptive", code: 4, frameHex: "055a080000210f0900000400" },
];

describe("ANC mode — byte-exact end-to-end (YfyDevice → VirtualTbDevice → read-back)", () => {
  it("Studio's encode/decode mapping is off=1, anc=2, transparency=3, adaptive=4", () => {
    for (const { mode, code } of MODES) {
      expect(encodeAncMode(mode)).toBe(code);
      expect(decodeAncMode(code)).toBe(mode);
    }
    expect(YFY_SETTING_ID.ANC_MODE).toBe(9);
  });

  for (const { mode, code, frameHex } of MODES) {
    it(`setAncMode("${mode}") writes the exact frame, lands in device state, reads back`, async () => {
      const device = new VirtualTbDevice();
      const tap = new TapTransport(device);
      const race = new RaceClient(tap);
      const yfy = new YfyDevice(race);
      const { settings: initial } = await yfy.handshakeAndRead();
      expect(initial.ancMode).toBe("anc"); // factory settings[9] = 2
      expect(initial.adaptiveAncSupported).toBe(true); // settings[28] = 1 on this model

      tap.tx.length = 0;
      const updated = await yfy.setAncMode(mode);

      // 1) Exact host frame Studio computes for this mode (and nothing else writes ANC).
      const ancFrames = tap.tx.filter(
        (f) => f.length >= 8 && (f[4] | (f[5] << 8)) === RACE_CMD.YFY_VENDOR && f[6] === 0x0f && f[7] === YFY_SETTING_ID.ANC_MODE,
      );
      expect(ancFrames.length).toBe(1);
      expect(toHex(ancFrames[0])).toBe(frameHex);
      expect(toHex(ancFrames[0])).toBe(toHex(buildSetSettingFrame(YFY_SETTING_ID.ANC_MODE, code)));

      // 2) ANC never touches an NVKEY on this path.
      const nvkeyWrites = tap.tx.filter((f) => (f[4] | (f[5] << 8)) === RACE_CMD.NVKEY_WRITE);
      expect(nvkeyWrites.length).toBe(0);

      // 3) Device-side state: the full 38-byte settings array, byte-exact.
      // The device's seed differs from FACTORY_SETTINGS at index 36 by
      // design: EMP_MULTIPOINT is 0xFF on the real 865.10/705.59 profile
      // (no multipoint switch exposed; NVKEY 0xF204 is the AAC codec flag,
      // not EMP status — upstream v1.10.5 correction; see virtualDevice.ts
      // and yfySettings.test.ts, which pins settings[36] === 0xFF). Task BE:
      // account for that documented seed difference here; the comparison
      // below still covers all 38 bytes exactly.
      const expected = FACTORY_SETTINGS.slice();
      expected[YFY_SETTING_ID.EMP_MULTIPOINT] = 0xff;
      expected[YFY_SETTING_ID.ANC_MODE] = code;
      expect(Array.from(device.settings)).toEqual(expected);
      expect(toHex(device.settings)).toBe(toHex(new Uint8Array(expected)));

      // 4) Read-back through the returned settings and through a fresh client.
      expect(updated.ancMode).toBe(mode);
      const race2 = new RaceClient(device);
      const yfy2 = new YfyDevice(race2);
      const reread = await yfy2.readSettings();
      expect(reread?.ancMode).toBe(mode);
      await race.close();
    }, 20_000);
  }

  it("cycles through all four modes in sequence on one device", async () => {
    const device = new VirtualTbDevice();
    const race = new RaceClient(device);
    const yfy = new YfyDevice(race);
    await yfy.handshakeAndRead();
    for (const { mode, code } of MODES) {
      const s = await yfy.setAncMode(mode);
      expect(s.ancMode).toBe(mode);
      expect(device.settings[YFY_SETTING_ID.ANC_MODE]).toBe(code);
    }
    await race.close();
  }, 30_000);
});
