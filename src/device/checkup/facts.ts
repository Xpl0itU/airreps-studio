import { compareDrain, type BatteryPoint } from "../../lib/batteryHistory";
import { buildRaceFrame, parsePeerFromDestinations, RACE_CMD, type PeerDestination, type RaceClient } from "../../lib/race";
import { PRESS_SENSITIVITY_DEFAULT } from "../../lib/yfy";
import type { BluetrumSession, HrSession, HuilianSession, Session, YfySession } from "../../session";
import { hasTips, supports } from "../capabilities";
import type { Facts } from "./rules";

/** What Studio reads by itself before the first question. */
export type ReadStage = "link" | "battery" | "settings" | "firmware";
export const READ_STAGES: Record<Session["chipset"], readonly ReadStage[]> = {
  yfy: ["link", "battery", "settings", "firmware"],
  huilian: ["link", "battery", "settings", "firmware"],
  hr: ["link", "battery", "settings"],
  bluetrum: ["link"],
};

/** Press sensitivity of new HR earbuds, as their own app resets it. */
export const HR_PRESS_DEFAULT = 50;
/** This far below the default, a normal press may not count any more. */
const PRESS_LOW_BY = 25;
const pressLow = (value: number | null, normal: number) => value === null ? null : value <= normal - PRESS_LOW_BY;

/** Double tap set to do nothing. */
const YFY_TAP_OFF = 4;
const HUILIAN_TAP_OFF = "01";

/** `equals(null, …)` is null: a setting that was not read is neither right nor wrong. */
const equals = <T>(value: T | null, ...wanted: T[]) => (value === null ? null : wanted.includes(value));

/** What was read again on the way, for the rest of Studio. */
export interface Fresh {
  info?: object;
  settings?: YfySession["settings"];
}

interface Context {
  headset: boolean;
  points: BatteryPoint[];
  /** Called after each stage: whether the earbuds answered. */
  onStage(stage: ReadStage, answered: boolean): void;
  /**
   * Called as soon as something arrives. The check goes on reading for seconds, and what the
   * owner changes meanwhile must not be replaced by an older value.
   */
  onFresh?(fresh: Fresh): void;
}

/** A read that fails leaves a gap in the facts. It never ends the check. */
async function quietly<T>(read: () => Promise<T>): Promise<T | null> {
  try {
    return await read();
  } catch {
    return null;
  }
}

const NOTHING: Omit<Facts, "headset" | "tips" | "drain" | "noiseSwitch"> = {
  bothReachable: null,
  sidesMatch: null,
  firmwareOld: null,
  level: { left: null, right: null },
  spatialFixed: null,
  noiseOff: null,
  inEar: null,
  quietWhenTalking: null,
  tapOff: { left: null, right: null },
  pressLow: { left: null, right: null },
};

export async function readFacts(session: Session, context: Context): Promise<Facts> {
  const base: Facts = {
    ...NOTHING,
    headset: context.headset,
    tips: !context.headset && hasTips(session),
    drain: compareDrain(context.points),
    noiseSwitch: supports(session, "noise"),
  };
  switch (session.chipset) {
    case "yfy":
      return readYfy(session, context, base);
    case "huilian":
      return readHuilian(session, context, base);
    case "hr":
      return readHr(session, context, base);
    case "bluetrum":
      return readBluetrum(session, context, base);
  }
}

/**
 * The other earbud: `null` when the answer names none, `undefined` when no answer came.
 * Only the first one means it is missing.
 */
async function askForPeer(race: RaceClient): Promise<PeerDestination | null | undefined> {
  const reply = await quietly(() =>
    race.request(buildRaceFrame(RACE_CMD.RELAY_GET_AVA_DST), (f) => f.cmd === RACE_CMD.RELAY_GET_AVA_DST, 1500),
  );
  return reply ? parsePeerFromDestinations(reply.payload) : undefined;
}

/** Whether both earbuds answer right now; null when they can't tell. */
export async function readLink(session: Session): Promise<boolean | null> {
  switch (session.chipset) {
    case "yfy": {
      const peer = await askForPeer(session.race);
      return peer === undefined ? null : peer !== null;
    }
    case "huilian": {
      const extra = await quietly(() => session.hl.readExtraInfo());
      return extra?.singleBudOnly == null ? null : !extra.singleBudOnly;
    }
    case "hr":
      return bothAnswered(await quietly(() => session.hr.refreshBattery()));
    case "bluetrum":
      return bluetrumLink(session);
  }
}

/** HR earbuds name no partner. A level from one side only means the other did not answer. */
function bothAnswered(battery: { left: number | null; right: number | null } | null): boolean | null {
  if (!battery || (battery.left === null && battery.right === null)) return null;
  return battery.left !== null && battery.right !== null;
}

/** Only the update link of Bluetrum earbuds tells. Without it `twsConnected` is a guess. */
const bluetrumLink = ({ info }: BluetrumSession): boolean | null => info.fot && info.twsConnected;

