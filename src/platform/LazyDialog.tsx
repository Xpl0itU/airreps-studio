import { Suspense, useState, type ReactNode } from "react";
import { ErrorBoundary } from "../components/ErrorBoundary";
import { Spinner } from "../components/ui";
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
    <ErrorBoundary resetKey={String(open)} onClose={open ? onClose : undefined}>
      <Suspense
        fallback={
          open && (
            <div aria-hidden="true" className="late-veil fixed inset-0 z-50 grid place-items-center bg-black/50">
              <Spinner size={28} />
            </div>
          )
        }
      >
        {children}
      </Suspense>
    </ErrorBoundary>
  );
}
