import { afterEach, beforeEach, describe, expect, it, vi } from "vitest";
import { PEQ_NVKEY_AB157X, computeFrequencyResponse, createDefaultBands, type EqBand } from "../lib/peq";
import { decodePeqCoefs, liveCoefs } from "../lib/peqDecode";
import type { DemoTransport } from "../lib/demo/airoha";
import { HuilianDemoTransport } from "../lib/demo/huilian";
import type { HuilianSession, Session, YfySession } from "../session";
import { bluetrumSession, closeSessions, huilianSession, yfySession, yfySessionOn } from "../testing/soundSessions";
import { FIXED_FREQS, FixedBandsTransport } from "../testing/fixedBands";
import { ownSound, sendable, type DrawnCurve, type NamedCurve } from "./curve";
import { earbudState, readEarbudSounds, readHuilianEq, readHuilianOwn, setEarbudState } from "./earbudSounds";
import { gallerySound } from "./gallery";
import { forgetPairsForTest, pairMemory } from "./pairMemory";
import { curveState, playingOn } from "./playing";
import {
  chooseHuilianStyle,
  chooseSound,
  endTrial,
  forgetLostSlots,
  keepTrial,
  lostSlots,
  noteLive,
  playAgain,
  playOriginal,
  putSlotsBack,
  saveHuilian,
  saveToSlot,
  setHuilianLevel,
  storedCurve,
  trialRunning,
  trialSlotCopy,
  tryCurve,
  tryInSlot,
} from "./send";

const FREQS = Array.from({ length: 120 }, (_, i) => 30 * (16000 / 30) ** (i / 119));
const SLOT_KEY = PEQ_NVKEY_AB157X.customCoefBase;
const vocal = gallerySound("vocal")!.bands;
const deep = gallerySound("bass-boost")!.bands;

beforeEach(forgetPairsForTest);
afterEach(closeSessions);

/** The curve as the page hands it over, on top of the maker's sound when that was read. */
function named(s: Session, bands: EqBand[], { onTop = true, name = "Test" } = {}): NamedCurve {
  const state = earbudState(s);
  const own = onTop && s.chipset === "yfy" ? ownSound(state, pairMemory(s)) : null;
  return { curve: sendable(s, state, bands, own), name, bands, base: own?.key ?? null };
}

/** The same on Huilian earbuds, once their maker's sound was read. */
function onOriginal(s: HuilianSession, bands: EqBand[]): NamedCurve & { curve: DrawnCurve } {
  const own = ownSound(earbudState(s), pairMemory(s as unknown as YfySession));
  if (!own) throw new Error("no maker's sound");
  return { curve: sendable(s, earbudState(s), bands, own), name: "Test", bands, base: own.key };
}

/** What the state pill shows for this curve. */
const pill = (s: Session, { curve }: NamedCurve) =>
  curveState(playingOn(s, earbudState(s)), curve.sig, s.chipset === "yfy" ? pairMemory(s) : undefined);

/** The page keeps the newest settings in the session and reads again when the sound changed. */
async function withSettings(s: YfySession, settings: YfySession["settings"] | null): Promise<YfySession> {
  const next = settings ? { ...s, settings } : s;
  await readEarbudSounds(next, "all");
  return next;
}

async function connected(profile?: Parameters<typeof yfySession>[0]) {
  const { buds, session } = await yfySession(profile);
  session.race.getAudioChannel = async () => "left";
  await readEarbudSounds(session, "all");
  return { buds, session };
}

