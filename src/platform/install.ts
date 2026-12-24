import { useSyncExternalStore } from "react";

/** Chromium only. https://developer.mozilla.org/docs/Web/API/BeforeInstallPromptEvent */
interface InstallPromptEvent extends Event {
  prompt(): Promise<unknown>;
}

let offer: InstallPromptEvent | null = null;
const listeners = new Set<() => void>();

function setOffer(next: InstallPromptEvent | null) {
  offer = next;
  for (const listener of listeners) listener();
}

/** Call before the app starts: the browser makes its offer once, soon after loading. */
export function watchInstallOffer(): void {
  window.addEventListener("beforeinstallprompt", (e) => {
    // No banner over the page: the offer waits in the menu.
    e.preventDefault();
    setOffer(e as InstallPromptEvent);
  });
  window.addEventListener("appinstalled", () => setOffer(null));
}

const subscribe = (listener: () => void) => {
  listeners.add(listener);
  return () => void listeners.delete(listener);
};

/**
 * Installs Studio as an app, or null when this browser doesn't offer it. iPhones never do, and
 * that is right: an app from the home screen has no Bluetooth there.
 */
export function useInstallOffer(): (() => void) | null {
  const current = useSyncExternalStore(subscribe, () => offer);
  return (
    current &&
    (() => {
      // An offer can be used once.
      setOffer(null);
      void current.prompt();
    })
  );
}
