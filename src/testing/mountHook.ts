import { act, createElement } from "react";
import { createRoot } from "react-dom/client";
import { vi } from "vitest";

/**
 * Runs a hook in the real React, with its state and effects, where there is no browser. A
 * component that shows nothing needs only a page to hang on to, so that page is all there is.
 */
export function mountHook<T>(hook: () => T) {
  const nothing = () => {};
  const page = { nodeType: 9, addEventListener: nothing, removeEventListener: nothing, activeElement: null };
  const place = { ...page, nodeType: 1, nodeName: "DIV", tagName: "DIV", ownerDocument: page, firstChild: null, lastChild: null };
  Object.assign(globalThis.window, { document: page, HTMLIFrameElement: class {} });
  vi.stubGlobal("document", page);
  vi.stubGlobal("IS_REACT_ACT_ENVIRONMENT", true);
  let latest: T;
  const Probe = () => {
    latest = hook();
    return null;
  };
  const root = createRoot(place as unknown as Element);
  const render = () => act(async () => root.render(createElement(Probe)));
  return {
    render,
    /** What the hook returned last. */
    get now() {
      return latest;
    },
    /** Lets something happen, and waits until the hook has taken it in. */
    during: (what: () => unknown) => act(async () => void (await what())),
    unmount: () => act(async () => root.unmount()),
  };
}
