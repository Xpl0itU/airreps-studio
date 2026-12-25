import type { DeviceView } from "../deviceView";
import type { Together } from "../home/pair";
import type { I18nContextValue, MessageKey } from "../i18n";
import { modelLabel } from "./modelLabel";

/**
 * Everything the quality card says, as text. The drawing, the copied text and the file name
 * all come from here, so what must stay private is decided in one place: a Bluetooth address
 * or a custom name is never part of it, and the serial number only when the owner adds it.
 */
export interface QcCardContent {
  model: string;
  maker: string;
  badge: string;
  demo: boolean;
  rows: Array<{ label: string; value: string }>;
  battery: Array<{ label: string; level: number | null }>;
  /** What the owner checked with "Check my earbuds" in this connection. */
  checked: string | null;
  footer: string;
  fileName: string;
}

export const MAKER_KEYS: Record<DeviceView["chipset"], MessageKey> = {
  yfy: "chipset.tigerbuilder",
  huilian: "chipset.huilian",
  hr: "chipset.hrFull",
  bluetrum: "chipset.bluetrum",
};

/** Enough to tell two pairs apart, not enough to copy: `•••• K7`. */
export function shortSerial(serial: string): string {
  const clean = serial.trim();
  return clean.length > 4 ? `•••• ${clean.slice(-2)}` : "••••";
}

export function qcCardContent(
  view: DeviceView,
  opts: { showSerial: boolean; when: Date; together: Together; checked?: string | null; locale?: string },
  t: I18nContextValue["t"],
): QcCardContent {
  const { battery: b, isDemo: demo } = view;
  const rows = [
    { label: t("identity.firmware"), value: view.firmware ?? t("common.notReported") },
    { label: t("identity.chip"), value: view.chipLabel },
  ];
  if (view.buildDate) rows.push({ label: t("identity.built"), value: view.buildDate });
  const { together } = opts;
  if (together !== "single" && together !== "unknown") {
    rows.push({ label: t("qc.link"), value: t(together === "both" ? "qc.linked" : "qc.notLinked") });
  }
  if (view.serial) {
    rows.push({
      label: t("device.serial.title"),
      value: opts.showSerial ? view.serial : shortSerial(view.serial),
    });
  }
  const battery =
    view.chipset === "bluetrum"
      ? []
      : view.singleUnit
        ? [{ label: t("common.headphones"), level: b.right ?? b.left ?? b.primary }]
        : b.hasLR
          ? [
              { label: t("common.left"), level: b.left },
              { label: t("common.right"), level: b.right },
              { label: t("common.case"), level: b.case },
            ]
          : [
              { label: t("common.primary"), level: b.primary },
              { label: t("common.partner"), level: b.partner },
            ];
  const date = opts.when.toLocaleDateString(opts.locale, { dateStyle: "medium" });
  const model = modelLabel(view, t);
  return {
    model,
    maker: t(MAKER_KEYS[view.chipset]),
    badge: t(demo ? "qc.badgeDemo" : opts.showSerial ? "qc.badgeSeller" : "qc.badge"),
    demo,
    rows,
    battery,
    // Both passed the check. The card is about now, and now one of them may not answer.
    checked: together === "both" || together === "single" ? (opts.checked ?? null) : null,
    footer: t(demo ? "check.card.footerDemo" : "qc.footer", { date }),
    fileName: cardFileName(model, opts.when),
  };
}

const slug = (text: string) =>
  text.toLowerCase().replace(/[^a-z0-9]+/g, "-").replace(/^-|-$/g, "") || "earbuds";

/** Says which model and when, nothing that points to one pair. */
export const cardFileName = (name: string, when: Date) => `airreps-${slug(name)}-${localDate(when)}.png`;

const localDate = (d: Date) =>
  [d.getFullYear(), d.getMonth() + 1, d.getDate()].map((n) => String(n).padStart(2, "0")).join("-");

/** The card as text, in the notation Discord and Reddit understand. */
export function qcCardText(content: QcCardContent, t: I18nContextValue["t"]): string {
  const battery = content.battery
    .map(({ label, level }) => `${label} ${level === null ? t("common.notReported") : `${level} %`}`)
    .join(" · ");
  return [
    `**${content.model}** (${content.maker})`,
    ...content.rows.map(({ label, value }) => `> **${label}:** ${value}`),
    ...(battery ? [`> **${t("identity.battery")}:** ${battery}`] : []),
    ...(content.checked ? [`> **${t("qc.checked")}:** ${content.checked}`] : []),
    `> ${content.footer}`,
    "AirReps Studio · studio.airpodsreplicas.com",
  ].join("\n");
}
