import { useEffect, useRef, useState, type ReactNode } from "react";
import { CloudOff, RefreshCw } from "lucide-react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { cx } from "../util";
import { isSavedCopy, keepOfflineCopy } from "./offline";
import { CHECK_EVERY_MS, askForNewVersion } from "./update";
import { APP_VERSION } from "./version";

/** `useEffect` for the moment the page is loaded and has nothing better to do. */
function useWhenIdle(ready: boolean, run: () => void) {
  const runRef = useRef(run);
  runRef.current = run;
  useEffect(() => {
    if (!ready) return;
    const idle = () => {
      if ("requestIdleCallback" in window) window.requestIdleCallback(() => runRef.current(), { timeout: 10_000 });
      else setTimeout(() => runRef.current(), 3000);
    };
    if (document.readyState === "complete") return idle();
    window.addEventListener("load", idle, { once: true });
    return () => window.removeEventListener("load", idle);
  }, [ready]);
}

function useOnline() {
  const [online, setOnline] = useState(() => navigator.onLine);
  useEffect(() => {
    const update = () => setOnline(navigator.onLine);
    window.addEventListener("online", update);
    window.addEventListener("offline", update);
    return () => {
      window.removeEventListener("online", update);
      window.removeEventListener("offline", update);
    };
  }, []);
  return online;
}

/**
 * Whether the server has another version, and whether this page still is the saved copy. Asked
 * when someone comes back to the page, at most every half hour, and as soon as internet is back.
 */
function useServer(quiet: boolean) {
  const [version, setVersion] = useState<"new" | "same" | "unknown">("unknown");
  const [saved, setSaved] = useState(isSavedCopy);
  const quietRef = useRef(quiet);
  quietRef.current = quiet;
  const savedRef = useRef(saved);
  savedRef.current = saved;
  useEffect(() => {
    // The page itself just came from the server, unless it is the saved copy.
    let askedAt = Date.now();
    const ask = async () => {
      if (quietRef.current) return;
      askedAt = Date.now();
      const answer = await askForNewVersion();
      if (answer === "unknown") return;
      setVersion(answer);
      setSaved(false);
    };
    const onReturn = () => {
      if (document.visibilityState !== "visible") return;
      if (savedRef.current || Date.now() - askedAt >= CHECK_EVERY_MS) void ask();
    };
    const onOnline = () => void ask();
    document.addEventListener("visibilitychange", onReturn);
    // An installed app can stay visible for days.
    window.addEventListener("focus", onReturn);
    window.addEventListener("online", onOnline);
    return () => {
      document.removeEventListener("visibilitychange", onReturn);
      window.removeEventListener("focus", onReturn);
      window.removeEventListener("online", onOnline);
    };
  }, []);
  return { version, saved };
}

function Line({ icon, title, body, action }: { icon: ReactNode; title: string; body?: string; action?: ReactNode }) {
  const { session, tab } = useSession();
  // The start page has no space of its own under the header.
  const start = !session && tab === "home";
  return (
    <div role="status" className={cx("notice notice-info items-center", start && "mt-3 sm:mt-5")}>
      {icon}
      <div className="min-w-0 flex-1">
        <span className="font-medium">{title}</span>
        {body && <p className="text-[12.5px] leading-relaxed text-ink-2">{body}</p>}
      </div>
      {action}
    </div>
  );
}

/**
 * One quiet line above the sections about the page itself: offline, or a newer version. It never
 * reloads by itself: a reload with earbuds connected can lock their port until the browser is
 * restarted, so the button is only there while nothing is connected.
 */
export function PlatformNotices() {
  const { session, connecting, fotaLock, restarting, toast } = useSession();
  const { t } = useI18n();
  const busy = fotaLock || restarting !== null || connecting !== null;
  const free = !busy && !session;
  const online = useOnline();
  const { version, saved } = useServer(busy);
  useWhenIdle(free, () => void keepOfflineCopy());
  useEffect(() => {
    try {
      if (!sessionStorage.getItem("studio.reset")) return;
      sessionStorage.removeItem("studio.reset");
    } catch {
      return;
    }
    toast({ tone: "success", title: t("offline.resetTitle"), body: t("offline.resetBody") });
  }, [t, toast]);

  if (busy) return null;
  if (online && version === "new" && free) {
    return (
      <Line
        icon={<RefreshCw size={17} aria-hidden="true" className="flex-none" />}
        title={t("offline.updateReady")}
        action={
          <Button size="sm" variant="secondary" onClick={() => window.location.reload()}>
            {t("offline.updateReload")}
          </Button>
        }
      />
    );
  }
  if (online && !saved) return null;
  const title = !saved
    ? t("offline.title")
    : t(online ? "offline.noAnswerTitle" : "offline.savedTitle", { version: APP_VERSION });
  return (
    <Line icon={<CloudOff size={17} aria-hidden="true" className="flex-none" />} title={title} body={t("offline.body")} />
  );
}
