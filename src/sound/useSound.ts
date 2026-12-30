import { useDeferredValue, useEffect, useMemo, useRef, useState } from "react";
import { useI18n, type MessageKey } from "../i18n";
import { describeSession } from "../deviceView";
import { useSession, type HuilianSession, type Session, type YfySession } from "../session";
import { ownSound, reduceBoost, sendable, type NamedCurve } from "./curve";
import { draftBands, settleDraft, undoDraft, useEditor, type Draft } from "./draft";
import {
  earbudState,
  hasCustomEq,
  readEarbudSounds,
  readHuilianEq,
  readHuilianOwn,
  setEarbudState,
  useEarbudState,
  type EarbudSound,
  type EarbudState,
} from "./earbudSounds";
import { keepSound } from "./library";
import { useMusic } from "./music";
import { isFlat } from "./onTop";
import { SLOTS, pairChangedElsewhere, pairMemory, usePairMemory, type Side, type Slot } from "./pairMemory";
import { curveState, playingOn, useReadPlaying, type CurveState } from "./playing";
import { latestOnly } from "./queue";
import {
  TRIAL_SLOT,
  chooseHuilianStyle,
  chooseSound,
  endTrial,
  keepTrial,
  playAgain,
  playOriginal,
  putSlotsBack,
  saveHuilian,
  saveToSlot,
  storedCurve,
  trialRunning,
  trialSlotCopy,
  tryCurve,
  tryInSlot,
  type Choice,
  type SaveOutcome,
} from "./send";
import { draftTitle, playingTitle, soundTitle } from "./titles";
import { NO_TONE } from "./tone";
import { refusedToast } from "./refused";
import { renameCurve } from "./rename";
import { useTuning, withTuning } from "./tuning";

/**
 * What the connected earbuds can do with a curve of the owner's.
 * `slots`: play and store four. `one`: play and store one. `temporary`: only play it.
 * `styles`: only the maker's own sound styles. `none`: no earbuds connected.
 */
export type Reach = "none" | "checking" | "slots" | "one" | "temporary" | "styles";

export function reachOf(s: Session | null, state: EarbudState): Reach {
  switch (s?.chipset) {
    case undefined:
      return "none";
    case "yfy":
      return "slots";
    case "bluetrum":
      return "temporary";
    case "hr":
      return "styles";
    case "huilian":
      if (!state.huilian || state.huilian === "reading") return "checking";
      return hasCustomEq(state.huilian) ? "one" : "styles";
  }
}

/** The maker's sound on Huilian earbuds arrives a moment after the rest. */
const ownPending = ({ huilian }: EarbudState) =>
  huilian !== null && huilian !== "reading" && huilian.layout !== null && huilian.maker === undefined;

/** A question the page has to ask before it replaces something. */
export interface Question {
  title: string;
  body: string;
  yes: string;
  run: () => void;
}

const queue = latestOnly();

/** Refusals in a row after which Studio stops offering a temporary curve. */
const GIVE_UP_AFTER = 2;

const ON_EARBUDS: readonly CurveState[] = ["trying", "saved", "oneSide"];

/** The changes of other tabs this page has seen. Not in the page, because they also happen while it is closed. */
let elsewhereSeen = 0;

