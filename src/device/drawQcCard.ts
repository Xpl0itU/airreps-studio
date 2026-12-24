import { LOGO_256 } from "../brand";
import { CHIP_THEME } from "../components/Chipset";
import type { DeviceView } from "../deviceView";
import { font, fitText, INK, INK_2, INK_3, LINE, loadFonts, loadImage, prepareCanvas, type Ctx } from "./canvasKit";
import { hasProArt, PRO_BUD_ART } from "./PairArt";
import type { QcCardContent } from "./qcCardContent";

/**
 * The quality card as a picture. Chats show it about 500 px wide, so its smallest text has
 * 21 px of the 1200 (17 for a very long value): it has to be readable without opening it.
 */
export const CARD_W = 1200;
export const CARD_H = 675;
const MARGIN = 56;
const COLUMN_X = 540;
const COLUMN_W = CARD_W - MARGIN - COLUMN_X;

/** The words of a long model name on at most two lines. */
function twoLines(ctx: Ctx, text: string, max: number): string[] {
  if (ctx.measureText(text).width <= max) return [text];
  const words = text.split(" ");
  let first = words.shift() ?? "";
  while (words.length && ctx.measureText(`${first} ${words[0]}`).width <= max) first += ` ${words.shift()}`;
  return words.length ? [first, words.join(" ")] : [first];
}

function glow(ctx: Ctx, x: number, y: number, r: number, rgb: string, alpha: number) {
  const g = ctx.createRadialGradient(x, y, 0, x, y, r);
  g.addColorStop(0, `rgba(${rgb},${alpha})`);
  g.addColorStop(1, `rgba(${rgb},0)`);
  ctx.fillStyle = g;
  ctx.fillRect(0, 0, CARD_W, CARD_H);
}

function drawBuds(ctx: Ctx, art: HTMLImageElement, pro: boolean) {
  const cx = 276;
  const cy = 338;
  ctx.save();
  ctx.shadowColor = "rgba(0,0,0,0.6)";
  ctx.shadowBlur = 40;
  ctx.shadowOffsetY = 22;
  if (pro) {
    const h = 330;
    const w = h * (art.naturalWidth / art.naturalHeight);
    ctx.drawImage(art, cx - w - 8, cy - h / 2, w, h);
    ctx.translate(cx * 2, 0);
    ctx.scale(-1, 1);
    ctx.drawImage(art, cx - w - 8, cy - h / 2, w, h);
  } else {
    // The model's line drawing is black: tint it to a soft white first.
    const size = 512;
    const tinted = document.createElement("canvas");
    tinted.width = tinted.height = size;
    const o = tinted.getContext("2d")!;
    const k = Math.min(size / (art.naturalWidth || size), size / (art.naturalHeight || size));
    const w = (art.naturalWidth || size) * k;
    const h = (art.naturalHeight || size) * k;
    o.drawImage(art, (size - w) / 2, (size - h) / 2, w, h);
    o.globalCompositeOperation = "source-in";
    o.fillStyle = "#e9e9ec";
    o.fillRect(0, 0, size, size);
    ctx.drawImage(tinted, cx - 150, cy - 150, 300, 300);
  }
  ctx.restore();
}

function drawBadge(ctx: Ctx, content: QcCardContent) {
  font(ctx, 600, 21);
  const w = ctx.measureText(content.badge).width + 44;
  const x = CARD_W - MARGIN - w;
  const rgb = content.demo ? "240,180,76" : "95,207,143";
  ctx.beginPath();
  ctx.roundRect(x, MARGIN - 4, w, 46, 23);
  ctx.fillStyle = `rgba(${rgb},0.13)`;
  ctx.fill();
  ctx.strokeStyle = `rgba(${rgb},0.45)`;
  ctx.lineWidth = 1.5;
  ctx.stroke();
  ctx.fillStyle = content.demo ? "#f6cd82" : "#8fe3b2";
  ctx.fillText(content.badge, x + 22, MARGIN + 26);
}

