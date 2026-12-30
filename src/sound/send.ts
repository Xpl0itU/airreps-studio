/**
 * Everything the Sound section sends to the earbuds: a temporary curve, a save, or the choice
 * of a stored sound. Only commands Studio always used; a maker's own sound is never written.
 */
import { loudnessMatchDb } from "../lib/findMySound";
import { HUILIAN_EQ_CUSTOM_ID, isHuilianTimeout } from "../lib/huilian";
import { buildHuilianEq, hasFixedBands } from "../lib/huilianEq";
import { computeFrequencyResponse, createDefaultBands, groupToPresetIndex, headroomDb, type EqBand } from "../lib/peq";
import { decodePeqCoefs, liveCoefs } from "../lib/peqDecode";
import { DetailedError, StudioError } from "../lib/say";
import type { YfySettings } from "../lib/yfy";
import type { HuilianSession, Session, YfySession } from "../session";
import { LOWEST_LEVEL_DB, sendable, type NamedCurve, type SendableCurve } from "./curve";
import {
  earbudState,
  huilianSaved,
  readHuilianSaved,
  setEarbudState,
  type EarbudSound,
  type EarbudState,
  type HuilianEq,
} from "./earbudSounds";
import { originalAsLoudAs, originalLevelDb } from "./onTop";
import {
  SLOTS,
  fromBase64,
  pairMemory,
  rememberPair,
  rememberSide,
  rememberSlot,
  toBase64,
  type KeptSlot,
  type Side,
  type Slot,
} from "./pairMemory";

const presetIndexOf = (s: Session) => (s.chipset === "yfy" ? s.settings.eqPresetIndex : null);

const huilianEq = (s: HuilianSession): HuilianEq | null => {
  const { huilian } = earbudState(s);
  return huilian && huilian !== "reading" ? huilian : null;
};

function patchHuilian(s: HuilianSession, patch: Partial<HuilianEq>): void {
  const { huilian } = earbudState(s);
  if (huilian && huilian !== "reading") setEarbudState(s, { huilian: { ...huilian, ...patch } });
}

function notePreset(s: HuilianSession, current: number): void {
  const { huilian } = earbudState(s);
  const presets = huilian && huilian !== "reading" ? huilian.presets : null;
  // Another style comes with a level of its own.
  patchHuilian(s, { levelDb: null, ...(presets && { presets: { ...presets, current } }) });
}

/** The maker's style that plays on Huilian earbuds; null for a curve or when it isn't known. */
function chosenStyle(s: Session): number | null {
  const { huilian } = earbudState(s);
  const current = huilian && huilian !== "reading" ? huilian.presets?.current : undefined;
  return s.chipset !== "huilian" || current === HUILIAN_EQ_CUSTOM_ID ? null : (current ?? null);
}

/** Huilian earbuds play a custom curve only while their preset "Custom" is chosen. */
async function chooseHuilianPreset(s: HuilianSession, id: number): Promise<void> {
  try {
    await s.hl.selectEqPreset(id);
  } catch (e) {
    // Only the answer may be lost, so the earbuds are asked what they play.
    const now = isHuilianTimeout(e) ? (await s.hl.readEqPresets())?.current : undefined;
    if (now !== undefined) notePreset(s, now);
    if (now !== id) throw e;
  }
  notePreset(s, id);
}

/** What played before Studio's first curve, for the way back. Asked before the next one is sent. */
function beforeCurve(s: Session): Pick<EarbudState, "before" | "styleBefore"> {
  const { live, before, styleBefore } = earbudState(s);
  const presetIndex = presetIndexOf(s);
  const style = chosenStyle(s);
  return {
    before: live && live.presetIndex === presetIndex ? before : presetIndex,
    styleBefore: live && style === null ? styleBefore : style,
  };
}

const havingPlayed = (s: Session, { sig }: SendableCurve) => [...new Set([...earbudState(s).played, sig])];

/**
 * The curve for the bands Huilian earbuds have. Asks again where those are when the first
 * reading got no answer: at a guessed place, or in half a file, every gain would be wrong.
 */
export async function placed(s: Session, curve: SendableCurve): Promise<SendableCurve> {
  const eq = s.chipset === "huilian" ? huilianEq(s) : null;
  if (!eq?.caps || eq.layout || !hasFixedBands(eq.caps)) return curve;
  const { layout } = await readHuilianSaved(s as HuilianSession, eq.caps);
  if (!layout) throw new StudioError("sound.errListUnread");
  patchHuilian(s as HuilianSession, { layout });
  return sendable(s, earbudState(s), curve.bands, null);
}

