import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { HUILIAN_EQ_CUSTOM_ID, HUILIAN_EQ_PARAM_TYPE } from "../lib/huilian";
import { DEFAULT_FREQUENCIES, PEQ_NVKEY_AB157X, createDefaultBands } from "../lib/peq";
import { MESSAGES } from "../testing/messages";
import { closeSessions, huilianSession, yfySession } from "../testing/soundSessions";
import { sendable } from "./curve";
import { bandsSig, earbudState, readEarbudSounds, readHuilianEq, setEarbudState, type EarbudSound } from "./earbudSounds";
import { gallerySound } from "./gallery";
import { forgetPairsForTest, pairMemory, rememberSlot } from "./pairMemory";
import { gainsOf, playingOn, soundPicture } from "./playing";
import { chooseHuilianStyle, saveHuilian, saveToSlot, tryCurve } from "./send";
import { playingTitle, soundTitle, type Translate } from "./titles";

const t: Translate = (key, params = {}) =>
  Object.entries(params).reduce((text, [name, value]) => text.replace(`{${name}}`, String(value)), MESSAGES.en[key]);
const vocal = gallerySound("vocal")!.bands;

beforeEach(forgetPairsForTest);
afterEach(closeSessions);

function soundsOf(s: { id: number }): EarbudSound[] {
  const { sounds } = earbudState(s);
  if (!Array.isArray(sounds)) throw new Error("not read");
  return sounds;
}

describe("telling two curves apart", () => {
  it("looks at the place of a band when the earbuds take nothing but gains", () => {
    const onlyGains = [HUILIAN_EQ_PARAM_TYPE.GAIN];
    const [bass, treble] = [createDefaultBands([3]), createDefaultBands([0, 0, 0, 0, 0, 0, 0, 0, 0, 3])];
    expect(bandsSig(bass, onlyGains)).not.toBe(bandsSig(treble, onlyGains));
    expect(bandsSig(bass, onlyGains)).toBe(bandsSig(bass.map((b) => ({ ...b, freq: b.freq + 5, q: 2 })), onlyGains));
  });
});

describe("the name of what plays", () => {
  it("is the maker's sound, then the curve that is tried, then the slot by its name", async () => {
    const { session } = await yfySession();
    const title = (s = session) => playingTitle(t, "yfy", playingOn(s, earbudState(s)), pairMemory(s));
    expect(title()).toBeNull();
    await readEarbudSounds(session, "all");
    expect(title()).toBe("Built-in 1");

    const curve = sendable(session, earbudState(session), vocal, null);
    const sound = { curve, name: "Evening", bands: vocal, base: null };
    await tryCurve(session, sound);
    expect(title()).toBe("Evening");

    const { settings } = await saveToSlot(session, 2, sound);
    const after = { ...session, settings: settings! };
    await readEarbudSounds(after, "all");
    expect(title(after)).toBe("Evening");
    // Another app put something else in the slot, so the old name must not stay on it.
    const kept = pairMemory(after).slots[2]!;
    // A ready-made sound is named when it is shown, in the language of that moment.
    rememberSlot(after, 2, { ...kept, name: "", origin: "vocal" });
    expect(title(after)).toBe(MESSAGES.en["sound.preset.vocal"]);
    expect(playingTitle((key) => MESSAGES.zh[key], "yfy", playingOn(after, earbudState(after)), pairMemory(after))).toBe(MESSAGES.zh["sound.preset.vocal"]);
    rememberSlot(after, 2, { ...kept, sig: "other" });
    expect(title(after)).toBe(MESSAGES.en["sound.ownCurve"]);
  });

  it("is the maker's own word for a style on Huilian earbuds", async () => {
    const { session } = await huilianSession();
    const title = () => playingTitle(t, "huilian", playingOn(session, earbudState(session)), pairMemory(session as never));
    expect(title()).toBeNull();
    await readHuilianEq(session);
    await chooseHuilianStyle(session, 0);
    expect(title()).toBe(MESSAGES.en["sound.hlStyle.0"]);
    await chooseHuilianStyle(session, HUILIAN_EQ_CUSTOM_ID);
    expect(title()).not.toBe(MESSAGES.en["sound.hlStyle.0"]);
  });
});

describe("the owner's curve on Huilian earbuds", () => {
  it("keeps its name after it was saved, and has none when it was only read", async () => {
    const { session } = await huilianSession();
    await readHuilianEq(session);
    const title = () => playingTitle(t, "huilian", playingOn(session, earbudState(session)), pairMemory(session as never));
    const curve = sendable(session, earbudState(session), vocal, null);
    await saveHuilian(session, { curve, name: "Evening", bands: vocal, base: null });
    expect(title()).toBe("Evening");
    setEarbudState(session, { live: null });
    expect(title()).toBe(MESSAGES.en["sound.ownCurve"]);
  });
});

