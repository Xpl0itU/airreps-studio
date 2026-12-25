import { modelLabel } from "./device/modelLabel";
import type { DeviceView } from "./deviceView";
import type { I18nContextValue } from "./i18n";

/** "AirPods Pro 3 V7 TB" as a title and a line under it: "AirPods Pro 3", "V7 TigerBuilder". */
export function splitModelName(name: string): { title: string; detail: string } {
  const m = /^(AirPods(?: Pro(?: \d)?| Max| \d)?)(?=\s|$)\s*(.*)$/.exec(name);
  if (!m) return { title: name, detail: "" };
  const detail = m[2].replace(/[()]/g, "").replace(/\bTB\b/, "TigerBuilder").trim();
  return { title: m[1], detail };
}

/** The name to show for the connected pair. A pair Studio doesn't know gets no model's name. */
export function productName(
  view: Pick<DeviceView, "modelName" | "chipset" | "unrecognizedModelCode">,
  t: I18nContextValue["t"],
): { title: string; detail: string } {
  const code = view.unrecognizedModelCode;
  if (code === null) return splitModelName(modelLabel(view, t));
  if (view.chipset === "hr") {
    return { title: code ? t("hero.hrUnknownModel", { code }) : t("hero.hrUnknownModelNoCode"), detail: "" };
  }
  return { title: code ? t("hero.huilianUnknownModel", { code }) : t("hero.huilianUnknownModelNoCode"), detail: "" };
}
