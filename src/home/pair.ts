import type { DeviceView } from "../deviceView";
import type { MessageKey } from "../i18n";
import type { BatteryPoint } from "../lib/batteryHistory";
import type { Session } from "../session";

/** At this level or below, a part that is not charging counts as low. */
const LOW_BATTERY_PERCENT = 20;

type Charging = Record<"left" | "right" | "case", boolean | null>;

function chargingOf(session: Session): Charging {
  switch (session.chipset) {
    case "yfy":
    case "hr":
      return session.info.batteryCharging;
    case "huilian": {
      const { leftCharging, rightCharging, caseCharging } = session.info;
      return { left: leftCharging ?? null, right: rightCharging ?? null, case: caseCharging ?? null };
    }
    case "bluetrum":
      return { left: null, right: null, case: null };
  }
}

export interface BatteryPart {
  id: "left" | "right" | "case" | "headphones" | "main" | "second";
  labelKey: MessageKey;
  /** Null: not reported. */
  value: number | null;
  /** Null: not reported. */
  charging: boolean | null;
}

/** What to show a battery level for. Empty for earbuds that never report one here. */
export function batteryParts(session: Session, view: DeviceView): BatteryPart[] {
  if (session.chipset === "bluetrum") return [];
  const b = view.battery;
  const charging = chargingOf(session);
  if (view.singleUnit) {
    const side = b.right !== null ? "right" : "left";
    return [
      {
        id: "headphones",
        labelKey: "common.headphones",
        value: b[side] ?? b.primary,
        charging: b[side] === null ? null : charging[side],
      },
    ];
  }
  const cup: BatteryPart = { id: "case", labelKey: "common.case", value: b.case, charging: charging.case };
  if (!b.hasLR && (b.primary !== null || b.partner !== null)) {
    // Read per role: which side that is, and whether it charges, was not said.
    const roles: BatteryPart[] = [
      { id: "main", labelKey: "home.battery.main", value: b.primary, charging: null },
      { id: "second", labelKey: "home.battery.second", value: b.partner, charging: null },
    ];
    return b.case === null ? roles : [...roles, cup];
  }
  return [
    { id: "left", labelKey: "common.left", value: b.left, charging: charging.left },
    { id: "right", labelKey: "common.right", value: b.right, charging: charging.right },
    cup,
  ];
}

export const isLow = (part: BatteryPart) =>
  part.value !== null && part.value <= LOW_BATTERY_PERCENT && part.charging !== true;

/** From here on the difference between two earbuds that are used together is worth a word. */
const GAP_POINTS = 15;

/** How far apart left and right are while neither charges; null when that is nothing special. */
export function batteryGap(parts: BatteryPart[]): number | null {
  const [left, right] = ["left", "right"].map((id) => parts.find((p) => p.id === id));
  if (left?.charging !== false || right?.charging !== false || left.value === null || right.value === null) return null;
  const gap = Math.abs(left.value - right.value);
  return gap >= GAP_POINTS ? gap : null;
}

/**
 * Which earbuds answer. `left` and `right` name the one that is missing, `one` when it is not
 * known which. `unknown` makes no claim: nothing said that both are there or that one is not.
 */
export type Together = "both" | "left" | "right" | "one" | "single" | "unknown";

const fromSides = (left: boolean, right: boolean): Together =>
  left && right ? "both" : left ? "right" : right ? "left" : "unknown";

/**
 * `silentAt` is when the other earbud was last asked for something and did not answer. While no
 * battery report is newer than that, nobody can say that both are there.
 */
export function earbudsTogether(session: Session, view: DeviceView, silentAt = 0): Together {
  if (view.singleUnit) return "single";
  switch (session.chipset) {
    case "huilian":
    case "hr":
      return fromSides(session.info.leftConnected, session.info.rightConnected);
    case "yfy": {
      const { batteryLeft, batteryRight, batteryAgent, batteryPartner, batteryUpdatedAt, peer } = session.info;
      // Every battery report says which sides are there. The other earbud itself is looked for
      // only once, while connecting, and a slow answer then looks like none.
      const now = fromSides(batteryLeft !== null, batteryRight !== null);
      const both = now === "both" || (now === "unknown" && (peer || batteryPartner !== null));
      if (both) return silentAt > (batteryUpdatedAt ?? 0) ? "unknown" : "both";
      if (now !== "unknown") return now;
      return batteryAgent !== null ? "one" : "unknown";
    }
    case "bluetrum":
      // Only the update link tells. Without it `twsConnected` is a guess.
      return session.info.fot ? (session.info.twsConnected ? "both" : "one") : "unknown";
  }
}

/** The reading on screen in the form the battery history keeps; null when there is none. */
export function historyReading(session: Session, view: DeviceView): Omit<BatteryPoint, "t"> | null {
  if (session.chipset === "bluetrum") return null;
  const b = view.battery;
  if (b.left === null && b.right === null && b.case === null) return null;
  const ch = chargingOf(session);
  return { l: b.left, r: b.right, c: b.case, chL: ch.left, chR: ch.right, chC: ch.case };
}
