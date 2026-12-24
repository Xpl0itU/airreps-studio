import { Component, type ErrorInfo, type ReactNode } from "react";
import { RotateCw, TriangleAlert } from "lucide-react";
import { useI18n } from "../i18n";
import { ViewLoadError, retryFailedViews } from "../lazyView";
import { ReportThisButton } from "../report/ReportButtons";
import { reportLog } from "../report/sessionLog";

interface Props {
  children: ReactNode;
  /** Changing it (another tab) gives the content a fresh start. */
  resetKey?: string;
  /** A real connection is open: reloading the page ends it, so say that first. */
  connected?: boolean;
}

/** Keeps a crash inside one section, instead of a blank page and a lost connection. */
export class ErrorBoundary extends Component<Props, { error: Error | null }> {
  state = { error: null as Error | null };

  static getDerivedStateFromError(error: unknown) {
    return { error: error instanceof Error ? error : new Error(String(error)) };
  }

  componentDidCatch(error: Error, info: ErrorInfo) {
    const where = (info.componentStack ?? "").trim().split("\n").slice(0, 4).map((line) => line.trim());
    reportLog.error("ui.crash", [error.message, ...where].join(" "));
  }

  componentDidUpdate(prev: Props) {
    if (this.state.error && prev.resetKey !== this.props.resetKey) {
      retryFailedViews();
      this.setState({ error: null });
    }
  }

  render() {
    const { error } = this.state;
    if (!error) return this.props.children;
    return (
      <CrashCard
        error={error}
        connected={this.props.connected ?? false}
        onRetry={() => {
          retryFailedViews();
          this.setState({ error: null });
        }}
      />
    );
  }
}

function CrashCard({
  error,
  connected,
  onRetry,
}: {
  error: Error;
  connected: boolean;
  onRetry: () => void;
}) {
  const { t } = useI18n();
  const missing = error instanceof ViewLoadError;
  return (
    <section className="card p-6 sm:p-8" role="alert">
      <div className="flex items-start gap-3">
        <TriangleAlert size={20} className="mt-0.5 flex-none text-warn" />
        <div className="min-w-0">
          <h2 className="text-[16px] font-semibold">
            {t(missing ? "crash.missingTitle" : "crash.title")}
          </h2>
          <p className="mt-1.5 max-w-[60ch] text-[13.5px] leading-relaxed text-ink-2">
            {t(missing ? "crash.missingBody" : "crash.body")}
            {connected && <> {t("crash.reloadDisconnects")}</>}
          </p>
          <div className="mt-4 flex flex-wrap gap-2">
            <button type="button" className="btn btn-primary btn-sm" onClick={onRetry}>
              {t("crash.retry")}
            </button>
            <button type="button" className="btn btn-secondary btn-sm" onClick={() => window.location.reload()}>
              <RotateCw size={14} /> {t("crash.reload")}
            </button>
            {!missing && <ReportThisButton source="crash" message={error.message} />}
          </div>
        </div>
      </div>
    </section>
  );
}
