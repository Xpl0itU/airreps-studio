/**
 * Waveform Liquid Glass brand assets. The `?v=` suffix busts caches that still hold
 * the older AirPods artwork under the same filenames; bump it when the art changes.
 */
const V = "?v=wave2";

export const LOGO_96 = `./studio-logo-96.png${V}`;
export const LOGO_256 = `./studio-logo-256.png${V}`;
/** studio-logo-256.png with the five bars painted out; BrandMark draws the bars live. */
export const LOGO_BG = `./studio-logo-bg.png${V}`;
/** The five logo bars cut out with alpha (left → right), animated by BrandMark. */
export const LOGO_BARS = [0, 1, 2, 3, 4].map((i) => `./brand/bar-${i}.png${V}`);
