/**
 * The two devices test: which round the owner chose, what the earbuds said last, and the measurement.
 * Only for the build in `lib/twoDevices.ts`. It listens from the moment they connect, whatever page is
 * open, and stays in the memory of this page: a reload ends the test.
 *
 * Studio itself says as little as possible, so that it does not disturb what is measured. It sends a
 * round when one is chosen, again when the earbuds turn out to have forgotten it, and one question when
 * the other earbud seems to have no link to the sound.
 */
import { useSyncExternalStore } from "react";
import { oneAtATime } from "../../controls/deviceValue";
import { stableDeviceKey } from "../../lib/deviceKey";
import { RACE_CMD } from "../../lib/race";
import {
  ASK_LINE,
  ROUNDS,
  TWO_DEVICES_TEST,
  earbudsApart,
  msBetween,
  parseTwoDevicesLine,
  roundCommands,
  sameSwitches,
  switchesInWords,
  type Round,
  type TwoDevicesLine,
} from "../../lib/twoDevices";
import { APP_VERSION } from "../../platform/version";
import { ATTACHMENT_KINDS } from "../../report/schema";
import { reportLog } from "../../report/sessionLog";
import { offerMeasurement, type RecordedMeasurement } from "../../report/store";
import type { YfySession } from "../../session";
import { Measurement } from "./measurement";

/** What the owner can say they heard, as it is written into the measurement. */
export const HEARD = {
  good: "all good",
  stayed: "play was pressed but the sound didn't move",
  noPause: "the other device didn't pause",
  late: "sound came late",
  gap: "the music paused for a moment",
  silent: "no sound",
  oneSide: "only one earbud played",
  itself: "something played or paused by itself",
} as const;
export type Heard = keyof typeof HEARD;

/** The other earbud may be without the sound this long while the sound moves from one device to the other. */
const APART_MS = 1000;

export interface TwoDevicesState {
  sessionId: number;
  /** Lines of this connection are being kept. Its code arrives a moment after the page can. */
  listening: boolean;
  round: Round | null;
  /** The round that is on its way to the earbuds. Until they have it, the switches may differ. */
  sending: Round | null;
  /** The last line on this connection. */
  last: { line: TwoDevicesLine; at: number } | null;
  /** The product ID of device 1 to 3 where a line gave it, otherwise 0. */
  products: readonly number[];
  apart: boolean;
  /** When Studio had to send the round again by itself. */
  sentAgain: number | null;
  heard: { what: Heard; at: number } | null;
  lines: number;
  lost: number;
  /** The rounds this measurement has. */
  rounds: readonly Round[];
}

const NOTHING_SAID = { sending: null, last: null, products: [0, 0, 0], apart: false, sentAgain: null } as const;
const NEW_TEST = { ...NOTHING_SAID, listening: false, round: null, heard: null, lines: 0, lost: 0, rounds: [] } as const;

let state: TwoDevicesState | null = null;
let measurement = new Measurement();
/** Which pair it belongs to, when the earbuds can be told apart. */
let pair: string | null = null;
let firmware = "";
/** Whether an update runs. Then nothing else may be sent, also not what was waiting for its turn. */
let isLocked = () => false;
const listeners = new Set<() => void>();
const inTurn = oneAtATime();

const stateOf = (session: YfySession, now = state): TwoDevicesState =>
  now?.sessionId === session.id ? now : { ...NEW_TEST, sessionId: session.id };

function update(session: YfySession, change: Partial<TwoDevicesState>): void {
  // Session ids only grow: an answer for an earlier connection says nothing about this one.
  if (state && session.id < state.sessionId) return;
  state = { ...stateOf(session), ...change, lines: measurement.lines, lost: measurement.lost };
  listeners.forEach((l) => l());
}

/** Into the measurement, and into the session log of every report. */
function note(text: string, at?: number): void {
  measurement.note(text, at);
  reportLog.event("two-devices", text);
}

const hasRound = ({ round, last }: TwoDevicesState): boolean =>
  !round || !last || sameSwitches(last.line.switches, ROUNDS[round]);

/** Whether the earbuds do something else than the round says. */
export const hasOtherSwitches = (now: TwoDevicesState): boolean => !now.sending && !hasRound(now);

async function command(session: YfySession, code: number): Promise<TwoDevicesLine> {
  if (isLocked()) throw new Error("An update is being installed.");
  return session.yfy.testCommand(TWO_DEVICES_TEST, code);
}
const ask = (session: YfySession): Promise<TwoDevicesLine> => command(session, ASK_LINE);

/** `done` says what is new once the earbuds have answered. */
async function send(session: YfySession, round: Round, done: () => Partial<TwoDevicesState>): Promise<void> {
  let change: Partial<TwoDevicesState> = {};
  update(session, { sending: round });
  try {
    for (const code of roundCommands(round)) await command(session, code);
    change = done();
  } finally {
    update(session, { ...change, sending: null });
  }
}

const startsWith = (round: Round) => `${round}: ${switchesInWords(ROUNDS[round])}`;

export const chooseRound = (session: YfySession, round: Round): Promise<void> =>
  inTurn(() =>
    send(session, round, () => {
      note(`Round ${startsWith(round)}`);
      const { rounds } = stateOf(session);
      return {
        round,
        rounds: rounds.includes(round) ? rounds : [...rounds, round].sort(),
        sentAgain: null,
        heard: null,
      };
    }),
  );

