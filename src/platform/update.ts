import { APP_BUILD } from "./version";

export const CHECK_EVERY_MS = 30 * 60_000;

/**
 * Asks the server whether this page is still the current one. "unknown": it didn't answer, or
 * this is `vite dev`.
 */
export async function askForNewVersion(): Promise<"new" | "same" | "unknown"> {
  if (!APP_BUILD) return "unknown";
  try {
    const response = await fetch("./version.json", { cache: "no-store" });
    const { build } = (await response.json()) as { build?: unknown };
    if (!response.ok || typeof build !== "string") return "unknown";
    return build === APP_BUILD ? "same" : "new";
  } catch {
    return "unknown";
  }
}