function drawBattery(ctx: Ctx, battery: QcCardContent["battery"], y: number) {
  const gap = 16;
  const w = (COLUMN_W - gap * (battery.length - 1)) / Math.max(battery.length, 1);
  battery.forEach(({ label, level }, i) => {
    const x = COLUMN_X + i * (w + gap);
    ctx.fillStyle = INK_3;
    fitText(ctx, label, x, y, { max: w - 86, weight: 500, px: 21, minPx: 17 });
    ctx.fillStyle = level === null ? INK_3 : INK;
    fitText(ctx, level === null ? "–" : `${level} %`, x + w, y, { max: 84, weight: 600, px: 25, minPx: 19, align: "right" });
    ctx.beginPath();
    ctx.roundRect(x, y + 16, w, 9, 5);
    ctx.fillStyle = "rgba(255,255,255,0.1)";
    ctx.fill();
    if (level === null) return;
    ctx.beginPath();
    ctx.roundRect(x, y + 16, Math.max(9, (w * level) / 100), 9, 5);
    ctx.fillStyle = level <= 20 ? "#f2555a" : level <= 35 ? "#f0b44c" : "#5fcf8f";
    ctx.fill();
  });
}

export async function drawQcCard(view: DeviceView, content: QcCardContent, checkedLabel: string): Promise<HTMLCanvasElement> {
  const pro = hasProArt(view);
  const theme = CHIP_THEME[view.family];
  const [logo, art] = await Promise.all([
    loadImage(LOGO_256),
    loadImage(pro ? PRO_BUD_ART : view.iconSvg),
    loadFonts(),
  ]);

  const { canvas, ctx } = prepareCanvas(CARD_W, CARD_H);
  ctx.beginPath();
  ctx.roundRect(0, 0, CARD_W, CARD_H, 40);
  ctx.clip();
  ctx.fillStyle = "#111112";
  ctx.fillRect(0, 0, CARD_W, CARD_H);
  glow(ctx, 60, 60, 620, "92,169,190", 0.24);
  glow(ctx, 520, 700, 620, "236,100,93", 0.2);
  glow(ctx, 276, 330, 260, "255,255,255", 0.1);

  if (logo) ctx.drawImage(logo, MARGIN, MARGIN - 8, 54, 54);
  font(ctx, 600, 27, -0.4);
  ctx.fillStyle = INK;
  ctx.fillText("AirReps Studio", MARGIN + 70, MARGIN + 28);
  drawBadge(ctx, content);
  if (art) drawBuds(ctx, art, pro);

  // Name and maker
  let px = 54;
  font(ctx, 600, px, -1.4);
  while (twoLines(ctx, content.model, COLUMN_W).some((l) => ctx.measureText(l).width > COLUMN_W) && px > 34) {
    font(ctx, 600, --px, -1.4);
  }
  const lines = twoLines(ctx, content.model, COLUMN_W);
  let y = 172;
  ctx.fillStyle = INK;
  for (const line of lines) {
    ctx.fillText(line, COLUMN_X, y);
    y += px * 1.08;
  }
  ctx.fillStyle = theme.text;
  fitText(ctx, content.maker, COLUMN_X, y - 8, { max: COLUMN_W, weight: 500, px: 25, minPx: 21 });
  y += 14;

  // Facts, one per line. The space left decides how tight they sit.
  const rows = content.checked ? [...content.rows, { label: checkedLabel, value: content.checked }] : content.rows;
  const bottom = content.battery.length ? 506 : 560;
  const step = Math.min(50, (bottom - y) / rows.length);
  for (const { label, value } of rows) {
    ctx.fillStyle = LINE;
    ctx.fillRect(COLUMN_X, y, COLUMN_W, 1);
    const base = y + step / 2 + 9;
    ctx.fillStyle = INK_3;
    fitText(ctx, label, COLUMN_X, base, { max: 200, weight: 500, px: 22, minPx: 18 });
    ctx.fillStyle = INK;
    fitText(ctx, value, CARD_W - MARGIN, base, { max: COLUMN_W - 214, weight: 500, px: 24, minPx: 17, align: "right" });
    y += step;
  }
  if (content.battery.length) drawBattery(ctx, content.battery, 550);

  ctx.fillStyle = LINE;
  ctx.fillRect(MARGIN, 602, CARD_W - 2 * MARGIN, 1);
  ctx.fillStyle = content.demo ? "#f6cd82" : INK_2;
  fitText(ctx, content.footer, MARGIN, 641, { max: 650, weight: 400, px: 21, minPx: 17 });
  ctx.fillStyle = INK_3;
  fitText(ctx, "studio.airpodsreplicas.com", CARD_W - MARGIN, 641, { max: 400, weight: 400, px: 21, minPx: 17, align: "right" });
  return canvas;
}
