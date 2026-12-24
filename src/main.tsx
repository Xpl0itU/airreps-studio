import { StrictMode, useEffect, type ReactNode } from "react";
import { createRoot } from "react-dom/client";
import "./platform/fonts/fonts.css";
import "./index.css";
import App from "./App";
import { I18nProvider, detectInitialLocale, loadLocale } from "./i18n";
import { watchInstallOffer } from "./platform/install";
import { removeOfflineCopyIfSwitchedOff } from "./platform/offline";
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
  installTranslateGuard();
  removeOfflineCopyIfSwitchedOff();
  watchInstallOffer();
  const trouble = globalThis.studioBoot?.trouble;
  if (trouble) reportLog.event("start.repaired", trouble);
  // A rule in public/_headers that is too strict: worth knowing before it is enforced.
  document.addEventListener("securitypolicyviolation", (e) => {
    reportLog.event("csp", `${e.effectiveDirective} ${e.blockedURI}`);
  });

  const initialLocale = detectInitialLocale();
  await Promise.race([
    loadLocale(initialLocale).catch(() => {}),
    new Promise((done) => setTimeout(done, LANGUAGE_WAIT_MS)),
  ]);
  createRoot(document.getElementById("root")!, {
    // Nothing of the app could be drawn.
    onUncaughtError: (error) => {
      console.error(error);
      globalThis.studioBoot?.failed(`crash: ${error instanceof Error ? error.message : String(error)}`);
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
