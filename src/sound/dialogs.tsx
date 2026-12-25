import { useRef, useState, type ReactNode } from "react";
import { X } from "lucide-react";
import { Button, Modal } from "../components/ui";
import { useDialog } from "../components/useDialog";
import { useI18n } from "../i18n";
import { MAX_SOUND_NAME, cleanSoundName } from "../lib/eqShare";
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
  useDialog(panel, open, onClose);
  if (!open) return null;
  return (
    <div className="fixed inset-0 z-50 grid place-items-center sm:p-6" role="presentation">
      <div className="absolute inset-0 bg-black/60 backdrop-blur-sm max-sm:hidden" onClick={onClose} />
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
          <button type="button" className="icon-btn !size-10" onClick={onClose} aria-label={t("common.close")}>
            <X size={18} />
          </button>
        </header>
        <div className="flex flex-1 flex-col px-5 pt-2 pb-[max(20px,env(safe-area-inset-bottom))] sm:px-6 sm:pb-6">{children}</div>
      </div>
    </div>
  );
}
