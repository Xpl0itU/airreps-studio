import { useState } from "react";
import { RefreshCw, Zap } from "lucide-react";
import { BatteryHistoryPanel, DrainSummary, useBatteryHistory, useDrainEstimate } from "../components/BatteryHistory";
import { Button, Sheet } from "../components/ui";
import type { DeviceView } from "../deviceView";
import { useI18n, type Locale } from "../i18n";
import { stableDeviceKey } from "../lib/deviceKey";
import { useSession, type Session } from "../session";
import { cx } from "../util";
import { batteryGap, historyReading, isLow, type BatteryPart } from "./pair";
import { useNow } from "./useNow";

/** Readings come in on their own. A recent one needs no remark, an old one may no longer be true. */
const FRESH_MS = 2 * 60_000;
const STALE_MS = 15 * 60_000;

/** "4 min. ago", in the words of the language itself. */
export function readingAge(ageMs: number, locale: Locale): string {
  const minutes = Math.max(1, Math.round(ageMs / 60_000));
  const [value, unit] =
    minutes < 60
      ? ([minutes, "minute"] as const)
      : minutes < 48 * 60
        ? ([Math.floor(minutes / 60), "hour"] as const)
        : ([Math.floor(minutes / 1440), "day"] as const);
  return new Intl.RelativeTimeFormat(locale, { style: "short" }).format(-value, unit);
}

function tone(part: BatteryPart): string {
  if (part.charging === true) return "bg-ok";
  if (isLow(part)) return "bg-bad";
  return part.value !== null && part.value <= 35 ? "bg-warn" : "bg-ok";
}

function Bar({ part, stale, arriving }: { part: BatteryPart; stale: boolean; arriving: boolean }) {
  const { t } = useI18n();
  const { value } = part;
  const charging = value !== null && part.charging === true;
  return (
    <span className="grid min-w-0 gap-1.5">
      <span className="flex items-baseline justify-between gap-1.5">
        <span className="min-w-0 text-[13px] leading-tight text-ink-2">{t(part.labelKey)}</span>
        <span
          className={cx(
            "inline-flex flex-none items-baseline font-mono text-[15px] leading-none font-medium tabular",
            charging ? "text-ok" : value !== null && isLow(part) ? "text-bad" : value === null ? "text-ink-3" : "text-ink",
          )}
        >
          {charging && <Zap size={11} aria-hidden fill="currentColor" strokeWidth={2} className="me-0.5 self-center" />}
          {value ?? "–"}
          {value !== null && <span className="text-[11px] font-normal text-ink-3">%</span>}
        </span>
      </span>
      <span className="block h-[5px] overflow-hidden rounded-full bg-white/[0.09]">
        {value !== null && (
          <span
            className={cx("battery-fill", tone(part), stale && "opacity-45")}
            data-arriving={arriving || undefined}
            style={{ width: `${value}%` }}
          />
        )}
      </span>
    </span>
  );
}

/** One bar per part. Opens the history. */
export function Battery({
  session,
  view,
  parts,
  arriving,
}: {
  session: Session;
  view: DeviceView;
  parts: BatteryPart[];
  arriving: boolean;
}) {
  const { t, locale } = useI18n();
  const { refreshBattery, pending, fotaLock } = useSession();
  const [open, setOpen] = useState(false);
  const now = useNow();
  const readAt = session.chipset === "bluetrum" ? 0 : session.info.batteryUpdatedAt ?? 0;
  // Kept in this browser only for a pair with an address or serial; otherwise until it disconnects.
  const stableKey = stableDeviceKey(session);
  const [history, clearHistory] = useBatteryHistory(
    stableKey ?? `session-${session.id}`,
    historyReading(session, view),
    readAt,
    stableKey !== null,
  );
  const estimate = useDrainEstimate(history);

  if (session.chipset === "bluetrum") {
    return <p className="pb-1.5 text-center text-[13px] leading-snug text-balance text-ink-3">{t("home.battery.never")}</p>;
  }
  const gap = batteryGap(parts);
  const known = parts.some((p) => p.value !== null);
  const charging = parts.some((p) => p.id !== "case" && p.charging === true);
  const age = known && readAt > 0 ? Math.max(0, now - readAt) : 0;
  const spoken = parts
    .map((p) =>
      p.value === null
        ? t("home.battery.partUnknown", { part: t(p.labelKey) })
        : t(p.charging ? "home.battery.partCharging" : "home.battery.part", { part: t(p.labelKey), value: p.value }),
    )
    .join(" ");

  return (
    <div className="grid gap-1.5">
      <button
        type="button"
        className="battery-row"
        aria-label={t("home.battery.open", { levels: spoken })}
        onClick={() => setOpen(true)}
      >
        {parts.map((part) => (
          <Bar key={part.id} part={part} stale={age >= STALE_MS} arriving={arriving} />
        ))}
      </button>
      {(!known || age >= FRESH_MS || (estimate && !charging)) && (
        <p className="flex flex-wrap items-baseline justify-center gap-x-3 text-center text-[12px] leading-tight text-ink-3">
          {!known && <span>{t("home.battery.notReported")}</span>}
          {age >= FRESH_MS && <span>{t("home.battery.updated", { age: readingAge(age, locale) })}</span>}
          {estimate && !charging && <DrainSummary estimate={estimate} />}
        </p>
      )}
      <Sheet open={open} onClose={() => setOpen(false)} title={t("home.battery.title")}>
        <div className="grid grid-cols-1 gap-5">
          <Button
            size="sm"
            icon={RefreshCw}
            className="justify-self-start"
            loading={pending.battery}
            disabled={fotaLock}
            onClick={() => void refreshBattery()}
          >
            {t("home.battery.refresh")}
          </Button>
          {gap !== null && (
            <p className="text-[13px] leading-snug text-ink-2">{t("home.battery.gap", { points: gap })}</p>
          )}
          <BatteryHistoryPanel points={history} estimate={estimate} charging={charging} onClear={clearHistory} now={now} />
        </div>
      </Sheet>
    </div>
  );
}
