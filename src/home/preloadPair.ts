const PICTURES = ["pro", "airpods", "airpods-max"];

/** Kept, so that the browser does not drop a picture before Home shows it. */
let pictures: HTMLImageElement[] = [];

/**
 * Fetches what Home shows as it opens: the earbuds slide in once, and an empty ring would miss
 * them. Nothing waits for this, and what fails is fetched again by Home itself.
 */
export function preloadPair(): void {
  if (pictures.length > 0) return;
  pictures = PICTURES.map((name) => {
    const image = new Image();
    image.src = `./buds/${name}.webp`;
    return image;
  });
  // The battery levels.
  document.fonts?.load('500 14px "Geist Mono"').catch(() => {});
}
