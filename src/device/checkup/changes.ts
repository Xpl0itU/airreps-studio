import { useState } from "react";
import { useI18n } from "../../i18n";
import { StudioError } from "../../lib/say";
import { PRESS_SENSITIVITY_DEFAULT, YFY_SETTING_ID } from "../../lib/yfy";
import {
  useSession,
  type HrSession,
  type HuilianSession,
  type Session,
  type YfySession,
} from "../../session";
import { HR_PRESS_DEFAULT } from "./facts";
import type { Finding, Side } from "./rules";
import { dropChange, keepChange, useKeptChanges, type Changed, type SettingValue } from "./store";

/** One setting: what Studio knows it is, what the button makes of it, and the way to set it. */
interface Change {
  now: SettingValue | null;
  after: SettingValue;
  /** Rejects when the earbuds do not take the value. */
  put(value: SettingValue): Promise<void>;
}

/** How a family stores what the earbuds confirmed. */
type Commit<S> = (next: S) => void;

/** `write` sends a value and tells the settings afterwards; `read` finds the value in them. */
function change<S, V extends SettingValue>(
  commit: Commit<S>,
  now: V | null,
  after: NoInfer<V>,
  write: (value: V) => Promise<S>,
  read: (next: S) => V | null | undefined,
): Change {
  return {
    now,
    after,
    put: async (value) => {
      // Only ever `after`, or a `now` that this same setting had.
      const next = await write(value as V);
      commit(next);
      if (read(next) !== value) throw new StudioError("check.notTaken");
    },
  };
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
      const { pressSensitivityLeft: left, pressSensitivityRight: right } = now;
      if (left === null || right === null) return [];
      // Both sides travel in one message, so both are one change.
      return [
        {
          now: [left, right],
          after: [sides.includes("left") ? HR_PRESS_DEFAULT : left, sides.includes("right") ? HR_PRESS_DEFAULT : right],
          put: async (value) => {
            const [pressSensitivityLeft, pressSensitivityRight] = value as [number, number];
            await hr.setPressSensitivity(pressSensitivityLeft, pressSensitivityRight);
            commit({ pressSensitivityLeft, pressSensitivityRight });
          },
        },
      ];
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

const equal = (a: SettingValue | null, b: SettingValue) => String(a) === String(b);

export interface Changes {
  /**
   * The settings the checks changed on this pair and that still are as they left them. When
   * one is not, the owner or another app chose something since, and there is nothing to undo.
   */
  changed: readonly Changed[];
  /** The button of a verdict. Resolves to whether the earbuds took it. */
  fix(finding: Finding): Promise<boolean>;
  putBack(changed: Changed): Promise<boolean>;
}

export function useChanges(session: Session): Changes {
  const writers = useSession();
  const { t } = useI18n();
  const kept = useKeptChanges(session);
  const write = async (values: Array<readonly [Change, SettingValue]>) =>
    values.length > 0 &&
    (await writers.act(
      "check",
      async (current) => {
        if (current.id !== session.id) throw new StudioError("check.otherPair");
        for (const [change, value] of values) await change.put(value);
        return true;
      },
      { errorTitle: t("check.fixFailed") },
    )) === true;
  // Looked up anew each time: after a reconnect the way back leads over the new connection.
  const changes = (finding: Finding) => changesFor(session, finding, writers);
  return {
    changed: kept.filter(({ finding }) => {
      const settings = changes(finding);
      return settings.length > 0 && settings.every(({ now, after }) => equal(now, after));
    }),
    async fix(finding) {
      const settings = changes(finding);
      // A finding needs a value that was read, so there is always one to go back to.
      const before = settings.flatMap(({ now }) => (now === null ? [] : [now]));
      if (before.length < settings.length || !(await write(settings.map((c) => [c, c.after])))) return false;
      keepChange(session, { finding, before });
      return true;
    },
    async putBack(changed) {
      if (!(await write(changes(changed.finding).map((c, i) => [c, changed.before[i]])))) return false;
      dropChange(session, changed);
      return true;
    },
  };
}

/** Noise cancelling on and off for a comparison, and the owner's own mode afterwards. */
export interface NoiseSwitch {
  /** Rejects when the earbuds did not take the mode. */
  to(mode: "on" | "off"): Promise<void>;
  /** False when these earbuds don't tell what was chosen before. */
  restores: boolean;
  /** Ends the comparison: puts the owner's mode back when it was touched. */
  leave(): Promise<void>;
}

interface NoiseModes<Mode extends string> {
  on: Mode;
  off: Mode;
  /** What was chosen before; null when these earbuds don't tell. */
  own: Mode | null;
  /** Resolves to the mode the earbuds are in afterwards; null when they stay silent. */
  set(mode: Mode): Promise<Mode | null>;
}

/** One write after the other, across questions too: the last one asked for has to win. */
let line: Promise<unknown> = Promise.resolve();
function inLine<T>(job: () => Promise<T>): Promise<T> {
  const done = line.then(job);
  line = done.catch(() => {});
  return done;
}

/**
 * The owner's mode while a comparison is on. The question can be left and opened again before
 * it is back, and by then the earbuds only tell the mode of the comparison.
 */
let owed: { sessionId: number; mode: string } | null = null;

export function compareNoise<Mode extends string>(
  sessionId: number,
  { on, off, own, set }: NoiseModes<Mode>,
): NoiseSwitch {
  const before = owed?.sessionId === sessionId ? (owed.mode as Mode) : own;
  const mine = { sessionId, mode: before ?? "" };
  let touched = false;
  const put = async (mode: Mode) => {
    if ((await set(mode)) !== mode) throw new StudioError("check.notTaken");
  };
  return {
    restores: before !== null,
    to(mode) {
      touched = true;
      if (before !== null) owed = mine;
      return inLine(() => put(mode === "on" ? on : off));
    },
    async leave() {
      if (!touched || before === null) return;
      touched = false;
      await inLine(async () => {
        try {
          await put(before);
        } finally {
          if (owed === mine) owed = null;
        }
      });
    },
  };
}

function noiseSwitch(session: Session, w: Writers): NoiseSwitch {
  switch (session.chipset) {
    case "yfy":
      return compareNoise(session.id, {
        on: "anc",
        off: "off",
        own: session.settings.ancMode,
        set: async (mode) => {
          const next = await session.yfy.setAncMode(mode);
          w.setSettings(next);
          return next.ancMode;
        },
      });
    case "hr":
      return compareNoise(session.id, {
        on: "anc",
        off: "off",
        own: session.settings.ancMode,
        set: async (mode) => {
          const ancMode = await session.hr.setAncModeChecked(mode);
          w.patchHrSettings({ ancMode });
          return ancMode;
        },
      });
    case "huilian":
      return compareNoise(session.id, {
        on: "anc",
        // Huilian earbuds have no "off". Transparency is the mode without noise cancelling.
        off: "transparency",
        own: session.settings.noiseMode,
        set: async (noiseMode) => {
          await session.hl.setNoiseMode(noiseMode);
          w.patchHlSettings({ noiseMode });
          return noiseMode;
        },
      });
    case "bluetrum":
      return compareNoise(session.id, {
        on: "anc",
        off: "off",
        own: null,
        set: async (ancMode) => {
          const { ancFfTrimSteps, ancFbTrimSteps } = session.settings;
          await session.bt.setAnc({ mode: ancMode, channel: 3, ffTrimSteps: ancFfTrimSteps, fbTrimSteps: ancFbTrimSteps });
          w.patchBluetrumSettings({ ancMode });
          return ancMode;
        },
      });
  }
}

/** Made once per question, so "before" stays the owner's own choice while the test switches. */
export function useNoiseSwitch(session: Session): NoiseSwitch {
  const writers = useSession();
  return useState(() => noiseSwitch(session, writers))[0];
}
