import { useEffect, useRef } from "react";
import { useSession, type Session } from "../session";
import { watchReturn } from "../lib/watchReturn";
import { huilianSettingsPatch, type HuilianSettings } from "../lib/huilian";
import { clearMarks, reported } from "./marks";

/** What the earbuds say on their own: a press on the stem, a new battery level. */
function useEarbudEvents() {
  const { session, patchHlInfo, patchHlSettings, patchHrInfo, patchHrSettings } = useSession();
  const hl = session?.chipset === "huilian" ? session.hl : null;
  const hr = session?.chipset === "hr" ? session.hr : null;

  useEffect(
    () =>
      hl?.onEvent((ev) => {
        if (ev.type === "battery") {
          const { type: _type, ...levels } = ev;
          patchHlInfo({ ...levels, batteryUpdatedAt: Date.now() });
          return;
        }
        const patch = huilianSettingsPatch(ev);
        if (patch) patchHlSettings(patch);
      }),
    [hl, patchHlInfo, patchHlSettings],
  );

  useEffect(
    () =>
      hr?.onEvent((ev) => {
        if (ev.type === "settings") {
          patchHrSettings(ev.patch);
          reported(Object.keys(ev.patch));
        } else {
          const { left, right, case: cup, charging } = ev.battery;
          patchHrInfo({
            batteryLeft: left,
            batteryRight: right,
            batteryCase: cup,
            batteryCharging: charging,
            batteryUpdatedAt: Date.now(),
            leftConnected: left !== null,
            rightConnected: right !== null,
          });
        }
      }),
    [hr, patchHrInfo, patchHrSettings],
  );
}

/** The client that is asked again when someone comes back. Bluetrum has nothing to read. */
function readableClient(session: Session | null) {
  if (session?.chipset === "yfy") return session.yfy;
  if (session?.chipset === "huilian") return session.hl;
  return session?.chipset === "hr" ? session.hr : null;
}

/**
 * Settings can also change outside Studio: the iPhone has its own Conversation Awareness switch,
 * and the earbuds share one state between the two but tell neither side about the other's change
 * (#74; ULTRA v1.7T1 for the S705 is the first firmware that does). So read them again when a
 * page that shows them opens and when someone comes back to it.
 */
function useFreshSettings() {
  const { session, setSettings, patchHlSettings, pending, fotaLock, tab } = useSession();
  const client = readableClient(session);
  const shown = tab === "home" || tab === "controls";
  const live = useRef({ session, busy: false });
  live.current = { session, busy: fotaLock || Object.keys(pending).length > 0 };

  useEffect(() => {
    if (!client || !shown) return;
    let gone = false;
    const refresh = async () => {
      const before = live.current;
      if (before.busy || !before.session) return;
      /** A write that started meanwhile reads back itself; an older answer must not undo it. */
      const outdated = () =>
        gone || live.current.busy || live.current.session?.settings !== before.session?.settings;
      const s = before.session;
      if (s.chipset === "yfy") {
        const next = await s.yfy.readSettings();
        const { raw } = s.settings;
        const same = !next || (next.raw.length === raw.length && next.raw.every((b, i) => b === raw[i]));
        if (next && !same && !outdated()) setSettings(next);
      } else if (s.chipset === "huilian") {
        const next = await s.hl.readSettings();
        const changed = (Object.keys(next) as Array<keyof HuilianSettings>).some((k) => next[k] !== s.settings[k]);
        if (changed && !outdated()) patchHlSettings(next);
      } else if (s.chipset === "hr") {
        // Every answer arrives as an event, in the order the earbuds gave it.
        await s.hr.readSettings("answering");
      }
    };
    /** Nobody asked for this read. A lost connection shows up on its own. */
    const quietly = () => void refresh().catch(() => {});
    // One request on TigerBuilder. The others need one per setting and also report changes, so
    // on HR only a setting whose answer was lost is worth it: without a value it stays locked.
    const { session: opened, busy } = live.current;
    if (opened?.chipset === "yfy") quietly();
    else if (opened?.chipset === "hr" && !busy) void opened.hr.readSettings("missing").catch(() => {});
    const stop = watchReturn(quietly);
    return () => {
      gone = true;
      stop();
    };
  }, [client, shown, setSettings, patchHlSettings]);
}

/** Keeps the shown settings and battery equal to what the earbuds hold. Mounted once, in the shell. */
export function useLiveState() {
  const id = useSession().session?.id;
  useEffect(() => clearMarks, [id]);
  useEarbudEvents();
  useFreshSettings();
}
