import { useState } from "react";
import { useI18n } from "../../i18n";
import { StudioError } from "../../lib/say";
import { PRESS_SENSITIVITY_DEFAULT, YFY_SETTING_ID } from "../../lib/yfy";
import {
  useSession,
  type BluetrumSession,
  type HrSession,
  type HuilianSession,
  type Session,
  type YfySession,
} from "../../session";
import { HR_PRESS_DEFAULT } from "./facts";
import type { Finding, Side } from "./rules";
import type { Changed } from "./store";

/** One setting with its way back. Both reject when the earbuds do not take the value. */
interface Change {
  apply(): Promise<void>;
  undo(): Promise<void>;
}

/** How a family stores what the earbuds confirmed. */
type Commit<S> = (next: S) => void;

/**
 * `write` sends a value and tells the settings afterwards; `read` finds the value in them.
 * A finding needs a value that was read, so there is always a `before` to go back to.
 */
function change<S, V>(
  commit: Commit<S>,
  before: V | null,
  after: NoInfer<V>,
  write: (value: V) => Promise<S>,
  read: (next: S) => V | null | undefined,
): Change {
  const set = async (value: V) => {
    const next = await write(value);
    commit(next);
    if (read(next) !== value) throw new StudioError("check.notTaken");
  };
  return { apply: () => set(after), undo: async () => (before === null ? undefined : set(before)) };
}

const PLAY_PAUSE = 1;
const HUILIAN_PLAY_PAUSE = "03";

function yfyChanges(s: YfySession, commit: Commit<YfySession["settings"]>, id: Finding["id"], sides: Side[]): Change[] {
  const { yfy, settings: now } = s;
  switch (id) {
    case "spatial-fixed":
      return [change(commit, now.headTracking, "off", (v) => yfy.setHeadTracking(v), (n) => n.headTracking)];
    case "noise-off":
      return [change(commit, now.ancMode, "anc", (v) => yfy.setAncMode(v), (n) => n.ancMode)];
    case "in-ear":
      return [change(commit, now.inEarDetection, false, (v) => yfy.setInEarDetection(v), (n) => n.inEarDetection)];
    case "talking":
      return [
        change(commit, now.conversationAwareness, false, (v) => yfy.setConversationAwareness(v), (n) => n.conversationAwareness),
      ];
    case "tap-off":
      return sides.map((side) =>
        side === "left"
          ? change(commit, now.doubleTapL, PLAY_PAUSE, (v) => yfy.setSetting(YFY_SETTING_ID.DOUBLE_TAP_L, v), (n) => n.doubleTapL)
          : change(commit, now.doubleTapR, PLAY_PAUSE, (v) => yfy.setSetting(YFY_SETTING_ID.DOUBLE_TAP_R, v), (n) => n.doubleTapR),
      );
    case "press-low":
      return sides.map((side) =>
        side === "left"
          ? change(commit, now.pressSensitivityL, PRESS_SENSITIVITY_DEFAULT, (v) => yfy.setPressSensitivity("L", v), (n) => n.pressSensitivityL)
          : change(commit, now.pressSensitivityR, PRESS_SENSITIVITY_DEFAULT, (v) => yfy.setPressSensitivity("R", v), (n) => n.pressSensitivityR),
      );
    default:
      return [];
  }
}

function huilianChanges(
  s: HuilianSession,
  commit: Commit<Partial<HuilianSession["settings"]>>,
  id: Finding["id"],
  sides: Side[],
): Change[] {
  const { hl, settings: now } = s;
  switch (id) {
    case "noise-off":
      return [
        change(commit, now.noiseMode, "anc", async (noiseMode) => {
          await hl.setNoiseMode(noiseMode);
          return { noiseMode };
        }, (n) => n.noiseMode),
      ];
    case "in-ear":
      return [
        change(commit, now.inEarDetection, false, async (inEarDetection) => {
          await hl.setInEar(inEarDetection);
          return { inEarDetection };
        }, (n) => n.inEarDetection),
      ];
    case "talking":
      return [
        change(commit, now.conversationAwareness, false, async (conversationAwareness) => {
          await hl.setConversationAwareness(conversationAwareness);
          return { conversationAwareness };
        }, (n) => n.conversationAwareness),
      ];
    case "tap-off":
      return sides.map((side) =>
        side === "left"
          ? change(commit, now.doubleTapLeft, HUILIAN_PLAY_PAUSE, async (doubleTapLeft) => {
              await hl.setDoubleTap("L", doubleTapLeft);
              return { doubleTapLeft };
            }, (n) => n.doubleTapLeft)
          : change(commit, now.doubleTapRight, HUILIAN_PLAY_PAUSE, async (doubleTapRight) => {
              await hl.setDoubleTap("R", doubleTapRight);
              return { doubleTapRight };
            }, (n) => n.doubleTapRight),
      );
    default:
      return [];
  }
}

