import { Suspense, useRef, useState, type ReactNode } from "react";
import { ErrorBoundary } from "../components/ErrorBoundary";
import { Spinner } from "../components/ui";
import { useDialog } from "../components/useDialog";
import { useI18n } from "../i18n";
import "./platform.css";

/**
 * A drawer or dialog whose code is fetched the first time it opens. It stays mounted after
 * that, for its closing animation. When the code can't be fetched, a dialog says so.
 */
export function LazyDialog({
  open,
  onClose,
  children,
}: {
  open: boolean;
  onClose: () => void;
  children: ReactNode;
}) {
  const [opened, setOpened] = useState(open);
  if (open && !opened) setOpened(true);
  if (!opened) return null;
  return (
    <ErrorBoundary resetKey={String(open)} dialog={{ open, onClose }}>
      <Suspense fallback={open && <OnItsWay onClose={onClose} />}>{children}</Suspense>
    </ErrorBoundary>
  );
}

/** Stands in while the code arrives, which can take a while. Closes like any other dialog. */
function OnItsWay({ onClose }: { onClose: () => void }) {
  const { t } = useI18n();
  const ref = useRef<HTMLDivElement>(null);
  useDialog(ref, true, onClose);
  return (
    <div
      ref={ref}
      tabIndex={-1}
      role="dialog"
      aria-modal="true"
      aria-label={t("offline.dialogLoading")}
      onClick={onClose}
      className="late-veil fixed inset-0 z-50 grid place-items-center bg-black/50 outline-none"
    >
      <Spinner size={28} />
    </div>
  );
}
