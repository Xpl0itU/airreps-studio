/**
 * Who sent a request, as far as a rate limit needs to know. Used by both workers.
 *
 * Neither worker stores or logs an address: it only ever leaves here as a hash that changes
 * every day.
 */

/**
 * The part of an address that belongs to one customer. An IPv6 customer gets at least a whole
 * /64 and can pick a new address in it for every request, so the /64 is what has to be counted.
 */
export function senderGroup(ip: string): string {
  if (!ip.includes(":")) return ip;
  const mapped = /^::ffff:(\d{1,3}(?:\.\d{1,3}){3})$/i.exec(ip);
  if (mapped) return mapped[1];
  const [head, tail] = ip.split("::");
  const left = head ? head.split(":") : [];
  const right = tail ? tail.split(":") : [];
  const gap = tail === undefined ? 0 : Math.max(0, 8 - left.length - right.length);
  const network = [...left, ...new Array<string>(gap).fill("0"), ...right].slice(0, 4);
  return `${network.map((group) => Number.parseInt(group, 16).toString(16)).join(":")}::/64`;
}

/** Counter key for the sender of `request` on `day` (`YYYY-MM-DD`). */
export async function senderKey(request: Request, salt: string, day: string): Promise<string> {
  const group = senderGroup(request.headers.get("CF-Connecting-IP") ?? "unknown");
  const digest = await crypto.subtle.digest(
    "SHA-256",
    new TextEncoder().encode(`${salt}|${day}|${group}`),
  );
  return [...new Uint8Array(digest).slice(0, 16)]
    .map((b) => b.toString(16).padStart(2, "0"))
    .join("");
}
