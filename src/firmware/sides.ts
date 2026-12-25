interface Hinted {
  /** The earbud a file says it is for, in its name or its version. Many files say nothing. */
  sideHint: "left" | "right" | null;
}

/**
 * What a left and a right file say about how they lie. `unclear` when one of them says nothing,
 * or both say the same: then only the owner can know.
 */
export function sidesSay({ sideHint: left }: Hinted, { sideHint: right }: Hinted): "fits" | "swapped" | "unclear" {
  if (left === "left" && right === "right") return "fits";
  return (left === "right" && right !== "right") || (right === "left" && left !== "left") ? "swapped" : "unclear";
}

/** Two files picked at once, each where it says it belongs. */
export const placeFiles = <T extends Hinted>(first: T, second: T): { left: T; right: T } =>
  sidesSay(first, second) === "swapped" ? { left: second, right: first } : { left: first, right: second };
