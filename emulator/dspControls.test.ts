/**
 * Pro DSP Controls (Studio v1.6.0, src/lib/dspControls.ts) end-to-end against
 * VirtualTbDevice, using Studio's own unmodified client functions — the same
 * pattern as emulator/anc.test.ts for YFY ANC mode.
 *
 * Covered wire surfaces:
 *   - A2DP latency tuner      NVKEY 0xE440 (21 B, stock 865.10 seed)
 *   - Global chime volume     NVKEY 0xE084 (20 B, stock seed, byte 1 = level)
 *   - ANC/PassThru gain       RACE 0x0E06 subcmd 0x0F (live) + NVKEY 0xE1E0 bytes 4..7 (persist)
 *   - Ear Tip Fit Test        RACE 0x0E13 start -> 0x0E13 indication (payload[13]/[14])
 *   - Ambient & Wind Meter    RACE 0x0E15 type 0x03 (ambient, 11 B) / type 0x02 (wind, 4 B)
 *   - PEQ persistence (v1.6.0 fix): NVKEY 0xE401 -> 0xE402 group table,
 *     coef 0xE42C..0xE42F, and PeqController.getGroupIndex (0x0901, 4-byte reply)
 * All NVKEY writes are dual-bud: Agent direct + Partner via 0x0D01 relay,
 * with read-back verification on both (writeNvkeyDualAndVerify).
 */
import { describe, expect, it } from "vitest";
import { RaceClient, RACE_CMD } from "../src/lib/race";
import type { PeerDestination } from "../src/lib/race";
import { AWS_PEER_TYPE } from "../src/lib/race";
import {
  NVKEY_A2DP_LATENCY, NVKEY_ANC_STATUS, NVKEY_CHIME_VOLUME,
  STOCK_A2DP_LATENCY_RAW, STOCK_CHIME_VOLUME_RAW,
  readA2dpLatency, readAncRuntimeGain, readChimeVolume,
  readEnvironmentDetection, runEarTipFitTest, setAncRuntimeGain,
  setChimeVolume, writeA2dpLatency,
} from "../src/lib/dspControls";
import { PeqController, createDefaultBands } from "../src/lib/peq";
import { VirtualTbDevice } from "./virtualDevice";

const PEER: PeerDestination = { type: AWS_PEER_TYPE, id: 0x06 };

function setup() {
  const device = new VirtualTbDevice();
  const race = new RaceClient(device);
  return { device, race };
}

