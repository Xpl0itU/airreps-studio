import { useId, useMemo, useState } from "react";
import { Check, ChevronDown, Copy, ShieldCheck } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { copyText, cx } from "../util";
import type { ReportDiagnostics, ReportPayload } from "./schema";
import { useCopied } from "./useCopied";

const FAMILY_KEYS = {
  yfy: "chipset.tbFull",
  huilian: "chipset.hlFull",
  hr: "chipset.hrFull",
  bluetrum: "chipset.btFull",
} as const satisfies Record<string, MessageKey>;

type Translate = ReturnType<typeof useI18n>["t"];
type Row = [label: MessageKey, value: string];

function deviceRows(t: Translate, { connection, device, settings }: ReportDiagnostics): Row[] {
  if (!device) {
    const rows: Row[] = [
      [
        "report.row.device",
        connection.lastFamily
          ? t("report.value.notConnectedAfter", { family: t(FAMILY_KEYS[connection.lastFamily]) })
          : t("report.value.notConnected"),
      ],
    ];
    if (connection.lastError) {
      const message = connection.lastError.split("\n")[0].slice(0, 140);
      rows.push(["report.row.connection", t("report.value.lastError", { message })]);
    }
    return rows;
  }
  const { firmware: fw, battery } = device;
  const versions = [fw.primary ?? fw.reported, fw.partner && t("report.value.partner", { version: fw.partner })];
  const level = (v: number | boolean | null | undefined) => (typeof v === "number" ? `${v}%` : "-");
  const rows: Row[] = [
    ["report.row.device", [device.model, t(FAMILY_KEYS[device.family])].filter(Boolean).join(", ")],
    [
      "report.row.connection",
      connection.demo ? t("report.value.demo") : (connection.transportName ?? "-"),
    ],
  ];
  if (versions.some(Boolean)) rows.push(["report.row.firmware", versions.filter(Boolean).join(", ")]);
  rows.push([
    "report.row.battery",
    `${t("common.left")} ${level(battery.left)}, ${t("common.right")} ${level(battery.right)}, ${t("common.case")} ${level(battery.case)}`,
  ]);
  if (settings) {
    const count = Object.keys(settings).length;
    rows.push(["report.row.settings", t("report.value.settingsIncluded", { count })]);
  }
  return rows;
}

function rowsFor(t: Translate, diagnostics: ReportDiagnostics): Row[] {
  const { app, platform, identityCheck, maxLayout, log, errors } = diagnostics;
  const rows: Row[] = [
    ["report.row.app", app.commit ? `${app.version} (${app.commit})` : app.version],
    ["report.row.browser", `${platform.browser}, ${platform.os}`],
    ...deviceRows(t, diagnostics),
  ];
  if (identityCheck) rows.push(["report.row.identityCheck", t("report.value.identityCheck")]);
  if (maxLayout) {
    rows.push([
      "report.row.maxLayout",
      t(maxLayout.ok ? "report.value.maxLayoutOk" : "report.value.maxLayoutFailed"),
    ]);
  }
  rows.push([
    "report.row.activity",
    log.length || errors.length
      ? t("report.value.activity", { lines: log.length, errors: errors.length })
      : t("report.value.activityEmpty"),
  ]);
  return rows;
}

/** What Studio adds to a report: one sentence, and all of it on request. */
export function IncludedData({ payload }: { payload: ReportPayload }) {
  const { t } = useI18n();
  const id = useId();
  const [open, setOpen] = useState(false);
  const [copied, flashCopied] = useCopied();
  const json = useMemo(() => (open ? JSON.stringify(payload, null, 2) : ""), [open, payload]);
  const { masked } = payload.diagnostics.redaction;
  return (
    <section className="mt-6" aria-labelledby={`${id}-title`}>
      <h3 id={`${id}-title`} className="report-label">
        {t("report.includedTitle")}
      </h3>
      <p className="report-hint">{t("report.includedHint")}</p>
      <p className="mt-2.5 flex items-start gap-2 text-[13px] leading-snug text-ink-2">
        <ShieldCheck size={16} className="flex-none text-teal" aria-hidden />
        <span>{t("report.maskedNote")}</span>
      </p>
      <button
        type="button"
        className="report-link mt-1"
        aria-expanded={open}
        aria-controls={id}
        onClick={() => setOpen((v) => !v)}
      >
        <ChevronDown size={15} aria-hidden className={cx("transition-transform", open && "rotate-180")} />
        {open ? t("report.previewHide") : t("report.previewShow")}
      </button>
      {open && (
        <div id={id} className="well mt-1.5 px-4 py-3.5">
          <dl className="kv report-kv">
            {rowsFor(t, payload.diagnostics).map(([label, value]) => (
              <div key={label} className="contents">
                <dt>{t(label)}</dt>
                <dd className="!font-sans">{value}</dd>
              </div>
            ))}
          </dl>
          <div className="mt-3 flex min-h-10 flex-wrap items-center justify-between gap-x-3 gap-y-1">
            <span className="text-[12.5px] text-ink-3">
              {masked > 0 && t("report.maskedCount", { count: masked })}
            </span>
            <Button
              size="sm"
              icon={copied ? Check : Copy}
              onClick={async () => {
                if (await copyText(json)) flashCopied();
              }}
            >
              {copied ? t("common.copied") : t("report.previewCopy")}
            </Button>
          </div>
          <pre className="report-preview scroll-thin mt-2" tabIndex={0} aria-label={t("report.previewAria")}>
            {json}
          </pre>
        </div>
      )}
    </section>
  );
}
