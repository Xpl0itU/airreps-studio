import { createContext, useContext, useEffect, useId, useLayoutEffect, useMemo, useRef, useState, type ReactNode } from "react";
import { X } from "lucide-react";
import { Button, Modal } from "../components/ui";
import { useDialog } from "../components/useDialog";
import { useI18n, type MessageKey } from "../i18n";
import { MAX_SOUND_NAME, cleanSoundName } from "../lib/eqShare";
import { cx } from "../util";
import type { Question } from "./useSound";

export function QuestionDialog({ question, answer }: { question: Question | null; answer: (yes: boolean) => void }) {
  const { t } = useI18n();
  return (
    <Modal
      open={question !== null}
      onClose={() => answer(false)}
      title={question?.title}
      width={440}
      footer={
        <>
          <Button size="lg" className="!h-11" onClick={() => answer(false)}>
            {t("common.cancel")}
          </Button>
          <Button size="lg" variant="primary" className="!h-11" onClick={() => answer(true)}>
            {question?.yes}
          </Button>
        </>
      }
    >
      <p className="text-[14px] leading-relaxed text-ink-2">{question?.body}</p>
    </Modal>
  );
}

interface Naming {
  /** Asks to name a sound when left out. */
  title?: string;
  /** What the button says, when it does more than keep a name. */
  save?: string;
  name: string;
  onDone: (name: string) => void;
  onClose: () => void;
}

/** Asks for a name. `onDone` gets clean text, or an empty string when the field was emptied. */
export function NameDialog({ open, ...naming }: Naming & { open: boolean }) {
  // Made anew each time: the field has to hold the name before the dialog selects it.
  return open && <NameForm {...naming} />;
}

function NameForm({ title, save, name, onDone, onClose }: Naming) {
  const { t } = useI18n();
  const [text, setText] = useState(name);
  const done = () => {
    onDone(cleanSoundName(text));
    onClose();
  };
  return (
    <Modal
      open
      onClose={onClose}
      title={title ?? t("sound.nameTitle")}
      width={420}
      footer={
        <>
          <Button className="!h-11" onClick={onClose}>
            {t("common.cancel")}
          </Button>
          <Button variant="primary" className="!h-11" onClick={done}>
            {save ?? t("sound.nameSave")}
          </Button>
        </>
      }
    >
      <label className="block text-[13px] text-ink-2">
        {t("sound.nameLabel")}
        <input
          type="text"
          className="input mt-2 !h-11"
          maxLength={MAX_SOUND_NAME}
          value={text}
          onFocus={(e) => e.currentTarget.select()}
          onChange={(e) => setText(e.target.value)}
          onKeyDown={(e) => {
            if (e.key !== "Enter") return;
            // Focus goes back to the button that opened this, which would take the key as a click.
            e.preventDefault();
            done();
          }}
        />
      </label>
      <p className="mt-2 min-h-[18px] text-[12.5px] leading-snug text-ink-3" role="status">
        {text.length >= MAX_SOUND_NAME && t("sound.nameFull", { max: MAX_SOUND_NAME })}
      </p>
    </Modal>
  );
}

/** What closing now would lose, and how Studio asks about it. */
const AT_STAKE = {
  answers: { title: "sound.leave.test", body: "sound.leave.testBody", stay: "sound.leave.goOn", leave: "sound.leave.stop" },
  sound: { title: "sound.leave.sound", body: "sound.leave.soundBody", stay: "common.back", leave: "common.close" },
} as const satisfies Record<string, Record<string, MessageKey>>;
type AtStake = keyof typeof AT_STAKE;

const Leaving = createContext<{ asking: boolean; setAtStake: (what: AtStake | null) => void }>({
  asking: false,
  setAtStake: () => {},
});

/**
 * For a step inside a `Flow`: what closing it now would lose, or null. True while the owner is
 * asked about that, when nothing may play.
 */
