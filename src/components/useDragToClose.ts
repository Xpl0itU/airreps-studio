import { useRef, type PointerEvent, type RefObject } from "react";

/** From 640 px on the panel stands at the side, and there is nothing to pull down. */
const AT_THE_BOTTOM = "(max-width: 639.98px)";
const FAR_PX = 96;
/** A short, quick flick counts too. */
const FLICK_PX = 24;
const FLICK_PX_PER_MS = 0.5;

/** Handlers for the header of a panel at the bottom of the screen: a finger can pull it down. */
export function useDragToClose(panel: RefObject<HTMLElement | null>, onClose: () => void) {
  const start = useRef<{ y: number; at: number } | null>(null);
  const letGo = () => {
    start.current = null;
    // From where the finger left it, the panel slides back, or away.
    panel.current?.style.removeProperty("transform");
    panel.current?.style.removeProperty("transition");
  };
  return {
    onPointerDown: (e: PointerEvent<HTMLElement>) => {
      if ((e.target as Element).closest("button") || !window.matchMedia(AT_THE_BOTTOM).matches) return;
      start.current = { y: e.clientY, at: e.timeStamp };
      e.currentTarget.setPointerCapture(e.pointerId);
      panel.current?.style.setProperty("transition", "none");
    },
    onPointerMove: (e: PointerEvent<HTMLElement>) => {
      if (!start.current) return;
      const px = Math.max(0, e.clientY - start.current.y);
      panel.current?.style.setProperty("transform", `translateY(${px}px)`);
    },
    onPointerUp: (e: PointerEvent<HTMLElement>) => {
      if (!start.current) return;
      const px = e.clientY - start.current.y;
      const flick = px > FLICK_PX && px / (e.timeStamp - start.current.at) > FLICK_PX_PER_MS;
      letGo();
      if (px > FAR_PX || flick) onClose();
    },
    onPointerCancel: letGo,
  };
}
