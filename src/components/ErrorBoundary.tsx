import { Component, useState, type ErrorInfo, type ReactNode } from "react";
import { RotateCw, TriangleAlert } from "lucide-react";
import { useI18n } from "../i18n";
import { ViewLoadError, retryFailedViews } from "../lazyView";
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
  /** For dialogs: the message comes in a dialog of its own, closed with this. */
  onClose?: () => void;
}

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
    const { disconnect, updating = false, onClose } = this.props;
    const missing = error instanceof ViewLoadError;
    const message = (
      <CrashMessage error={error} missing={missing} updating={updating} disconnect={disconnect} onRetry={this.retry} />
    );
    if (onClose) {
      return (
        <Modal open onClose={onClose} title={<CrashTitle missing={missing} />}>
          {message}
        </Modal>
      );
    }
    return (
      <section className="card p-6 sm:p-8" role="alert">
        <div className="flex items-start gap-3">
          <TriangleAlert size={20} className="mt-0.5 flex-none text-warn" />
          <div className="min-w-0">
            <h2 className="mb-1.5 text-[16px] font-semibold">
              <CrashTitle missing={missing} />
            </h2>
            {message}
          </div>
        </div>
      </section>
    );
  }
}

function CrashTitle({ missing }: { missing: boolean }) {
  const { t } = useI18n();
  return <>{t(missing ? "crash.missingTitle" : "crash.title")}</>;
}

function CrashMessage({
  error,
  missing,
  updating,
  disconnect,
  onRetry,
}: {
  error: Error;
  missing: boolean;
  updating: boolean;
  disconnect?: () => Promise<void>;
  onRetry: () => void;
}) {
  const { t } = useI18n();
  const [leaving, setLeaving] = useState(false);
  const reload = async () => {
    setLeaving(true);
    await disconnect?.();
    window.location.reload();
  };
  return (
    <>
      <p className="max-w-[60ch] text-[13.5px] leading-relaxed text-ink-2">
        {t(updating ? "crash.updating" : missing ? "crash.missingBody" : "crash.body")}
      </p>
      <div className="mt-4 flex flex-wrap gap-2">
        <Button variant="primary" size="sm" onClick={onRetry}>
          {t("crash.retry")}
        </Button>
        {!updating && (
          <Button variant="secondary" size="sm" icon={RotateCw} loading={leaving} onClick={() => void reload()}>
            {t(disconnect ? "crash.disconnectReload" : "crash.reload")}
          </Button>
        )}
        {!missing && <ReportThisButton source="crash" message={error.message} />}
      </div>
    </>
  );
}
