import { describeSession } from "../deviceView";
import { deriveCapabilities, type CapabilityId, type CapabilityItem } from "../lib/capabilities";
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

/** Silicone tips: only the Pro models have them. A model Studio does not know is asked like one. */
export function hasTips(session: Session): boolean {
  const view = describeSession(session);
  if (view.singleUnit) return false;
  if (view.model) return view.model.category === "pro";
  // Bluetrum earbuds have no catalog entry, only the name that belongs to their model number.
  return isUnknownModel(view) || view.modelName.startsWith("AirPods Pro");
}
