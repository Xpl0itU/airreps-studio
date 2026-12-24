/** Pieces the help pages share. */
import { useState, type ReactNode } from "react";
import { Check, ChevronDown, Link2, Monitor, X } from "lucide-react";
import { ModelIcon } from "../components/Chipset";
import { Button, type IconType } from "../components/ui";
import { useI18n, type I18nContextValue, type MessageKey } from "../i18n";
import type { ChipsetFamily } from "../lib/models";
import { openReport } from "../report/store";
import { useSession } from "../session";
import { copyText, cx } from "../util";
import type { Place, TabId } from "../navigation";
import { landingFor, pickGoal, pickPlace, type GoalId } from "./goals";
import { shareLink } from "./params";
import { decodeFirmwareText, subjectToken, type Decoded, type Subject } from "./subject";

/** The model, or both when the number fits two, or the honest "not known". */
export function subjectName(t: I18nContextValue["t"], { models }: Subject): string {
  if (models.length === 0) return t("help.which.unknownModel");
  return models.length === 1 ? models[0].name : t("help.which.either", { a: models[0].name, b: models[1].name });
}

/** Picture, name and number of the earbuds an answer is about. */
export function SubjectHead({ subject, over }: { subject: Subject; over: string }) {
  const { t } = useI18n();
  const number = subject.version ?? subject.hrProfile ?? subject.board;
  return (
    <div className="flex items-center gap-3.5">
      <ModelIcon
        glyph={subject.models[0]?.iconSvg ?? "./buds/airpods.svg"}
        family={subject.maker}
        size={48}
        logo
      />
      <div className="min-w-0">
        <div className="text-[12.5px] text-ink-3">{over}</div>
        <div className="mt-0.5 text-[16px] leading-tight font-semibold tracking-[-0.015em] text-balance">
          {subjectName(t, subject)}
        </div>
        {number && <div className="mt-1 font-mono text-[12.5px] break-all text-ink-3">{number}</div>}
      </div>
    </div>
  );
}

/**
 * A field for a firmware number that answers while people type. It takes whole pasted texts too,
 * and says what is wrong when nothing in them is a firmware number.
 */
export function NumberInput({
  value,
  onChange,
  example,
}: {
  value: string;
  onChange: (text: string, decoded: Decoded) => void;
  example: string;
}) {
  const { t } = useI18n();
  const decoded = decodeFirmwareText(value);
  // Half a number is not an error yet.
  const complain = value.trim().length >= 4 && decoded.kind !== "pair";
  const change = (text: string) => onChange(text, decodeFirmwareText(text));
  return (
    <div>
      <label htmlFor="help-number" className="block text-[14px] font-medium">
        {t("help.field.label")}
      </label>
      <div className="relative mt-2">
        <input
          id="help-number"
          type="text"
          inputMode="text"
          autoComplete="off"
          autoCapitalize="off"
          autoCorrect="off"
          spellCheck={false}
          className="input !h-12 !pe-12 font-mono !text-[16px]"
          placeholder={t("help.field.placeholder", { example })}
          aria-describedby="help-number-note"
          value={value}
          onChange={(e) => change(e.target.value)}
        />
        {value && (
          <button
            type="button"
            className="icon-btn absolute end-1 top-1 !size-10"
            aria-label={t("help.field.clear")}
            onClick={() => change("")}
          >
            <X size={16} />
          </button>
        )}
      </div>
      <p id="help-number-note" role="status" className={cx("text-[13px] leading-snug", decoded.kind === "imitated" ? "text-ink-2" : "text-warn", complain && "mt-2")}>
        {complain && t(decoded.kind === "imitated" ? "help.field.imitated" : "help.field.unknown")}
        {complain && decoded.kind === "imitated" && decoded.shell && (
          <> {t("help.which.imitates", { shell: decoded.shell })}</>
        )}
      </p>
    </div>
  );
}

/** Hands a link to the share sheet of a phone, or copies it where there is none. */
export function ShareButton({
  link,
  label,
  variant = "secondary",
  icon = Link2,
  className,
}: {
  link: string;
  label: string;
  variant?: "primary" | "secondary" | "ghost";
  icon?: IconType;
  className?: string;
}) {
  const { toast } = useSession();
  const { t } = useI18n();
  const share = async () => {
    // On computers the share sheet is a detour: people there want the link in their chat.
    if (navigator.share && window.matchMedia("(pointer: coarse)").matches) {
      try {
        await navigator.share({ url: link });
        return;
      } catch (e) {
        if (e instanceof DOMException && e.name === "AbortError") return;
      }
    }
    if (await copyText(link)) toast({ tone: "success", title: t("help.share.copied"), body: t("help.share.copiedBody") });
    else toast({ tone: "warning", title: t("help.share.failed"), body: t("help.share.failedBody", { link }) });
  };
  return (
    <Button variant={variant} icon={icon} className={className} onClick={() => void share()}>
      {label}
    </Button>
  );
}