export function useSound() {
  const { session, act, toast, setSettings, pending } = useSession();
  const { t } = useI18n();
  const state = useEarbudState(session);
  const yfy = session?.chipset === "yfy" ? session : null;
  const memory = usePairMemory(yfy);
  const editor = useEditor();
  const tuning = useTuning();
  const music = useMusic();
  const [question, setQuestion] = useState<Question | null>(null);
  useReadPlaying(session, "all");

  const draft = editor.settled;
  const reach = reachOf(session, state);
  const own = ownSound(state, memory);
  /** Tune to my hearing, where a curve can reach the earbuds at all. */
  const tuned = reach !== "styles" && tuning?.result?.enabled ? tuning.result : null;
  const wanted = useMemo(
    () => ({ bands: withTuning(draftBands(draft), tuned), base: draft.onTop ? own : null }),
    // Only what the curve is made of: a new name or another look at the slots changes nothing.
    [draft.bands, draft.tone, draft.onTop, tuned, own?.key, own?.curve],
  );
  // Redrawing a curve on top of the maker's takes a moment; the slider moves first.
  const settled = useDeferredValue(wanted);
  const drawing = settled !== wanted;
  const curve = useMemo(
    () => sendable(session, state, settled.bands, settled.base),
    [session?.id, state.huilian, settled],
  );
  const title = draftTitle(t, draft, wanted.base !== null);
  /** What Try and Save use: the curve as it is now, also while the page still draws it. */
  const current = (): NamedCurve => ({
    curve: drawing ? sendable(session, state, wanted.bands, wanted.base) : curve,
    name: draft.name,
    origin: draft.origin,
    from: draft.from,
    bands: draftBands(draft),
    base: wanted.base?.key ?? null,
  });

  const playing = session && playingOn(session, state);
  const heard = playing?.kind === "curve" ? playing.curve : null;
  /** The maker's sound plays as it is: there is nothing to compare it with. */
  const plain = playing?.kind === "curve" && !playing.temporary && !!playing.sound?.builtIn;
  const refused = state.refused >= GIVE_UP_AFTER;
  const inBrowser = reach === "none" || reach === "styles";
  const canHold = heard !== null && !plain && !refused && reach !== "styles";
  // The owner is listening to this curve, so later changes follow by themselves.
  const following = state.follow && heard !== null && heard.sig === state.live?.curve.sig;

  /** A curve taken now would leave out the sound it is meant to be added to. */
  const waiting = reach === "one" && draft.onTop && ownPending(state);

  const where = ((): CurveState => {
    if (reach === "styles") return "browser";
    if (playing && state.original) return "original";
    const found = curveState(playing, curve.sig, memory);
    if (found === "offline") return found;
    // The change is on its way.
    if (following && (drawing || found === "draft")) return "trying";
    if (waiting) return "checking";
    return drawing && ON_EARBUDS.includes(found) ? "checking" : found;
  })();

  const say = (tone: "success" | "warning" | "info", key: MessageKey, body?: MessageKey, params?: Record<string, string | number>) =>
    toast({ tone, title: t(key, params), body: body && t(body, params) });

  const refusal = () => {
    const again = state.refused === 0;
    // The page itself explains it for these, next to "Check again".
    if (reach === "one") say("warning", "sound.refusedTitle");
    else if (again) say("warning", "sound.refusedTitle", "sound.refusedFirst");
    else say("warning", "sound.refusedTitle", yfy ? "sound.refusedSlot" : "sound.refusedFirst");
  };

  const send = (key: string) => {
    const sound = current();
    return queue.run(async () => {
      const ok = await act(key, (s) => tryCurve(s, sound), { errorTitle: t("sound.tryFailed") });
      if (ok === false) refusal();
      // Without an answer nobody knows whether this curve plays, so the page must not say so.
      if (ok === undefined && session) setEarbudState(session, { follow: false });
    });
  };

  /** "Hold for original" was asked for, also while the earbuds have not answered yet. */
  const comparing = useRef(false);
  const hold = (on: boolean) => {
    if (!heard) return;
    comparing.current = on;
    void queue.run(async () => {
      const run = async (s: Session) => {
        if (on) return playOriginal(s, heard, own);
        // The original never came on, so there is nothing to bring back.
        return !earbudState(s).original || playAgain(s, heard);
      };
      const ok = await act("soundHold", run, { errorTitle: t(on ? "sound.tryFailed" : "sound.backFailed") });
      if (ok !== false) return;
      if (on) say("warning", "sound.holdRefused", yfy && state.refused > 0 ? "sound.holdRefusedBody" : "sound.refusedFirst");
      else say("warning", "sound.backFailed", "sound.backFailedBody");
    });
  };
  const endComparison = () => (comparing.current || state.original) && hold(false);

  const shown = useRef(curve.sig);
  const elsewhere = (tuning?.changedElsewhere ?? 0) + (yfy ? pairChangedElsewhere(yfy) : 0);
  useEffect(() => {
    if (drawing) return;
    const changed = shown.current !== curve.sig;
    shown.current = curve.sig;
    const byOtherTab = elsewhereSeen !== elsewhere;
    elsewhereSeen = elsewhere;
    const behind = following && heard.sig !== curve.sig;
    if (byOtherTab) {
      // Nobody changed anything here, and by now the earbuds may play what the other tab sent.
      if (session && behind) setEarbudState(session, { follow: false });
    } else if (behind) {
      comparing.current = false;
      void send("soundFollow");
    } else if (changed) endComparison();
  }, [following, curve.sig, drawing, elsewhere]);

  // Nobody finds the button again from another page, so leaving brings the curve back.
  const leave = useRef(endComparison);
  leave.current = endComparison;
  useEffect(() => () => void leave.current(), []);

  const sounds = Array.isArray(state.sounds) ? state.sounds : null;
  const inSlot = (slot: Slot): EarbudSound | undefined => sounds?.find((x) => x.slot === slot);
  const slotName = (slot: Slot): string => {
    const there = inSlot(slot);
    if (there) return soundTitle(t, there, memory);
    if (sounds) return t("sound.empty");
    return t(state.sounds === "unreadable" ? "sound.slotUnread" : "sound.state.checking");
  };

  const store = async (key: "soundSave" | "soundTry", slot: Slot, write: (s: YfySession) => Promise<SaveOutcome>) => {
    await queue.settled();
    const out = await act(key, (s) => write(s as YfySession), { errorTitle: t("sound.saveFailed") });
    if (!out) return;
    if (out.settings) setSettings(out.settings);
    const params = { name: title, n: slot };
    if (out.onlyOn) say("warning", ONLY_ON[out.onlyOn], "sound.onlyOnBody", params);
    else if (!out.plays) say("warning", out.plays === null ? "sound.savedUnchecked" : "sound.savedNotPlaying", "sound.savedNotPlayingBody", params);
    // A trial that worked has its own "Keep it?" on the page.
    else if (key === "soundSave")
      say("success", "sound.savedTo", yfy?.yfy.isSingleUnitHeadset ? "sound.savedStaysOne" : "sound.savedStays", params);
  };

  /** Asks first when the slot holds a different sound, or one that Studio can't read. */
  const replacing = async (s: YfySession, slot: Slot, sig: string, body: () => MessageKey, run: () => void) => {
    const look = () => {
      const { sounds: list } = earbudState(s);
      return Array.isArray(list) ? list.find((x) => x.slot === slot) : null;
    };
    let there = look();
    if (there === null || (there && !there.curve)) {
      await act("soundSave", () => readEarbudSounds(s, "all", true));
      there = look();
    }
    if (there === undefined || there?.sig === sig) return run();
    const params = { name: there ? soundTitle(t, there, pairMemory(s)) : "", n: slot };
    const known = there?.curve;
    setQuestion({
      title: t(known ? "sound.replaceTitle" : "sound.replaceUnread", params),
      body: t(known ? body() : "sound.replaceUnreadBody", params),
      yes: t("sound.replaceYes"),
      run,
    });
  };

  const saveSlot = (slot: Slot) => {
    if (!yfy) return;
    const sound = current();
    void replacing(yfy, slot, sound.curve.sig, () => "sound.replaceBody", () =>
      void store("soundSave", slot, (s) => {
        // Saving there on purpose is the answer to "keep it?".
        if (trialRunning(s) && slot === TRIAL_SLOT) keepTrial(s);
        return saveToSlot(s, slot, sound);
      }));
  };

  const trySlot = (s: YfySession) => {
    const sound = current();
    const run = () => void store("soundTry", TRIAL_SLOT, (now) => tryInSlot(now, sound));
    // Only another try would be replaced; what was there before the first one is already kept.
    if (trialRunning(s)) return run();
    // "Go back" can only keep its promise when Studio has a copy of what is there.
    void replacing(s, TRIAL_SLOT, sound.curve.sig, () => (trialSlotCopy(s) ? "sound.trySlotBody" : "sound.replaceBody"), run);
  };

  const storeOne = async (sound: NamedCurve) => {
    await queue.settled();
    const same = await act("soundSave", (s) => saveHuilian(s as HuilianSession, sound), {
      errorTitle: t("sound.saveFailed"),
    });
    if (same === undefined) return;
    if (same) say("success", "sound.savedOne", "sound.savedStaysOne", { name: title });
    else if (same === null) say("warning", "sound.savedOneUnchecked", "sound.savedOneUncheckedBody", { name: title });
    else say("warning", "sound.savedDifferent", "sound.savedDifferentBody", { name: title });
  };

  /** These earbuds keep one curve, so saving another one loses it. */
  const saveOne = async () => {
    const sound = current();
    const there = await act("soundSave", (s) => storedCurve(s as HuilianSession));
    if (there === undefined) return;
    if (!there || isFlat(there.bands) || there.sig === sound.curve.sig) return void storeOne(sound);
    setQuestion({
      title: t("sound.replaceOneTitle"),
      body: t("sound.replaceOneBody", { name: title }),
      yes: t("sound.replaceYes"),
      run: () => void storeOne(sound),
    });
  };

  const reduce = () => {
    const less = reduceBoost(draftBands(draft), tuned, wanted.base);
    settleDraft({ bands: less.bands, tone: NO_TONE });
    if (!tuned || less.amount === tuned.amount) return;
    tuning?.adjust({ amount: less.amount });
    say("info", "sound.hearingLowered", "sound.hearingLoweredBody", { percent: Math.round(less.amount * 100) });
  };

  const choose = async (x: Choice) => {
    await queue.settled();
    const next = await act("soundChoose", (s) => chooseSound(s as YfySession, x), { errorTitle: t("sound.chooseFailed") });
    if (next) setSettings(next);
  };

  const chooseStyle = (id: number) =>
    act("soundChoose", (s) => chooseHuilianStyle(s as HuilianSession, id), { errorTitle: t("sound.chooseFailed") });

  /** Another sound than the one on the page, which these earbuds never played. */
  const neverPlayed = (last: Draft) => {
    // The same ready-made sound can have got its name since.
    if (last.origin === draft.origin && (last.name === draft.name || (last.origin && !last.name))) return false;
    const { sig } = sendable(session, state, withTuning(draftBands(last), tuned), last.onTop ? own : null);
    return !state.played.includes(sig);
  };

  /**
   * One step back in the editor. The earbuds follow, but not to a sound that never played on them:
   * then they go back to what was on before Studio sent the first one.
   */
  const undo = async () => {
    const last = editor.undo.at(-1);
    if (!last) return;
    const back = session !== null && following && neverPlayed(last);
    if (back) setEarbudState(session, { follow: false });
    undoDraft();
    if (!back) return;
    const before = sounds?.find((x) => x.presetIndex === state.before);
    if (yfy && before) await choose(before);
    else if (session.chipset === "huilian" && state.styleBefore !== null) await chooseStyle(state.styleBefore);
  };

  const goBack = async () => {
    const tried = slotName(TRIAL_SLOT);
    await queue.settled();
    const out = await act("soundTrial", (s) => endTrial(s as YfySession), { errorTitle: t("sound.chooseFailed") });
    if (!out) return;
    setSettings(out.settings);
    const params = { name: tried, n: TRIAL_SLOT };
    if (out.stays) say("info", "sound.trialStays", "sound.trialStaysBody", params);
    if (out.onlyOn) say("warning", ONLY_ON[out.onlyOn], "sound.putBackOneSide");
  };

  const putBack = async () => {
    const onlyOn = await act("soundPutBack", (s) => putSlotsBack(s as YfySession), { errorTitle: t("sound.saveFailed") });
    if (onlyOn) say("warning", ONLY_ON[onlyOn], "sound.putBackOneSide");
    else if (onlyOn === null) say("success", "sound.putBackDone");
  };

  return {
    session,
    state,
    reach,
    memory,
    editor,
    draft,
    tuning,
    tuned,
    own,
    curve,
    reduce,
    title,
    playing,
    /** What the earbuds play instead of the curve on the page, when that is known. */
    playingInstead: session && where === "draft" && !inBrowser ? playingTitle(t, session.chipset, playing, memory) : null,
    /** Huilian earbuds that did not say whether they have an equalizer. */
    curveUnclear: session?.chipset === "huilian" && !!state.huilian && state.huilian !== "reading" && state.huilian.caps === null,
    where,
    /** Trying and saving have to wait a moment, for the maker's sound. */
    waiting,
    /** The earbuds play the curve on the page, or are about to. */
    onEarbuds: ON_EARBUDS.includes(where),
    sounds,
    inSlot,
    slotName,
    canHold: canHold || where === "original",
    hold,
    /** The earbuds don't apply the curve, so the browser does it in its own music. */
    inBrowser,
    music,
    /** The original plays in place of the curve on the page. */
    holding: inBrowser ? music.side === "a" : where === "original",
    /** The next slot to offer: the one with this curve, else the first empty one. */
    freeSlot: SLOTS.find((n) => inSlot(n)?.sig === curve.sig) ?? SLOTS.find((n) => !inSlot(n)) ?? 1,
    mustUseSlot: refused && yfy !== null,
    tryIt: () => (refused && yfy ? trySlot(yfy) : void send("soundTry")),
    trying: Boolean(pending.soundTry),
    saveSlot,
    saveOne: () => void saveOne(),
    saving: Boolean(pending.soundSave),
    keep: () => {
      const { name, problem } = keepSound({ name: title, bands: draftBands(draft), onTop: draft.onTop });
      if (name) say("success", "sound.kept", undefined, { name });
      else if (problem === "full") say("warning", "sound.libraryFull", "sound.libraryFullBody");
      else toast(refusedToast(t));
    },
    rename: (name: string) => {
      const shown = { sig: current().curve.sig, title, bands: draftBands(draft), onTop: draft.onTop };
      if (!renameCurve(t, session, shown, name)) toast(refusedToast(t));
    },
    choose: (x: Choice) => void choose(x),
    chooseStyle: (id: number) => void chooseStyle(id),
    undo: () => void undo(),
    choosing: Boolean(pending.soundChoose),
    trial: yfy && trialRunning(yfy) && {
      name: slotName(TRIAL_SLOT),
      keep: () => keepTrial(yfy),
      end: () => void goBack(),
      busy: Boolean(pending.soundTrial),
    },
    putBack: () => void putBack(),
    puttingBack: Boolean(pending.soundPutBack),
    checkAgain: () => {
      if (session?.chipset === "huilian") {
        void readHuilianEq(session, true);
        void readHuilianOwn(session);
      }
      if (yfy) void readEarbudSounds(yfy, "all", true);
    },
    question,
    answer: (yes: boolean) => {
      setQuestion(null);
      if (yes) question?.run();
    },
    madeOn: session ? (describeSession(session).model?.id ?? null) : null,
  };
}

const ONLY_ON = {
  left: "sound.savedOnlyLeft",
  right: "sound.savedOnlyRight",
  unknown: "sound.savedOnlyOne",
} as const satisfies Record<Side, MessageKey>;

export type Sound = ReturnType<typeof useSound>;
