/**
 * What a connected pair supports, derived only from what the app already knows:
 * the chip family, the catalog model's capability flags and the settings flags the
 * earbuds reported. No extra device traffic.
 */
import type { TabId } from "../navigation";
import type { AirRepsModelSpec } from "./models";

export type CapabilityId =
  | "noise"
  | "popup"
  | "gestures"
  | "inEar"
  | "eq"
  | "findMe"
  | "battery"
  | "rename"
  | "firmware"
  | "personalSound";

export interface CapabilityItem {
  id: CapabilityId;
  available: boolean;
  /** Where the feature lives: a section, and the page inside it when it has its own. */
  tab: TabId;
  section?: string;
}

export interface CapabilityInput {
  chipset: "yfy" | "huilian" | "hr" | "bluetrum";
  model: AirRepsModelSpec | null;
  /** What Huilian, HR and Bluetrum earbuds say about noise control when they connect. */
  supportsNoiseControl?: boolean;
  /** YFY settings flags when connected to a YFY pair. */
  yfy?: { inEarDetectionSupported: boolean } | null;
}

export function deriveCapabilities(input: CapabilityInput): CapabilityItem[] {
  const { chipset, model } = input;
  const caps = model?.capabilities;
  const yfy = chipset === "yfy";
  const bluetrum = chipset === "bluetrum";

  const noise = yfy ? (caps?.ancControls ?? true) : (input.supportsNoiseControl ?? true);
  const popup = yfy ? (caps?.popup ?? true) : !bluetrum;
  const gestures = yfy ? (caps?.stemRemap ?? true) : !bluetrum;
  const inEar = yfy ? Boolean(input.yfy?.inEarDetectionSupported) : !bluetrum;
  // Custom EQ: TigerBuilder, Huilian (custom or built-in presets) and Bluetrum; not HR.
  const eq = yfy ? (caps?.eq10Band ?? true) : chipset !== "hr";
  const findMe = yfy && caps?.findMe !== false;
  const firmware = yfy ? (caps?.fota ?? true) : true;

  return [
    { id: "noise", available: noise, tab: "controls", section: "noise" },
    { id: "popup", available: popup, tab: "controls", section: "devices" },
    { id: "gestures", available: gestures, tab: "controls", section: "touch" },
    { id: "inEar", available: inEar, tab: "controls", section: "wear" },
    { id: "eq", available: eq, tab: "eq" },
    // The questions that tune the curve to your ears need a curve to tune.
    ...(eq ? [{ id: "personalSound", available: true, tab: "eq" } as const] : []),
    { id: "findMe", available: findMe, tab: "home" },
    { id: "battery", available: !bluetrum, tab: "identity", section: "battery" },
    { id: "rename", available: !bluetrum, tab: "identity", section: "name" },
    { id: "firmware", available: firmware, tab: "firmware" },
  ];
}