describe("Pro DSP Controls — VirtualTbDevice", () => {
  it("seeds stock DSP NVKEYs so the UI's initial reads succeed (agent + partner)", async () => {
    const { device, race } = setup();
    expect(await readA2dpLatency(race)).toMatchObject({
      normalMs: 140, normalExtMs: 140, gameMs: 100, gameExtMs: 140,
    });
    expect(device.nvkeys.get(NVKEY_A2DP_LATENCY)).toEqual(STOCK_A2DP_LATENCY_RAW);
    expect(await readChimeVolume(race)).toMatchObject({ level: 13, maxLevel: 15 });
    expect(device.nvkeys.get(NVKEY_CHIME_VOLUME)).toEqual(STOCK_CHIME_VOLUME_RAW);
    expect(await readAncRuntimeGain(race)).toMatchObject({ ancGainDb: 0, passthruGainDb: 0 });
    // Chip name for PeqController.resolveChipFamily / readChipName.
    expect(await race.readChipName()).toBe("AB1571AM");
    await race.close();
  });

  it("A2DP latency: writeA2dpLatency persists to 0xE440 on both buds, preserving bytes 0 and 9..20", async () => {
    const { device, race } = setup();
    const res = await writeA2dpLatency(race, PEER, {
      normalMs: 100, normalExtMs: 100, gameMs: 70, gameExtMs: 90,
    });
    expect(res).toMatchObject({ normalMs: 100, gameMs: 70, gameExtMs: 90 });
    for (const store of [device.nvkeys, device.peerNvkeys]) {
      const raw = store.get(NVKEY_A2DP_LATENCY)!;
      expect(raw.length).toBe(21);
      expect(Array.from(raw.subarray(9))).toEqual(Array.from(STOCK_A2DP_LATENCY_RAW.subarray(9)));
      expect(raw[0]).toBe(STOCK_A2DP_LATENCY_RAW[0]);
    }
    expect(await readA2dpLatency(race)).toMatchObject({ normalMs: 100, gameMs: 70 });
    await race.close();
  });

  it("Chime volume: setChimeVolume changes only byte 1 of 0xE084 on both buds", async () => {
    const { device, race } = setup();
    const res = await setChimeVolume(race, PEER, 5);
    expect(res.level).toBe(5);
    for (const store of [device.nvkeys, device.peerNvkeys]) {
      const raw = store.get(NVKEY_CHIME_VOLUME)!;
      expect(raw[1]).toBe(5);
      expect(Array.from(raw.filter((_, i) => i !== 1))).toEqual(
        Array.from(STOCK_CHIME_VOLUME_RAW.filter((_, i) => i !== 1)),
      );
    }
    await race.close();
  });

  it("ANC gain: live 0x0E06/0x0F applies, persist writes only bytes 4..7 of 0xE1E0 on both buds, never calibration keys", async () => {
    const { device, race } = setup();
    const res = await setAncRuntimeGain(race, PEER, {
      ancGainDb: -3, passthruGainDb: 4.5, persist: true,
    });
    expect(res.appliedLive).toBe(true);
    expect(res.persisted).toBe(true);
    expect(res).toMatchObject({ ancGainDb: -3, passthruGainDb: 4.5 });
    // Live gain sent was the ANC gain (stock 0xE1E0 filter byte 1 = 1 < 5).
    expect(device.liveAncGainDb).toBe(-3);
    for (const store of [device.nvkeys, device.peerNvkeys]) {
      const raw = store.get(NVKEY_ANC_STATUS)!;
      expect(raw.length).toBe(12);
      expect(raw[1]).toBe(0x01); // filter byte preserved
      expect(raw[4] | (raw[5] << 8)).toBe(0xfed4); // -300 = -3.00 dB, int16 LE
      expect(raw[6] | (raw[7] << 8)).toBe(450); // +4.50 dB
      // Calibration-safety invariant: factory keys are never written.
      expect(store.has(0xe1e5)).toBe(false);
      expect(store.has(0xe1c0)).toBe(false);
    }
    expect(await readAncRuntimeGain(race)).toMatchObject({ ancGainDb: -3, passthruGainDb: 4.5 });
    await race.close();
  });

  it("Ear Tip Fit Test: 0x0E13 indication maps agent/partner sealing codes to left/right good", async () => {
    const { race } = setup();
    const res = await runEarTipFitTest(race, { timeoutMs: 3000 });
    expect(res).toMatchObject({ left: "good", right: "good", leftScore: 0, rightScore: 0 });
    await race.close();
  });

  it("Ambient & Wind Meter: 0x0E15 replies parse (supported, level, FF/FB, noise, no wind)", async () => {
    const { race } = setup();
    const res = await readEnvironmentDetection(race, 1000);
    expect(res).toEqual({
      supported: true, level: 2, ffDb: -4.5, fbDb: 1.25,
      agentNoiseDb: -52, partnerNoiseDb: -54,
      windDetected: false, windGainDb: 0,
    });
    await race.close();
  });

  it("PEQ v1.6.0 persistence: saveCustomSlot writes 0xE42C + registers 0xE402 on both buds; getGroupIndex round-trips", async () => {
    const { device, race } = setup();
    const peq = new PeqController(race);
    expect(await peq.resolveChipFamily()).toBe("ab157x");
    const bands = createDefaultBands();
    bands[0] = { ...bands[0], enabled: true, gain: 3 };
    expect(await peq.saveCustomSlot(1, bands, 0, { chipFamily: "ab157x" })).toBe(true);
    for (const store of [device.nvkeys, device.peerNvkeys]) {
      expect(store.get(0xe42c)?.length).toBeGreaterThan(0);
      const group = store.get(0xe402)!;
      expect(group).toBeDefined();
      // Group table must reference the custom coef key 0xE42C.
      expect(group.includes(0x2c) && group.includes(0xe4)).toBe(true);
    }
    await peq.setGroupIndex(1);
    expect(await peq.getGroupIndex()).toBe(1);
    // RACE_CMD sanity: the device answered the 0x0901 query, not a timeout.
    expect(RACE_CMD.HOSTAUDIO_MMI_GET_ENUM).toBe(0x0901);
    await race.close();
  });
});
