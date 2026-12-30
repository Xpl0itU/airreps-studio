/**
 * What the connected earbuds have and play, once per connection and shared by every page:
 * the maker's sounds, the four slots, and a temporary curve on top of them.
 */
import { fnv1a } from "../lib/deviceKey";
import {
  HUILIAN_EQ_PARAM_TYPE,
  huilianCustomEqSupport,
  type HuilianCustomEqCapabilities,
  type HuilianEqPresets,
} from "../lib/huilian";
import { parseHuilianEq, type HuilianBands } from "../lib/huilianEq";
import {
  getPeqNvkeyMap,
  groupToPresetIndex,
  parsePeqAudioPathSubsetKey,
  parsePeqGroups,
  type EqBand,
  type PeqNvkeyMap,
} from "../lib/peq";
import { decodePeqCoefs, liveCoefs, type StoredCurve } from "../lib/peqDecode";
import type { HuilianSession, Session, YfySession } from "../session";
import type { NamedCurve, SendableCurve } from "./curve";
import { activeBands } from "./onTop";
import { pairMemory, rememberPair, rememberSide, rememberSlot, toBase64, type Slot } from "./pairMemory";
import { createStore } from "./store";

/** One entry of the list of sounds on TigerBuilder earbuds. */
export interface EarbudSound {
  /** Position in the list, from 0, as setting 10 counts it. */
  presetIndex: number;
  /** Coefficient key; the maker's sound to build on is remembered by it. */
  key: number;
  slot: Slot | null;
  /** 1, 2, 3 … for the maker's own sounds; null for a slot. */
  builtIn: number | null;
  /** Undefined until it was read, null when Studio could not read or understand it. */
  curve: StoredCurve | null | undefined;
  /** Fingerprint of `curve`. */
  sig: string | null;
}

export interface HuilianEq {
  /** Null when the earbuds did not answer, which is not the same as "no equalizer". */
  caps: HuilianCustomEqCapabilities | null;
  presets: HuilianEqPresets | null;
  /** The curve saved on the earbuds; null when there is none or it could not be read. */
  saved: SendableCurve | null;
  /** The bands the earbuds have; null when they did not say. */
  layout: HuilianBands | null;
  /** Overall level of the owner's curve, kept on the earbuds next to it. */
  preGainDb: number;
  /** The level that plays now, as far as Studio knows. */
  levelDb: number | null;
  /** The maker's standard sound. Undefined until it was read, null when it could not be. */
  maker: EarbudSound | null | undefined;
}

/** The curve Studio sent last. It plays until another sound is chosen or the earbuds restart. */
export interface LiveCurve extends NamedCurve {
  /** The sound that was chosen when it was sent. Choosing another one ends it. */
  presetIndex: number | null;
  /** Studio also stored it on the earbuds: it still plays after a restart. */
  kept: boolean;
}

export interface EarbudState {
  sessionId: number;
  sounds: EarbudSound[] | "reading" | "unreadable" | null;
  huilian: HuilianEq | "reading" | null;
  live: LiveCurve | null;
  /** Later changes are sent by themselves, because the owner is listening to this curve. */
  follow: boolean;
  /** The entry of the list that played until Studio sent a curve, on TigerBuilder earbuds. */
  before: number | null;
  /** The maker's style that played until Studio sent a curve, on Huilian earbuds. */
  styleBefore: number | null;
  /** Fingerprints of the curves that have played on these earbuds. */
  played: readonly string[];
  /** How often in a row the earbuds refused a temporary curve. */
  refused: number;
  /** "Hold for original" is on. */
  original: boolean;
}

const fresh = (sessionId: number): EarbudState => ({
  sessionId,
  sounds: null,
  huilian: null,
  live: null,
  follow: false,
  before: null,
  styleBefore: null,
  played: [],
  refused: 0,
  original: false,
});

const store = createStore<EarbudState>(() => fresh(-1));

export function earbudState(s: { id: number }): EarbudState {
  const state = store.get();
  return state.sessionId === s.id ? state : fresh(s.id);
}

/** An answer that arrives after the next connection started must not change that one. */
export function setEarbudState(s: { id: number }, patch: Partial<EarbudState>): void {
  if (s.id >= store.get().sessionId) store.set({ ...earbudState(s), ...patch });
}

const NONE = fresh(-1);
export function useEarbudState(s: Session | null): EarbudState {
  const state = store.use();
  return s && state.sessionId === s.id ? state : NONE;
}

/** The same curve has the same fingerprint, sent live or read back from a slot. */
export const curveSig = (coefs: Uint8Array) => fnv1a(String.fromCharCode(...liveCoefs(coefs)));

