import { useEffect } from "react";
import { isBusy, openSetup, run, waiting } from "./state";

/** The link somebody else opens to see this setup. */
export const setupLink = (code: string) => `${window.location.origin}${window.location.pathname}#setup=${code}`;

const KEY = "airreps.setupLink";

/**
 * A phone can drop the page while its owner is in the Bluetooth settings. So the tab keeps a link
 * that was opened until the setup was applied, kept or closed. Null: that is the case now.
 */
export function holdLink(text: string | null): void {
  try {
    if (text) window.sessionStorage.setItem(KEY, text);
    else window.sessionStorage.removeItem(KEY);
  } catch {
    // Without storage it is gone after a reload, as everything else here.
  }
}

function heldLink(): string | null {
  try {
    return window.sessionStorage.getItem(KEY);
  } catch {
    return null;
  }
}

/**
 * Links look like `/#setup=…`: the part after `#` never leaves the browser. Opening one only shows
 * what it would change. It is taken out of the address at once, so a bookmark does not bring it back.
 */
export function useSetupLinks(): void {
  useEffect(() => {
    const take = () => {
      const { hash, pathname, search } = window.location;
      if (!/[#&]setup=/.test(hash)) return false;
      history.replaceState(history.state, "", pathname + search);
      holdLink(hash);
      const source = { kind: "link", text: hash } as const;
      // Not over a setup that is being written: its turn comes when that one is closed.
      if (isBusy(run.get())) waiting.set({ source, name: null });
      else openSetup(source);
      return true;
    };
    const held = heldLink();
    if (!take() && held) openSetup({ kind: "link", text: held });
    window.addEventListener("hashchange", take);
    return () => window.removeEventListener("hashchange", take);
  }, []);
}
