import { StudioError } from "../lib/say";

/** What the pictures to share have in common: colours, fonts, and text that fits. */
const SANS = `"Geist", -apple-system, "SF Pro Display", "Segoe UI", system-ui, sans-serif`;

export const INK = "#f3f2ef";
export const INK_2 = "#b4b3af";
export const INK_3 = "#96958f";
export const LINE = "rgba(255,255,255,0.09)";

export type Ctx = CanvasRenderingContext2D;

export function loadImage(src: string): Promise<HTMLImageElement | null> {
  return new Promise((resolve) => {
    const img = new Image();
    img.onload = () => resolve(img);
    img.onerror = () => resolve(null); // The card is still worth sending without a picture.
    img.src = src;
  });
}

export function font(ctx: Ctx, weight: number, px: number, spacing = 0) {
  ctx.font = `${weight} ${px}px ${SANS}`;
  (ctx as unknown as { letterSpacing: string }).letterSpacing = `${spacing}px`;
}

/** Draws text that never leaves its space: it gets smaller first, then loses its end. */
export function fitText(
  ctx: Ctx,
  text: string,
  x: number,
  y: number,
  opts: { max: number; weight: number; px: number; minPx: number; align?: CanvasTextAlign },
) {
  let { px } = opts;
  font(ctx, opts.weight, px);
  while (ctx.measureText(text).width > opts.max && px > opts.minPx) font(ctx, opts.weight, --px);
  let shown = text;
  while (shown.length > 1 && ctx.measureText(shown).width > opts.max) shown = `${shown.slice(0, -2)}…`;
  ctx.textAlign = opts.align ?? "left";
  ctx.fillText(shown, x, y);
  ctx.textAlign = "left";
}

/** Breaks a text into lines: between words, and between any two Chinese characters. */
export function wrapText(ctx: Ctx, text: string, max: number): string[] {
  const pieces = text.match(/[\u3000-\u9fff\uff00-\uffef]|[^\s\u3000-\u9fff\uff00-\uffef]+\s*|\s+/g) ?? [];
  const lines: string[] = [];
  let line = "";
  for (const piece of pieces) {
    if (line && ctx.measureText((line + piece).trimEnd()).width > max) {
      lines.push(line.trimEnd());
      line = "";
    }
    line += piece;
  }
  if (line.trim()) lines.push(line.trimEnd());
  return lines;
}

/** Without the web font the system one does. A picture must not fail over a font. */
export const loadFonts = () => document.fonts?.load(`600 40px "Geist"`).catch(() => []);

/** Drawn at twice its size, so it stays sharp where chats show it large. */
export function prepareCanvas(width: number, height: number): { canvas: HTMLCanvasElement; ctx: Ctx } {
  const canvas = document.createElement("canvas");
  canvas.width = width * 2;
  canvas.height = height * 2;
  const ctx = canvas.getContext("2d");
  if (!ctx) throw new StudioError("qc.noCanvas");
  ctx.scale(2, 2);
  return { canvas, ctx };
}

export const canvasToPng = (canvas: HTMLCanvasElement) =>
  new Promise<Blob>((resolve, reject) =>
    canvas.toBlob((blob) => (blob ? resolve(blob) : reject(new StudioError("qc.noCanvas"))), "image/png"),
  );
