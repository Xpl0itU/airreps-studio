import { afterEach, beforeEach, describe, expect, it } from "vitest";
import { HUILIAN_EQ_CUSTOM_ID } from "../lib/huilian";
import { DEFAULT_FREQUENCIES, PEQ_NVKEY_AB157X } from "../lib/peq";
import { MESSAGES } from "../testing/messages";
import { closeSessions, huilianSession, yfySession } from "../testing/soundSessions";
import { sendable } from "./curve";
import { earbudState, readEarbudSounds, readHuilianEq, type EarbudSound } from "./earbudSounds";
import { gallerySound } from "./gallery";
import { forgetPairsForTest, pairMemory, rememberSlot } from "./pairMemory";
import { gainsOf, playingOn, soundPicture } from "./playing";
import { chooseHuilianStyle, saveToSlot, tryCurve } from "./send";
import { playingTitle, type Translate } from "./titles";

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
    rememberSlot(after, 2, { ...pairMemory(after).slots[2]!, sig: "other" });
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
