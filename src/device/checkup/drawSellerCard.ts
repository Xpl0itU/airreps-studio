import { LOGO_256 } from "../../brand";
import { fitText, font, INK, INK_2, INK_3, LINE, loadFonts, loadImage, prepareCanvas, wrapText } from "../canvasKit";
import type { SellerCard } from "./report";

const W = 1080;
const PAD = 64;
const INNER = W - 2 * PAD;
const ROW = 78;

/** The check for the seller as one picture, as tall as its list needs. */
export async function drawSellerCard(card: SellerCard): Promise<HTMLCanvasElement> {
  const [logo] = await Promise.all([loadImage(LOGO_256), loadFonts()]);

  // The height depends on how the long texts break, so they are measured first.
  const measure = prepareCanvas(1, 1).ctx;
  font(measure, 600, 40, -0.8);
  const title = wrapText(measure, card.title, INNER - 64);
  font(measure, 400, 23);
  const note = wrapText(measure, card.note, INNER);
  const boxH = 74 + title.length * 48;
  const factsY = 232;
  const boxY = factsY + card.facts.length * 42 + 14;
  const listY = boxY + boxH + 22;
  const noteY = listY + card.tested.length * ROW + 46;
  const height = noteY + note.length * 33 + 66;

  const { canvas, ctx } = prepareCanvas(W, height);
  ctx.fillStyle = "#131314";
  ctx.fillRect(0, 0, W, height);

  if (logo) ctx.drawImage(logo, PAD, 54, 50, 50);
  ctx.fillStyle = INK;
  fitText(ctx, "AirReps Studio", PAD + 66, 88, { max: 330, weight: 600, px: 27, minPx: 22 });
  ctx.fillStyle = card.demo ? "#f6cd82" : INK_2;
  fitText(ctx, card.heading, W - PAD, 88, { max: 500, weight: 500, px: 25, minPx: 19, align: "right" });

  ctx.fillStyle = INK;
  fitText(ctx, card.model, PAD, 182, { max: INNER, weight: 600, px: 46, minPx: 30 });
  card.facts.forEach(({ label, value }, i) => {
    const y = factsY + i * 42;
    ctx.fillStyle = INK_3;
    fitText(ctx, label, PAD, y, { max: 250, weight: 500, px: 25, minPx: 19 });
    ctx.fillStyle = INK_2;
    fitText(ctx, value, PAD + 270, y, { max: INNER - 270, weight: 500, px: 25, minPx: 18 });
  });

  ctx.beginPath();
  ctx.roundRect(PAD, boxY, INNER, boxH, 26);
  ctx.fillStyle = "rgba(240,180,76,0.09)";
  ctx.fill();
  ctx.strokeStyle = "rgba(240,180,76,0.34)";
  ctx.lineWidth = 1.5;
  ctx.stroke();
  ctx.fillStyle = "#f6cd82";
  fitText(ctx, card.kind, PAD + 32, boxY + 46, { max: INNER - 64, weight: 500, px: 25, minPx: 19 });
  font(ctx, 600, 40, -0.8);
  ctx.fillStyle = INK;
  title.forEach((line, i) => ctx.fillText(line, PAD + 32, boxY + 96 + i * 48));

  card.tested.forEach(({ test, result, from, source }, i) => {
    const y = listY + i * ROW;
    if (i > 0) {
      ctx.fillStyle = LINE;
      ctx.fillRect(PAD, y, INNER, 1);
    }
    ctx.fillStyle = INK_2;
    fitText(ctx, test, PAD, y + 36, { max: INNER * 0.5, weight: 500, px: 26, minPx: 19 });
    ctx.fillStyle = INK_3;
    fitText(ctx, from, PAD, y + 63, { max: INNER * 0.5, weight: 400, px: 21, minPx: 17 });
    ctx.fillStyle = source === "read" || source === "answer" ? INK : INK_3;
    fitText(ctx, result, W - PAD, y + 48, { max: INNER * 0.47, weight: 500, px: 26, minPx: 17, align: "right" });
  });

  font(ctx, 400, 23);
  ctx.fillStyle = INK_3;
  note.forEach((line, i) => ctx.fillText(line, PAD, noteY + i * 33));
  ctx.fillStyle = card.demo ? "#f6cd82" : INK_2;
  fitText(ctx, card.footer, PAD, height - 44, { max: INNER, weight: 500, px: 23, minPx: 17 });
  return canvas;
}
