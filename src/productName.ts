import { modelLabel } from "./device/modelLabel";
import type { DeviceView } from "./deviceView";
import type { I18nContextValue, MessageKey } from "./i18n";

/** The names in the catalog say in English whose chip is inside. */
const MAKERS: Record<string, MessageKey> = {
  TB: "chipset.short.tb",
  Huilian: "chipset.short.hl",
  HR: "chipset.short.hr",
  Bluetrum: "chipset.short.bt",
};
const MAKER = /\b(TB|Huilian|HR|Bluetrum)\b/;

/** "AirPods Pro 3 V7 TB" as a title and a line under it: "AirPods Pro 3", "V7 TigerBuilder". */
export function splitModelName(name: string, t: I18nContextValue["t"]): { title: string; detail: string } {
  const m = /^(AirPods(?: Pro(?: \d)?| Max| \d)?)(?=\s|$)\s*(.*)$/.exec(name);
  if (!m) return { title: name, detail: "" };
  const detail = m[2].replace(/[()]/g, "").replace(MAKER, (maker) => t(MAKERS[maker])).trim();
  return { title: m[1], detail };
}

/** A model's name in full, for a list to choose from. Sellers write it in English, so the maker comes on top. */
export function modelChoice(name: string, t: I18nContextValue["t"]): string {
  const maker = MAKER.exec(name);
  const own = maker && t(MAKERS[maker[0]]);
  return own && !name.includes(own) ? `${name} · ${own}` : name;
}

/** The name to show for the connected pair. A pair Studio doesn't know gets no model's name. */
export function productName(
  view: Pick<DeviceView, "modelName" | "chipset" | "unrecognizedModelCode">,
  t: I18nContextValue["t"],
): { title: string; detail: string } {
  const code = view.unrecognizedModelCode;
  if (code === null) return splitModelName(modelLabel(view, t), t);
  if (view.chipset === "hr") {
    return { title: code ? t("hero.hrUnknownModel", { code }) : t("device.unknown.hr"), detail: "" };
  }
  return { title: code ? t("hero.huilianUnknownModel", { code }) : t("device.unknown.huilian"), detail: "" };
}
