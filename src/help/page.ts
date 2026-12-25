export const isTouchScreen = () => window.matchMedia("(pointer: coarse)").matches;

/** Runs `then` when the page that was just opened stands still. Navigation scrolls it to the top first. */
export function afterArrival(then: () => void): () => void {
  let frames = 3;
  let id = requestAnimationFrame(function next() {
    if (--frames) id = requestAnimationFrame(next);
    else then();
  });
  return () => cancelAnimationFrame(id);
}
