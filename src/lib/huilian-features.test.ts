import { describe, expect, it } from "vitest";
import {
  HUILIAN_EQ_CUSTOM_ID,
  HUILIAN_HEARING_TUNES,
  HuilianClient,
  HuilianDemoTransport,
  decodeHuilianHearing,
  encodeHuilianHearing,
  hearingGains,
  hearingSliders,
} from "./huilian";

describe("Huilian (StarFun) extended features", () => {
  it("encodes hearing assistance as C0 82 64 + 25 LE floats and round-trips", () => {
    const h = {
      enable: true, aTune: HUILIAN_HEARING_TUNES["Volume · Strong"], aGain: 0.25, aTone: -0.5, aConvBoost: true, aAmbientNr: 0.75,
      bTune: HUILIAN_HEARING_TUNES["Volume · Strong"], bGain: 0.5, bTone: -0.5, bConvBoost: true, bAmbientNr: 0.75,
    };
    const f = encodeHuilianHearing(h);
    expect(Array.from(f.subarray(0, 3))).toEqual([0xc0, 0x82, 100]);
    expect(f.length).toBe(103);
    const back = decodeHuilianHearing(f.subarray(3))!;
    expect(back.enable).toBe(true);
    expect(back.aGain).toBeCloseTo(0.25);
    expect(back.bAmbientNr).toBeCloseTo(0.75);
    expect(back.aTune[3]).toBeCloseTo(67.298, 2);
  });

  it("matches the vendor app's amplify/balance math", () => {
    expect(hearingGains(0.2, -0.3)).toEqual({ aGain: 0.5, bGain: 0.2 });
    expect(hearingGains(0.2, 0.3)).toEqual({ aGain: 0.2, bGain: 0.5 });
    const s = hearingSliders({ aGain: 0.2, bGain: 0.5 });
    expect(s.amplify).toBeCloseTo(0.2);
    expect(s.balance).toBeCloseTo(0.3);
  });

  it("reads/selects EQ presets by id, writes hearing, reads status on the demo", async () => {
    const c = new HuilianClient(new HuilianDemoTransport());
    await c.handshakeAndRead();
    const p = (await c.readEqPresets())!;
    expect(p.ids).toEqual([0, 1, 2, 6, 17, 18, HUILIAN_EQ_CUSTOM_ID]);
    expect(p.current).toBe(0);
    await c.selectEqPreset(18);
    expect((await c.readEqPresets())!.current).toBe(18);

    const h = (await c.readHearing())!;
    expect(h.enable).toBe(false);
    await c.writeHearing({ ...h, enable: true, aGain: 0.4 });
    const h2 = (await c.readHearing())!;
    expect(h2.enable).toBe(true);
    expect(h2.aGain).toBeCloseTo(0.4);

    expect(await c.readBothInEar()).toBe(true);
    const x = await c.readExtraInfo();
    expect(x.otaSupported).toBe(true);
    expect(x.versionMismatch).toBe(false);
    expect(x.productionDate).toBe("20261118");
    await c.close();
  });
});
