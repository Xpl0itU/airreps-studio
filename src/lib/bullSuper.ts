/** BullSuper official OTA version lookup endpoint (`Net.java` / `RequestInterface.java`). */
const BULLSUPER_OTA_BASE_URL = "http://43.138.251.38/upgrade";

/**
 * Derive BullSuper's `deviceType` & direct official OTA metadata URL from `VER=`.
 * Matches `OtaFragmentPresenter.java`: first 5 underscore-separated segments.
 */
export function getBullSuperOtaLookup(
  otaVersion: string | null | undefined,
): { deviceType: string; url: string } | null {
  if (!otaVersion) return null;
  const parts = otaVersion
    .trim()
    .split("_")
    .filter((s) => s.length > 0);
  if (parts.length < 5) return null;
  const deviceType = parts.slice(0, 5).join("_");
  return {
    deviceType,
    url: `${BULLSUPER_OTA_BASE_URL}?deviceType=${encodeURIComponent(deviceType)}&gray=`,
  };
}
