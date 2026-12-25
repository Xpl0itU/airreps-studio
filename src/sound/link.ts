import { useEffect } from "react";
import { createStore } from "./store";

/** Text of a sound link that was opened and not dealt with yet. */
const incoming = createStore<string | null>(() => null);

export const useIncomingLink = () => incoming.use();
export const setIncomingLink = (text: string | null) => incoming.set(text);

/**
 * Links look like `/#eq=…`: the part after `#` never leaves the browser. It is taken out of the
 * address at once, so a reload or a bookmark does not bring the question back.
 */
export function useSoundLinks(openSound: () => void): void {
  useEffect(() => {
    const take = () => {
      const { hash, pathname, search } = window.location;
      if (!/[#&]eq=/.test(hash)) return;
      history.replaceState(history.state, "", pathname + search);
      incoming.set(hash);
      openSound();
    };
    take();
    window.addEventListener("hashchange", take);
    return () => window.removeEventListener("hashchange", take);
  }, []);
}

/** The link somebody else opens to get this sound. */
export const linkFor = (code: string) => `${window.location.origin}${window.location.pathname}#eq=${code}`;
