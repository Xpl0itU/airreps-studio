/**
 * Measuring in one test build: ULTRA v1.8T10 for Pro 2 V5.3 TB (S705). With two devices connected the
 * sound sometimes stays with the wrong one, stays away or reaches one earbud only (#80, #84), and no
 * test bench knows what a real iPhone, Mac or PC sends. So the earbuds send a line, `0D 44`, for every
 * step, and the two changes of v1.8T9 can be switched one by one while they run.
 *
 * How the commands are sent is in `testBuild.ts`. The switches are kept in RAM, and each earbud has its
 * own: in the case they are gone, and after a change of the main earbud those of the other one count.
 */
import { isTwoDevicesBuild, type TestBuild } from "./testBuild";

/** The two changes. A: "playing" from a device that waits brings its sound. B: no "play" to a device after a sound of its own. */
export interface Switches {
  a: boolean;
  b: boolean;
}

/** The four ways to do the test. The first is what v1.8.0 does, the last is v1.8T9. */
export const ROUNDS = {
  1: { a: false, b: false },
  2: { a: true, b: false },
  3: { a: false, b: true },
  4: { a: true, b: true },
} as const satisfies Record<number, Switches>;
export type Round = keyof typeof ROUNDS;
export const ROUND_IDS = [1, 2, 3, 4] as const satisfies readonly Round[];

/** Changes nothing, only asks for a line. */
export const ASK_LINE = 0xd4;

export const roundCommands = (round: Round): number[] => [ROUNDS[round].a ? 0xd1 : 0xd0, ROUNDS[round].b ? 0xd3 : 0xd2];

export const sameSwitches = (x: Switches, y: Switches): boolean => x.a === y.a && x.b === y.b;

const PLAYER = ["stopped", "playing", "paused", "unknown"] as const;
export type Player = (typeof PLAYER)[number];

export interface DeviceState {
  connected: boolean;
  /** What the device says itself. */
  player: Player;
  /** It has a stream open, whether or not it can be heard. */
  open: boolean;
  /** It would like the sound and does not have it. */
  waits: boolean;
  /** The earbuds mean to tell it "play" later. */
  playLater: boolean;
  /** Its stream is the one that is being decoded. */
  decoded: boolean;
}

const STEP = { opens: 1, closes: 2, says: 3, key: 4, getsSound: 5, otherEarbud: 6, link: 7, answer: 8 } as const;

export interface TwoDevicesLine {
  /** Counts on from one line to the next and starts again after 255. */
  number: number;
  /** Milliseconds since this earbud started. Starts again after four and a half hours. */
  ms: number;
  step: number;
  /** 1 to 3, or 0 for none. The numbers can move up when a device disconnects. */
  device: number;
  detail: number;
  /** Of `device`, or 0 when the earbuds don't know it. */
  productId: number;
  devices: readonly [DeviceState, DeviceState, DeviceState];
  /** The device that the link to the other earbud is meant for, or 0. */
  otherFollows: number;
  linkState: number;
  /** The device that has the sound, or 0. */
  hasSound: number;
  switches: Switches;
}

const START = [0x0d, 0x44, 0x01];
/** `0D 44 01` and 15 more. */
export const LINE_BYTES = 18;
/** The time in a line has 24 bits. */
const TIME = 0xffffff;

const deviceState = (byte: number): DeviceState => ({
  connected: (byte & 0x80) !== 0,
  player: PLAYER[byte & 3],
  open: (byte & 0x04) !== 0,
  waits: (byte & 0x08) !== 0,
  playLater: (byte & 0x10) !== 0,
  decoded: (byte & 0x20) !== 0,
});

/** What a line says, or null for anything else. */
export function parseTwoDevicesLine(payload: Uint8Array): TwoDevicesLine | null {
  if (payload.length < LINE_BYTES || START.some((byte, i) => payload[i] !== byte)) return null;
  const p = payload.subarray(2);
  return {
    number: p[1],
    ms: p[2] | (p[3] << 8) | (p[4] << 16),
    step: p[5],
    device: p[6],
    detail: p[7],
    productId: p[8] | (p[9] << 8),
    devices: [deviceState(p[10]), deviceState(p[11]), deviceState(p[12])],
    otherFollows: p[13] & 0x0f,
    linkState: p[13] >> 4,
    hasSound: p[14],
    switches: { a: (p[15] & 1) !== 0, b: (p[15] & 2) !== 0 },
  };
}

