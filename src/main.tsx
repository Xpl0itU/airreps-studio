import { StrictMode, useEffect, type ReactNode } from "react";
import { createRoot } from "react-dom/client";
import "./platform/fonts/fonts.css";
import "./index.css";
import App from "./App";
import { I18nProvider, detectInitialLocale, loadLocale } from "./i18n";
import { watchInstallOffer } from "./platform/install";
import { removeOfflineCopyIfSwitchedOff } from "./platform/offline";
import { watchPolicy } from "./platform/policy";
import { installTranslateGuard } from "./platform/translateGuard";
import { reportLog } from "./report/sessionLog";

/** How long a start waits for its language. After that it starts in English and swaps. */
const LANGUAGE_WAIT_MS = 3000;

/** Tells the start-up script in index.html that there is something on screen. */
function OnScreen({ children }: { children: ReactNode }) {
  useEffect(() => globalThis.studioBoot?.mounted(), []);
  return children;
}

async function start() {
  watchPolicy();
  installTranslateGuard();
  removeOfflineCopyIfSwitchedOff();
  watchInstallOffer();
  const trouble = globalThis.studioBoot?.trouble;
  if (trouble) reportLog.event("start.repaired", trouble);
  await globalThis.studioBoot?.resetting;

  const initialLocale = detectInitialLocale();
  await Promise.race([
    loadLocale(initialLocale).catch(() => {}),
    new Promise((done) => setTimeout(done, LANGUAGE_WAIT_MS)),
  ]);
  createRoot(document.getElementById("root")!, {
    // Nothing is left on screen.
    onUncaughtError: (error) => {
      console.error(error);
      globalThis.studioBoot?.crashed(`crash: ${error instanceof Error ? error.message : String(error)}`);
    },
  }).render(
    <StrictMode>
      <I18nProvider initialLocale={initialLocale}>
        <OnScreen>
          <App />
        </OnScreen>
      </I18nProvider>
    </StrictMode>,
  );
}

void start();
