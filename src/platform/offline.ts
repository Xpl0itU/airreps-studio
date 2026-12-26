/** The offline copy, seen from the page. The worker itself is sw.js, its off switch offlineSwitch.ts. */
import { loadAllTexts } from "../i18n";
import { reportLog } from "../report/sessionLog";
import { OFFLINE_COPY } from "./offlineSwitch";

/** Previews and local builds never get a worker: it would outlive them on their address. */
const HOST = "studio.airpodsreplicas.com";
/** Tests set this to try the worker on another address. */
const TEST_KEY = "airreps.offline";

const isTest = () => {
  try {
    return localStorage.getItem(TEST_KEY) === "1";
  } catch {
    return false;
  }
};

const meta = (name: string) => document.querySelector<HTMLMetaElement>(`meta[name=${name}]`);

/** This page is the saved copy: the server could not be reached, or did not answer in time. */
export const isSavedCopy = () => meta("studio-saved-copy") !== null;

/** The second off switch, for pages: works even if a broken worker no longer updates itself. */
export function removeOfflineCopyIfSwitchedOff(): void {
  if (meta("studio-offline")?.content === "off") void globalThis.studioBoot?.forgetSavedCopy();
}

/** Saves this release for use without internet. The browser looks for newer ones by itself. */
export async function keepOfflineCopy(): Promise<void> {
  // The browser finds the worker that removes itself without this. Asking for it here at the
  // same moment can bring it back.
  if (OFFLINE_COPY === "off") return;
  if (meta("studio-offline")?.content !== "on") return;
  if (!("serviceWorker" in navigator) || !(location.hostname === HOST || isTest())) return;
  // It downloads about half a megabyte that the visit itself does not need.
  if ((navigator as { connection?: { saveData?: boolean } }).connection?.saveData) return;
  try {
    // The worker saves a language only when this browser already has all of it.
    await loadAllTexts();
    // "none": the browser's own cache must never answer the question whether there is a new worker.
    const fresh: RegistrationOptions = { updateViaCache: "none" };
    const { active, installing, waiting } = await navigator.serviceWorker.register("./sw.js", fresh);
    // The copy was removed while another tab still used its worker. The browser then brings that
    // worker back as it is, and only a new one saves files. For the browser another address is a new one.
    if (active && !installing && !waiting && !(await caches.match("./__complete"))) {
      await navigator.serviceWorker.register("./sw.js?again", fresh);
    }
  } catch (e) {
    reportLog.event("offline.copy", `not saved: ${e instanceof Error ? e.message : String(e)}`);
  }
}
