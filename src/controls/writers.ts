import { asBluetrum, asHl, asHr, asYfy, type useSession } from "../session";
import type { MessageKey } from "../i18n";
import type { TextParams } from "../i18n/format";
import type { YfyDevice, YfySettings } from "../lib/yfy";
import type { HuilianClient, HuilianSettings } from "../lib/huilian";
import type { HrClient, HrSettings } from "../lib/hr";
import type { BluetrumSettings } from "../lib/bluetrum";
import { oneAtATime } from "./deviceValue";
import { setMark } from "./marks";

type SessionApi = ReturnType<typeof useSession>;

export interface ControlsApi {
  studio: SessionApi;
  t: (key: MessageKey, params?: TextParams) => string;
}

interface Refusal {
  title: string;
  body?: string;
}

/** Says that the earbuds kept the old setting, and marks the control. */
export function refuse({ studio, t }: ControlsApi, mark: string, why?: Refusal) {
  setMark(mark, "refused");
  studio.toast({
    tone: "warning",
    title: why?.title ?? t("controls2.kept"),
    body: why ? why.body : t("controls2.keptBody"),
  });
}

/** One earbud may have taken a new press, so the message names the one that did not. */
export const pressRefused = (t: ControlsApi["t"], side: "L" | "R"): Refusal => ({
  title: t("controls.pressNotApplied", { side: t(side === "L" ? "common.left" : "common.right") }),
  body: t("controls2.keptBody"),
});

/**
 * TigerBuilder. Every write is followed by a read of all settings; `holds` tells from that
 * whether the earbuds took the change. Resolves to true when they did.
 */
export function yfyWriter(api: ControlsApi) {
  return async (
    key: string,
    write: (yfy: YfyDevice, now: YfySettings) => Promise<YfySettings>,
    holds: (next: YfySettings) => boolean,
    { mark = key, refusal }: { mark?: string; refusal?: (next: YfySettings) => Refusal } = {},
  ): Promise<boolean> => {
    setMark(mark, null);
    const next = await api.studio.act(key, (s) => write(asYfy(s).yfy, asYfy(s).settings));
    if (!next) return false;
    api.studio.setSettings(next);
    if (holds(next)) setMark(mark, "done");
    else refuse(api, mark, refusal?.(next));
    return holds(next);
  };
}

/** Huilian. The earbuds acknowledge every command; without that the write throws. */
export function huilianWriter(api: ControlsApi) {
  return async (
    key: string,
    patch: Partial<HuilianSettings>,
    write: (hl: HuilianClient) => Promise<void>,
    mark = key,
  ): Promise<boolean> => {
    setMark(mark, null);
    const ok = await api.studio.act(key, async (s) => {
      await write(asHl(s).hl);
      return true;
    });
    if (!ok) return false;
    api.studio.patchHlSettings(patch);
    setMark(mark, "done");
    return true;
  };
}

/**
 * HR. The earbuds may echo the new value, tell a different one, or say nothing. Only the first
 * is a success; after silence the control says that nothing was confirmed.
 */
export function hrWriter(api: ControlsApi) {
  return async (
    key: string,
    patch: Partial<HrSettings>,
    write: (hr: HrClient, now: HrSettings) => Promise<Partial<HrSettings> | null>,
    { mark = key, refusal }: { mark?: string; refusal?: (answer: Partial<HrSettings>) => Refusal } = {},
  ): Promise<boolean> => {
    setMark(mark, null);
    const answer = await api.studio.act(key, (s) => write(asHr(s).hr, asHr(s).settings), {
      errorTitle: api.t("controls.updateFailed"),
    });
    if (answer === undefined) return false;
    const changed = Object.keys(patch) as Array<keyof HrSettings>;
    if (!answer || !changed.every((k) => k in answer)) {
      api.studio.patchHrSettings(patch);
      setMark(mark, "sent", changed);
      return true;
    }
    api.studio.patchHrSettings(answer);
    const kept = changed.some((k) => answer[k] !== patch[k]);
    if (kept) refuse(api, mark, refusal?.(answer));
    else setMark(mark, "done");
    return !kept;
  };
}

const bluetrumTurn = oneAtATime();

/** Bluetrum. The noise mode and its two gains travel in one command. */
export function bluetrumWriter(api: ControlsApi) {
  return (key: string, patch: Partial<Omit<BluetrumSettings, "aec">>): Promise<boolean> =>
    bluetrumTurn(async () => {
      setMark(key, null);
      const ok = await api.studio.act(
        key,
        async (s) => {
          const { bt, settings } = asBluetrum(s);
          const next = { ...settings, ...patch };
          // The gains can only be sent along with a mode, and guessing one would change it.
          if (!next.ancMode) return false;
          await bt.setAnc({
            mode: next.ancMode,
            channel: 3,
            ffTrimSteps: next.ancFfTrimSteps,
            fbTrimSteps: next.ancFbTrimSteps,
          });
          return true;
        },
        { errorTitle: api.t("ancMode" in patch ? "bt.ancFailed" : "controls.updateFailed") },
      );
      if (!ok) return false;
      api.studio.patchBluetrumSettings(patch);
      setMark(key, "done");
      return true;
    });
}
