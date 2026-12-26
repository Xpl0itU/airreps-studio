import { useEffect, useRef, type RefObject } from "react";

/** Open dialogs, the topmost last. Only that one answers Escape, Tab and the Back button. */
const open: { close: () => void; panel: RefObject<HTMLElement | null> }[] = [];

/** Closes the topmost dialog. False when none is open. Used by the browser's Back button. */
export function closeTopDialog(): boolean {
  const top = open[open.length - 1];
  top?.close();
  return !!top;
}

let changedListener: ((isOpen: boolean) => void) | null = null;

/** Navigation needs to know, for the Back button and for double taps. */
export function onDialogChange(listener: (isOpen: boolean) => void): () => void {
  changedListener = listener;
  return () => {
    changedListener = null;
  };
}

const FOCUSABLE =
  'a[href], button:not([disabled]), textarea:not([disabled]), input:not([disabled]), select:not([disabled]), [tabindex="0"]';

/**
 * What every dialog owes the keyboard: focus moves in when it opens, Tab stays inside, Escape
 * closes it, and focus returns to where it was. Focus goes to `[data-autofocus]`, else to the
 * first text field, else to the dialog itself (give it `tabIndex={-1}`).
 */
export function useDialog(panel: RefObject<HTMLElement | null>, isOpen: boolean, onClose: () => void) {
  // Read through a ref: a new `onClose` on every render must not move the focus again while
  // someone is typing.
  const closeRef = useRef(onClose);
  closeRef.current = onClose;

  useEffect(() => {
    if (!isOpen) return;
    const me = { close: () => closeRef.current(), panel };
    const before = document.activeElement as HTMLElement | null;
    open.push(me);
    document.documentElement.dataset.dialog = "open";
    changedListener?.(true);
    const root = panel.current;
    (
      root?.querySelector<HTMLElement>("[data-autofocus]") ??
      root?.querySelector<HTMLElement>("textarea:not([disabled]), input:is([type=text], [type=email], [type=search], :not([type])):not([disabled])") ??
      root
    )?.focus({ preventScroll: true });

    const onKey = (e: KeyboardEvent) => {
      if (open[open.length - 1] !== me) return;
      if (e.key === "Escape") {
        me.close();
        return;
      }
      if (e.key !== "Tab" || !panel.current) return;
      const inside = Array.from(panel.current.querySelectorAll<HTMLElement>(FOCUSABLE)).filter(
        (el) => el.getClientRects().length > 0,
      );
      if (inside.length === 0) {
        // Its content is still loading. The page behind is no place to go to.
        e.preventDefault();
        panel.current.focus({ preventScroll: true });
        return;
      }
      const first = inside[0];
      const last = inside[inside.length - 1];
      const at = document.activeElement;
      if (e.shiftKey && (at === first || at === panel.current || !panel.current.contains(at))) {
        e.preventDefault();
        last.focus();
      } else if (!e.shiftKey && (at === last || !panel.current.contains(at))) {
        e.preventDefault();
        first.focus();
      }
    };
    window.addEventListener("keydown", onKey);
    return () => {
      window.removeEventListener("keydown", onKey);
      open.splice(open.indexOf(me), 1);
      if (open.length === 0) delete document.documentElement.dataset.dialog;
      before?.focus?.({ preventScroll: true });
      changedListener?.(false);
    };
  }, [isOpen, panel]);

  // The button that was pressed can be gone by now, and the page behind picks up a lost focus.
  useEffect(() => {
    const root = panel.current;
    if (!isOpen || !root || open.at(-1)?.panel !== panel || root.contains(document.activeElement)) return;
    root.focus({ preventScroll: true });
  });
}
