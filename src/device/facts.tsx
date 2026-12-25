import { Copy } from "lucide-react";
import type { ReactNode } from "react";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { useTechNames } from "../techNames";
import { copyText, cx } from "../util";

export function CopyButton({ label, value }: { label: string; value: string }) {
  const { toast } = useSession();
  const { t } = useI18n();
  const text = t("device.copy", { label });
  return (
    <button
      type="button"
      className="icon-btn"
      aria-label={text}
      title={text}
      onClick={async () => {
        if (await copyText(value)) toast({ tone: "info", title: t("identity.copiedToast", { label }) });
        else toast({ tone: "error", title: t("common.clipboardBlocked") });
      }}
    >
      <Copy size={15} />
    </button>
  );
}

/** One value the earbuds told, or "Not reported". Made for a `list-card`. */
export function FactRow({
  label,
  value,
  tech,
  copy,
}: {
  label: string;
  value: ReactNode;
  /** Protocol field, shown with technical names on. */
  tech?: string;
  /** Offers to copy this text. */
  copy?: string | null;
}) {
  const { t } = useI18n();
  const showTech = useTechNames();
  return (
    <div className="setting">
      <div className="min-w-0 flex-1">
        <dt className="text-[13px] text-ink-3">
          {label}
          {showTech && tech && <span className="ms-2 font-mono text-[12px]">{tech}</span>}
        </dt>
        <dd className="mt-0.5 text-[15px] leading-snug [overflow-wrap:anywhere] text-ink">
          {value || <span className="text-ink-3">{t("common.notReported")}</span>}
        </dd>
      </div>
      {copy && <CopyButton label={label} value={copy} />}
    </div>
  );
}

/** The one value a page is about: large, with a button to copy it. */
export function StoredValue({
  label,
  value,
  empty,
  tech,
  copyLabel,
  mono,
}: {
  label: string;
  value: string | null;
  /** Said when there is no value. */
  empty: string;
  tech?: string | null;
  copyLabel: string;
  mono?: boolean;
}) {
  const showTech = useTechNames();
  return (
    <div className="flex items-start gap-3">
      <div className="min-w-0 flex-1">
        <div className="text-[13px] text-ink-3">
          {label}
          {showTech && tech && <span className="ms-2 font-mono text-[12px]">{tech}</span>}
        </div>
        {value ? (
          <div className={cx("mt-1.5 text-[22px] leading-tight", mono ? "font-mono tracking-[0.04em] break-all" : "font-medium tracking-[-0.02em] [overflow-wrap:anywhere]")}>
            {value}
          </div>
        ) : (
          <div className="mt-1.5 text-[17px] text-ink-3">{empty}</div>
        )}
      </div>
      {value && <CopyButton label={copyLabel} value={value} />}
    </div>
  );
}

export function FactList({ children }: { children: ReactNode }) {
  return <dl className="card list-card overflow-hidden">{children}</dl>;
}
