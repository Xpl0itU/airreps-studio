import { useDeferredValue, useEffect, useMemo, useRef, useState } from "react";
import { useI18n, type MessageKey } from "../i18n";
import { describeSession } from "../deviceView";
import { useSession, type HuilianSession, type Session, type YfySession } from "../session";
import { ownSound, sendable } from "./curve";
import { draftBands, useEditor } from "./draft";
import {
  earbudState,
  hasCustomEq,
  readHuilianEq,
  useEarbudState,
  type EarbudSound,
  type EarbudState,
} from "./earbudSounds";
import { keepSound } from "./library";
import { useMusic } from "./music";
import { SLOTS, usePairMemory, type Slot } from "./pairMemory";
import { curveState, playingOn, useReadPlaying } from "./playing";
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
  trialRunning,
  trialSlotCopy,
  tryCurve,
  tryInSlot,
  type NamedCurve,
  type SaveOutcome,
} from "./send";
import { draftTitle, playingTitle, soundTitle } from "./titles";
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
  const base = draft.onTop ? own : null;
  const bands = useMemo(() => withTuning(draftBands(draft), tuning?.result ?? null), [draft, tuning]);
  // Redrawing a curve on top of the maker's takes a moment; the slider moves first.
  const settledBands = useDeferredValue(bands);
  const curve = useMemo(
    () => sendable(session, state, settledBands, base),
    [session?.id, state.huilian, settledBands, base],
  );
  const title = draftTitle(t, draft, base !== null);
  const sound: NamedCurve = { curve, name: title, bands: draftBands(draft), base: base?.key ?? null };

  const playing = session && playingOn(session, state);
  const where = curveState(playing, curve.sig, memory);
  const heard = playing?.kind === "curve" ? playing.curve : null;
  /** The maker's sound plays as it is: there is nothing to compare it with. */
  const plain = playing?.kind === "curve" && !playing.temporary && !!playing.sound?.builtIn;
  const refused = state.refused >= GIVE_UP_AFTER;
  const inBrowser = reach === "none" || reach === "styles";
  const canHold = heard !== null && !plain && !refused && reach !== "styles";

  const say = (tone: "success" | "warning" | "info", key: MessageKey, body?: MessageKey, params?: Record<string, string | number>) =>
    toast({ tone, title: t(key, params), body: body && t(body, params) });

  const refusal = () => {
    const again = state.refused === 0;
    // The page itself explains it for these, next to "Check again".
    if (reach === "one") say("warning", "sound.refusedTitle");
    else if (again) say("warning", "sound.refusedTitle", "sound.refusedFirst");
    else say("warning", "sound.refusedTitle", yfy ? "sound.refusedSlot" : "sound.refusedFirst");
  };

  const send = (key: string) =>
    queue.run(async () => {
      const ok = await act(key, (s) => tryCurve(s, sound), { errorTitle: t("sound.tryFailed") });
      if (ok === false) refusal();
    });

  // The owner is listening to this curve, so later changes follow by themselves.
  const following = state.follow && !state.original && heard !== null && heard.sig === state.live?.curve.sig;
  useEffect(() => {
    if (following && heard.sig !== curve.sig) void send("soundFollow");
  }, [following, curve.sig]);

  const hold = (on: boolean) => {
    if (!heard) return;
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

  // Nobody finds the button again from another page, so leaving brings the curve back.
  const leave = useRef(() => {});
  leave.current = () => state.original && hold(false);
  useEffect(() => () => leave.current(), []);

  const sounds = Array.isArray(state.sounds) ? state.sounds : null;
  const inSlot = (slot: Slot): EarbudSound | undefined => sounds?.find((x) => x.slot === slot);

  const store = async (key: "soundSave" | "soundTry", slot: Slot, write: (s: YfySession) => Promise<SaveOutcome>) => {
    await queue.settled();
    const out = await act(key, (s) => write(s as YfySession), { errorTitle: t("sound.saveFailed") });
    if (!out) return;
    if (out.settings) setSettings(out.settings);
    const params = { name: title, n: slot };
    if (out.onlyOn) say("warning", ONLY_ON[out.onlyOn], "sound.onlyOnBody", params);
    else if (!out.settings) say("warning", "sound.savedNotPlaying", "sound.savedNotPlayingBody", params);
    // A trial that worked has its own "Keep it?" on the page.
    else if (key === "soundSave")
      say("success", "sound.savedTo", yfy?.yfy.isSingleUnitHeadset ? "sound.savedStaysOne" : "sound.savedStays", params);
  };

  /** Asks first when the slot holds a different sound. */
  const replacing = (slot: Slot, body: MessageKey, run: () => void) => {
    const there = inSlot(slot);
    if (!there || there.sig === curve.sig) return run();
    const params = { name: soundTitle(t, there, memory), n: slot };
    setQuestion({ title: t("sound.replaceTitle", params), body: t(body, params), yes: t("sound.replaceYes"), run });
  };

  const saveSlot = (slot: Slot) =>
    replacing(slot, "sound.replaceBody", () =>
      void store("soundSave", slot, (s) => {
        // Saving there on purpose is the answer to "keep it?".
        if (trialRunning(s) && slot === TRIAL_SLOT) keepTrial(s);
        return saveToSlot(s, slot, sound);
      }));

  // "Go back" can only keep its promise when Studio has a copy of what is there.
  const trySlot = () =>
    replacing(TRIAL_SLOT, yfy && trialSlotCopy(yfy) ? "sound.trySlotBody" : "sound.replaceBody", () =>
      void store("soundTry", TRIAL_SLOT, (s) => tryInSlot(s, sound)));

  const saveOne = async () => {
    await queue.settled();
    const same = await act("soundSave", (s) => saveHuilian(s as HuilianSession, sound), {
      errorTitle: t("sound.saveFailed"),
    });
    if (same === undefined) return;
    if (same) say("success", "sound.savedOne", "sound.savedStaysOne", { name: title });
    else say("warning", "sound.savedDifferent", "sound.savedDifferentBody", { name: title });
  };

  const settle = async (key: string, run: (s: YfySession) => Promise<Awaited<ReturnType<typeof chooseSound>>>) => {
    await queue.settled();
    const next = await act(key, (s) => run(s as YfySession), { errorTitle: t("sound.chooseFailed") });
    if (next) setSettings(next);
    return next !== undefined;
  };

  return {
    session,
    state,
    reach,
    memory,
    editor,
    draft,
    tuning,
    own,
    curve,
    title,
    playing,
    /** What the earbuds play instead of the curve on the page, when that is known. */
    playingInstead: session && where === "draft" && !inBrowser ? playingTitle(t, session.chipset, playing, memory) : null,
    where,
    sounds,
    inSlot,
    canHold,
    hold,
    /** The earbuds don't apply the curve, so the browser does it in its own music. */
    inBrowser,
    /** The original plays in place of the curve on the page. */
    holding: inBrowser ? music.side === "a" : state.original && heard?.sig === curve.sig,
    /** The next slot to offer: the one with this curve, else the first empty one. */
    freeSlot: SLOTS.find((n) => inSlot(n)?.sig === curve.sig) ?? SLOTS.find((n) => !inSlot(n)) ?? 1,
    mustUseSlot: refused && yfy !== null,
    tryIt: refused && yfy ? trySlot : () => void send("soundTry"),
    trying: Boolean(pending.soundTry),
    saveSlot,
    saveOne: () => void saveOne(),
    saving: Boolean(pending.soundSave),
    keep: () => {
      const name = keepSound({ name: title, bands: draftBands(draft), onTop: draft.onTop });
      if (name) say("success", "sound.kept", undefined, { name });
      else say("warning", "sound.libraryFull", "sound.libraryFullBody");
    },
    choose: (x: EarbudSound) => void settle("soundChoose", (s) => chooseSound(s, x)),
    chooseStyle: (id: number) =>
      void act("soundChoose", (s) => chooseHuilianStyle(s as HuilianSession, id), { errorTitle: t("sound.chooseFailed") }),
    choosing: Boolean(pending.soundChoose),
    trial: yfy && trialRunning(yfy) && {
      keep: () => keepTrial(yfy),
      end: () => void settle("soundTrial", endTrial),
      busy: Boolean(pending.soundTrial),
    },
    putBack: () => void act("soundPutBack", (s) => putSlotsBack(s as YfySession), {
      success: t("sound.putBackDone"),
      errorTitle: t("sound.saveFailed"),
    }),
    puttingBack: Boolean(pending.soundPutBack),
    checkAgain: () => session?.chipset === "huilian" && void readHuilianEq(session, true),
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
} as const satisfies Record<string, MessageKey>;

export type Sound = ReturnType<typeof useSound>;
