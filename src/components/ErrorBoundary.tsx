import { Component, useEffect, useState, type ErrorInfo, type ReactNode } from "react";
import { RotateCw, TriangleAlert } from "lucide-react";
import { useI18n } from "../i18n";
import { retryFailedViews } from "../lazyView";
import { ViewLoadError } from "../platform/fetchPart";
import { ReportThisButton } from "../report/ReportButtons";
import { reportLog } from "../report/sessionLog";
import { Button, Modal } from "./ui";

interface Props {
  children: ReactNode;
  /** Changing it (another tab) gives the content a fresh start. */
  resetKey?: string;
  /**
   * Set while real earbuds are connected. A reload with an open port can lock it until the
   * browser restarts, so the page is only reloaded after this has finished.
   */
  disconnect?: () => Promise<void>;
  /** Firmware is being written: never offer to reload. */
  updating?: boolean;
  /** What is inside is a dialog: the message comes in one too, and only while it is open. */
  dialog?: { open: boolean; onClose: () => void };
  /** Shown above the message: what still helps without the part that is missing. */
  instead?: ReactNode;
  /** What is inside is all of Studio: there is no other section to go to, and no page around it. */
  wholePage?: boolean;
}

/** A port that does not close must not keep someone on a broken page. */
const DISCONNECT_WAIT_MS = 5000;

/** Keeps a crash inside one section, instead of a blank page and a lost connection. */
export class ErrorBoundary extends Component<Props, { error: Error | null }> {
  state = { error: null as Error | null };

  static getDerivedStateFromError(error: unknown) {
    return { error: error instanceof Error ? error : new Error(String(error)) };
  }

  componentDidCatch(error: Error, info: ErrorInfo) {
    // A view that could not be fetched is already in the log, and has no stack worth reading.
    if (error instanceof ViewLoadError) return;
    const where = (info.componentStack ?? "").trim().split("\n").slice(0, 4).map((line) => line.trim());
    reportLog.error("ui.crash", [error.message, ...where].join(" "));
  }

  componentDidUpdate(prev: Props) {
    if (this.state.error && prev.resetKey !== this.props.resetKey) this.retry();
  }

  retry = () => {
    retryFailedViews();
    this.setState({ error: null });
  };

  render() {
    const { error } = this.state;
    if (!error) return this.props.children;
    const { disconnect, updating = false, dialog, instead, wholePage = false } = this.props;
    const missing = error instanceof ViewLoadError;
    const title = <CrashTitle missing={missing} wholePage={wholePage} />;
    const message = (
      <CrashMessage
        error={error}
        missing={missing}
        updating={updating}
        wholePage={wholePage}
        inDialog={!!dialog}
        disconnect={disconnect}
        onRetry={this.retry}
      />
    );
    if (dialog) {
      return (
        <Modal open={dialog.open} onClose={dialog.onClose} title={title}>
          {message}
        </Modal>
      );
    }
    const card = (
      <section className="card p-6 sm:p-8" role="alert">
        <div className="flex items-start gap-3">
          <TriangleAlert size={20} className="mt-0.5 flex-none text-warn" />
          <div className="min-w-0">
            <h2 className="mb-1.5 text-[16px] font-semibold">{title}</h2>
            {message}
          </div>
        </div>
      </section>
    );
    if (wholePage) return <main className="mx-auto max-w-[680px] px-4 pt-[14vh] pb-10">{card}</main>;
    return instead ? (
      <>
        {instead}
        <div className="mt-3">{card}</div>
      </>
    ) : (
      card
    );
  }
}

function CrashTitle({ missing, wholePage }: { missing: boolean; wholePage: boolean }) {
  const { t } = useI18n();
  return <>{t(missing ? "crash.missingTitle" : wholePage ? "boot.crashedTitle" : "crash.title")}</>;
}

function CrashMessage({
  error,
  missing,
  updating,
  wholePage,
  inDialog,
  disconnect,
  onRetry,
}: {
  error: Error;
  missing: boolean;
  updating: boolean;
  wholePage: boolean;
  inDialog: boolean;
  disconnect?: () => Promise<void>;
  onRetry: () => void;
}) {
  const { t } = useI18n();
  const [leaving, setLeaving] = useState(false);
  const late = error instanceof ViewLoadError ? error.late : null;
  useEffect(() => {
    if (!missing) return;
    window.addEventListener("online", onRetry);
    return () => window.removeEventListener("online", onRetry);
  }, [missing, onRetry]);
  useEffect(() => {
    let gone = false;
    const again = () => {
      if (!gone) onRetry();
    };
    late?.then(again, again);
    return () => void (gone = true);
  }, [late, onRetry]);
  const reload = async () => {
    setLeaving(true);
    await Promise.race([disconnect?.(), new Promise((done) => setTimeout(done, DISCONNECT_WAIT_MS))]);
    window.location.reload();
  };
  // Without internet a reload would replace a page that mostly works with the browser's own error.
  const offline = missing && !navigator.onLine;
  const body = updating
    ? "crash.updating"
    : offline
      ? "crash.offlineBody"
      : late
        ? "crash.slowBody"
        : missing
          ? "crash.missingBody"
          : wholePage
            ? "crash.pageBody"
            : inDialog
              ? "crash.dialogBody"
              : "crash.body";
  return (
    <>
      <p className="max-w-[60ch] text-[13.5px] leading-relaxed text-ink-2">{t(body)}</p>
      <div className="mt-4 flex flex-wrap gap-2">
        <Button variant="primary" size="sm" onClick={onRetry}>
          {t("common.tryAgain")}
        </Button>
        {!updating && !offline && (
          <Button variant="secondary" size="sm" icon={RotateCw} loading={leaving} onClick={() => void reload()}>
            {t(disconnect ? "crash.disconnectReload" : "crash.reload")}
          </Button>
        )}
        {/* The report form is a dialog itself, and may be the one that crashed. */}
        {!missing && !inDialog && <ReportThisButton source="crash" message={error.message} />}
      </div>
    </>
  );
}
