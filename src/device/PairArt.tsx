import { Glyph } from "../components/Earbuds";
import type { DeviceView } from "../deviceView";

/** The render of a Pro earbud. It shows the left one; mirrored it is the right one. */
export const PRO_BUD_ART = "./buds/pro-bud.webp";

/** True when the render looks like this pair. Everything else gets its line drawing. */
export function hasProArt(view: DeviceView): boolean {
  return view.iconSvg.endsWith("/airpods-pro.svg") && (view.model !== null || view.chipset === "bluetrum");
}

/** Both earbuds, or the glyph of the model where there is no render. Decorative. */
export function PairArt({ view, height }: { view: DeviceView; height: number }) {
  if (!hasProArt(view)) {
    return <Glyph src={view.iconSvg} width={height * 1.1} height={height * 0.86} className="text-[#e9e9ec]" />;
  }
  const width = Math.round(height * (212 / 315));
  const bud = "h-full w-auto select-none drop-shadow-[0_8px_16px_rgb(0_0_0/0.5)]";
  return (
    <span aria-hidden className="flex flex-none gap-[4%]" style={{ height }}>
      <img src={PRO_BUD_ART} alt="" width={width} height={height} draggable={false} className={bud} />
      <img src={PRO_BUD_ART} alt="" width={width} height={height} draggable={false} className={`${bud} -scale-x-100`} />
    </span>
  );
}
