import {
  CircleCheck,
  CloudDownload,
  FlaskConical,
  RefreshCw,
  ShieldAlert,
  ShieldCheck,
  TriangleAlert,
} from "lucide-react";
import { Button, CheckItem } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import {
  H23_OFFICIAL_50,
  type MaxLayoutCheckId,
  type MaxLayoutVerdict,
  type OfficialMaxTarget,
} from "../lib/maxLayout";
import { openReport } from "../report/store";
import { cx } from "../util";

const MAX_LAYOUT_CHECK_TITLES: Record<MaxLayoutCheckId, MessageKey> = {
  "header-identity": "firmware.maxLayoutCheckHeaderIdentity",
  "header-records": "firmware.maxLayoutCheckHeaderRecords",
  "header-ext-table": "firmware.maxLayoutCheckExtTable",
  "boot-config": "firmware.maxLayoutCheckBootConfig",
  "fota-partition": "firmware.maxLayoutCheckFotaPartition",
};

/**
 * Tester-only card. Two flavours, picked by the `?tester=` flag:
 *  - `h23-50`: the vendor's official H23 152.6.23.50 for a 152.6.23.41 unit its manifest leaves out;
 *  - `h23-50-ios27`: that same package with the one code byte the vendor changed in its newer
 *    build (untested on hardware), for a .41 or a .50 unit.
 * Read-only layout check first, then an explicit opt-in, then the download.
 */
export function MaxOverrideCard({
  target = H23_OFFICIAL_50,
  current,
  locked,
  checking,
  verdict,
  error,
  optIn,
  onOptIn,
  downloading,
  fetching,
  onCheck,
  onDownload,
}: {
  target?: OfficialMaxTarget;
  current: string;
  locked: boolean;
  checking: boolean;
  verdict: MaxLayoutVerdict | null;
  error: string | null;
  optIn: boolean;
  onOptIn: (v: boolean) => void;
  downloading: { label: string; loaded: number; total: number } | null;
  fetching: boolean;
  onCheck: () => void;
  onDownload: () => void;
}) {
  const { t } = useI18n();
  const passed = Boolean(verdict?.ok);
  const modified = target.variant === "ios27-byte";
  const titleKey = modified ? "firmware.maxCandidateTitle" : "firmware.maxOverrideTitle";
  return (
    <section
      aria-label={t(titleKey, {
        project: target.project,
        version: target.toVersion,
      })}
      className="mt-4 rounded-xl border border-warn/35 bg-warn/[0.06] px-3.5 py-3 text-[12.5px]"
    >
      <div className="flex flex-wrap items-center gap-2">
        <FlaskConical size={14} className="flex-none text-warn" />
        <div className="font-medium text-ink">
          {t(titleKey, {
            project: target.project,
            version: target.toVersion,
          })}
        </div>
        <span className="badge badge-warn">
          {t(modified ? "firmware.maxCandidateBadge" : "firmware.maxOverrideBadge")}
        </span>
      </div>
      <p className="mt-1.5 leading-relaxed text-ink-2">
        {t(modified ? "firmware.maxCandidateIntro" : "firmware.maxOverrideIntro", {
          current,
          version: target.toVersion,
        })}
      </p>

      <div className="mt-3 border-t border-line pt-3">
        <div className="font-medium text-ink">{t("firmware.maxOverrideStep1")}</div>
        <p className="mt-0.5 text-ink-3">{t("firmware.maxOverrideStep1Body")}</p>
        <div className="mt-2 flex flex-wrap items-center gap-2">
          <Button
            size="sm"
            variant="secondary"
            icon={verdict ? RefreshCw : ShieldCheck}
            loading={checking}
            disabled={locked || checking || Boolean(downloading)}
            onClick={onCheck}
          >
            {checking ? t("firmware.maxOverrideChecking") : t("firmware.maxOverrideRunCheck")}
          </Button>
          {(verdict || error) && (
            <Button
              size="sm"
              variant="ghost"
              icon={ShieldAlert}
              disabled={checking}
              onClick={() =>
                openReport({
                  source: "firmware.max-layout",
                  category: "firmware",
                  message: verdict
                    ? `Max layout check for ${target.id}: ${verdict.ok ? "passed" : "failed"}`
                    : (error ?? undefined),
                })
              }
            >
              {t("firmware.maxOverrideSendReport")}
            </Button>
          )}
        </div>
        {error && (
          <div className="notice notice-bad mt-2.5">
            <TriangleAlert size={15} className="mt-0.5 flex-none" />
            <span>{error}</span>
          </div>
        )}
        {verdict && (
          <>
            <div
              className={cx(
                "mt-2.5 flex items-center gap-1.5 font-medium",
                passed ? "text-ok" : "text-bad",
              )}
            >
              {passed ? <CircleCheck size={14} /> : <TriangleAlert size={14} />}
              {passed ? t("firmware.maxOverridePassed") : t("firmware.maxOverrideFailed")}
            </div>
            <ul className="mt-1 divide-y divide-line">
              {verdict.checks.map((c) => (
                <CheckItem
                  key={c.id}
                  ok={c.ok}
                  title={t(MAX_LAYOUT_CHECK_TITLES[c.id])}
                  detail={<span className="font-mono text-[11.5px]">{c.detail}</span>}
                />
              ))}
            </ul>
          </>
        )}
        <p className="mt-2 leading-relaxed text-ink-3">{t("firmware.maxOverrideReportHint")}</p>
      </div>

      <div className="mt-3 border-t border-line pt-3">
        <div className="font-medium text-ink">{t("firmware.maxOverrideStep2")}</div>
        <label
          className={cx(
            "mt-1.5 flex items-start gap-2.5 leading-relaxed",
            passed ? "cursor-pointer text-ink-2" : "cursor-not-allowed text-ink-3",
          )}
        >
          <input
            type="checkbox"
            className="mt-1 size-4 flex-none accent-[var(--color-warn)]"
            checked={optIn}
            disabled={!passed || locked}
            onChange={(e) => onOptIn(e.target.checked)}
          />
          <span>
            {t(modified ? "firmware.maxCandidateOptIn" : "firmware.maxOverrideOptIn", {
              current,
              version: target.toVersion,
            })}
          </span>
        </label>
      </div>

      <div className="mt-3 border-t border-line pt-3">
        <div className="font-medium text-ink">
          {t(modified ? "firmware.maxCandidateStep3" : "firmware.maxOverrideStep3")}
        </div>
        <div className="mt-2">
          <Button
            size="sm"
            variant="primary"
            icon={CloudDownload}
            loading={Boolean(downloading)}
            disabled={!passed || !optIn || locked || fetching || Boolean(downloading)}
            onClick={onDownload}
          >
            {downloading
              ? t("firmware.downloading", {
                  label: downloading.label,
                  pct:
                    downloading.total > 0
                      ? ` ${Math.round((downloading.loaded / downloading.total) * 100)}%`
                      : "…",
                })
              : t(modified ? "firmware.maxCandidateDownload" : "firmware.maxOverrideDownload", {
                  version: target.toVersion,
                })}
          </Button>
        </div>
      </div>
    </section>
  );
}
