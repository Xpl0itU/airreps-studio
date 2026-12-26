import { useEffect, useState } from "react";
import { useBatteryHistory, useDrainEstimate } from "../components/BatteryHistory";
import type { BatteryPoint, DrainEstimate } from "../lib/batteryHistory";
import { stableDeviceKey } from "../lib/deviceKey";
import { useSession, type Session } from "../session";

/** What the earbuds last said about their battery, in history form; null when they said nothing. */
function batteryReading(session: Session): Omit<BatteryPoint, "t"> | null {
  if (session.chipset === "bluetrum") return null;
  const { batteryLeft: l, batteryRight: r, batteryCase: c } = session.info;
  if (l === null && r === null && c === null) return null;
  const charging =
    session.chipset === "huilian"
      ? { left: session.info.leftCharging, right: session.info.rightCharging, case: session.info.caseCharging }
      : session.info.batteryCharging;
  return { l, r, c, chL: charging.left ?? null, chR: charging.right ?? null, chC: charging.case ?? null };
}

export interface SessionBattery {
  points: BatteryPoint[];
  clear: () => void;
  estimate: DrainEstimate | null;
  charging: boolean;
  /** When the battery was last read; 0 when it never was. */
  readAt: number;
}

/** The battery history of the connected pair. Records each new reading while it is in use. */
export function useSessionBattery(session: Session): SessionBattery {
  const stable = stableDeviceKey(session);
  const reading = batteryReading(session);
  const readAt = session.chipset === "bluetrum" ? 0 : (session.info.batteryUpdatedAt ?? 0);
  const [points, clear] = useBatteryHistory(
    reading ? (stable ?? `session-${session.id}`) : null,
    reading,
    readAt,
    stable !== null,
  );
  const estimate = useDrainEstimate(points);
  return { points, clear, estimate, charging: reading?.chL === true || reading?.chR === true, readAt };
}

/** Records on every page. A history with holes says nothing about how fast a battery drains. */
export function BatteryRecorder() {
  const { session } = useSession();
  return session ? <Recorder key={session.id} session={session} /> : null;
}

function Recorder({ session }: { session: Session }) {
  useSessionBattery(session);
  return null;
}

/** The time, updated often enough for "now" on a chart. */
export function useNow(intervalMs = 30_000): number {
  const [now, setNow] = useState(Date.now);
  useEffect(() => {
    const timer = window.setInterval(() => setNow(Date.now()), intervalMs);
    return () => window.clearInterval(timer);
  }, [intervalMs]);
  return now;
}
