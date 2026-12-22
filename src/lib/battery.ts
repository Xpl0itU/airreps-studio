import { buildRaceFrame, RACE_CMD, RACE_TYPE_INDICATION, RACE_TYPE_RESPONSE,
  type RaceClient, type RaceFrame } from "./race";

export interface BatterySnapshot {
  batteryLeft: number | null;
  batteryRight: number | null;
  batteryCase: number | null;
  batteryAgent: number | null;
  batteryPartner: number | null;
  batteryCharging: { left: boolean | null; right: boolean | null; case: boolean | null };
  batteryUpdatedAt: number;
  batterySource: "check" | "event" | "race" | "unavailable";
}

/** A bud only charges inside its case, so a charging bud is one that is not out of it. */
export function budsChargingInCase(
  charging: BatterySnapshot["batteryCharging"] | null | undefined,
): boolean {
  return charging?.left === true || charging?.right === true;
}

function percentage(n: number) {
  return Number.isInteger(n) && n >= 0 && n <= 100 ? n : null;
}

function unpack(raw: number) {
  const level = percentage(raw & 0x7f);
  return { level, charging: level === null ? null : Boolean(raw & 0x80) };
}

// FlyCC showBattery and the 865.10 capture use R, L, case, ear status.
// Status 05 means a pair. With a single bud the high bit selects left.
// Keep the two distinct readings for preflight even when roles change.
export function parseYfyBattery(payload: Uint8Array, now = Date.now()): BatterySnapshot | null {
  const check = payload[0] === 0x09;
  const event = payload[0] === 0x0d && (payload[1] === 0 || payload[1] === 5);
  if (check ? payload.length < 13 || !(payload[2] & 4) : !event || payload.length < 6) return null;
  const [r, l, c, status] = payload.subarray(check ? 9 : 2);
  const both = (status & 0x7f) === 5;
  const leftPrimary = Boolean(status & 0x80);
  const left = unpack(both || leftPrimary ? l : 0xff);
  const right = unpack(both || !leftPrimary ? r : 0xff);
  const box = unpack(c);
  return {
    batteryLeft: left.level, batteryRight: right.level, batteryCase: box.level,
    batteryAgent: leftPrimary ? left.level : right.level,
    batteryPartner: leftPrimary ? right.level : left.level,
    batteryCharging: { left: left.charging, right: right.charging, case: box.charging },
    batterySource: check ? "check" : "event", batteryUpdatedAt: now,
  };
}

export function batteryEvent(f: RaceFrame) {
  if (f.cmd !== RACE_CMD.YFY_VENDOR || f.payload[0] !== 0x0d ||
      (f.type !== RACE_TYPE_RESPONSE && f.type !== RACE_TYPE_INDICATION)) return null;
  return parseYfyBattery(f.payload);
}

// FlyCC FotaStage_00_TwsGetBatery sends one byte per role. The first 5B 00
// only acknowledges the command. The actual level arrives later in a 5D.
export async function readRoleBattery(race: RaceClient, role: 0 | 1) {
  const cmd = RACE_CMD.TWS_GET_BATTERY;
  try {
    const reply = await race.request(buildRaceFrame(cmd, new Uint8Array([role])),
      (f) => f.cmd === cmd && (
        (f.type === RACE_TYPE_INDICATION && f.payload.length >= 3 && f.payload[1] === role) ||
        (f.type === RACE_TYPE_RESPONSE && f.payload.length === 1 && f.payload[0] !== 0)
      ), 1800);
    return reply.payload[0] === 0 ? percentage(reply.payload[2]) : null;
  } catch {
    return null;
  }
}

export async function readRoleBatteries(race: RaceClient): Promise<BatterySnapshot> {
  const agent = await readRoleBattery(race, 0);
  const partner = await readRoleBattery(race, 1);
  const missing = agent === null && partner === null;
  return {
    batteryAgent: agent, batteryPartner: partner,
    batteryLeft: null, batteryRight: null, batteryCase: null,
    batteryCharging: { left: null, right: null, case: null },
    batteryUpdatedAt: missing ? 0 : Date.now(), batterySource: missing ? "unavailable" : "race",
  };
}
