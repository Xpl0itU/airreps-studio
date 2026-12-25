import type { ComponentProps } from "react";
import { ErrorBoundary } from "../components/ErrorBoundary";
import { useSession } from "../session";

/**
 * Catches a crash below the session, so the earbuds stay connected and a running update goes on.
 * What it offers then depends on both.
 */
export function SafeArea(props: Omit<ComponentProps<typeof ErrorBoundary>, "disconnect" | "updating">) {
  const { session, disconnect, fotaLock } = useSession();
  return (
    <ErrorBoundary
      {...props}
      disconnect={session && session.kind !== "demo" ? disconnect : undefined}
      updating={fotaLock}
    />
  );
}