async function readYfy(session: YfySession, { headset, onStage, onFresh }: Context, base: Facts): Promise<Facts> {
  const { yfy, race } = session;
  const peer = headset ? undefined : await askForPeer(race);
  onStage("link", headset || peer !== undefined);
  const snapshot = await quietly(() => yfy.readBatterySnapshot());
  // It also resolves when neither earbud answered, with nothing in it.
  const told = snapshot && [snapshot.batteryLeft, snapshot.batteryRight, snapshot.batteryAgent].some((n) => n !== null);
  const battery = told ? snapshot : null;
  if (battery) onFresh?.({ info: battery });
  onStage("battery", battery !== null);
  const settings = await quietly(() => yfy.readSettings());
  if (settings) onFresh?.({ settings });
  onStage("settings", settings !== null);
  const verified = await quietly(() => yfy.verifyInstalledFirmware({ peer: peer ?? null, checkPartner: Boolean(peer) }));
  const firmware = verified?.status === "unsupported" ? null : verified;
  onStage("firmware", firmware !== null);
  return {
    ...base,
    bothReachable: peer === undefined ? null : peer !== null,
    sidesMatch: firmware?.partnerMatchesAgent ?? null,
    firmwareOld: firmware ? firmware.status === "outdated-community" : null,
    // Headphones have one battery, and may name it after neither side.
    level: { left: battery?.batteryLeft ?? (headset ? battery?.batteryAgent : null) ?? null, right: battery?.batteryRight ?? null },
    ...(settings && {
      spatialFixed: settings.headTrackingSupported ? settings.headTracking === "fixed" : null,
      noiseOff: equals(settings.ancMode, "off", "transparency"),
      inEar: settings.inEarDetectionSupported ? settings.inEarDetection : null,
      quietWhenTalking: settings.conversationAwarenessSupported ? settings.conversationAwareness : null,
      tapOff: { left: equals(settings.doubleTapL, YFY_TAP_OFF), right: equals(settings.doubleTapR, YFY_TAP_OFF) },
      pressLow: settings.pressSensitivitySupported
        ? {
            left: pressLow(settings.pressSensitivityL, PRESS_SENSITIVITY_DEFAULT),
            right: pressLow(settings.pressSensitivityR, PRESS_SENSITIVITY_DEFAULT),
          }
        : base.pressLow,
    }),
  };
}

async function readHuilian(session: HuilianSession, { onStage, onFresh }: Context, base: Facts): Promise<Facts> {
  const { hl, settings } = session;
  const extra = await quietly(() => hl.readExtraInfo());
  const single = extra?.singleBudOnly ?? null;
  onStage("link", single !== null);
  const battery = await quietly(() => hl.readBattery());
  if (battery) onFresh?.({ info: { ...battery, batteryUpdatedAt: Date.now() } });
  onStage("battery", battery !== null);
  onStage("settings", true);
  // With one earbud there is nothing to compare, whatever the answer says about versions.
  const mismatch = single === false ? (extra?.versionMismatch ?? null) : null;
  onStage("firmware", mismatch !== null);
  return {
    ...base,
    bothReachable: single === null ? null : !single,
    sidesMatch: mismatch === null ? null : !mismatch,
    level: { left: battery?.batteryLeft ?? null, right: battery?.batteryRight ?? null },
    noiseOff: equals(settings.noiseMode, "transparency"),
    inEar: settings.inEarDetection,
    quietWhenTalking: settings.conversationAwareness,
    tapOff: {
      left: equals(settings.doubleTapLeft, HUILIAN_TAP_OFF),
      right: equals(settings.doubleTapRight, HUILIAN_TAP_OFF),
    },
  };
}

async function readHr(session: HrSession, { onStage, onFresh }: Context, base: Facts): Promise<Facts> {
  const { hr, settings } = session;
  const battery = await quietly(() => hr.refreshBattery());
  const { left, right } = battery ?? { left: null, right: null };
  const both = bothAnswered(battery);
  if (battery) {
    onFresh?.({
      info: {
        batteryLeft: left,
        batteryRight: right,
        batteryCase: battery.case,
        batteryCharging: battery.charging,
        batteryUpdatedAt: Date.now(),
        leftConnected: left !== null,
        rightConnected: right !== null,
      },
    });
  }
  onStage("link", both !== null);
  onStage("battery", battery !== null);
  onStage("settings", true);
  return {
    ...base,
    bothReachable: both,
    level: { left, right },
    noiseOff: equals(settings.ancMode, "off", "transparency"),
    inEar: settings.inEarDetection,
    quietWhenTalking: settings.conversationAwareness,
    pressLow: {
      left: pressLow(settings.pressSensitivityLeft, HR_PRESS_DEFAULT),
      right: pressLow(settings.pressSensitivityRight, HR_PRESS_DEFAULT),
    },
  };
}

async function readBluetrum(session: BluetrumSession, { onStage }: Context, base: Facts): Promise<Facts> {
  const bothReachable = bluetrumLink(session);
  onStage("link", bothReachable !== null);
  return { ...base, bothReachable };
}
