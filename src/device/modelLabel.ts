import type { DeviceView } from "../deviceView";
import type { I18nContextValue, MessageKey } from "../i18n";

const UNKNOWN: Record<DeviceView["chipset"], MessageKey> = {
  yfy: "device.unknown.yfy",
  huilian: "device.unknown.huilian",
  hr: "device.unknown.hr",
  bluetrum: "device.unknown.bluetrum",
};

/** True when Studio cannot say which model this is. */
export function isUnknownModel(view: DeviceView): boolean {
  return view.chipset === "bluetrum" ? view.modelNumber === null : view.model === null;
}

/** The full model name, or a neutral one in the owner's language. */
export function modelLabel(view: DeviceView, t: I18nContextValue["t"]): string {
  return isUnknownModel(view) ? t(UNKNOWN[view.chipset]) : view.modelName;
}