/** For earbuds that take bands instead of a record. `params`: the ones they can store. */
export function bandsSig(bands: readonly EqBand[], params?: readonly number[]): string {
  const has = (p: number) => !params?.length || params.includes(p);
  return activeBands(bands)
    .map((b) =>
      [
        // Earbuds that take only gains know a band by its place, and so do two such curves.
        bands.indexOf(b),
        has(HUILIAN_EQ_PARAM_TYPE.FREQ) && Math.round(b.freq),
        b.gain.toFixed(1),
        has(HUILIAN_EQ_PARAM_TYPE.Q) && b.q.toFixed(2),
        has(HUILIAN_EQ_PARAM_TYPE.FILTER_TYPE) && b.type,
      ].join(" "),
    )
    .join("|");
}

const slotOf = (key: number, map: PeqNvkeyMap): Slot | null => {
  const slot = key - map.customCoefBase + 1;
  return slot >= 1 && slot <= 4 ? (slot as Slot) : null;
};

async function readList({ race, peq }: YfySession, known: EarbudSound[]): Promise<EarbudSound[]> {
  const map = getPeqNvkeyMap(await peq.resolveChipFamily());
  const path = await race.readNvkey(map.audioPath);
  const raw = await race.readNvkey(parsePeqAudioPathSubsetKey(path, map.groupBase));
  let builtIn = 0;
  const playable = parsePeqGroups(raw ?? new Uint8Array()).filter((g) => g.coefKeys.length > 0);
  return playable.map(({ group, coefKeys: [key] }) => {
    const slot = slotOf(key, map);
    // Studio never writes the maker's sounds, so one reading per connection is enough.
    const before = slot ? undefined : known.find((k) => k.key === key && k.curve);
    return {
      presetIndex: groupToPresetIndex(group),
      key,
      slot,
      builtIn: slot ? null : ++builtIn,
      curve: before?.curve,
      sig: before?.sig ?? null,
    };
  });
}

/** Keeps a copy of every slot, so an update that empties them loses nothing. */
function rememberSlots(s: YfySession, sounds: EarbudSound[]): void {
  for (const { slot, curve, sig } of sounds) {
    if (!slot || !curve || !sig || pairMemory(s).slots[slot]?.sig === sig) continue;
    rememberSlot(s, slot, { sig, name: "", bands: null, base: null, coefs: toBase64(curve.coefs) });
  }
}

/** A save that missed one earbud can be made up for elsewhere, such as from a backup. */
async function recheckOneSided(s: YfySession, sounds: EarbudSound[]): Promise<void> {
  const { oneSided } = pairMemory(s);
  const doubtful = sounds.filter(({ slot, sig }) => slot && sig && oneSided[slot]);
  const peer = doubtful.length > 0 && (await s.race.getPeerDestination());
  if (!peer) return;
  for (const { slot, key, sig } of doubtful) {
    const there = decodePeqCoefs(await s.race.readPeerNvkey(key, peer).catch(() => null));
    if (there && curveSig(there.coefs) === sig) rememberSide(s, slot!, null);
  }
}

async function readSoundsNow(peq: YfySession["peq"], scope: "playing" | "all", again: boolean): Promise<void> {
  const s = latest.get(peq)!;
  const before = earbudState(s).sounds;
  let sounds = Array.isArray(before) ? before : [];
  if (again || sounds.length === 0) {
    if (before === "unreadable" && !again) return;
    if (sounds.length === 0) setEarbudState(s, { sounds: "reading" });
    try {
      const known = sounds;
      // One lost reply is common, and without the list nobody can say which slots are free.
      sounds = await readList(s, known).catch(() => readList(s, known));
    } catch {
      setEarbudState(s, { sounds: "unreadable" });
      return;
    }
    setEarbudState(s, { sounds });
  }
  const playing = s.settings.eqPresetIndex;
  // The playing one first: the page can say what is on while the rest arrives.
  const wanted = sounds
    .filter((x) => x.curve === undefined && (scope === "all" || x.presetIndex === playing))
    .sort((a, b) => Number(b.presetIndex === playing) - Number(a.presetIndex === playing));
  // A key that isn't answered at all would hold up everything else on the link.
  let answered = true;
  for (const { key } of wanted) {
    const raw: Uint8Array | null = answered ? await s.race.readNvkey(key).catch(() => null) : null;
    answered = raw !== null;
    const curve = decodePeqCoefs(raw);
    sounds = sounds.map((x) => (x.key === key ? { ...x, curve, sig: curve && curveSig(curve.coefs) } : x));
    setEarbudState(s, { sounds });
  }
  if (scope === "all") {
    rememberSlots(s, sounds);
    await recheckOneSided(s, sounds);
  }
  const now = sounds.find((x) => x.presetIndex === playing);
  if (now) buildOn(s, now);
}

/**
 * Changes are added to the maker's sound that was played last. A slot counts as the one it was
 * made on; otherwise the same curve in the editor would no longer match it.
 */
