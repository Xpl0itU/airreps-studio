/**
 * Three repairs to try in one test build: ULTRA v1.8T12 for Pro 2 V5.3 TB (S705). With two devices
 * connected the other one often isn't paused, or a press on play does nothing (#80, #84). The earbuds
 * send a line, `0D 44`, for every step, and the repairs can be switched one by one while they run.
 *
 * v1.8T10 and v1.8T11 sent earlier formats of the line and had other changes behind the same commands.
 * What they measured is known, so Studio no longer has a page for them. Repair A is the one of v1.8T11.
 * Its repair B, for a silent earbud, never had anything to do and is gone. Its letter is not used again.
 *
 * How the commands are sent is in `testBuild.ts`. The switches are kept in RAM, and each earbud has its
 * own: in the case they are gone, and after a change of the main earbud those of the other one count.
 */
import { isTwoDevicesBuild, type TestBuild } from "./testBuild";

/**
 * The repairs. A: a device says that it plays only while it is asked to, and the original firmware stops
 * asking after one failure. With A it asks again. C: a device that was paused keeps its stream open for
 * some seconds, and the original firmware ignores play on it in that time. With C it gets the sound.
 * D: the original firmware tells a device it has paused to go on as soon as that one opens a stream, also
 * for a notification sound. With D it doesn't.
 */
export interface Switches {
  a: boolean;
  c: boolean;
  d: boolean;
}

/** The four ways to do the test. The first is what v1.8.0 does. */
export const ROUNDS = {
  1: { a: false, c: false, d: false },
  2: { a: false, c: true, d: false },
  3: { a: false, c: true, d: true },
  4: { a: true, c: true, d: true },
} as const satisfies Record<number, Switches>;
export type Round = keyof typeof ROUNDS;
export const ROUND_IDS = [1, 2, 3, 4] as const satisfies readonly Round[];

/** Changes nothing, only asks for a line. */
export const ASK_LINE = 0xd4;

export function roundCommands(round: Round): number[] {
  const { a, c, d } = ROUNDS[round];
  return [a ? 0xd1 : 0xd0, c ? 0xd3 : 0xd2, d ? 0xd6 : 0xd5];
}

export const sameSwitches = (x: Switches, y: Switches): boolean => x.a === y.a && x.c === y.c && x.d === y.d;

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
  /** It can be paused, and asked whether it plays. */
  control: boolean;
  /** Its link to the other earbud, which has one device at a time. */
  link: { state: LinkState; meant: boolean; possible: boolean };
}

const LINK_STATE = ["off", "going off", "coming", "on"] as const;
type LinkState = (typeof LINK_STATE)[number];

const STEP = {
  opens: 1, closes: 2, says: 3, key: 4, getsSound: 5, otherEarbud: 6, link: 7, answer: 8,
  asks: 9, answers: 10, noLink: 11, movesSound: 12,
} as const;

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
  /** The device that has the sound, or 0. */
  hasSound: number;
  switches: Switches;
}

const START = [0x0d, 0x44, 0x03];
/** `0D 44 03` and 15 more. */
export const LINE_BYTES = 18;
/** The time in a line has 24 bits. */
const TIME = 0xffffff;

