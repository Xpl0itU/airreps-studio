/** One StarFun login, kept for a few minutes, instead of a new login for every check. */

const LOGIN_URL = "https://ota.starfun.fun/api/v1/authentication/user";
/** The server doesn't say how long a login lasts. A refused one is replaced at once (`renew`). */
const KEEP_MS = 10 * 60_000;

/** Reads a bounded response body, see `readBoundedText` in index.ts. */
type ReadText = (response: Response) => Promise<string>;

/** Lives as long as this worker instance. It is the same login for every visitor. */
let current: { token: string; until: number } | null = null;

export async function starfunToken(options: {
  authBody: string;
  timeoutMs: number;
  readText: ReadText;
  /** The server refused the login we had. */
  renew?: boolean;
}): Promise<string> {
  if (options.renew) current = null;
  if (current && Date.now() < current.until) return current.token;
  const res = await fetch(LOGIN_URL, {
    method: "POST",
    headers: { "Content-Type": "application/json; charset=utf-8" },
    body: options.authBody,
    redirect: "manual",
    signal: AbortSignal.timeout(options.timeoutMs),
  });
  if (!res.ok) throw new Error(`login returned HTTP ${res.status}`);
  const { tokenId } = JSON.parse(await options.readText(res)) as { tokenId?: unknown };
  if (typeof tokenId !== "string" || !tokenId) throw new Error("login answer has no token");
  current = { token: tokenId, until: Date.now() + KEEP_MS };
  return tokenId;
}
