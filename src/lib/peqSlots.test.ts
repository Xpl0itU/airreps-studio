import { afterEach, describe, expect, it, vi } from "vitest";
import { DemoTransport } from "./demo/airoha";
import { RaceClient } from "./race";
import { YfyDevice } from "./yfy";
import {
  PEQ_NVKEY_AB1562,
  PEQ_NVKEY_AB157X,
  PeqController,
  createDefaultBands,
  groupToPresetIndex,
  presetIndexToGroup,
} from "./peq";
import { decodePeqCoefs } from "./peqDecode";

const curve = (first: number) => createDefaultBands([first, 0, 0, 0, 0, 0, 0, 0, 0, 0]);

async function connect(profile: ConstructorParameters<typeof DemoTransport>[0] = "865.10-ultra") {
  const buds = new DemoTransport(profile);
  const race = new RaceClient(buds);
  const yfy = new YfyDevice(race);
  await yfy.handshakeAndRead();
  opened.push(race);
  return { buds, race, yfy, peq: new PeqController(race) };
}
const opened: RaceClient[] = [];
afterEach(async () => {
  for (const race of opened.splice(0)) await race.close();
});

describe("saving a sound switches on that sound", () => {
  it("counts groups from 1 and presets from 0", () => {
    expect(groupToPresetIndex(6)).toBe(5);
    expect(presetIndexToGroup(5)).toBe(6);
  });

  // What a Pro 3 V7 TB logged: five sounds of the maker plus three slots. Writing the group
  // number as the preset turned on the slot after the one that was saved.
  it("plays slots 1 to 4 right after saving each of them", async () => {
    const { buds, yfy, peq } = await connect();
    for (const slot of [1, 2, 3, 4]) {
      const saved = await peq.saveCustomSlotDetailed(slot, curve(slot), undefined, { activate: true });
      expect(saved).toMatchObject({ ok: true, groupIndex: 5 + slot, activated: true, partner: "written" });
      const settings = await yfy.setEqPreset(groupToPresetIndex(saved.groupIndex!));
      expect(settings).toMatchObject({ eqPresetIndex: 4 + slot, eqPresetCount: 5 + slot });
      expect(buds.playingPeqKey).toBe(PEQ_NVKEY_AB157X.customCoefBase + slot - 1);
      expect(await peq.getGroupIndex()).toBe(saved.groupIndex);
    }
  });

  it("uses the other set of records on an AB1562 pair", async () => {
    const { buds, peq } = await connect("505.190");
    await peq.saveCustomSlotDetailed(2, curve(3), undefined, { activate: true });
    expect(buds.playingPeqKey).toBe(PEQ_NVKEY_AB1562.customCoefBase + 1);
    expect([...buds.nvkeys.keys()].filter((k) => k >= 0xe400 && k < 0xe440)).toEqual([]);
  });

  it("ignores a preset that isn't on the list, like the earbuds", async () => {
    const { yfy } = await connect();
    expect((await yfy.setEqPreset(4)).eqPresetIndex).toBe(4);
    expect((await yfy.setEqPreset(9)).eqPresetIndex).toBe(4);
  });

  it("says when only the connected earbud got the sound", async () => {
    const { buds, peq } = await connect();
    buds.peerConnected = false;
    expect(await peq.saveCustomSlotDetailed(1, curve(2))).toMatchObject({ ok: true, partner: "missing" });
    expect(buds.peerNvkeys.has(PEQ_NVKEY_AB157X.customCoefBase)).toBe(false);
  });

  it("puts an earlier record back bit by bit", async () => {
    const { buds, race, peq } = await connect();
    await peq.saveCustomSlot(4, curve(5));
    const key = PEQ_NVKEY_AB157X.customCoefBase + 3;
    const before = (await race.readNvkey(key))!;
    await peq.saveCustomSlot(4, curve(-5));
    await peq.saveSlotCoefs(4, before);
    expect(buds.nvkeys.get(key)).toEqual(before);
    expect(decodePeqCoefs(before)!.bands).toMatchObject([{ freq: 32, gain: 5 }]);
  });

  it("says so when the other earbud leaves in the middle of a save", async () => {
    const { race, peq } = await connect();
    vi.spyOn(race, "relayFrame").mockRejectedValue(new Error("Timeout"));
    expect(await peq.saveCustomSlotDetailed(1, curve(2))).toMatchObject({ ok: true, partner: "missing" });
  });

  it("tells listeners after every write of a slot, also a failed one", async () => {
    const { race, peq } = await connect();
    const changed = vi.fn();
    const stop = peq.onChange(changed);
    await peq.saveCustomSlot(1, curve(1));
    vi.spyOn(race, "writeNvkey").mockRejectedValueOnce(new Error("Timeout"));
    await expect(peq.saveCustomSlot(1, curve(1))).rejects.toThrow("Timeout");
    expect(changed.mock.calls).toEqual([["slots"], ["slots"]]);
    await peq.saveCustomSlotDetailed(1, curve(1), undefined, { activate: true });
    expect(changed.mock.calls.slice(2)).toEqual([["choice"], ["slots"]]);
    stop();
    await peq.saveCustomSlot(1, curve(1));
    expect(changed).toHaveBeenCalledTimes(4);
  });
});

describe("a live preview", () => {
  it("plays until another sound is picked", async () => {
    const { buds, yfy, peq } = await connect();
    expect(await peq.applyRealtime(curve(4))).toBe(true);
    expect(decodePeqCoefs(buds.livePeq)!.bands).toMatchObject([{ freq: 32, gain: 4 }]);
    await yfy.setEqPreset(1);
    expect(buds.livePeq).toBeNull();
  });

  it("reports a refusal instead of failing", async () => {
    const { buds, peq } = await connect();
    buds.liveEqRefused = true;
    expect(await peq.applyRealtime(curve(4))).toBe(false);
    expect(buds.livePeq).toBeNull();
  });
});