function hrChanges(s: HrSession, commit: Commit<Partial<HrSession["settings"]>>, id: Finding["id"], sides: Side[]): Change[] {
  const { hr, settings: now } = s;
  switch (id) {
    case "noise-off":
      return [
        change(commit, now.ancMode, "anc", async (mode) => ({ ancMode: await hr.setAncModeChecked(mode) }), (n) => n.ancMode),
      ];
    case "in-ear":
      return [
        change(commit, now.inEarDetection, false, async (inEarDetection) => {
          await hr.setInEarDetection(inEarDetection);
          return { inEarDetection };
        }, (n) => n.inEarDetection),
      ];
    case "talking":
      return [
        change(commit, now.conversationAwareness, false, async (conversationAwareness) => {
          await hr.setConversationAwareness(conversationAwareness);
          return { conversationAwareness };
        }, (n) => n.conversationAwareness),
      ];
    case "press-low": {
      // Both sides travel in one message, so both are one change.
      const write = async ([left, right]: readonly [number, number]) => {
        await hr.setPressSensitivity(left, right);
        return { pressSensitivityLeft: left, pressSensitivityRight: right };
      };
      const { pressSensitivityLeft: left, pressSensitivityRight: right } = now;
      if (left === null || right === null) return [];
      const before = [left, right] as const;
      const after = [
        sides.includes("left") ? HR_PRESS_DEFAULT : left,
        sides.includes("right") ? HR_PRESS_DEFAULT : right,
      ] as const;
      const set = async (pair: readonly [number, number]) => commit(await write(pair));
      return [{ apply: () => set(after), undo: () => set(before) }];
    }
    default:
      return [];
  }
}

type Writers = Pick<
  ReturnType<typeof useSession>,
  "setSettings" | "patchHlSettings" | "patchHrSettings" | "patchBluetrumSettings"
>;

function changesFor(session: Session, { id, side }: Finding, w: Writers): Change[] {
  const sides: Side[] = side === "left" || side === "right" ? [side] : ["left", "right"];
  if (session.chipset === "yfy") return yfyChanges(session, w.setSettings, id, sides);
  if (session.chipset === "huilian") return huilianChanges(session, w.patchHlSettings, id, sides);
  if (session.chipset === "hr") return hrChanges(session, w.patchHrSettings, id, sides);
  return [];
}

/** Applies the button of a verdict. Resolves to what was changed, or null when it failed. */
export function useFix(): (finding: Finding) => Promise<Changed | null> {
  const writers = useSession();
  const { t } = useI18n();
  const { act } = writers;
  const all = (session: Session, changes: Change[], step: "apply" | "undo") =>
    act(
      "check",
      async (current) => {
        if (current.id !== session.id) throw new StudioError("check.otherPair");
        for (const c of changes) await c[step]();
        return true;
      },
      { errorTitle: t("check.fixFailed") },
    );
  return async (finding) => {
    const { session } = writers;
    if (!session) return null;
    const changes = changesFor(session, finding, writers);
    if (changes.length === 0 || !(await all(session, changes, "apply"))) return null;
    return {
      finding,
      sessionId: session.id,
      undo: async () => (await all(session, [...changes].reverse(), "undo")) === true,
    };
  };
}

/** Switches noise cancelling on and off for a comparison, and puts the owner's choice back. */
export interface NoiseSwitch {
  on(): Promise<void>;
  off(): Promise<void>;
  /** Null when these earbuds don't tell what was chosen before. */
  restore: (() => Promise<void>) | null;
}

function noiseSwitch(session: Session, w: Writers): NoiseSwitch {
  if (session.chipset === "bluetrum") return bluetrumNoise(session, w);
  if (session.chipset === "yfy") {
    const { yfy, settings } = session;
    return switchWith("off", settings.ancMode, async (mode) => w.setSettings(await yfy.setAncMode(mode)));
  }
  if (session.chipset === "hr") {
    const { hr, settings } = session;
    return switchWith("off", settings.ancMode, async (mode) => w.patchHrSettings({ ancMode: await hr.setAncModeChecked(mode) }));
  }
  const { hl, settings } = session;
  // Huilian earbuds have no "off". Transparency is the mode without noise cancelling.
  return switchWith("transparency", settings.noiseMode, async (noiseMode) => {
    await hl.setNoiseMode(noiseMode);
    w.patchHlSettings({ noiseMode });
  });
}

function switchWith<Mode extends string>(
  off: Mode,
  before: Mode | null,
  set: (mode: Mode | "anc") => Promise<void>,
): NoiseSwitch {
  return { on: () => set("anc"), off: () => set(off), restore: before === null ? null : () => set(before) };
}

function bluetrumNoise({ bt, settings }: BluetrumSession, w: Writers): NoiseSwitch {
  const set = async (ancMode: "anc" | "off") => {
    await bt.setAnc({
      mode: ancMode,
      channel: 3,
      ffTrimSteps: settings.ancFfTrimSteps,
      fbTrimSteps: settings.ancFbTrimSteps,
    });
    w.patchBluetrumSettings({ ancMode });
  };
  return { on: () => set("anc"), off: () => set("off"), restore: null };
}

/** Made once per question, so "before" stays the owner's own choice while the test switches. */
export function useNoiseSwitch(session: Session): NoiseSwitch {
  const writers = useSession();
  return useState(() => noiseSwitch(session, writers))[0];
}