/** One temporary curve. False when the earbuds refuse it. */
async function transmit(s: Session, curve: SendableCurve): Promise<boolean> {
  switch (s.chipset) {
    case "yfy":
      return s.peq.applyRealtimeCoefs(liveCoefs(curve.coefs!));
    case "huilian": {
      const eq = huilianEq(s);
      const style = eq?.presets?.current;
      // "Custom" first, as in StarFun: choosing it may bring back the curve that is stored.
      if (style !== HUILIAN_EQ_CUSTOM_ID) await chooseHuilianPreset(s, HUILIAN_EQ_CUSTOM_ID);
      const { preGainDb = 0, levelDb = null } = huilianEq(s) ?? {};
      const level = curve.preGainDb ?? preGainDb;
      const louder = levelDb === null || level > levelDb;
      const setLevel = async (db: number) => {
        if (eq?.caps?.supportsPreGain && level !== levelDb) await s.hl.setCustomEqPreGain(db);
      };
      patchHuilian(s, { levelDb: null });
      try {
        // Quieter comes first and louder last, so that no boost plays at the level of another
        // curve. Where the level isn't known, any new one could be the louder one.
        if (levelDb === null) await setLevel(LOWEST_LEVEL_DB);
        if (!louder) await setLevel(level);
        await s.hl.applyCustomEqGains(curve.bands, { paramTypes: eq?.caps?.paramTypes });
        if (louder) await setLevel(level);
        patchHuilian(s, { levelDb: level });
      } catch (e) {
        if (!isHuilianTimeout(e)) throw e;
        if (style !== undefined && style !== HUILIAN_EQ_CUSTOM_ID) await chooseHuilianPreset(s, style).catch(() => {});
        return false;
      }
      return true;
    }
    case "bluetrum":
      await s.bt.applyLiveEq(curve.bands);
      return true;
    case "hr":
      return false;
  }
}

/** Plays a curve until the earbuds restart. False when the earbuds refuse it. */
export async function tryCurve(s: Session, sound: NamedCurve): Promise<boolean> {
  const presetIndex = presetIndexOf(s);
  const before = beforeCurve(s);
  const curve = await placed(s, sound.curve);
  const ok = await transmit(s, curve);
  setEarbudState(
    s,
    ok
      ? {
          live: { ...sound, curve, presetIndex, kept: false },
          follow: true,
          ...before,
          played: havingPlayed(s, curve),
          refused: 0,
          original: false,
        }
      : { follow: false, refused: earbudState(s).refused + 1 },
  );
  return ok;
}

/** Something else sent a curve, such as an AI agent. The pages must know what plays now. */
export function noteLive(s: Session, bands: EqBand[], name: string): void {
  if (s.chipset === "huilian") notePreset(s, HUILIAN_EQ_CUSTOM_ID);
  const curve = sendable(s, earbudState(s), bands, null);
  setEarbudState(s, {
    live: { curve, name, bands, base: null, presetIndex: presetIndexOf(s), kept: false },
    follow: false,
    refused: 0,
    original: false,
  });
}

/** On Huilian earbuds that can play the original at another level: the one that is as loud as `playing`. */
function originalLevel(s: Session, original: SendableCurve, playing: SendableCurve, own: EarbudSound | null) {
  if (s.chipset !== "huilian" || !own?.curve || original.preGainDb === undefined) return {};
  const gainDb = playing.preGainDb ?? huilianEq(s)?.preGainDb ?? 0;
  const responseDb = (freqs: readonly number[]) => computeFrequencyResponse(playing.bands, freqs);
  return { preGainDb: Math.max(LOWEST_LEVEL_DB, originalLevelDb(own.curve, { responseDb, gainDb })) };
}

/** "Hold for original": the earbuds' own sound, or no equalizer, as loud as `playing`. */
export async function playOriginal(s: Session, playing: SendableCurve, own: EarbudSound | null): Promise<boolean> {
  const flat = createDefaultBands();
  let ok: boolean;
  if (s.chipset === "yfy") {
    const coefs = originalAsLoudAs(own?.curve ?? null, decodePeqCoefs(playing.coefs)!);
    ok = await s.peq.applyRealtimeCoefs(coefs);
  } else if (s.chipset === "bluetrum") {
    const louder = -loudnessMatchDb(playing.bands);
    await s.bt.applyLiveEq(flat, Math.min(0, louder + headroomDb(playing.bands)));
    ok = true;
  } else {
    const original = await placed(s, sendable(s, earbudState(s), flat, own));
    ok = await transmit(s, { ...original, ...originalLevel(s, original, playing, own) });
  }
  setEarbudState(s, ok ? { original: true, refused: 0 } : { refused: earbudState(s).refused + 1 });
  return ok;
}

/** The end of "Hold for original". Tried twice, because the owner must get the curve back. */
export async function playAgain(s: Session, playing: SendableCurve): Promise<boolean> {
  const ok = (await transmit(s, playing).catch(() => false)) || (await transmit(s, playing));
  if (ok) setEarbudState(s, { original: false });
  return ok;
}

