import { describeSession } from "../deviceView";
import { deriveCapabilities, type CapabilityId, type CapabilityItem } from "../lib/capabilities";
import type { MessageKey } from "../i18n";
import type { Session } from "../session";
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

/** The same answer as on "What this pair supports". */
export const supports = (session: Session, id: CapabilityId): boolean =>
  capabilitiesForSession(session).some((c) => c.id === id && c.available);

/**
 * What an iPhone offers although these boards can't do it. S705: read in the official firmware
 * and in ULTRA. S865 looks the same, but was not taken apart, so its text says less.
 */
const IPHONE_GAPS: Partial<Record<string, MessageKey>> = {
  S705: "device.supports.iphoneNone",
  S865: "device.supports.iphoneLikelyNone",
};

/** The sentence about iPhone features this pair will never have; null when Studio knows of none. */
export const iphoneGaps = (session: Session): MessageKey | null =>
  IPHONE_GAPS[describeSession(session).model?.yfyProject ?? ""] ?? null;

/** Silicone tips: only the Pro models have them. A model Studio does not know is asked like one. */
export function hasTips(session: Session): boolean {
  const view = describeSession(session);
  if (view.singleUnit) return false;
  if (view.model) return view.model.category === "pro";
  // Bluetrum earbuds have no catalog entry, only the name that belongs to their model number.
  return isUnknownModel(view) || view.modelName.startsWith("AirPods Pro");
}
