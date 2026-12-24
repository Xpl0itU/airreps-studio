import { StrictMode } from "react";
import { createRoot } from "react-dom/client";
import "./platform/fonts/fonts.css";
import "./index.css";
import App from "./App";
import { I18nProvider, detectInitialLocale, loadLocale } from "./i18n";

async function start() {
  const initialLocale = detectInitialLocale();
  // Fetched before the first paint, so the page never flashes English first. If it fails,
  // the provider starts in English.
  await loadLocale(initialLocale).catch(() => {});
  createRoot(document.getElementById("root")!).render(
    <StrictMode>
      <I18nProvider initialLocale={initialLocale}>
        <App />
      </I18nProvider>
    </StrictMode>,
  );
}

void start();
