import { compareDrain, type BatteryPoint } from "../../lib/batteryHistory";
import { buildRaceFrame, parsePeerFromDestinations, RACE_CMD, type PeerDestination, type RaceClient } from "../../lib/race";
import { PRESS_SENSITIVITY_DEFAULT } from "../../lib/yfy";
import type { BluetrumSession, HrSession, HuilianSession, Session, YfySession } from "../../session";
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
const pressLow = (value: number, normal: number) => value <= normal - PRESS_LOW_BY;

/** Double tap set to do nothing. */
export const YFY_TAP_OFF = 4;
export const HUILIAN_TAP_OFF = "01";

export interface CheckupReads {
  facts: Facts;
  /** What was read again on the way, for the rest of Studio. */
  fresh: { info?: object; settings?: YfySession["settings"] };
}

interface Context {
  headset: boolean;
  points: BatteryPoint[];
  /** Called after each stage: whether the earbuds answered. */
  onStage(stage: ReadStage, answered: boolean): void;
}

/** A read that fails leaves a gap in the facts. It never ends the check. */
async function quietly<T>(read: () => Promise<T>): Promise<T | null> {
  try {
    return await read();
  } catch {
    return null;
  }
}

const NOTHING: Omit<Facts, "headset" | "drain"> = {
  bothReachable: null,
  sidesMatch: null,
  firmwareOld: null,
  level: { left: null, right: null },
  spatialFixed: null,
  noiseOff: null,
  noiseSwitch: false,
  inEar: null,
  quietWhenTalking: null,
  tapOff: { left: null, right: null },
  pressLow: { left: null, right: null },
};

export async function readFacts(session: Session, context: Context): Promise<CheckupReads> {
  const base: Facts = { ...NOTHING, headset: context.headset, drain: compareDrain(context.points) };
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
      return session.info.twsConnected;
  }
}

/** HR earbuds name no partner. A level from one side only means the other did not answer. */
function bothAnswered(battery: { left: number | null; right: number | null } | null): boolean | null {
  if (!battery || (battery.left === null && battery.right === null)) return null;
  return battery.left !== null && battery.right !== null;
}

async function readYfy(session: YfySession, { headset, onStage }: Context, base: Facts): Promise<CheckupReads> {
  const { yfy, race } = session;
  const peer = headset ? undefined : await askForPeer(race);
  onStage("link", headset || peer !== undefined);
  const battery = await quietly(() => yfy.readBatterySnapshot());
  onStage("battery", battery !== null);
  const settings = await quietly(() => yfy.readSettings());
  onStage("settings", settings !== null);
  const firmware = await quietly(() => yfy.verifyInstalledFirmware({ peer: peer ?? null, checkPartner: Boolean(peer) }));
  onStage("firmware", firmware !== null);
  return {
    facts: {
      ...base,
      bothReachable: peer === undefined ? null : peer !== null,
      sidesMatch: firmware?.partnerMatchesAgent ?? null,
      firmwareOld: firmware ? firmware.status === "outdated-community" : null,
      level: { left: battery?.batteryLeft ?? null, right: battery?.batteryRight ?? null },
      noiseSwitch: true,
      ...(settings && {
        spatialFixed: settings.headTrackingSupported ? settings.headTracking === "fixed" : null,
        noiseOff: settings.ancMode === "off" || settings.ancMode === "transparency",
        inEar: settings.inEarDetectionSupported ? settings.inEarDetection : null,
        quietWhenTalking: settings.conversationAwarenessSupported ? settings.conversationAwareness : null,
        tapOff: { left: settings.doubleTapL === YFY_TAP_OFF, right: settings.doubleTapR === YFY_TAP_OFF },
        pressLow: settings.pressSensitivitySupported
          ? {
              left: pressLow(settings.pressSensitivityL, PRESS_SENSITIVITY_DEFAULT),
              right: pressLow(settings.pressSensitivityR, PRESS_SENSITIVITY_DEFAULT),
            }
          : base.pressLow,
      }),
    },
    fresh: { info: battery ?? undefined, settings: settings ?? undefined },
  };
}

async function readHuilian(session: HuilianSession, { onStage }: Context, base: Facts): Promise<CheckupReads> {
  const { hl, settings } = session;
  const extra = await quietly(() => hl.readExtraInfo());
  const single = extra?.singleBudOnly ?? null;
  onStage("link", single !== null);
  const battery = await quietly(() => hl.readBattery());
  onStage("battery", battery !== null);
  onStage("settings", true);
  // With one earbud there is nothing to compare, whatever the answer says about versions.
  const mismatch = single === false ? (extra?.versionMismatch ?? null) : null;
  onStage("firmware", mismatch !== null);
  return {
    facts: {
      ...base,
      bothReachable: single === null ? null : !single,
      sidesMatch: mismatch === null ? null : !mismatch,
      level: { left: battery?.batteryLeft ?? null, right: battery?.batteryRight ?? null },
      noiseSwitch: true,
      noiseOff: settings.noiseMode === "transparency",
      inEar: settings.inEarDetection,
      quietWhenTalking: settings.conversationAwareness,
      tapOff: {
        left: settings.doubleTapLeft === HUILIAN_TAP_OFF,
        right: settings.doubleTapRight === HUILIAN_TAP_OFF,
      },
    },
    fresh: { info: battery ?? undefined },
  };
}

async function readHr(session: HrSession, { onStage }: Context, base: Facts): Promise<CheckupReads> {
  const { hr, info, settings } = session;
  const battery = await quietly(() => hr.refreshBattery());
  const { left, right } = battery ?? { left: null, right: null };
  const both = bothAnswered(battery);
  onStage("link", both !== null);
  onStage("battery", battery !== null);
  onStage("settings", true);
  return {
    facts: {
      ...base,
      bothReachable: both,
      level: { left, right },
      noiseSwitch: info.supportsAnc,
      noiseOff: info.supportsAnc ? settings.ancMode === "off" || settings.ancMode === "transparency" : null,
      inEar: settings.inEarDetection,
      quietWhenTalking: settings.conversationAwareness,
      pressLow: {
        left: pressLow(settings.pressSensitivityLeft, HR_PRESS_DEFAULT),
        right: pressLow(settings.pressSensitivityRight, HR_PRESS_DEFAULT),
      },
    },
    fresh: battery
      ? {
          info: {
            batteryLeft: left,
            batteryRight: right,
            batteryCase: battery.case,
            batteryCharging: battery.charging,
            leftConnected: left !== null,
            rightConnected: right !== null,
          },
        }
      : {},
  };
}

async function readBluetrum(session: BluetrumSession, { onStage }: Context, base: Facts): Promise<CheckupReads> {
  onStage("link", true);
  return {
    facts: { ...base, bothReachable: session.info.twsConnected, noiseSwitch: session.info.ancSupported },
    fresh: {},
  };
}