export function useAskBeforeClosing(what: AtStake | null): boolean {
  const { asking, setAtStake } = useContext(Leaving);
  // Before anything else can be pressed.
  useLayoutEffect(() => {
    setAtStake(what);
    return () => setAtStake(null);
  }, [what, setAtStake]);
  return asking;
}

/** A task with a few steps: the whole screen on a phone, a dialog on a computer. */
export function Flow({
  open,
  onClose,
  title,
  children,
}: {
  open: boolean;
  onClose: () => void;
  title: string;
  children: ReactNode;
}) {
  const { t } = useI18n();
  const panel = useRef<HTMLDivElement>(null);
  const [atStake, setAtStake] = useState<AtStake | null>(null);
  const [asked, setAsked] = useState(false);
  const asking = asked && atStake !== null;
  /** What had the focus when the question came. */
  const before = useRef<Element | null>(null);
  // Not a second dialog: Back closes the one on top, and must find the browser's history unchanged.
  const close = () => {
    if (!atStake) return onClose();
    if (!asking) before.current = document.activeElement;
    setAsked(!asking);
  };
  useDialog(panel, open, close);
  useEffect(() => {
    if (!atStake) setAsked(false);
  }, [atStake]);
  useEffect(() => {
    if (!asking && before.current instanceof HTMLElement) before.current.focus({ preventScroll: true });
  }, [asking]);
  const leaving = useMemo(() => ({ asking, setAtStake }), [asking]);
  if (!open) return null;
  return (
    <div className="fixed inset-0 z-50 grid place-items-center sm:p-6" role="presentation">
      <div className="absolute inset-0 bg-black/60 backdrop-blur-sm max-sm:hidden" onClick={atStake ? undefined : onClose} />
      <div
        ref={panel}
        tabIndex={-1}
        role="dialog"
        aria-modal="true"
        aria-label={title}
        className="rise relative flex h-full w-full flex-col overflow-auto bg-canvas outline-none sm:h-auto sm:max-h-[88dvh] sm:max-w-[520px] sm:rounded-[20px] sm:border sm:border-line-strong sm:bg-surface"
      >
        <header className="sticky top-0 z-10 flex items-center justify-between gap-3 bg-inherit px-5 pt-[max(12px,env(safe-area-inset-top))] pb-2 sm:px-6 sm:pt-5">
          <h2 className="text-[17px] font-semibold tracking-[-0.015em]">{title}</h2>
          <button type="button" className="icon-btn !size-10" onClick={close} aria-label={t("common.close")}>
            <X size={18} />
          </button>
        </header>
        {asking && <StayOrLeave what={atStake} onStay={close} onLeave={onClose} />}
        {/* Stays in place under the question, with every answer in it. */}
        <div className={cx("flex flex-1 flex-col", FLOW_BODY, asking && "!hidden")}>
          <Leaving value={leaving}>{children}</Leaving>
        </div>
      </div>
    </div>
  );
}

const FLOW_BODY = "px-5 pt-2 pb-[max(20px,env(safe-area-inset-bottom))] sm:px-6 sm:pb-6";

function StayOrLeave({ what, onStay, onLeave }: { what: AtStake; onStay: () => void; onLeave: () => void }) {
  const { t } = useI18n();
  const id = useId();
  const { title, body, stay, leave } = AT_STAKE[what];
  return (
    <div className={cx("flex flex-1 flex-col justify-center", FLOW_BODY)}>
      <h3 id={`${id}title`} className="text-[18px] font-semibold">
        {t(title)}
      </h3>
      <p id={`${id}body`} className="mt-1.5 text-[14px] leading-relaxed text-ink-2">
        {t(body)}
      </p>
      <div className="mt-6 grid grid-cols-1 gap-2 sm:grid-cols-2">
        <Button autoFocus variant="primary" className="!h-12" aria-describedby={`${id}title ${id}body`} onClick={onStay}>
          {t(stay)}
        </Button>
        <Button className="!h-12" onClick={onLeave}>
          {t(leave)}
        </Button>
      </div>
    </div>
  );
}