/** A reason and the button to act on it. */
export function Next({ hint, children }: { hint?: string; children: ReactNode }) {
  return (
    <div className="grid justify-items-start gap-2.5">
      {hint && <p className="text-[13.5px] leading-snug text-ink-2">{hint}</p>}
      {children}
    </div>
  );
}

/** On an iPhone: this check goes on with a computer, so the page travels there. */
export function ComputerStep({ hint, subject }: { hint: string; subject?: Subject }) {
  const { t } = useI18n();
  const link = shareLink({ tab: "help", section: "iphone" }, subject && { for: subjectToken(subject) });
  return (
    <Next hint={hint}>
      <ShareButton variant="primary" icon={Monitor} link={link} label={t("help.share.computer")} />
    </Next>
  );
}

/** Opens the section for a goal, or the start page first when nothing is connected yet. */
export function useOpenGoal(): (goal: GoalId) => void {
  const { session, setTab } = useSession();
  return (goal) => {
    if (session) {
      const { tab, section } = landingFor(goal, session);
      setTab(tab, section);
    } else {
      pickGoal(goal);
      setTab("home");
    }
  };
}

/** These show nothing but the wish to connect while there are no earbuds. */
const NEEDS_EARBUDS: TabId[] = ["controls", "identity"];

/** Opens the place an answer leads to, after connecting where that is needed. */
export function useOpenPlace(): (place: Place) => void {
  const { session, setTab } = useSession();
  return (place) => {
    if (session || !NEEDS_EARBUDS.includes(place.tab)) {
      setTab(place.tab, place.section);
    } else {
      pickPlace(place);
      setTab("home");
    }
  };
}

/** `about`: what the page just said, for people who write from a phone without earbuds connected. */
export const reportFromHelp = (about?: string) => openReport({ source: "help", message: about });

export function Steps({ items }: { items: ReactNode[] }) {
  return (
    <ol className="grid gap-3">
      {items.map((item, i) => (
        <li key={i} className="flex gap-3 text-[14px] leading-snug text-ink-2">
          <span className="grid size-6 flex-none place-items-center rounded-full bg-white/[0.07] text-[12.5px] font-semibold text-ink">
            {i + 1}
          </span>
          <span className="pt-0.5">{item}</span>
        </li>
      ))}
    </ol>
  );
}

export function Ticks({ items }: { items: ReactNode[] }) {
  return (
    <ul className="grid gap-2.5">
      {items.map((item, i) => (
        <li key={i} className="flex gap-2.5 text-[14px] leading-snug text-ink-2">
          <Check size={16} strokeWidth={2.4} aria-hidden className="mt-0.5 flex-none text-ok" />
          <span>{item}</span>
        </li>
      ))}
    </ul>
  );
}

/** A question that opens to its answer. `startOpen` is for links to one answer. */
export function Question({
  id,
  title,
  startOpen,
  children,
}: {
  id: string;
  title: string;
  startOpen: boolean;
  children: ReactNode;
}) {
  const [open, setOpen] = useState(startOpen);
  return (
    <details
      id={`q-${id}`}
      open={open}
      onToggle={(e) => setOpen(e.currentTarget.open)}
    >
      <summary className="flex min-h-14 cursor-pointer list-none items-center gap-3 px-4 py-3 text-[15px] leading-snug font-medium sm:px-[22px] [&::-webkit-details-marker]:hidden">
        <span className="min-w-0 flex-1">{title}</span>
        <ChevronDown size={17} aria-hidden className={cx("flex-none text-ink-3 transition-transform", open && "rotate-180")} />
      </summary>
      <div className="px-4 pb-5 sm:px-[22px]">{children}</div>
    </details>
  );
}

const MAKER: Record<ChipsetFamily, MessageKey> = {
  "airoha-yfy": "chipset.tigerbuilder",
  huilian: "chipset.huilian",
  "airoha-hr": "chipset.hr",
  bluetrum: "chipset.bluetrum",
};

export const makerName = (t: I18nContextValue["t"], maker: ChipsetFamily): string => t(MAKER[maker]);