export function buildOn(s: YfySession, { builtIn, slot, sig, key, curve }: EarbudSound): void {
  const memory = pairMemory(s);
  const kept = slot ? memory.slots[slot] : undefined;
  const base = builtIn && curve ? key : kept?.sig === sig ? kept?.base : null;
  if (base && base !== memory.base) rememberPair(s, { base });
}

const chains = new WeakMap<object, Promise<void>>();
/** The session object is replaced on every settings change; a reading needs the newest one. */
const latest = new WeakMap<YfySession["peq"], YfySession>();

/** One reading at a time per pair; a second page asking for the same finds it already done. */
function inTurn(client: object, read: () => Promise<void>): Promise<void> {
  const next = (chains.get(client) ?? Promise.resolve()).then(read);
  chains.set(client, next);
  return next;
}

/** `playing`: just the list and the sound that is on. `all`: every curve too. */
export function readEarbudSounds(s: YfySession, scope: "playing" | "all", again = false): Promise<void> {
  if (!latest.has(s.peq)) {
    // Saves come from this page, a restored backup or an AI agent, and all end up here.
    s.peq.onChange((what) => {
      if (what === "choice") setEarbudState(s, { live: null, follow: false, original: false });
      else void readEarbudSounds(latest.get(s.peq)!, "all", true);
    });
  }
  latest.set(s.peq, s);
  return inTurn(s.peq, () => readSoundsNow(s.peq, scope, again));
}

type HuilianSaved = Pick<HuilianEq, "saved" | "preGainDb" | "layout">;

/** The curve in the file of Huilian earbuds, in the form Studio compares and sends. */
export function huilianSaved(
  file: Uint8Array | null | undefined,
  caps: HuilianCustomEqCapabilities | null | undefined,
): HuilianSaved {
  const { config, layout } = file && caps ? parseHuilianEq(file, caps) : { config: null, layout: null };
  if (!config) return { saved: null, preGainDb: 0, layout };
  const bands = config.bands.map((b): EqBand => ({ ...b, type: typeof b.type === "string" ? b.type : "peaking" }));
  const preGainDb = config.preGain;
  const level = caps?.supportsPreGain ? { preGainDb } : {};
  return { saved: { bands, coefs: null, sig: bandsSig(bands, caps?.paramTypes), ...level }, preGainDb, layout };
}

export const readHuilianSaved = async (
  s: HuilianSession,
  caps: HuilianCustomEqCapabilities | null | undefined,
): Promise<HuilianSaved> => huilianSaved(caps && (await s.hl.readCustomEqFile().catch(() => null)), caps);

export function readHuilianEq(s: HuilianSession, again = false): Promise<void> {
  return inTurn(s.hl, async () => {
    const { huilian: before } = earbudState(s);
    if (before && !again) return;
    setEarbudState(s, { huilian: "reading", refused: 0, styleBefore: null });
    const first = await s.hl.readCustomEqCapabilities();
    const presets = await s.hl.readEqPresets();
    const caps = first ?? (await s.hl.readCustomEqCapabilities());
    const custom = huilianCustomEqSupport(caps) === "supported";
    const stored = custom ? await readHuilianSaved(s, caps) : { saved: null, preGainDb: 0, layout: null };
    // The file says what is stored. What plays after a curve was sent can be another level.
    const levelDb = before && before !== "reading" ? before.levelDb : stored.saved && stored.preGainDb;
    setEarbudState(s, { huilian: { caps, presets, ...stored, levelDb, maker: makers.get(s.hl) } });
  });
}

/** They have no list with keys; this only says that a curve was built on the maker's sound. */
const HUILIAN_MAKER_KEY = 1;
/** What the maker put on the earbuds stays the same while they are connected. */
const makers = new WeakMap<HuilianSession["hl"], EarbudSound>();

/** Reads the maker's sound to build on, after `readHuilianEq` and only for earbuds that take a curve. */
export function readHuilianOwn(s: HuilianSession): Promise<void> {
  return inTurn(s.hl, async () => {
    const { huilian } = earbudState(s);
    if (!huilian || huilian === "reading" || huilian.maker !== undefined || !hasCustomEq(huilian)) return;
    const read = async () => (await import("../lib/huilianMaker")).readHuilianMaker(s.hl);
    const curve = await read().catch(() => null);
    const maker = curve && { presetIndex: 0, key: HUILIAN_MAKER_KEY, slot: null, builtIn: 1, curve, sig: null };
    if (maker) makers.set(s.hl, maker);
    const now = earbudState(s).huilian;
    if (now && now !== "reading") setEarbudState(s, { huilian: { ...now, maker } });
  });
}

export const hasCustomEq = (eq: HuilianEq) => huilianCustomEqSupport(eq.caps) === "supported";
