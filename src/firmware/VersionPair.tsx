import { ArrowRight } from "lucide-react";
import { useId, useState, type ReactNode } from "react";
import { useI18n } from "../i18n";
import type { CommunityFirmwareEntry } from "../lib/models";
import { cx } from "../util";
import { buildLabel, shortVersion, splitVersion } from "./builds";

const CHANNEL = { official: "fw.channel.official", "community-mod": "fw.channel.community" } as const;

function Version({ label, name, sub, accent }: { label: string; name: string; sub: ReactNode; accent?: boolean }) {
  return (
    <span className="block min-w-0 text-start">
      <span className="block text-[13px] leading-snug text-ink-3">{label}</span>
      <span
        className={cx(
          "mt-1 block font-mono text-[19px] leading-tight [overflow-wrap:anywhere] lg:text-[28px]",
          accent ? "fw-target" : "text-ink",
        )}
      >
        {name}
      </span>
      {sub && <span className="mt-1.5 block text-[13px] leading-snug text-ink-3">{sub}</span>}
    </span>
  );
}

/** What is on the earbuds and what Studio suggests. A tap shows the versions in full. */
export function VersionPair({
  reported,
  channel,
  target,
  askedLater = false,
}: {
  reported: string | null;
  channel: CommunityFirmwareEntry["channel"] | null;
  /** Leave out when the recommended build is on the earbuds already. */
  target: CommunityFirmwareEntry | null;
  /** These earbuds only say their version when an update is prepared. */
  askedLater?: boolean;
}) {
  const { t } = useI18n();
  const [full, setFull] = useState(false);
  const fullId = useId();
  const unread = askedLater ? "fw.status.notAsked" : "common.notReported";
  return (
    <div>
      <button
        type="button"
        aria-expanded={full}
        aria-controls={fullId}
        title={t("fw.status.fullVersions")}
        onClick={() => setFull((v) => !v)}
        className={cx(
          "grid w-full cursor-pointer items-start gap-3 rounded-2xl border border-line bg-well p-3.5 transition-colors hover:border-line-strong lg:px-6 lg:py-5",
          target && "grid-cols-[1fr_auto_1.25fr]",
        )}
      >
        <Version
          label={t("fw.status.now")}
          name={reported ? shortVersion(reported) : t(unread)}
          sub={channel ? t(CHANNEL[channel]) : !reported && askedLater && t("fw.status.askedLater")}
        />
        {target && (
          <>
            <ArrowRight size={18} aria-hidden className="self-center text-ink-3 rtl:rotate-180" />
            <Version
              accent
              label={t("fw.status.recommended")}
              name={buildLabel(target)}
              sub={t(CHANNEL[target.channel])}
            />
          </>
        )}
      </button>
      <dl id={fullId} hidden={!full} className="kv mt-3 px-1">
        <dt>{t("fw.status.now")}</dt>
        <dd>{reported ?? t(unread)}</dd>
        {target && (
          <>
            <dt>{t("fw.status.recommended")}</dt>
            <dd>{splitVersion(target.version).code}</dd>
          </>
        )}
      </dl>
    </div>
  );
}
