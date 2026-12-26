/** Build-time configuration for the "Report a problem" feature. */

function env(name: string): string | undefined {
  try {
    const value = (import.meta.env as Record<string, unknown> | undefined)?.[name];
    return typeof value === "string" ? value : undefined;
  } catch {
    return undefined;
  }
}

/** Private intake Worker (`workers/reports`). Override with `VITE_REPORT_ENDPOINT` for local Worker dev. */
export const REPORT_ENDPOINT = env("VITE_REPORT_ENDPOINT") || "https://reports.airpodsreplicas.com";

/**
 * Cloudflare Turnstile site key (public by design). The check is "soft": a report
 * is still accepted when the widget cannot load. Set `VITE_TURNSTILE_SITE_KEY=`
 * (empty) to build without it.
 */
export const TURNSTILE_SITE_KEY = env("VITE_TURNSTILE_SITE_KEY") ?? "0x4AAAAAAGvCzltiUyI_LhEv";
