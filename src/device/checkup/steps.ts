import type { MessageKey } from "../../i18n";
import type { AudioBench } from "../../lib/audioBench";
import type { HostEnv } from "../../lib/connectGuidance";
import type { AnswerTo, StepId } from "./rules";

/** The test sounds. All of them come from the sound check that Studio already had. */
export const SOUNDS = {
  ping: (bench: AudioBench) => bench.playStereoChime("center"),
  sides: (bench: AudioBench) => bench.playStereoSequence(),
  steady: (bench: AudioBench) => bench.startNoise("cafe"),
  sweep: (bench: AudioBench) => bench.startSweep(),
  deep: (bench: AudioBench) => bench.startDiscreteTone(60),
} satisfies Record<string, (bench: AudioBench) => void>;
export type SoundId = keyof typeof SOUNDS;

interface StepView<S extends StepId> {
  title: MessageKey;
  body: MessageKey;
  /** Instead of `body` for earbuds without silicone tips. */
  noTips?: MessageKey;
  /** Instead of `body` for an AirPods Max, which has no case and is one piece. */
  headset?: MessageKey;
  /** Name of the test in the list of what was tested. */
  test: MessageKey;
  sound?: SoundId;
  /** The earbuds go into the case or get paired again, which ends the connection to Studio. */
  dropsLink?: boolean;
  options: Record<AnswerTo<S>, MessageKey>;
}

const SIDES = { both: "check.a.both", left: "check.a.left", right: "check.a.right", none: "check.a.none" } as const;
const HELPED = { better: "check.a.better", same: "check.a.same" } as const;