const deviceState = (byte: number, link: number): DeviceState => ({
  connected: (byte & 0x80) !== 0,
  player: PLAYER[byte & 3],
  open: (byte & 0x04) !== 0,
  waits: (byte & 0x08) !== 0,
  playLater: (byte & 0x10) !== 0,
  decoded: (byte & 0x20) !== 0,
  control: (byte & 0x40) !== 0,
  link: { state: LINK_STATE[link & 3], meant: (link & 4) !== 0, possible: (link & 8) !== 0 },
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
    devices: [deviceState(p[10], p[13]), deviceState(p[11], p[13] >> 4), deviceState(p[12], p[14] >> 4)],
    hasSound: p[14] & 0x0f,
    switches: { a: (p[15] & 1) !== 0, c: (p[15] & 2) !== 0, d: (p[15] & 4) !== 0 },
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

/** The device that the other earbud plays, or 0. */
export const otherFollows = ({ devices }: TwoDevicesLine): number => devices.findIndex(({ link }) => link.state === "on") + 1;

/**
 * One earbud plays a device that the other one is not linked to: that one stays silent. With the other
 * earbud in the case there is no link either, but then none is possible or meant for another device.
 */
export function earbudsApart({ devices, hasSound, step }: TwoDevicesLine): boolean {
  const own = devices[hasSound - 1]?.link;
  if (!own || own.state === "on") return false;
  return step === STEP.noLink || own.possible || devices.some(({ link }) => link !== own && (link.meant || link.state === "on"));
}

/** The devices once the step is done. The states in a line are those from before an opened or closed stream. */
export function devicesNow({ devices, step, device }: TwoDevicesLine): DeviceState[] {
  return devices.map((state, i) => {
    if (i + 1 !== device) return state;
    if (step === STEP.opens) return { ...state, open: true };
    return step === STEP.closes ? { ...state, open: false, waits: false, decoded: false } : state;
  });
}

const KEYS: Record<number, string> = { 0x44: "play", 0x45: "stop", 0x46: "pause", 0x4b: "next", 0x4c: "previous" };
/** What the earbuds ask a device, by the low half of the byte. The last two are repair A. */
const QUESTION = ["", "what it can report", "to say when it plays", "to say it the next time", "to say when it plays, repair A", "whether it plays, repair A"];
const NOT_ASKED = ["", ", but another question is open", ", but there is no buffer", ", but that failed"];
const ANSWER = ["what it can report", "will say when it plays", "reports", "whether it plays", "key", "can be controlled now"];
const NO_ANSWER = ["", "refused", "not supported", "no answer", "failed"];
const ORDER = ["not known", "open", "asked for", "lost"];
/** Why there is no link, by the bits of the byte: the first three when they are 0, the others when they are 1. */
const NO_LINK = [
  // The fourth was repair B in v1.8T11.
  "wrong role", "other earbud not ready", "not encrypted", "bit 3", "role is changing", "was refused", "other links are closing", "is being moved",
];
const LINK: Record<number, string> = { 4: "off", 5: "on its way", 6: "on" };
const hex = (value: number, digits: number) => `0x${value.toString(16).toUpperCase().padStart(digits, "0")}`;
export const productIdText = (id: number): string => hex(id, 4);

function stepInWords({ step, device, detail, productId }: TwoDevicesLine): string {
  const who = device ? `device ${device}${productId ? ` (${productIdText(productId)})` : ""}` : "no device";
  const link = LINK[detail >> 4] ?? hex(detail, 2);
  switch (step) {
    case STEP.opens:
      return `${who} opens its stream${detail & 1 ? ", was open already" : ""}${detail & 2 ? ", was to play later" : ""}, order to say when it plays: ${ORDER[(detail >> 4) & 3]}`;
    case STEP.closes:
      return `${who} closes its stream`;
    case STEP.says:
      return `${who} says: ${PLAYER[detail & 3]}`;
    case STEP.key:
      return `${who} is told: ${KEYS[detail] ?? hex(detail, 2)}`;
    case STEP.getsSound:
      // A detail means that the sound chip of an earbud could not go on and asked for a new start.
      return `${who} gets the sound${detail ? ` again, asked for by the sound chip, buffer ${detail * 2} ms` : ""}`;
    case STEP.otherEarbud:
      return `other earbud is told: ${(detail & 0x0f) === 1 ? "stop" : "start"} ${who}, link ${link}`;
    case STEP.link:
      return `link to the other earbud for ${who}: ${link}`;
    case STEP.answer:
      return "answer";
    case STEP.asks:
      return `${who} is asked ${QUESTION[detail & 0x0f] || hex(detail, 2)}${NOT_ASKED[detail >> 4] ?? ""}`;
    case STEP.answers: {
      const about = (detail >> 4) & 7;
      const said =
        detail & 0x80 ? NO_ANSWER[detail & 0x0f]
        : about === 0 ? (detail & 1 ? "also when it plays" : "not when it plays")
        : about < 4 ? PLAYER[detail & 3]
        : "";
      return `${who} answers, ${ANSWER[about] ?? hex(detail, 2)}${said ? `: ${said}` : ""}`;
    }
    case STEP.noLink: {
      const why = NO_LINK.filter((_, bit) => ((detail ^ 7) >> bit) & 1).join(", ");
      return `no link to the other earbud, meant for ${who}: ${why || "no reason known"}`;
    }
    case STEP.movesSound:
      return `${who} is to get the sound, play was pressed on it, repair C`;
    default:
      return `step ${step}, ${who}, ${hex(detail, 2)}`;
  }
}

const onOff = (on: boolean) => (on ? "on" : "off");
export const switchesInWords = ({ a, c, d }: Switches): string => `A ${onOff(a)}, C ${onOff(c)}, D ${onOff(d)}`;

/** A line in English, for whoever reads the measurement: the step, then the state the line itself gives. */
export function lineInWords(line: TwoDevicesLine): string {
  const devices = line.devices.flatMap((d, i) =>
    d.connected
      ? [[`${i + 1} ${d.player}`, d.open && "open", d.waits && "waits", d.playLater && "play later", d.decoded && "decoded", !d.control && "no control"].filter(Boolean).join(" ")]
      : [],
  );
  // Only what is not as it should be: one link that is on, and meant to be.
  const links = line.devices.flatMap(({ link }, i) =>
    link.state === "off" && !link.meant ? [] : [`${i + 1}${link.state === "on" ? "" : ` ${link.state}`}${link.meant ? "" : " not meant"}`],
  );
  return [
    stepInWords(line),
    ...devices,
    `sound ${line.hasSound || "none"}, other earbud ${links.join(" and ") || "none"}`,
    switchesInWords(line.switches),
  ].join(" | ");
}
