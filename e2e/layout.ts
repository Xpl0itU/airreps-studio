import type { Page } from "playwright-core";

/** Animations change what is on screen for a moment; the tests look at the page at rest. */
export const atRest = (page: Page) =>
  page.waitForFunction(() =>
    document.getAnimations().every((a) => a.playState !== "running" || a.effect?.getTiming().iterations === Infinity),
  );

/**
 * Words that go on in the next line without a hyphen, like "Geräuschmodu" and "s", or whose colon
 * does. A soft hyphen in the text is a fine place to break, and so is any between Chinese characters.
 */
export function brokenWords(page: Page): Promise<string[]> {
  return page.evaluate(() => {
    const word = /[\p{Ps}\p{Pi}¿¡]*(?:(?!\p{Script=Han})[\p{L}\p{M}\p{N}'’])+[\p{Pe}\p{Pf}\p{Pi}.,:;!?…%]*/gu;
    const found: string[] = [];
    const range = document.createRange();
    const walk = document.createTreeWalker(document.body, NodeFilter.SHOW_TEXT);
    while (walk.nextNode()) {
      const node = walk.currentNode as Text;
      const parent = node.parentElement!;
      if (parent.closest("select, script, style, .sr-only")) continue;
      if (!parent.checkVisibility({ checkOpacity: true, checkVisibilityCSS: true })) continue;
      // The letter after a soft hyphen has a box in both lines. Its own is the last one.
      const letter = (at: number) => {
        range.setStart(node, at);
        range.setEnd(node, at + 1);
        return [...range.getClientRects()].at(-1);
      };
      for (const { 0: text, index } of node.data.matchAll(word)) {
        const first = letter(index);
        const last = letter(index + text.length - 1);
        if (first && last && last.top - first.top > first.height / 2) found.push(`"${text}" in "${node.data.trim()}"`);
      }
    }
    return found;
  });
}

/** What is wrong with the page on screen, or with one part of it, in words. Empty when all is well. */
export function problems(page: Page, phone: boolean, part = "main"): Promise<string[]> {
  return page.evaluate(({ phone, part }) => {
    const found: string[] = [];
    const main = document.querySelector<HTMLElement>(part)!;
    const seen = (el: Element) => {
      const r = el.getBoundingClientRect();
      return r.width > 1 && r.height > 1 && el.checkVisibility({ checkOpacity: true, checkVisibilityCSS: true });
    };
    const text = main.innerText;

    const protocol = /0x[0-9A-F]{2,}|NVKEY|AT\+|RACE|[Ss]ettings? \d/.exec(text);
    if (protocol) found.push(`protocol text "${protocol[0]}"`);

    if (document.documentElement.scrollWidth > innerWidth) found.push("the page scrolls sideways");
    const height = document.documentElement.scrollHeight;
    if (phone && part === "main" && height > 1700) found.push(`${height} px tall`);

    // A long choice wraps, and never runs under its arrow.
    for (const el of main.querySelectorAll(".wrap-select > span:first-child")) {
      if (seen(el) && el.scrollWidth > el.clientWidth + 1) found.push(`"${el.textContent}" is wider than its field`);
    }

    // Words of something to press have to lie inside it, in full.
    for (const el of main.querySelectorAll("button, a, [role=radio], [role=checkbox], .tile, .wrap-select")) {
      if (!seen(el)) continue;
      const box = el.getBoundingClientRect();
      const walk = document.createTreeWalker(el, NodeFilter.SHOW_TEXT);
      while (walk.nextNode()) {
        const node = walk.currentNode;
        const parent = node.parentElement!;
        if (!node.textContent!.trim() || !seen(parent) || parent.closest("select, .sr-only")) continue;
        const range = document.createRange();
        range.selectNodeContents(node);
        const r = range.getBoundingClientRect();
        const outside = r.left < box.left - 1 || r.right > box.right + 1 || r.top < box.top - 1 || r.bottom > box.bottom + 1;
        const style = getComputedStyle(parent);
        const cut = style.overflowX !== "visible" && parent.scrollWidth > parent.clientWidth + 1;
        if (outside || cut) found.push(`"${node.textContent}" is cut off`);
      }
    }

    // The words in a row of buttons keep off its edges.
    for (const label of main.querySelectorAll(".seg-label")) {
      const range = document.createRange();
      range.selectNodeContents(label);
      const words = range.getBoundingClientRect();
      const box = label.parentElement!.getBoundingClientRect();
      if (seen(label) && Math.min(words.left - box.left, box.right - words.right) < 4) {
        found.push(`"${label.textContent}" touches the edge`);
      }
    }

    for (const el of main.querySelectorAll("button, [role=radio], [role=switch], input[type=range], select")) {
      const r = el.getBoundingClientRect();
      // A switch is pressed on its whole tile or row.
      if (phone && seen(el) && !el.closest("label, .setting, .tile") && r.height < 40) {
        found.push(`"${el.textContent || el.getAttribute("aria-label")}" is only ${Math.round(r.height)} px high`);
      }
    }
    return found;
  }, { phone, part });
}
