/**
 * Lets Studio survive the page translation of Chrome and Edge.
 *
 * A translator takes React's text nodes out of the page and puts `<font>` elements there. React
 * doesn't know: removing or inserting next to such a text throws, which blanks the page, and a
 * changing text (a percentage) keeps its old value on screen because React writes to the node
 * that is no longer there. This remembers which `<font>` stands in for which text node, so that
 * React's changes land in the right place. Without a translator nothing here does anything.
 */
import { reportLog } from "../report/sessionLog";

export function installTranslateGuard(): void {
  const { removeChild, insertBefore } = Node.prototype;
  /** React's text node → the element shown instead of it. */
  const standIns = new WeakMap<Node, Element>();
  const taken = new WeakSet<Element>();
  let seen = false;

  const isStandIn = (node: Node | null): node is Element => node?.nodeName === "FONT" && !taken.has(node as Element);

  /** The child of `parent` that shows `node`: itself, its stand-in, or what was wrapped around it. */
  const shownBy = (parent: Node, node: Node): Node | null => {
    let at: Node | null = node.parentNode ? node : (standIns.get(node) ?? null);
    while (at && at.parentNode !== parent) at = at.parentNode;
    return at;
  };

  const observer = new MutationObserver((records) => {
    for (const { type, target, addedNodes, removedNodes, previousSibling, nextSibling } of records) {
      if (type === "characterData") {
        // React changed a text that is not on the page. Put it back: the translator takes it again.
        const standIn = target.parentNode ? undefined : standIns.get(target);
        standIn?.replaceWith(target);
        continue;
      }
      for (const node of removedNodes) {
        if (node.nodeType !== Node.TEXT_NODE || node.parentNode) continue;
        const standIn = [...addedNodes, previousSibling, nextSibling].find(isStandIn);
        if (!standIn) continue;
        if (!seen) reportLog.event("page.translated", "a translator changes the texts of this page");
        seen = true;
        standIns.set(node, standIn);
        taken.add(standIn);
        observer.observe(node, { characterData: true });
      }
      for (const node of addedNodes) {
        if (node.nodeType !== Node.TEXT_NODE || !node.parentNode) continue;
        standIns.get(node)?.remove();
        standIns.delete(node);
      }
    }
  });
  observer.observe(document, { childList: true, subtree: true });

  Node.prototype.removeChild = function <T extends Node>(this: Node, child: T): T {
    if (child.parentNode === this) return removeChild.call(this, child) as T;
    const shown = shownBy(this, child);
    // Something wrapped around the text can hold other texts too: only the text goes.
    if (shown?.contains(child)) removeChild.call(child.parentNode!, child);
    else if (shown) removeChild.call(this, shown);
    return child;
  };
  Node.prototype.insertBefore = function <T extends Node>(this: Node, node: T, before: Node | null): T {
    const place = before && before.parentNode !== this ? shownBy(this, before) : before;
    return insertBefore.call(this, node, place) as T;
  };
}