describe("the state of a curve on TigerBuilder earbuds", () => {
  it("is not on the earbuds, then tried, then saved, and stays saved", async () => {
    const { buds, session } = await connected();
    const sound = named(session, vocal);
    expect(pill(session, sound)).toBe("draft");

    expect(await tryCurve(session, sound)).toBe(true);
    expect(pill(session, sound)).toBe("trying");
    expect(buds.livePeq).toEqual(liveCoefs(sound.curve.coefs!));

    const out = await saveToSlot(session, 2, sound);
    expect(out.onlyOn).toBeNull();
    const after = await withSettings(session, out.settings);
    expect(pill(after, sound)).toBe("saved");
    expect(buds.playingPeqKey).toBe(SLOT_KEY + 1);

    // Another change is not on the earbuds, and the saved one is again once it is back.
    expect(pill(after, named(after, deep))).toBe("draft");
    expect(pill(after, sound)).toBe("saved");
  });

  it("is read from the earbuds again after a reload, not remembered as sent", async () => {
    const { buds, session } = await connected();
    const sound = named(session, vocal);
    await saveToSlot(session, 1, sound);

    const again = await yfySessionOn(buds);
    expect(playingOn(again, earbudState(again)).kind).toBe("checking");
    await readEarbudSounds(again, "all");
    expect(pill(again, sound)).toBe("saved");
    expect(pill(again, named(again, deep))).toBe("draft");
  });

  it("ends the trial of a curve when a stored sound is chosen, also the one underneath", async () => {
    const { buds, session } = await connected();
    const sound = named(session, vocal);
    await tryCurve(session, sound);
    const sounds = earbudState(session).sounds;
    if (!Array.isArray(sounds)) throw new Error("not read");
    const under = sounds.find((x) => x.presetIndex === session.settings.eqPresetIndex)!;

    await chooseSound(session, under);
    expect(buds.livePeq).toEqual(liveCoefs(under.curve!.coefs));
    expect(pill(session, sound)).toBe("draft");
    // Later changes in the editor are no longer sent by themselves.
    expect(earbudState(session)).toMatchObject({ live: null, follow: false });
  });

  it("never says that a refused curve plays", async () => {
    const { buds, session } = await connected();
    buds.liveEqRefused = true;
    const sound = named(session, vocal);
    expect(await tryCurve(session, sound)).toBe(false);
    expect(await tryCurve(session, sound)).toBe(false);
    expect(earbudState(session)).toMatchObject({ live: null, refused: 2, follow: false });
    expect(pill(session, sound)).toBe("draft");
  });

  it("remembers what played before the first curve, and which curves have played", async () => {
    const { session } = await connected();
    const s = await withSettings(session, await session.yfy.setEqPreset(2));
    const [first, second] = [named(s, vocal), named(s, deep)];
    await tryCurve(s, first);
    const saved = await withSettings(s, (await saveToSlot(s, 1, second)).settings);
    expect(earbudState(saved)).toMatchObject({ before: 2, played: [first.curve.sig, second.curve.sig] });
  });

  it("stays saved when another built-in sound played in between", async () => {
    const { session } = await connected();
    const sound = named(session, vocal);
    const saved = await withSettings(session, (await saveToSlot(session, 1, sound)).settings);
    const bySlot = (slot: number | null, builtIn: number | null) => {
      const { sounds } = earbudState(saved);
      if (!Array.isArray(sounds)) throw new Error("not read");
      return sounds.find((x) => x.slot === slot && x.builtIn === builtIn)!;
    };

    // New changes are added to the sound that plays now.
    const other = await withSettings(saved, await chooseSound(saved, bySlot(null, 3)));
    expect(ownSound(earbudState(other), pairMemory(other))?.builtIn).toBe(3);
    expect(named(other, vocal).curve.sig).not.toBe(sound.curve.sig);

    // The slot was made on the first one, so the same curve in the editor matches it again.
    const back = await withSettings(other, await chooseSound(other, bySlot(1, null)));
    expect(ownSound(earbudState(back), pairMemory(back))?.builtIn).toBe(1);
    expect(pill(back, named(back, vocal))).toBe("saved");
  });

  it("says when a save reached one earbud only, until it is saved on both", async () => {
    const { buds, session } = await connected();
    buds.peerConnected = false;
    const sound = named(session, vocal);
    const out = await saveToSlot(session, 1, sound);
    expect(out.onlyOn).toMatch(/left|right|unknown/);
    const after = await withSettings(session, out.settings);
    expect(pill(after, sound)).toBe("oneSide");

    buds.peerConnected = true;
    await saveToSlot(after, 1, sound);
    expect(pairMemory(after).oneSided).toEqual({});
    expect(pill(after, sound)).toBe("saved");
  });

  it("knows a curve something else sent, such as an AI agent", async () => {
    const { session } = await connected();
    noteLive(session, vocal, "Vocal Clarity");
    expect(pill(session, named(session, vocal, { onTop: false }))).toBe("trying");
    expect(playingOn(session, earbudState(session))).toMatchObject({ temporary: true, sent: { name: "Vocal Clarity" } });
  });

  it("starts empty with the next pair, and ignores late answers of the last one", async () => {
    const { session: first } = await connected();
    await tryCurve(first, named(first, vocal));
    const { session: second } = await connected();
    setEarbudState(first, { refused: 5 });
    expect(earbudState(second)).toMatchObject({ live: null, refused: 0 });
  });
});

