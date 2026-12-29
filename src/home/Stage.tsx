import { useEffect, useState } from "react";
import { Link2, Sparkles, Unlink } from "lucide-react";
import { Segmented } from "../components/ui";
import type { NoiseMode } from "../controls/options";
import { useMark } from "../controls/marks";
import { isUnread, type ControlItem } from "../controls/types";
import { describeSession } from "../deviceView";
import { useI18n, type MessageKey } from "../i18n";
import { extractProjectCode } from "../lib/airohaProject";
import { productName } from "../productName";
import { ReportThisButton } from "../report/ReportButtons";
import { useSession, type Session } from "../session";
import { cx, withGap } from "../util";
import { Battery } from "./Battery";
import { batteryParts, earbudsTogether, type Together } from "./pair";
import { PairArt } from "./PairArt";
import { SoundField } from "./SoundField";

const MODE_TEXT: Record<NoiseMode, readonly [MessageKey, MessageKey]> = {
  off: ["home.mode.off", "home.mode.offBody"],
  anc: ["home.mode.anc", "home.mode.ancBody"],
  transparency: ["home.mode.transparency", "home.mode.transparencyBody"],
  adaptive: ["home.mode.adaptive", "home.mode.adaptiveBody"],
  wind: ["home.mode.wind", "home.mode.windBody"],
};

const TOGETHER_TEXT: Partial<Record<Together, MessageKey>> = {
  both: "home.pair.both",
  left: "home.pair.leftMissing",
  right: "home.pair.rightMissing",
  one: "home.pair.oneMissing",
  single: "home.pair.single",
};

/** The connection that was greeted last. Coming back to Home is no arrival. */
let greeted: number | null = null;

function useArrival(sessionId: number): boolean {
  const [arriving] = useState(() => greeted !== sessionId);
  useEffect(() => {
    greeted = sessionId;
  }, [sessionId]);
  return arriving;
}

function PairBadge({ demo, emulator, together }: { demo: boolean; emulator: boolean; together: Together }) {
  const { t } = useI18n();
  if (emulator) {
    return (
      <span data-emulator className="badge badge-warn">
        Emulator · virtual earbuds
      </span>
    );
  }
  if (demo) {
    return (
      <span data-demo className="badge badge-warn">
        {t("header.demo")}
      </span>
    );
  }
  const key = TOGETHER_TEXT[together];
  if (!key) return null;
  const complete = together === "both" || together === "single";
  const Icon = complete ? Link2 : Unlink;
  return (
    <span className={cx("badge max-w-[55%] text-end", complete ? "badge-ok" : "badge-warn")}>
      <Icon size={12} aria-hidden className="flex-none" />
      {t(key)}
    </span>
  );
}

/**
 * What a noise mode does on these earbuds. On the Pro 2 V5.2 TB, Adaptive is a second Transparency with
 * a fixed filter: nothing in its firmware follows the noise around (read in 505.190, #65).
 */
function modeBody(session: Session, mode: NoiseMode): MessageKey {
  return mode === "adaptive" && extractProjectCode(session.info.firmwareVersion) === "S505"
    ? "home.mode.adaptiveFixed"
    : MODE_TEXT[mode][1];
}

/** What the noise mode means, in one sentence. */
function ModeLine({ item, session }: { item: ControlItem; session: Session }) {
  const { t } = useI18n();
  const mark = useMark(item.key);
  const mode = item.control.kind === "choice" ? (item.control.value as NoiseMode | null) : null;
  let strong: string;
  let rest: string;
  if (mode === null) {
    strong = "";
    rest = t(item.writeOnly ? "home.mode.choose" : "home.mode.unread");
  } else if (item.writeOnly) {
    // Bluetrum can't be asked for its mode.
    strong = t(MODE_TEXT[mode][0]);
    rest = t("home.mode.lastSetHere");
  } else {
    strong = t(MODE_TEXT[mode][0]);
    rest = t(mark === "sent" ? "controls2.mark.sent" : modeBody(session, mode));
  }
  return (
    <p className="text-center text-[14px] leading-snug text-balance text-ink-2 sm:text-[15px]" role="status">
      {strong && <b className="font-semibold text-ink">{withGap(strong)}</b>}
      {rest}
    </p>
  );
}

function UnknownModel({ session, code }: { session: Session; code: string }) {
  const { t } = useI18n();
  const hr = session.chipset === "hr";
  return (
    <div className="notice notice-info" data-unrecognized-model>
      <Sparkles size={17} className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1 text-[13px] leading-snug">
        <div className="text-[14px] font-medium">{t("home.newModel.title")}</div>
        <p className="mt-0.5">{t("home.newModel.body")}</p>
        <ReportThisButton
          variant="link"
          className="mt-1.5 min-h-10"
          source={hr ? "hr-unknown-model" : "huilian-unknown-model"}
          category="connect"
          message={hr ? `Unrecognised HR board profile: "${code}"` : `Unrecognised Huilian product mode: "${code}"`}
        />
      </div>
    </div>
  );
}

/** The connected pair: which it is, whether both are there, its noise mode and its battery. */
export function Stage({ session, noise }: { session: Session; noise: ControlItem | undefined }) {
  const { t } = useI18n();
  const { pending } = useSession();
  const arriving = useArrival(session.id);
  const view = describeSession(session);
  const name = productName(view, t);
  const parts = batteryParts(session, view);
  const together = earbudsTogether(session, view);
  const control = noise?.control.kind === "choice" ? noise.control : null;
  const changing = Boolean(noise && pending[noise.key]);

  return (
    <section className="card stage rise" aria-label={name.title}>
      <header className="flex items-start justify-between gap-3">
        <div className="min-w-0">
          <h1 className="text-[20px] leading-tight font-semibold tracking-[-0.025em] text-balance sm:text-[28px]">
            {name.title}
          </h1>
          {name.detail && <p className="mt-0.5 text-[13px] leading-snug text-ink-3">{name.detail}</p>}
        </div>
        <PairBadge demo={view.isDemo} emulator={view.isEmulator} together={together} />
      </header>
      <div className="stage-pair">
        <SoundField mode={(control?.value as NoiseMode | null) ?? null} pending={changing} />
        <PairArt view={view} parts={parts} together={together} arriving={arriving} />
      </div>
      {noise && control && (
        <>
          <ModeLine item={noise} session={session} />
          <Segmented
            tall
            label={t(noise.titleKey)}
            options={control.options}
            value={control.value}
            pending={changing}
            disabled={noise.disabled || isUnread(noise)}
            onChange={control.set}
          />
        </>
      )}
      <Battery session={session} view={view} parts={parts} arriving={arriving} />
      {view.unrecognizedModelCode !== null && <UnknownModel session={session} code={view.unrecognizedModelCode} />}
    </section>
  );
}
