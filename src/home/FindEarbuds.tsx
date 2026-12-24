import { useCallback, useEffect, useRef, useState } from "react";
import { BellRing, Share2 } from "lucide-react";
import { Button, Sheet } from "../components/ui";
import { describeSession } from "../deviceView";
import { useI18n } from "../i18n";
import { asYfy, useSession, type Session } from "../session";

const CHIME_MS = 8000;

/** Whether the pair has the chime: TigerBuilder, except the models known not to. */
export const canChime = (session: Session) =>
  session.chipset === "yfy" && describeSession(session).model?.capabilities.findMe !== false;

/** Plays the chime for a few seconds, on the connection it was started on. */
function useChime() {
  const { session, act } = useSession();
  const { t } = useI18n();
  const [playing, setPlaying] = useState(false);
  /** Set while the chime plays: ends it. */
  const timer = useRef<number | null>(null);
  const id = session?.id ?? null;
  const idNow = useRef(id);
  idNow.current = id;

  const stop = useCallback(async () => {
    if (timer.current !== null) window.clearTimeout(timer.current);
    timer.current = null;
    const ok = await act("findme", (s) => asYfy(s).yfy.triggerFindMe(false).then(() => true), {
      errorTitle: t("home.find.stopFailed"),
    });
    if (ok) setPlaying(false);
  }, [act, t]);

  const start = useCallback(async () => {
    const ok = await act("findme", (s) => asYfy(s).yfy.triggerFindMe(true).then(() => true), {
      errorTitle: t("home.find.failed"),
    });
    if (!ok || idNow.current !== id) return;
    setPlaying(true);
    timer.current = window.setTimeout(() => void stop(), CHIME_MS);
  }, [act, id, stop, t]);

  const stopNow = useRef(stop);
  stopNow.current = stop;
  useEffect(() => {
    setPlaying(false);
    return () => {
      if (timer.current === null) return;
      // Another pair is connected: this one can't be told any more. Otherwise the page was left,
      // and nobody would stop the chime.
      if (idNow.current !== id) window.clearTimeout(timer.current);
      else void stopNow.current();
      timer.current = null;
    };
  }, [id]);

  return { playing, start, stop };
}

function ChimeControl({ className }: { className?: string }) {
  const { t } = useI18n();
  const { pending, fotaLock } = useSession();
  const { playing, start, stop } = useChime();
  return (
    <>
      <p className="text-[13px] leading-snug text-ink-3">{t("home.find.body")}</p>
      <Button
        className={className}
        variant={playing ? "primary" : "secondary"}
        loading={pending.findme}
        disabled={fotaLock}
        onClick={() => void (playing ? stop() : start())}
      >
        {t(playing ? "home.find.stop" : "home.find.play")}
      </Button>
    </>
  );
}

/** Computer: with its warning in the page. */
export function FindCard() {
  const { t } = useI18n();
  return (
    <section className="card rise grid gap-3 p-4">
      <h2 className="flex items-center gap-2.5 text-[15px] font-semibold tracking-[-0.01em]">
        <BellRing size={17} aria-hidden className="flex-none text-ink-2" />
        {t("home.find.title")}
      </h2>
      <ChimeControl className="w-full" />
    </section>
  );
}

/** Phone: a button that says first that the chime is loud. */
export function FindButton() {
  const { t } = useI18n();
  const [open, setOpen] = useState(false);
  return (
    <>
      <Button icon={BellRing} className="home-action" onClick={() => setOpen(true)}>
        {t("home.find.button")}
      </Button>
      <Sheet open={open} onClose={() => setOpen(false)} title={t("home.find.title")}>
        <div className="grid gap-4">{open && <ChimeControl className="w-full" />}</div>
      </Sheet>
    </>
  );
}

export function ShareButton() {
  const { t } = useI18n();
  const { setQcOpen } = useSession();
  return (
    <Button icon={Share2} className="home-action" onClick={() => setQcOpen(true)}>
      {t("home.share")}
    </Button>
  );
}
