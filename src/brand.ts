/**
 * Waveform Liquid Glass brand assets. Imported, so every file gets a name from its content
 * and the one-year cache that comes with it.
 */
import bar0 from "./platform/brand/bar-0.webp";
import bar1 from "./platform/brand/bar-1.webp";
import bar2 from "./platform/brand/bar-2.webp";
import bar3 from "./platform/brand/bar-3.webp";
import bar4 from "./platform/brand/bar-4.webp";
import logo128 from "./platform/brand/logo-128.webp";
import logo256 from "./platform/brand/logo-256.webp";
import logoNoBars from "./platform/brand/logo-256-no-bars.webp";

/** For the header: sharp up to 42 px on a 3x screen. */
export const LOGO_128 = logo128;
/** For drawings that are saved or shared as a picture. */
export const LOGO_256 = logo256;
/** The logo with the five bars painted out; BrandMark draws the bars live. */
export const LOGO_BG = logoNoBars;
/** The five logo bars cut out with alpha (left → right), animated by BrandMark. */
export const LOGO_BARS = [bar0, bar1, bar2, bar3, bar4];
