import type { I18nContextValue, MessageKey } from "../../i18n";
import type { Finding, FindingId, VerdictKind } from "./rules";

type Translate = I18nContextValue["t"];

/** The two texts of each verdict. `{earbud}` is "left earbud", `{where}` is "left". */
export const FINDING_VIEW: Record<FindingId, { title: MessageKey; body: MessageKey }> = {
  "spatial-fixed": { title: "check.f.spatial", body: "check.f.spatialBody" },
  "noise-off": { title: "check.f.noiseOff", body: "check.f.noiseOffBody" },
  "tap-off": { title: "check.f.tapOff", body: "check.f.tapOffBody" },
  "press-low": { title: "check.f.pressLow", body: "check.f.pressLowBody" },
  "in-ear": { title: "check.f.inEar", body: "check.f.inEarBody" },
  talking: { title: "check.f.talking", body: "check.f.talkingBody" },
  "sides-differ": { title: "check.f.sidesDiffer", body: "check.f.sidesDifferBody" },
  "firmware-old": { title: "check.f.firmwareOld", body: "check.f.firmwareOldBody" },
  "partner-gone": { title: "check.f.partnerGone", body: "check.f.partnerGoneBody" },
  silent: { title: "check.f.silent", body: "check.f.silentBody" },
  quiet: { title: "check.f.quiet", body: "check.f.quietBody" },
  rattle: { title: "check.f.rattle", body: "check.f.rattleBody" },
  "noise-side": { title: "check.f.noiseSide", body: "check.f.noiseSideBody" },
  "taps-side": { title: "check.f.tapsSide", body: "check.f.tapsSideBody" },
  "drops-side": { title: "check.f.dropsSide", body: "check.f.dropsSideBody" },
  "charge-side": { title: "check.f.chargeSide", body: "check.f.chargeSideBody" },
  "battery-side": { title: "check.f.batterySide", body: "check.f.batterySideBody" },
  "battery-both": { title: "check.f.batteryBoth", body: "check.f.batteryBothBody" },
  "partner-back": { title: "check.f.partnerBack", body: "check.f.partnerBackBody" },
  "charge-first": { title: "check.f.chargeFirst", body: "check.f.chargeFirstBody" },
  swapped: { title: "check.f.swapped", body: "check.f.swappedBody" },
  fit: { title: "check.f.fit", body: "check.f.fitBody" },
  "phone-balance": { title: "check.f.phoneBalance", body: "check.f.phoneBalanceBody" },
  cleaned: { title: "check.f.cleaned", body: "check.f.cleanedBody" },
  volume: { title: "check.f.volume", body: "check.f.volumeBody" },
  tips: { title: "check.f.tips", body: "check.f.tipsBody" },
  restarted: { title: "check.f.restarted", body: "check.f.restartedBody" },
  phone: { title: "check.f.phone", body: "check.f.phoneBody" },
  "paired-again": { title: "check.f.pairedAgain", body: "check.f.pairedAgainBody" },
  contacts: { title: "check.f.contacts", body: "check.f.contactsBody" },
  "no-sound": { title: "check.f.noSound", body: "check.f.noSoundBody" },
  "balance-unknown": { title: "check.f.balanceUnknown", body: "check.f.balanceUnknownBody" },
  "noise-both": { title: "check.f.noiseBoth", body: "check.f.noiseBothBody" },
  "taps-both": { title: "check.f.tapsBoth", body: "check.f.tapsBothBody" },
  "taps-unknown": { title: "check.f.tapsUnknown", body: "check.f.tapsUnknownBody" },
  "drops-both": { title: "check.f.dropsBoth", body: "check.f.dropsBothBody" },
  "drops-unknown": { title: "check.f.dropsUnknown", body: "check.f.dropsUnknownBody" },
  "drops-other": { title: "check.f.dropsOther", body: "check.f.dropsOtherBody" },
  "battery-short": { title: "check.f.batteryShort", body: "check.f.batteryShortBody" },
  "drain-even": { title: "check.f.drainEven", body: "check.f.drainEvenBody" },
  "drain-uneven": { title: "check.f.drainUneven", body: "check.f.drainUnevenBody" },
  "not-tested": { title: "check.f.notTested", body: "check.f.notTestedBody" },
  fine: { title: "check.f.fine", body: "check.f.fineBody" },
};

/** The settings a check can change: their name, and the value it gives them. */
export const SETTING_VIEW: Partial<Record<FindingId, { name: MessageKey; now: MessageKey }>> = {
  "spatial-fixed": { name: "check.t.spatial", now: "check.v.off" },
  "noise-off": { name: "check.t.noiseMode", now: "check.v.on" },
  "tap-off": { name: "check.t.tapSetting", now: "check.v.playPause" },
  "press-low": { name: "check.t.press", now: "check.v.normal" },
  "in-ear": { name: "check.t.inEar", now: "check.v.off" },
  talking: { name: "check.t.talking", now: "check.v.off" },
};

/**
 * Not a clear fault, but one the owner is sent to the seller with. The card then says "not
 * clear yet" where it names the fault otherwise.
 */
export const ASK_SELLER: ReadonlySet<FindingId> = new Set(["noise-both", "taps-unknown", "drops-both", "battery-short"]);

/** What the verdict means, above its title. */
export const KIND_LABEL: Record<VerdictKind, MessageKey> = {
  setting: "check.kind.setting",
  update: "check.kind.update",
  hardware: "check.kind.hardware",
  care: "check.kind.care",
  unsure: "check.kind.unsure",
  fine: "check.kind.fine",
};

export function sideWords(side: Finding["side"], headset: boolean, t: Translate): { earbud: string; where: string } {
  if (side === "left") return { earbud: t(headset ? "check.side.leftCup" : "check.side.leftEarbud"), where: t("check.side.left") };
  if (side === "right") return { earbud: t(headset ? "check.side.rightCup" : "check.side.rightEarbud"), where: t("check.side.right") };
  return { earbud: "", where: t("check.side.both") };
}

export function findingText({ id, side }: Finding, headset: boolean, t: Translate): { title: string; body: string } {
  const { title, body } = FINDING_VIEW[id];
  const words = sideWords(side, headset, t);
  return { title: t(title, words), body: t(body, words) };
}
