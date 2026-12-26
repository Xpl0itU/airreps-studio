import type { ControlItem } from "./types";

/** Settings that want a card to themselves get one; the ones between them share. */
export function intoCards(items: ControlItem[]): ControlItem[][] {
  const cards: ControlItem[][] = [];
  let shared: ControlItem[] | null = null;
  for (const item of items) {
    if (item.card) {
      cards.push([item]);
      shared = null;
    } else if (shared) {
      shared.push(item);
    } else {
      cards.push((shared = [item]));
    }
  }
  return cards;
}