/** Stores a record in a slot, and remembers it and whether an earbud missed it. */
async function writeSlot(s: YfySession, slot: Slot, kept: KeptSlot, activate = false) {
  const partnerMissedIt = pairMemory(s).oneSided[slot] !== undefined;
  const saved = await s.peq.saveSlotCoefs(slot, fromBase64(kept.coefs), { activate, partnerMissedIt });
  if (!saved.ok || saved.groupIndex === null) throw new StudioError("sound.errSaveRefused");
  const whole = saved.partner === "written" || s.yfy.isSingleUnitHeadset;
  const onlyOn: Side | null = whole ? null : ((await s.race.getAudioChannel().catch(() => null)) ?? "unknown");
  rememberSlot(s, slot, kept);
  rememberSide(s, slot, onlyOn);
  return { presetIndex: groupToPresetIndex(saved.groupIndex), activated: saved.activated, onlyOn };
}

export interface SaveOutcome {
  /** The newest settings, or null when they could not be read. */
  settings: YfySettings | null;
  /** The earbuds switched to the slot; null when Studio could not check. */
  plays: boolean | null;
  /** The only earbud that got it, or null when nothing is missing. */
  onlyOn: Side | null;
}

/** Saves to a slot, switches it on, and remembers its name. */
export async function saveToSlot(s: YfySession, slot: Slot, sound: NamedCurve): Promise<SaveOutcome> {
  const { curve, ...about } = sound;
  const kept = { ...about, sig: curve.sig, coefs: toBase64(curve.coefs!) };
  const before = beforeCurve(s);
  const { presetIndex, activated, onlyOn } = await writeSlot(s, slot, kept, true);

  const read =
    (await s.yfy.setEqPreset(presetIndex).catch(() => null)) ?? (await s.yfy.readSettings().catch(() => null));
  // The earbuds already confirmed the switch once, so a lost answer to the second one says nothing.
  const settings = read ?? (activated ? { ...s.settings, eqPresetIndex: presetIndex } : null);
  const plays = settings && settings.eqPresetIndex === presetIndex;
  if (plays) {
    const { refused } = earbudState(s);
    setEarbudState(s, {
      live: { ...sound, presetIndex, kept: true },
      follow: refused === 0,
      ...before,
      played: havingPlayed(s, curve),
      original: false,
    });
  }
  return { settings, plays, onlyOn };
}

/** The curve on Huilian earbuds. Read again when there seemed to be none: that answer may have been lost. */
export async function storedCurve(s: HuilianSession): Promise<SendableCurve | null> {
  const eq = huilianEq(s);
  return eq?.saved ?? (await readHuilianSaved(s, eq?.caps)).saved;
}

/**
 * What they hold after a save. An answer can get lost, so they are asked again before anything is
 * made of it. `answered`: a file came at least once, so without a curve in it they have none.
 */
async function savedNow(s: HuilianSession, caps: HuilianEq["caps"]) {
  let answered = false;
  for (let left = 3; ; ) {
    const file = await s.hl.readCustomEqFile().catch(() => null);
    const { saved } = huilianSaved(file, caps);
    answered ||= file !== null;
    if (saved || --left === 0) return { saved, answered };
    await new Promise((r) => setTimeout(r, s.kind === "demo" ? 0 : 500));
  }
}

/**
 * Huilian earbuds have one place for a curve. False when they stored a different one, null when
 * they said no and nothing could be read: some firmware says no to every curve it stores (#141).
 */
export async function saveHuilian(s: HuilianSession, sound: NamedCurve): Promise<boolean | null> {
  const curve = await placed(s, sound.curve);
  const before = beforeCurve(s);
  const { caps, layout, preGainDb } = huilianEq(s)!;
  const preGain = curve.preGainDb ?? preGainDb;
  const refusal = await s.hl.writeCustomEqFile(buildHuilianEq({ preGain, bands: curve.bands }, caps!, layout));
  const { saved, answered } = await savedNow(s, caps);
  const unknown = !saved && refusal !== 0;
  if (unknown && answered) {
    patchHuilian(s, { saved });
    throw new DetailedError(`The earbuds answered ${refusal} to the saved curve.`, "sound.errSaveRefused");
  }
  await chooseHuilianPreset(s, HUILIAN_EQ_CUSTOM_ID);
  setEarbudState(s, {
    live: { ...sound, curve, presetIndex: null, kept: !unknown },
    follow: true,
    ...before,
    played: havingPlayed(s, curve),
    refused: 0,
    original: false,
  });
  const same = saved?.sig === curve.sig;
  const levelKept = Math.abs((saved?.preGainDb ?? NaN) - preGain) < 0.01;
  patchHuilian(s, { saved, levelDb: same && levelKept ? preGain : null });
  return unknown ? null : !saved || same;
}