describe("adding to the sound the earbuds came with", () => {
  it("sends the maker's sound plus the change, to a fraction of a dB", async () => {
    const { session } = await connected();
    const own = ownSound(earbudState(session), pairMemory(session))!;
    const { curve } = named(session, vocal);
    const sent = decodePeqCoefs(curve.coefs)!.responseDb(FREQS);
    const exact = own.curve!.responseDb(FREQS).map((v, i) => v + computeFrequencyResponse(vocal, FREQS)[i]);
    const gap = sent.map((v, i) => v - exact[i]);
    const mean = gap.reduce((a, b) => a + b, 0) / gap.length;
    expect(Math.max(...gap.map((g) => Math.abs(g - mean)))).toBeLessThan(0.5);
  });

  it("plays the maker's own record for no change at all", async () => {
    const { session } = await connected();
    const own = ownSound(earbudState(session), pairMemory(session))!;
    expect(named(session, createDefaultBands()).curve.coefs).toEqual(own.curve!.coefs);
  });

  it("replaces it, as before, on earbuds that don't let Studio read their sounds", async () => {
    const { session } = await yfySession();
    session.race.readNvkey = async () => null;
    await readEarbudSounds(session, "all");
    expect(earbudState(session).sounds).toBe("unreadable");
    expect(ownSound(earbudState(session), pairMemory(session))).toBeNull();
    const sound = named(session, vocal);
    expect(pill(session, sound)).toBe("notSent");
    await tryCurve(session, sound);
    expect(pill(session, sound)).toBe("trying");
  });
});

describe("Hold for original", () => {
  it("counts refusals until the earbuds take a temporary curve again", async () => {
    const { buds, session } = await connected();
    const sound = named(session, deep);
    await saveToSlot(session, 1, sound);
    buds.liveEqRefused = true;
    expect(await playOriginal(session, sound.curve, null)).toBe(false);
    expect(await playOriginal(session, sound.curve, null)).toBe(false);
    expect(earbudState(session)).toMatchObject({ original: false, refused: 2 });

    buds.liveEqRefused = false;
    expect(await playOriginal(session, sound.curve, null)).toBe(true);
    expect(earbudState(session)).toMatchObject({ original: true, refused: 0 });
  });

  it("plays the maker's sound and brings the curve back", async () => {
    const { buds, session } = await connected();
    const sound = named(session, deep);
    await tryCurve(session, sound);
    const own = ownSound(earbudState(session), pairMemory(session))!;

    await playOriginal(session, sound.curve, own);
    expect(earbudState(session).original).toBe(true);
    const heard = decodePeqCoefs(buds.livePeq)!;
    const level = heard.responseDb(FREQS).map((v, i) => v - own.curve!.responseDb(FREQS)[i]);
    expect(Math.max(...level) - Math.min(...level)).toBeLessThan(0.05);

    await playAgain(session, sound.curve);
    expect(buds.livePeq).toEqual(liveCoefs(sound.curve.coefs!));
    expect(pill(session, sound)).toBe("trying");
  });

  it("tries a second time when the curve doesn't come back at once", async () => {
    const { buds, session } = await connected();
    const sound = named(session, deep);
    await tryCurve(session, sound);
    await playOriginal(session, sound.curve, null);
    const apply = session.peq.applyRealtimeCoefs.bind(session.peq);
    const once = vi.spyOn(session.peq, "applyRealtimeCoefs").mockRejectedValueOnce(new Error("timeout")).mockImplementation(apply);
    expect(await playAgain(session, sound.curve)).toBe(true);
    expect(once).toHaveBeenCalledTimes(2);
    expect(buds.livePeq).toEqual(liveCoefs(sound.curve.coefs!));
  });
});