export const STEP_VIEW: { [S in StepId]: StepView<S> } = {
  "partner-case": {
    title: "check.q.partnerCase",
    body: "check.q.partnerCaseBody",
    test: "check.t.reset",
    dropsLink: true,
    options: { back: "check.a.caseDone", missing: "check.a.caseTried" },
  },
  wake: {
    title: "check.q.wake",
    body: "check.q.wakeBody",
    test: "check.t.reset",
    dropsLink: true,
    sound: "ping",
    options: { better: "check.a.wakeYes", same: "check.a.wakeNo" },
  },
  "partner-charge": {
    title: "check.q.charged",
    body: "check.q.chargedBody",
    test: "check.t.charged",
    dropsLink: true,
    options: { "not-yet": "check.a.chargedNo", missing: "check.a.chargedYes" },
  },
  output: {
    title: "check.q.output",
    body: "check.q.outputBody",
    headset: "check.q.outputBody.headset",
    test: "check.t.output",
    sound: "ping",
    options: { yes: "check.a.outputYes", no: "check.a.outputNo" },
  },
  "output-help": {
    title: "check.q.outputHelp",
    body: "check.q.outputHelpBody",
    test: "check.t.output",
    sound: "ping",
    options: { yes: "check.a.outputYes", no: "check.a.outputNo" },
  },
  channels: {
    title: "check.q.channels",
    body: "check.q.channelsBody",
    test: "check.t.channels",
    sound: "sides",
    options: { ...SIDES, both: "check.a.leftThenRight", swapped: "check.a.swapped", none: "check.a.nothing" },
  },
  balance: {
    title: "check.q.balance",
    body: "check.q.balanceBody",
    headset: "check.q.balanceBody.headset",
    test: "check.t.balance",
    sound: "steady",
    options: { left: "check.a.louderLeft", same: "check.a.even", right: "check.a.louderRight" },
  },
  swap: {
    title: "check.q.swap",
    body: "check.q.swapBody",
    headset: "check.q.swapHeadsetBody",
    test: "check.t.swap",
    sound: "steady",
    options: { left: "check.a.louderLeftEar", same: "check.a.even", right: "check.a.louderRightEar" },
  },
  "phone-balance": {
    title: "check.q.phoneBalance",
    body: "check.q.phoneBalanceBody",
    test: "check.t.phoneBalance",
    options: { middle: "check.a.sliderMiddle", moved: "check.a.sliderMoved", unknown: "check.a.sliderUnknown" },
  },
  clean: {
    title: "check.q.clean",
    body: "check.q.cleanBody",
    noTips: "check.q.cleanNoTips",
    test: "check.t.clean",
    sound: "steady",
    options: HELPED,
  },
  sweep: {
    title: "check.q.sweep",
    body: "check.q.sweepBody",
    test: "check.t.sweep",
    sound: "sweep",
    options: {
      smooth: "check.a.smooth",
      left: "check.a.rattleLeft",
      right: "check.a.rattleRight",
      both: "check.a.rattleBoth",
    },
  },
  "clean-rattle": {
    title: "check.q.cleanRattle",
    body: "check.q.cleanRattleBody",
    noTips: "check.q.cleanRattleNoTips",
    test: "check.t.cleanRattle",
    sound: "sweep",
    options: HELPED,
  },
  seal: {
    title: "check.q.seal",
    body: "check.q.sealBody",
    test: "check.t.seal",
    sound: "deep",
    options: { same: "check.a.sealSame", stronger: "check.a.sealStronger" },
  },
  noise: {
    title: "check.q.noise",
    body: "check.q.noiseBody",
    headset: "check.q.noiseBody.headset",
    test: "check.t.noise",
    options: SIDES,
  },
  "clean-noise": {
    title: "check.q.cleanNoise",
    body: "check.q.cleanNoiseBody",
    noTips: "check.q.cleanNoiseNoTips",
    test: "check.t.cleanNoise",
    options: HELPED,
  },
  taps: {
    title: "check.q.taps",
    body: "check.q.tapsBody",
    test: "check.t.taps",
    options: SIDES,
  },
  "taps-again": {
    title: "check.q.tapsAgain",
    body: "check.q.tapsAgainBody",
    test: "check.t.tapsAgain",
    dropsLink: true,
    options: SIDES,
  },
  drops: {
    title: "check.q.drops",
    body: "check.q.dropsBody",
    test: "check.t.drops",
    options: {
      left: "check.a.dropLeft",
      right: "check.a.dropRight",
      both: "check.a.dropBoth",
      pauses: "check.a.dropPauses",
      quieter: "check.a.dropQuieter",
    },
  },
  "other-phone": {
    title: "check.q.otherPhone",
    body: "check.q.otherPhoneBody",
    test: "check.t.otherPhone",
    options: { no: "check.a.otherPhoneNo", yes: "check.a.otherPhoneYes", unknown: "check.a.otherPhoneUnknown" },
  },
  "pair-again": {
    title: "check.q.pairAgain",
    body: "check.q.pairAgainBody",
    headset: "check.q.pairAgainBody.headset",
    test: "check.t.pairAgain",
    dropsLink: true,
    options: HELPED,
  },
  charge: {
    title: "check.q.charge",
    body: "check.q.chargeBody",
    test: "check.t.charge",
    dropsLink: true,
    options: {
      both: "check.a.both",
      left: "check.a.left",
      right: "check.a.right",
      unknown: "check.a.chargeUnknown",
    },
  },
  contacts: {
    title: "check.q.contacts",
    body: "check.q.contactsBody",
    test: "check.t.contacts",
    dropsLink: true,
    options: HELPED,
  },
  runtime: {
    title: "check.q.runtime",
    body: "check.q.runtimeBody",
    test: "check.t.runtime",
    options: {
      normal: "check.a.runtimeNormal",
      left: "check.a.runtimeLeft",
      right: "check.a.runtimeRight",
      shorter: "check.a.runtimeShorter",
      short: "check.a.runtimeShort",
    },
  },
};

/** Where each system keeps its slider for left and right. */
export const PHONE_BALANCE_HELP: Partial<Record<HostEnv["os"], MessageKey>> = {
  ios: "check.q.phoneBalanceIos",
  android: "check.q.phoneBalanceAndroid",
  macos: "check.q.phoneBalanceMac",
  windows: "check.q.phoneBalanceWindows",
};
