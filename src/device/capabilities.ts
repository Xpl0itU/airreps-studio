import { describeSession } from "../deviceView";
import { deriveCapabilities, type CapabilityId, type CapabilityItem } from "../lib/capabilities";
import type { MessageKey } from "../i18n";
import type { Session } from "../session";
import type { Reach } from "../sound/useSound";
import { isUnknownModel } from "./modelLabel";

export function capabilitiesForSession(session: Session): CapabilityItem[] {
  return deriveCapabilities({
    chipset: session.chipset,
    model: describeSession(session).model,
    supportsNoiseControl:
      session.chipset === "yfy"
        ? undefined
        : session.chipset === "bluetrum"
          ? session.info.ancSupported
          : session.info.supportsAnc,
    yfy:
      session.chipset === "yfy"
        ? { inEarDetectionSupported: session.settings.inEarDetectionSupported }
        : null,
  });
}

/** The equalizer as these earbuds answer about it: some have only the maker's own sound styles. */
export type SupportItem = Omit<CapabilityItem, "id"> & { id: CapabilityId | "styles" | "soundChecking" };

export function withSound(items: CapabilityItem[], reach: Reach): SupportItem[] {
  if (reach !== "styles" && reach !== "checking") return items;
  return items.flatMap((item): SupportItem[] => {
    // The listening test sets an equalizer.
    if (item.id === "personalSound") return [];
    if (item.id !== "eq") return [item];
    if (reach === "checking") return [{ ...item, id: "soundChecking" }];
    return [{ id: "styles", available: true, tab: item.tab }, { ...item, available: false }];
  });
}

/** The same answer as on "What this pair supports". */
export const supports = (session: Session, id: CapabilityId): boolean =>
  capabilitiesForSession(session).some((c) => c.id === id && c.available);

/** An iPhone feature these earbuds don't have, and what is known about the reason. */
interface IphoneGap {
  title: MessageKey;
  why?: MessageKey;
}

/**
 * What an iPhone offers although these boards can't do it. S705: read in the official firmware
 * and in ULTRA. S865 looks the same, but was not taken apart, so its texts say less.
 */
const IPHONE_GAPS: Partial<Record<string, { about: MessageKey; gaps: readonly IphoneGap[] }>> = {
  S705: {
    about: "device.supports.iphoneNone",
    gaps: [
      { title: "controls.personalizedVolume", why: "device.supports.volumeWhy" },
      { title: "device.supports.sleep", why: "device.supports.sleepWhy" },
      { title: "device.supports.tips", why: "device.supports.tipsWhy" },
      { title: "device.supports.hearing", why: "device.supports.hearingWhy" },
    ],
  },
  S865: {
    about: "device.supports.iphoneLikelyNone",
    gaps: [
      { title: "controls.personalizedVolume" },
      { title: "device.supports.sleep" },
      { title: "device.supports.tips", why: "device.supports.tipsOther" },
      { title: "device.supports.hearing" },
    ],
  },
};

/** The iPhone features this pair will never have; null when Studio knows of none. */
export const iphoneGaps = (session: Session) =>
  IPHONE_GAPS[describeSession(session).model?.yfyProject ?? ""] ?? null;

/** Silicone tips: only the Pro models have them. A model Studio does not know is asked like one. */
export function hasTips(session: Session): boolean {
  const view = describeSession(session);
  if (view.singleUnit) return false;
  if (view.model) return view.model.category === "pro";
  // Bluetrum earbuds have no catalog entry, only the name that belongs to their model number.
  return isUnknownModel(view) || view.modelName.startsWith("AirPods Pro");
}