describe("trying a curve in slot 4", () => {
  it("puts back what was there and what played", async () => {
    const { buds, session } = await connected();
    const kept = named(session, deep, { name: "Mine" });
    let s = await withSettings(session, (await saveToSlot(session, 4, kept)).settings);
    s = await withSettings(s, await s.yfy.setEqPreset(1));
    const record = buds.nvkeys.get(SLOT_KEY + 3);

    s = await withSettings(s, (await tryInSlot(s, named(s, vocal))).settings);
    expect(trialRunning(s)).toBe(true);
    expect(buds.nvkeys.get(SLOT_KEY + 3)).not.toEqual(record);

    // A second curve in between must not become the one to go back to.
    s = await withSettings(s, (await tryInSlot(s, named(s, createDefaultBands([1])))).settings);
    const back = await endTrial(s);
    expect(back).toMatchObject({ onlyOn: null, stays: false });
    s = await withSettings(s, back.settings);
    expect(buds.nvkeys.get(SLOT_KEY + 3)).toEqual(record);
    expect(s.settings.eqPresetIndex).toBe(1);
    expect(trialRunning(s)).toBe(false);
    expect(pairMemory(s).slots[4]?.name).toBe("Mine");
  });

  it("offers to put back only what is in the slot now", async () => {
    const { session } = await connected();
    expect(trialSlotCopy(session)).toBeNull();
    const s = await withSettings(session, (await saveToSlot(session, 4, named(session, deep))).settings);
    const kept = trialSlotCopy(s);
    expect(kept).toEqual(pairMemory(s).slots[4]);

    // Another app wrote to it and Studio couldn't read that: the old copy is not what was there.
    const { sounds } = earbudState(s);
    if (!Array.isArray(sounds)) throw new Error("not read");
    setEarbudState(s, { sounds: sounds.map((x) => (x.slot === 4 ? { ...x, curve: null, sig: null } : x)) });
    expect(trialSlotCopy(s)).toBeNull();
    await tryInSlot(s, named(s, vocal));
    expect(pairMemory(s).trial?.before).toBeNull();
  });

  it("says when the curve stays there, because the slot was empty before", async () => {
    const { session } = await connected();
    const s = await withSettings(session, (await tryInSlot(session, named(session, vocal, { name: "Evening" }))).settings);
    expect(await endTrial(s)).toMatchObject({ onlyOn: null, stays: true });
    expect(pairMemory(s).slots[4]?.name).toBe("Evening");
  });

  it("says when only one earbud got the old sound back", async () => {
    const { buds, session } = await connected();
    let s = await withSettings(session, (await saveToSlot(session, 4, named(session, deep))).settings);
    s = await withSettings(s, (await tryInSlot(s, named(s, vocal))).settings);
    buds.peerConnected = false;
    expect(await endTrial(s)).toMatchObject({ onlyOn: "left", stays: false });
    expect(pairMemory(s).oneSided[4]).toBe("left");
  });

  it("can be kept", async () => {
    const { session } = await connected();
    const sound = named(session, vocal);
    const s = await withSettings(session, (await tryInSlot(session, sound)).settings);
    keepTrial(s);
    expect(trialRunning(s)).toBe(false);
    expect(pill(s, sound)).toBe("saved");
  });

  it("remembers what to go back to before anything is written", async () => {
    const { session } = await connected();
    session.peq.saveSlotCoefs = async () => {
      expect(pairMemory(session).trial).toMatchObject({ presetIndex: session.settings.eqPresetIndex });
      throw new Error("link lost");
    };
    await expect(tryInSlot(session, named(session, vocal))).rejects.toThrow("link lost");
  });
});

describe("slots that an update emptied", () => {
  it("come back bit by bit, or are forgotten", async () => {
    const { session } = await connected();
    const sound = named(session, vocal, { name: "Evening" });
    const s = await withSettings(session, (await saveToSlot(session, 1, sound)).settings);
    expect(lostSlots(s)).toEqual([]);

    // The list without the slot, as a factory-new firmware has it.
    const sounds = earbudState(s).sounds;
    if (!Array.isArray(sounds)) throw new Error("not read");
    setEarbudState(s, { sounds: sounds.filter((x) => !x.slot) });
    expect(lostSlots(s)).toEqual([1]);
    const write = vi.spyOn(s.peq, "saveSlotCoefs");
    expect(await putSlotsBack(s)).toBeNull();
    expect(write.mock.calls[0].slice(0, 2)).toEqual([1, sound.curve.coefs]);
    expect(pairMemory(s).slots[1]?.name).toBe("Evening");

    setEarbudState(s, { sounds: sounds.filter((x) => !x.slot) });
    forgetLostSlots(s);
    expect(lostSlots(s)).toEqual([]);
  });
});

