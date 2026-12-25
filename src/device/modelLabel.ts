import type { DeviceView } from "../deviceView";
import type { I18nContextValue, MessageKey } from "../i18n";

const UNKNOWN: Record<DeviceView["chipset"], MessageKey> = {
  yfy: "device.unknown.yfy",
  huilian: "device.unknown.huilian",
  hr: "device.unknown.hr",
  bluetrum: "device.unknown.bluetrum",
};

/** True when Studio cannot say which model this is: every model it can name is an AirPods copy. */
export const isUnknownModel = (view: Pick<DeviceView, "modelName">): boolean => !view.modelName.startsWith("AirPods");

/** The full model name, or a neutral one in the owner's language. */
export function modelLabel(view: Pick<DeviceView, "chipset" | "modelName">, t: I18nContextValue["t"]): string {
  return isUnknownModel(view) ? t(UNKNOWN[view.chipset]) : view.modelName;
}