/** The same round for an earbud that has forgotten it, or never knew it. */
export const sendRoundAgain = (session: YfySession): Promise<void> =>
  inTurn(async () => {
    const { round } = stateOf(session);
    if (!round) return;
    const done = () => {
      note(`Sent again, round ${startsWith(round)}`);
      return { sentAgain: Date.now() };
    };
    await send(session, round, done);
  });

export const askTwoDevices = (session: YfySession): Promise<void> => inTurn(async () => void (await ask(session)));

/** The first time the page is open. */
export const meetTwoDevices = (session: YfySession): Promise<void> =>
  inTurn(async () => {
    if (!stateOf(session).last) await ask(session);
  });

export async function sayHeard(session: YfySession, what: Heard): Promise<void> {
  const at = Date.now();
  // First of all, and not in turn: a moment later the earbuds may agree again.
  const answer = what === "oneSide" ? ask(session) : null;
  note(`HEARD: ${HEARD[what]}`, at);
  update(session, { heard: { what, at }, sentAgain: null });
  await answer;
}

/** The product IDs as far as the lines have named them. Forgotten when the numbers may have moved. */
function productsAfter(before: TwoDevicesState, line: TwoDevicesLine): readonly number[] {
  const connected = (l: TwoDevicesLine) => l.devices.map((d) => d.connected).join();
  const known = before.last && connected(before.last.line) === connected(line) ? before.products : NOTHING_SAID.products;
  return line.productId ? known.map((id, i) => (i + 1 === line.device ? line.productId : id)) : known;
}

/**
 * Listens until the returned function is called. What was chosen before goes to the earbuds again when
 * they have forgotten it in the case. Quiet when that fails, the page shows what they really have.
 */
export function watchTwoDevices(session: YfySession, updateRuns: () => boolean): () => void {
  isLocked = updateRuns;
  const key = stableDeviceKey(session);
  if (key && pair && key !== pair) {
    measurement = new Measurement();
    state = null;
  }
  pair = key ?? pair;
  firmware = session.info.firmwareVersion ?? "";
  state = { ...(state ?? NEW_TEST), ...NOTHING_SAID, listening: true, sessionId: session.id };

  let apartSince: TwoDevicesLine | null = null;
  let check: ReturnType<typeof setTimeout> | undefined;
  let triedAgain = false;
  const quietly = (job: () => Promise<void>) => void job().catch(() => {});

  const followApart = (line: TwoDevicesLine) => {
    if (!earbudsApart(line)) {
      clearTimeout(check);
      apartSince = null;
      return false;
    }
    if (apartSince) return msBetween(apartSince, line) > APART_MS;
    apartSince = line;
    clearTimeout(check);
    // Nothing more may come by itself. One question then tells a fault from a slow change.
    check = setTimeout(() => quietly(() => askTwoDevices(session)), APART_MS + 100);
    return false;
  };

  const stopListening = session.race.onFrame((frame) => {
    const line = frame.cmd === RACE_CMD.YFY_VENDOR ? parseTwoDevicesLine(frame.payload) : null;
    if (!line) return;
    const before = stateOf(session);
    const at = Date.now();
    // Another earbud has another clock.
    if (!measurement.add(line, frame.payload, at)) apartSince = null;
    const apart = followApart(line);
    if (apart && !before.apart) note("The other earbud is not linked to the sound for more than a second");
    update(session, { last: { line, at }, products: productsAfter(before, line), apart });
    // The other earbud is the main one now, or it was in the case: its own switches count.
    const after = stateOf(session);
    if (hasRound(after)) triedAgain = false;
    else if (!after.sending && !triedAgain) {
      triedAgain = true;
      quietly(() => sendRoundAgain(session));
    }
  });

  note("Studio is connected");
  // Without a serial number nobody can tell. What was recorded stays, and whoever reads it knows.
  if (measurement.lines && !key) note("These may be other earbuds than before");
  offerMeasurement(() => measured(ATTACHMENT_KINDS.measurement.maxBytes));
  update(session, {});
  // Switching Bluetooth off at the computer ends the connection, but the earbuds go on with the round.
  // A line with other switches sends it again. Without any line nobody knows, so then it is sent as well.
  if (stateOf(session).round) quietly(() => askTwoDevices(session).catch(() => sendRoundAgain(session)));

  return () => {
    stopListening();
    clearTimeout(check);
    measurement.pause("Studio is disconnected");
  };
}

/** For a file it is all there is, for a report no more than the server takes. Null while there is no line in it. */
export function measured(maxBytes?: number): RecordedMeasurement | null {
  if (!measurement.lines) return null;
  const rounds = state?.rounds.join(", ") || "none";
  return {
    text: measurement.text({ firmware, studio: APP_VERSION }, maxBytes),
    lines: measurement.lines,
    note: `two devices test: ${measurement.lines} lines, ${measurement.lost} lost, rounds ${rounds}`,
  };
}

function subscribe(cb: () => void): () => void {
  listeners.add(cb);
  return () => listeners.delete(cb);
}

export function useTwoDevices(session: YfySession): TwoDevicesState {
  return stateOf(session, useSyncExternalStore(subscribe, () => state, () => state));
}