describe("a save that reached one earbud only", () => {
  const partnerHas = (buds: DemoTransport, key: number) => buds.peerNvkeys.get(key);

  it("is remembered for a slot that is put back too", async () => {
    const { buds, session } = await connected();
    const s = await withSettings(session, (await saveToSlot(session, 1, named(session, vocal))).settings);
    const { sounds } = earbudState(s);
    if (!Array.isArray(sounds)) throw new Error("not read");
    setEarbudState(s, { sounds: sounds.filter((x) => !x.slot) });
    buds.peerConnected = false;
    expect(await putSlotsBack(s)).toBe("left");
    expect(pairMemory(s).oneSided).toEqual({ 1: "left" });
  });

  it("is whole again after saving with both, also in the other earbud's list", async () => {
    const { buds, session } = await connected();
    buds.peerConnected = false;
    const sound = named(session, vocal);
    const s = await withSettings(session, (await saveToSlot(session, 1, sound)).settings);
    expect(pill(s, sound)).toBe("oneSide");
    expect(partnerHas(buds, PEQ_NVKEY_AB157X.groupBase)).not.toEqual(buds.nvkeys.get(PEQ_NVKEY_AB157X.groupBase));

    buds.peerConnected = true;
    expect((await saveToSlot(s, 1, sound)).onlyOn).toBeNull();
    expect(pill(s, sound)).toBe("saved");
    for (const key of [SLOT_KEY, PEQ_NVKEY_AB157X.groupBase]) expect(partnerHas(buds, key)).toEqual(buds.nvkeys.get(key));
  });

  it("is forgotten once something else gave the other earbud the same sound", async () => {
    const { buds, session } = await connected();
    buds.peerConnected = false;
    const s = await withSettings(session, (await saveToSlot(session, 1, named(session, vocal))).settings);
    buds.peerConnected = true;
    await readEarbudSounds(s, "all", true);
    expect(pairMemory(s).oneSided).toEqual({ 1: "left" });

    // As a restored backup does it.
    buds.peerNvkeys.set(SLOT_KEY, buds.nvkeys.get(SLOT_KEY)!);
    await readEarbudSounds(s, "all", true);
    expect(pairMemory(s).oneSided).toEqual({});
  });
});

describe("what plays after a save", () => {
  it("is read again when the answer to the switch got lost", async () => {
    const { session } = await connected();
    const sound = named(session, vocal);
    vi.spyOn(session.yfy, "setEqPreset").mockRejectedValue(new Error("timeout"));
    const out = await saveToSlot(session, 1, sound);
    expect(out.plays).toBe(true);
    expect(pill(await withSettings(session, out.settings), sound)).toBe("saved");
  });

  it("is what the earbuds confirmed first when nothing can be read, and unknown without that", async () => {
    const { session } = await connected();
    vi.spyOn(session.yfy, "setEqPreset").mockRejectedValue(new Error("timeout"));
    vi.spyOn(session.yfy, "readSettings").mockResolvedValue(null);
    expect((await saveToSlot(session, 1, named(session, vocal))).plays).toBe(true);

    vi.spyOn(session.peq, "setGroupIndex").mockRejectedValue(new Error("timeout"));
    expect(await saveToSlot(session, 2, named(session, deep))).toMatchObject({ plays: null, settings: null });
  });

  it("is another sound when the earbuds say so", async () => {
    const { session } = await connected();
    vi.spyOn(session.yfy, "setEqPreset").mockResolvedValue({ ...session.settings, eqPresetIndex: 1 });
    expect((await saveToSlot(session, 1, named(session, vocal))).plays).toBe(false);
  });
});

describe("Huilian earbuds", () => {
  it("play and store one curve of the owner's", async () => {
    const { session } = await huilianSession();
    await readHuilianEq(session);
    const sound = named(session, vocal);
    expect(pill(session, sound)).toBe("draft");
    expect(await tryCurve(session, sound)).toBe(true);
    expect(pill(session, sound)).toBe("trying");
    expect(await saveHuilian(session, sound)).toBe(true);
    expect(pill(session, sound)).toBe("saved");

    await chooseHuilianStyle(session, 2);
    expect(playingOn(session, earbudState(session))).toEqual({ kind: "style", id: 2 });
    expect(pill(session, sound)).toBe("draft");
  });

  it("know the saved curve again after connecting once more", async () => {
    const { session } = await huilianSession();
    await readHuilianEq(session);
    const sound = named(session, deep);
    await saveHuilian(session, sound);
    await readHuilianEq(session, true);
    setEarbudState(session, { live: null });
    expect(pill(session, sound)).toBe("saved");
  });

  it("remember the style a curve took the place of, until one is chosen", async () => {
    const { session } = await huilianSession();
    await readHuilianEq(session);
    await chooseHuilianStyle(session, 2);
    await tryCurve(session, named(session, vocal));
    await tryCurve(session, named(session, deep));
    expect(earbudState(session).styleBefore).toBe(2);
    await chooseHuilianStyle(session, 2);
    expect(earbudState(session).styleBefore).toBeNull();
    await tryCurve(session, named(session, deep));
    await saveHuilian(session, named(session, deep));
    // Undo in the editor goes back to it, also after a save.
    expect(earbudState(session).styleBefore).toBe(2);
  });

  it("say which curve would be lost, also when its first reading got no answer", async () => {
    const { session } = await huilianSession();
    await readHuilianEq(session);
    const sound = named(session, deep);
    await saveHuilian(session, sound);
    const { huilian } = earbudState(session);
    if (!huilian || huilian === "reading") throw new Error("not read");
    setEarbudState(session, { huilian: { ...huilian, saved: null } });
    expect((await storedCurve(session))?.sig).toBe(sound.curve.sig);
  });

  it("count an unanswered curve as refused", async () => {
    const { session } = await huilianSession();
    await readHuilianEq(session);
    session.hl.applyCustomEqGains = async () => {
      throw new Error("Timeout waiting for Huilian response 0xa3");
    };
    expect(await tryCurve(session, named(session, vocal))).toBe(false);
    expect(earbudState(session)).toMatchObject({ live: null, refused: 1 });
  });
});

