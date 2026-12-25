/**
 * Keeps the answer to an update check for two minutes, so that many owners of the same model
 * cost the vendor one request. Firmware files are deliberately not kept: what gets flashed
 * always comes from the vendor's server.
 */

/** The parameters that change an answer. Others, such as the `mac` old sites send, are ignored. */
const KEY_PARAMS = {
  "/flycc/check": ["version", "chip", "project", "company", "module", "flashSize"],
  "/starfun/check": ["model", "version"],
  "/bullsuper/check": ["otaVersion"],
} as const;

export type CheckRoute = keyof typeof KEY_PARAMS;

export const CHECK_CACHE_CONTROL = "public, max-age=120";

export function isCheckRoute(pathname: string): pathname is CheckRoute {
  return Object.hasOwn(KEY_PARAMS, pathname);
}

function keyFor(route: CheckRoute, params: URLSearchParams): Request {
  const key = new URL(route, "https://ota.airpodsreplicas.com");
  for (const name of KEY_PARAMS[route]) {
    const value = params.get(name)?.trim();
    if (value) key.searchParams.set(name, value);
  }
  return new Request(key);
}

/** The kept answer, without any headers that depend on who asked. Null when there is none. */
export async function readKeptCheck(
  route: CheckRoute,
  params: URLSearchParams,
): Promise<Record<string, unknown> | null> {
  try {
    const hit = await caches.default.match(keyFor(route, params));
    return hit ? await hit.json() : null;
  } catch {
    return null; // A cache that doesn't answer must not stop the check.
  }
}

export async function keepCheck(
  route: CheckRoute,
  params: URLSearchParams,
  answer: Response,
): Promise<void> {
  const kept = new Response(await answer.text(), {
    headers: { "Content-Type": "application/json", "Cache-Control": CHECK_CACHE_CONTROL },
  });
  try {
    await caches.default.put(keyFor(route, params), kept);
  } catch (e) {
    console.warn(JSON.stringify({ event: "cache_put_failed", route, message: String(e) }));
  }
}