/** Only the line that belongs to a command. The others come whenever a device does something. */
export const TWO_DEVICES_TEST: TestBuild<TwoDevicesLine> = {
  name: "two devices",
  runs: isTwoDevicesBuild,
  answer: (payload) => {
    const line = parseTwoDevicesLine(payload);
    return line?.step === STEP.answer ? line : null;
  },
};

/** Milliseconds from one line of the same earbud to a later one. */
export const msBetween = (from: TwoDevicesLine, to: TwoDevicesLine): number => (to.ms - from.ms) & TIME;

/** One earbud plays one device while the other waits for another: that one stays silent. */
export const earbudsApart = ({ otherFollows, hasSound }: TwoDevicesLine): boolean =>
  otherFollows !== 0 && hasSound !== 0 && otherFollows !== hasSound;

/** The devices once the step is done. The states in a line are those from before an opened or closed stream. */
export function devicesNow({ devices, step, device }: TwoDevicesLine): DeviceState[] {
  return devices.map((state, i) => {
    if (i + 1 !== device) return state;
    if (step === STEP.opens) return { ...state, open: true };
    return step === STEP.closes ? { ...state, open: false, waits: false, decoded: false } : state;
  });
}

const KEYS: Record<number, string> = { 0x44: "play", 0x45: "stop", 0x46: "pause", 0x4b: "next", 0x4c: "previous" };
const LINK: Record<number, string> = { 4: "off", 5: "on its way", 6: "on" };
const hex = (value: number, digits: number) => `0x${value.toString(16).toUpperCase().padStart(digits, "0")}`;
export const productIdText = (id: number): string => hex(id, 4);

function stepInWords({ step, device, detail, productId }: TwoDevicesLine): string {
  const who = device ? `device ${device}${productId ? ` (${productIdText(productId)})` : ""}` : "no device";
  const link = LINK[detail >> 4] ?? hex(detail, 2);
  switch (step) {
    case STEP.opens:
      return `${who} opens its stream${detail & 1 ? ", was open already" : ""}${detail & 2 ? ", was to play later" : ""}`;
    case STEP.closes:
      return `${who} closes its stream`;
    case STEP.says:
      return `${who} says: ${PLAYER[detail & 3]}${detail & 0x10 ? ", change A gives it the sound" : ""}`;
    case STEP.key:
      return `${who} is told: ${KEYS[detail] ?? hex(detail, 2)}`;
    case STEP.getsSound:
      return `${who} gets the sound`;
    case STEP.otherEarbud:
      return `other earbud is told: ${(detail & 0x0f) === 1 ? "stop" : "start"} ${who}, link ${link}`;
    case STEP.link:
      return `link to the other earbud for ${who}: ${link}`;
    case STEP.answer:
      return "answer";
    default:
      return `step ${step}, ${who}, ${hex(detail, 2)}`;
  }
}

const onOff = (on: boolean) => (on ? "on" : "off");
export const switchesInWords = ({ a, b }: Switches): string => `A ${onOff(a)}, B ${onOff(b)}`;

/** A line in English, for whoever reads the measurement: the step, then the state the line itself gives. */
export function lineInWords(line: TwoDevicesLine): string {
  const devices = line.devices.flatMap((d, i) =>
    d.connected
      ? [[`${i + 1} ${d.player}`, d.open && "open", d.waits && "waits", d.playLater && "play later", d.decoded && "decoded"].filter(Boolean).join(" ")]
      : [],
  );
  const link = line.linkState === 3 ? "" : ` (link ${line.linkState})`;
  return [
    stepInWords(line),
    ...devices,
    `sound ${line.hasSound || "none"}, other earbud ${line.otherFollows || "none"}${link}`,
    switchesInWords(line.switches),
  ].join(" | ");
}