describe("Huilian earbuds that miss an answer", () => {
  it("are asked a second time whether they have an equalizer", async () => {
    const { session } = await huilianSession();
    const ask = vi.spyOn(session.hl, "readCustomEqCapabilities").mockResolvedValueOnce(null);
    await readHuilianEq(session);
    expect(ask).toHaveBeenCalledTimes(2);
    expect(earbudState(session).huilian).toMatchObject({ caps: { freqCount: 10 } });
  });

  it("don't get a curve called playing when their styles are unknown", async () => {
    const { session } = await huilianSession();
    await readHuilianEq(session);
    const curve = sendable(session, earbudState(session), vocal, null);
    await saveHuilian(session, { curve, name: "", bands: vocal, base: null });
    vi.spyOn(session.hl, "readEqPresets").mockResolvedValue(null);
    await readHuilianEq(session, true);
    setEarbudState(session, { live: null });
    expect(earbudState(session).huilian).toMatchObject({ saved: { sig: curve.sig } });
    expect(playingOn(session, earbudState(session))).toEqual({ kind: "unknown" });
  });
});

describe("the small picture of a stored sound", () => {
  it("is what the owner drew, or the whole curve around its average", async () => {
    const { session } = await yfySession();
    await readEarbudSounds(session, "all");
    const [maker] = soundsOf(session);
    const own = soundPicture(maker, pairMemory(session))!(DEFAULT_FREQUENCIES);
    expect(Math.abs(own.reduce((a, b) => a + b, 0))).toBeLessThan(1e-6);
    expect(Math.max(...own)).toBeGreaterThan(1);

    const curve = sendable(session, earbudState(session), vocal, maker);
    const { settings } = await saveToSlot(session, 1, { curve, name: "", bands: vocal, base: maker.key });
    const after = { ...session, settings: settings! };
    await readEarbudSounds(after, "all");
    const slot = soundsOf(after).find((x) => x.slot === 1)!;
    expect(soundPicture(slot, pairMemory(after))!(DEFAULT_FREQUENCIES)).toEqual(gainsOf(vocal));
    expect(soundPicture({ ...slot, curve: null, sig: null }, pairMemory(after))).toBeNull();
  });
});

describe("the list of sounds on the earbuds", () => {
  it("is asked for twice before it counts as unreadable, and never as empty", async () => {
    const { session } = await yfySession();
    const read = vi.spyOn(session.race, "readNvkey");
    const lost = new Error("timeout");
    read.mockRejectedValueOnce(lost);
    await readEarbudSounds(session, "all");
    expect(soundsOf(session).length).toBeGreaterThan(0);

    read.mockRejectedValueOnce(lost).mockRejectedValueOnce(lost);
    await readEarbudSounds(session, "all", true);
    expect(earbudState(session).sounds).toBe("unreadable");
  });

  it("keeps a slot whose sound can't be read apart from an empty one", async () => {
    const { buds, session } = await yfySession();
    const curve = sendable(session, earbudState(session), vocal, null);
    const { settings } = await saveToSlot(session, 1, { curve, name: "Evening", bands: vocal, base: null });
    const after = { ...session, settings: settings! };
    const slotKey = PEQ_NVKEY_AB157X.customCoefBase;
    const record = buds.nvkeys.get(slotKey)!;
    buds.nvkeys.set(slotKey, new Uint8Array([1, 2, 3]));
    await readEarbudSounds(after, "all", true);
    const slot = soundsOf(after).find((x) => x.slot === 1)!;
    expect(slot).toMatchObject({ curve: null, sig: null });
    expect(soundTitle(t, slot, pairMemory(after))).toBe("Could not be read");
    expect(soundsOf(after).some((x) => x.slot === 2)).toBe(false);

    buds.nvkeys.set(slotKey, record);
    await readEarbudSounds(after, "all", true);
    expect(soundTitle(t, soundsOf(after).find((x) => x.slot === 1)!, pairMemory(after))).toBe("Evening");
  });

  it("leaves out an entry that holds no curve and keeps the places of the others", async () => {
    const { buds, session } = await yfySession();
    const list = buds.nvkeys.get(PEQ_NVKEY_AB157X.groupBase)!;
    // One group without a curve in front of the ones that are there.
    buds.nvkeys.set(PEQ_NVKEY_AB157X.groupBase, new Uint8Array([list[0] + 1, 0, 0, 0, ...list.slice(2)]));
    await readEarbudSounds(session, "all");
    const sounds = soundsOf(session);
    expect(sounds).toHaveLength(list[0]);
    expect(sounds[0]).toMatchObject({ presetIndex: 1, builtIn: 1 });
  });
});