/** The overall level of a curve on Huilian earbuds. It is stored with the next save. */
export async function setHuilianLevel(s: HuilianSession, preGainDb: number): Promise<void> {
  await s.hl.setCustomEqPreGain(preGainDb);
  patchHuilian(s, { preGainDb, levelDb: preGainDb });
}

/** What it takes to play a sound: also possible when only its number is known. */
export type Choice = Pick<EarbudSound, "presetIndex" | "curve">;

/** Plays an entry of the list on the earbuds and drops a temporary curve on top of it. */
export async function chooseSound(s: YfySession, sound: Choice): Promise<YfySettings> {
  const covered = earbudState(s).live !== null && s.settings.eqPresetIndex === sound.presetIndex;
  const settings = await s.yfy.setEqPreset(sound.presetIndex);
  setEarbudState(s, { live: null, follow: false, original: false });
  // Choosing the sound that is already chosen changes nothing in the earbuds, so the
  // temporary curve over it has to be replaced by hand.
  if (covered && sound.curve) await s.peq.applyRealtimeCoefs(liveCoefs(sound.curve.coefs));
  return settings;
}

export async function chooseHuilianStyle(s: HuilianSession, id: number): Promise<void> {
  await chooseHuilianPreset(s, id);
  setEarbudState(s, { live: null, follow: false, styleBefore: null, original: false });
}

export const TRIAL_SLOT: Slot = 4;

const slotSound = (s: YfySession, slot: Slot) => {
  const { sounds } = earbudState(s);
  return Array.isArray(sounds) ? sounds.find((x) => x.slot === slot) : undefined;
};

/** A curve is in slot 4 only to be tried, also when Studio was closed in between. */
export const trialRunning = (s: YfySession) => {
  const { trial } = pairMemory(s);
  return !!trial && slotSound(s, TRIAL_SLOT)?.sig === trial.sig;
};

/** The copy of what slot 4 holds now, or null when it is empty or could not be read. */
export function trialSlotCopy(s: YfySession): KeptSlot | null {
  const kept = pairMemory(s).slots[TRIAL_SLOT];
  return kept && slotSound(s, TRIAL_SLOT)?.sig === kept.sig ? kept : null;
}

/**
 * For earbuds that refuse a temporary curve: saves it to slot 4 and remembers what was there
 * and what played, before anything is written, so a lost link can still be undone.
 */
export async function tryInSlot(s: YfySession, sound: NamedCurve): Promise<SaveOutcome> {
  const memory = pairMemory(s);
  const { presetIndex, before } =
    trialRunning(s) && memory.trial
      ? memory.trial
      : { presetIndex: s.settings.eqPresetIndex, before: trialSlotCopy(s) };
  rememberPair(s, { trial: { sig: sound.curve.sig, presetIndex, before } });
  return saveToSlot(s, TRIAL_SLOT, sound);
}

export const keepTrial = (s: YfySession) => rememberPair(s, { trial: null });

/**
 * Puts slot 4 back as it was and plays the sound from before. `stays`: there was nothing to put
 * back, so the slot keeps the curve that was tried.
 */
export async function endTrial(s: YfySession): Promise<{ settings: YfySettings; onlyOn: Side | null; stays: boolean }> {
  const { trial } = pairMemory(s);
  const back = trial?.before ? await writeSlot(s, TRIAL_SLOT, trial.before) : null;
  const settings = await s.yfy.setEqPreset(trial?.presetIndex ?? 0);
  rememberPair(s, { trial: null });
  setEarbudState(s, { live: null, follow: false, original: false });
  return { settings, onlyOn: back?.onlyOn ?? null, stays: !back };
}

/** Slots this pair had when Studio last looked and that are empty now, as after an update. */
export function lostSlots(s: YfySession): Slot[] {
  const { sounds } = earbudState(s);
  if (!Array.isArray(sounds)) return [];
  const { slots } = pairMemory(s);
  return SLOTS.filter((slot) => slots[slot] && !sounds.some((x) => x.slot === slot));
}

/** Writes the copies of the lost slots. Returns the only earbud that got them, if one missed any. */
export async function putSlotsBack(s: YfySession): Promise<Side | null> {
  let onlyOn: Side | null = null;
  for (const slot of lostSlots(s)) onlyOn = (await writeSlot(s, slot, pairMemory(s).slots[slot]!)).onlyOn ?? onlyOn;
  return onlyOn;
}

export function forgetLostSlots(s: YfySession): void {
  for (const slot of lostSlots(s)) rememberSlot(s, slot, null);
}
