import { useId, type ReactNode } from "react";
import { ArrowUp, AudioLines, Check, ChevronRight, HardDriveDownload } from "lucide-react";
import type { IconType } from "../components/ui";
import { useFirmwareSummary, type FirmwareSummary } from "../firmware/summary";
import { useI18n, type MessageKey } from "../i18n";
import { useSession } from "../session";
import { useSoundSummary, type SoundSummary } from "../sound/summary";

/** A card that sums a section up and opens it. */
function LinkCard({
  id,
  icon: Icon,
  title,
  picture,
  main,
  sub,
  onClick,
}: {
  id: string;
  icon: IconType;
  title: string;
  picture?: ReactNode;
  main: string;
  sub?: string;
  onClick: () => void;
}) {
  return (
    <button type="button" id={id} className="card link-card rise" onClick={onClick}>
      <span className="flex items-center gap-2.5">
        <Icon size={17} aria-hidden className="flex-none text-ink-2" />
        <span className="flex-1 text-[15px] font-semibold tracking-[-0.01em] text-ink">{title}</span>
        <ChevronRight size={17} aria-hidden className="flex-none text-ink-3 rtl:rotate-180" />
      </span>
      <span className="flex min-h-10 items-center gap-3.5">
        {picture}
        <span className="min-w-0 flex-1">
          <span className="block text-[15px] leading-tight font-medium text-ink">{main}</span>
          {sub && <span className="mt-1 block text-[13px] leading-snug text-ink-3">{sub}</span>}
        </span>
      </span>
    </button>
  );
}

const CURVE = { w: 120, h: 44, limitDb: 12 };

/** The curve from low to high notes, in small. */
export function MiniCurve({ gains }: { gains: number[] }) {
  const id = useId();
  const { w, h, limitDb } = CURVE;
  const scale = (h / 2 - 3) / Math.max(limitDb / 2, ...gains.map(Math.abs));
  const points = gains.map((g, i) => [((i + 0.35) / (gains.length - 0.3)) * w, h / 2 - g * scale] as const);
  const line = points.slice(1).reduce(
    (d, [x, y], i) => {
      const [px, py] = points[i];
      const mid = (px + x) / 2;
      return `${d}C${mid} ${py} ${mid} ${y} ${x} ${y}`;
    },
    `M0 ${points[0][1]}H${points[0][0]}`,
  );
  return (
    <svg aria-hidden width={w} height={h} viewBox={`0 0 ${w} ${h}`} className="flex-none">
      <defs>
        <linearGradient id={id} gradientUnits="userSpaceOnUse" x1="0" x2={w}>
          <stop stopColor="#5ca9be" />
          <stop offset="1" stopColor="#ec645d" />
        </linearGradient>
      </defs>
      <path d={`M0 ${h / 2}H${w}`} stroke="#fff" strokeOpacity="0.1" strokeDasharray="3 4" />
      <path d={`${line}H${w}`} fill="none" stroke={`url(#${id})`} strokeWidth="2" strokeLinecap="round" />
    </svg>
  );
}

const SOUND_STATE: Record<SoundSummary["state"], MessageKey> = {
  saved: "home.sound.saved",
  trying: "home.sound.trying",
  draft: "home.sound.draft",
  unconfirmed: "home.tile.notConfirmed",
  unknown: "home.sound.unknown",
};

export function SoundCard() {
  const { t } = useI18n();
  const { setTab } = useSession();
  const sound = useSoundSummary();
  return (
    <LinkCard
      id="home-sound"
      icon={AudioLines}
      title={t("tabs.sound")}
      picture={sound?.gains?.length ? <MiniCurve gains={sound.gains} /> : undefined}
      main={sound?.name ?? t("home.sound.open")}
      sub={sound ? t(SOUND_STATE[sound.state]) : undefined}
      onClick={() => setTab("eq")}
    />
  );
}

/** What the card says. It repeats the summary and concludes nothing by itself. */
export function firmwareText(
  firmware: FirmwareSummary | null,
  reported: string | null,
  t: (key: MessageKey, params?: Record<string, string>) => string,
): { main: string; sub?: string } {
  const version = firmware?.installed ?? reported;
  const installed = version ? t("home.firmware.installed", { version }) : t("home.firmware.notReported");
  if (firmware?.state === "update" && firmware.recommended) {
    return { main: t("home.firmware.available", { version: firmware.recommended }), sub: installed };
  }
  if (firmware?.state === "latest") return { main: t("home.firmware.latest"), sub: installed };
  return { main: installed };
}

export function FirmwareCard({ reported }: { reported: string | null }) {
  const { t } = useI18n();
  const { setTab } = useSession();
  const firmware = useFirmwareSummary();
  const { main, sub } = firmwareText(firmware, reported, t);
  const update = firmware?.state === "update" && firmware.recommended !== null;
  return (
    <LinkCard
      id="home-firmware"
      icon={HardDriveDownload}
      title={t("tabs.firmware")}
      picture={
        update ? (
          <span className="grid size-10 flex-none place-items-center rounded-[13px] text-[#1a0f0e] [background:var(--brand-gradient)]">
            <ArrowUp size={19} strokeWidth={2.4} />
          </span>
        ) : firmware?.state === "latest" ? (
          <span className="grid size-10 flex-none place-items-center rounded-[13px] bg-ok/15 text-ok">
            <Check size={19} strokeWidth={2.4} />
          </span>
        ) : undefined
      }
      main={main}
      sub={sub}
      onClick={() => setTab("firmware")}
    />
  );
}