// The first real pair whose owner could draw a curve (AR-BC4D42).
describe("Huilian earbuds with fourteen fixed bands", () => {
  const start = async () => {
    const made = await huilianSession(new FixedBandsTransport());
    await readHuilianEq(made.session);
    return made;
  };

  it("play the curve at the frequencies they have", async () => {
    const { session, buds } = await start();
    const sound = named(session, vocal);
    expect(sound.curve.bands.map((b) => b.freq)).toEqual([
      25, 50, 75, 150, 300, 600, 1000, 2000, 3000, 6000, 8000, 10000, 12000, 16000,
    ]);
    expect(await tryCurve(session, sound)).toBe(true);
    sound.curve.bands.forEach((b, i) => expect(buds.playing[i]).toBeCloseTo(b.gain));
    await playOriginal(session, sound.curve, null);
    expect(buds.playing).toEqual(Array(14).fill(0));
  });

  it("keep it, and are asked what they kept", async () => {
    const { session, buds } = await start();
    const sound = named(session, vocal);
    expect(await saveHuilian(session, sound)).toBe(true);
    expect(buds.customEqFlash).toHaveLength(464);
    await readHuilianEq(session, true);
    setEarbudState(session, { live: null });
    expect(pill(session, sound)).toBe("saved");
  });

  it("are repaired by the next save after one that stopped halfway", async () => {
    const { session, buds } = await start();
    buds.customEqFlash.set([0x53, 0x4c, 0x45, 0x51, 2, 1, 0, 0, 16, 0, 10, 0, 0xaf, 0x48, 0x1c, 0xd3]);
    buds.customEqFlash.fill(0, 16, 64);
    await readHuilianEq(session, true);
    expect(playingOn(session, earbudState(session)).kind).not.toBe("curve");
    expect(await saveHuilian(session, named(session, vocal))).toBe(true);
  });

  it("are asked again where their bands are, and get nothing while that isn't known", async () => {
    const { session, buds } = await huilianSession(new FixedBandsTransport());
    const read = session.hl.readCustomEqFile.bind(session.hl);
    session.hl.readCustomEqFile = async () => null;
    await readHuilianEq(session);
    const sound = named(session, vocal);
    const before = buds.customEqFlash.slice();
    await expect(saveHuilian(session, sound)).rejects.toThrow();
    await expect(tryCurve(session, sound)).rejects.toThrow();
    expect(buds.customEqFlash).toEqual(before);
    expect(buds.playing).toEqual(Array(14).fill(0));

    session.hl.readCustomEqFile = read;
    expect(await saveHuilian(session, sound)).toBe(true);
    expect(pill(session, named(session, vocal))).toBe("saved");
  });

  it("are only believed when they refuse and keep nothing", async () => {
    const { session, buds } = await start();
    buds.customEqFlash.fill(0);
    buds.refuses = true;
    await expect(saveHuilian(session, named(session, vocal))).rejects.toThrow("The earbuds answered 1");
  });

  it("are read again when they say no and the first answers get lost", async () => {
    const { session, buds } = await start();
    const read = session.hl.readCustomEqFile.bind(session.hl);
    const sound = named(session, vocal);
    // The firmware of the first pair that sent its result says no to every curve and keeps it (#141).
    session.hl.writeCustomEqFile = async (file) => (buds.customEqFlash.set(file), 1);
    let lost = 2;
    session.hl.readCustomEqFile = async () => (lost-- > 0 ? null : read());
    expect(await saveHuilian(session, sound)).toBe(true);
    expect(pill(session, sound)).toBe("saved");

    // With no answer at all nobody knows, and that is neither saved nor refused.
    session.hl.readCustomEqFile = async () => null;
    expect(await saveHuilian(session, named(session, deep))).toBeNull();
    expect(pill(session, named(session, deep))).toBe("trying");
    session.hl.readCustomEqFile = read;
    await readHuilianEq(session, true);
    expect(pill(session, named(session, deep))).toBe("saved");

    // One look at a file without a curve is enough to believe them, also when the next answers get lost.
    let looks = 1;
    session.hl.readCustomEqFile = async () => (looks-- > 0 ? new Uint8Array(464) : null);
    await expect(saveHuilian(session, sound)).rejects.toThrow("The earbuds answered 1");
  });

  it("play their style again when they don't answer to a curve", async () => {
    const { session, buds } = await start();
    await chooseHuilianStyle(session, 2);
    buds.silentCommands.add(0xa3);
    session.hl.applyCustomEqGains = async () => {
      throw new Error("Timeout waiting for Huilian response 0xa3");
    };
    expect(await tryCurve(session, named(session, vocal))).toBe(false);
    expect(playingOn(session, earbudState(session))).toEqual({ kind: "style", id: 2 });
  });
});

describe("Huilian earbuds with the maker's sound underneath", () => {
  /** Writes down what the earbuds are sent: the level and the gains, in this order. */
  class Listening extends HuilianDemoTransport {
    level = 0;
    readonly gains: number[] = [];
    readonly sent: string[] = [];
    override async write(data: Uint8Array): Promise<void> {
      for (let at = 3; data[1] === 0xa3 && at + 8 <= data.length; at += 8) {
        const value = new DataView(data.buffer, data.byteOffset).getFloat32(at + 4, true);
        if (data[at + 1] === 221) this.level = value;
        if (data[at + 1] === 2) this.gains[data[at + 2]] = value;
        const what = { 221: "level", 2: "gains" }[data[at + 1]];
        if (what && this.sent.at(-1) !== what) this.sent.push(what);
      }
      return super.write(data);
    }
  }
  const start = async <T extends HuilianDemoTransport>(buds: T) => {
    const made = await huilianSession(buds);
    await readHuilianEq(made.session);
    await readHuilianOwn(made.session);
    return { ...made, maker: ownSound(earbudState(made.session), pairMemory(made.session as unknown as YfySession))!.curve! };
  };
  const off = (a: readonly number[], b: readonly number[]) => {
    const rest = a.map((v, i) => v - b[i]);
    return (Math.max(...rest) - Math.min(...rest)) / 2;
  };

  it("plays both together, as low as the maker or lower", async () => {
    const { session, buds, maker } = await start(new Listening());
    for (const [change, lower] of [[createDefaultBands(), false], [vocal, true], [deep, true]] as const) {
      const sound = onOriginal(session, change);
      expect(sound.curve.bands).toHaveLength(10);
      expect(sound.curve.errorDb).toBeLessThan(1);
      const wanted = maker.responseDb(FREQS).map((v, i) => v + computeFrequencyResponse(change, FREQS)[i]);
      expect(off(computeFrequencyResponse(sound.curve.bands, FREQS), wanted)).toBeLessThan(1);
      expect(await tryCurve(session, sound)).toBe(true);
      expect(buds.level).toBeCloseTo(sound.curve.preGainDb!);
      if (lower) expect(buds.level).toBeLessThan(0);
      else expect(buds.level).toBeCloseTo(-5);
      // Never over full level, and never louder than the maker lets it get.
      const peak = Math.max(...computeFrequencyResponse(sound.curve.bands, FREQS)) + buds.level;
      expect(peak).toBeLessThan(0.3);
      expect(pill(session, sound)).toBe("trying");
    }
  });

  it("keeps the level with the curve, also after connecting once more", async () => {
    const { session } = await start(new Listening());
    const sound = onOriginal(session, deep);
    expect(await saveHuilian(session, sound)).toBe(true);
    await readHuilianEq(session, true);
    setEarbudState(session, { live: null });
    expect(pill(session, onOriginal(session, deep))).toBe("saved");
    expect(earbudState(session).huilian).toMatchObject({ preGainDb: expect.closeTo(sound.curve.preGainDb!) });
  });

  it("goes back to the owner's level for a curve from zero, and gets quieter before it gets a boost", async () => {
    const { session, buds } = await start(new Listening());
    await setHuilianLevel(session, -1);
    await tryCurve(session, named(session, vocal));
    expect(buds.level).toBe(-1);
    // The earbuds came from a style of the maker, so nobody knows how loud they play.
    expect(buds.sent).toEqual(["level", "gains", "level"]);
    buds.sent.length = 0;
    await tryCurve(session, onOriginal(session, deep));
    expect(buds.level).toBeLessThan(-5);
    expect(buds.sent).toEqual(["level", "gains"]);
    buds.sent.length = 0;
    await tryCurve(session, named(session, vocal));
    expect(buds.level).toBe(-1);
    expect(buds.sent).toEqual(["gains", "level"]);
    // The same level isn't sent again with every move of a slider.
    buds.sent.length = 0;
    await tryCurve(session, named(session, deep));
    expect(buds.sent).toEqual(["gains"]);

    // A curve they gave no answer to can have changed the level, and what is stored doesn't tell.
    const send = session.hl.applyCustomEqGains;
    session.hl.applyCustomEqGains = async () => {
      throw new Error("Timeout waiting for Huilian response 0xa3");
    };
    expect(await tryCurve(session, onOriginal(session, deep))).toBe(false);
    session.hl.applyCustomEqGains = send;
    await readHuilianEq(session, true);
    buds.sent.length = 0;
    await tryCurve(session, onOriginal(session, deep));
    expect(buds.sent).toEqual(["level", "gains", "level"]);
  });

  it("sends the level of a curve again when saving it left another one there", async () => {
    const { session, buds } = await start(new Listening());
    await tryCurve(session, named(session, vocal));
    session.hl.writeCustomEqFile = async () => 1;
    expect(await saveHuilian(session, onOriginal(session, deep))).toBe(false);
    await tryCurve(session, onOriginal(session, deep));
    expect(buds.level).toBeCloseTo(onOriginal(session, deep).curve.preGainDb!);
  });

  it("holds the original as loud as the curve, and brings the curve back at its own level", async () => {
    const { session, buds, maker } = await start(new Listening());
    const own = ownSound(earbudState(session), pairMemory(session as unknown as YfySession));
    const sound = onOriginal(session, deep);
    await tryCurve(session, sound);
    expect(await playOriginal(session, sound.curve, own)).toBe(true);
    expect(off(computeFrequencyResponse(buds.gains.map((gain, i) => ({ ...createDefaultBands()[0], ...onOriginal(session, createDefaultBands()).curve.bands[i], gain })), FREQS), maker.responseDb(FREQS))).toBeLessThan(0.5);
    expect(buds.level).toBeLessThanOrEqual(-3);
    await playAgain(session, sound.curve);
    expect(buds.level).toBeCloseTo(sound.curve.preGainDb!);
    expect(pill(session, sound)).toBe("trying");
  });

  it("comes as close as fixed bands can, and says so", async () => {
    const { session, buds, maker } = await start(new FixedBandsTransport());
    const sound = onOriginal(session, createDefaultBands());
    expect(sound.curve).toMatchObject({ preGainDb: undefined, mayDistort: true, levelDb: 0 });
    expect(sound.curve.bands.map((b) => b.freq)).toEqual(FIXED_FREQS);
    expect(sound.curve.errorDb).toBeLessThan(2);
    await tryCurve(session, sound);
    const heard = sound.curve.bands.map((b, i) => ({ ...b, gain: buds.playing[i] }));
    expect(off(computeFrequencyResponse(heard, FREQS), maker.responseDb(FREQS))).toBeLessThan(2);
    expect(await saveHuilian(session, sound)).toBe(true);
    // No value they did not have before.
    expect(buds.customEqFlash).toHaveLength(464);
  });

  it("says when there is nothing to build on, and looks again when asked", async () => {
    const buds = new HuilianDemoTransport();
    const { session } = await huilianSession(buds);
    session.hl.sendCommand = new Proxy(session.hl.sendCommand, {
      apply: (send, hl, [frame]) => (buds.failFlashRead && frame[1] === 0x83 ? Promise.reject(new Error("no answer")) : Reflect.apply(send, hl, [frame])),
    });
    buds.failFlashRead = true;
    await readHuilianEq(session);
    await readHuilianOwn(session);
    expect(earbudState(session).huilian).toMatchObject({ maker: null });
    expect(ownSound(earbudState(session), pairMemory(session as unknown as YfySession))).toBeNull();

    buds.failFlashRead = false;
    await readHuilianEq(session, true);
    await readHuilianOwn(session);
    expect(onOriginal(session, vocal).curve.preGainDb).toBeLessThan(0);
    // From here on it is known, whatever else is read again.
    buds.failFlashRead = true;
    await readHuilianEq(session, true);
    expect(onOriginal(session, vocal).curve.preGainDb).toBeLessThan(0);
  });
});

describe("Bluetrum earbuds", () => {
  it("say nothing before a curve was sent, and only ever try it out", async () => {
    const { session } = await bluetrumSession();
    const sound = named(session, vocal);
    expect(pill(session, sound)).toBe("notSent");
    await tryCurve(session, sound);
    expect(pill(session, sound)).toBe("trying");
    await playOriginal(session, sound.curve, null);
    await playAgain(session, sound.curve);
    expect(pill(session, sound)).toBe("trying");
  });
});
