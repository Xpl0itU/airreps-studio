import { StudioError } from "../lib/say";

type OnProgress = (loaded: number, total: number) => void;

/** Download a bundled firmware with streaming progress (same-origin, no external host). */
export async function fetchWithProgress(url: string, onProgress: OnProgress): Promise<Uint8Array<ArrayBuffer>> {
  try {
    return await download(url, onProgress);
  } catch (e) {
    // No connection, or one that broke off: browsers only say "Failed to fetch", in English.
    if (e instanceof TypeError) throw new StudioError("fw.problem.offline");
    throw e;
  }
}

async function download(url: string, onProgress: OnProgress): Promise<Uint8Array<ArrayBuffer>> {
  const res = await fetch(url, { cache: "no-cache" });
  if (!res.ok) throw new StudioError("firmware.errLoadHttp", { status: res.status });
  const total = Number(res.headers.get("content-length")) || 0;
  if (!res.body) {
    const buf = new Uint8Array(await res.arrayBuffer());
    onProgress(buf.length, buf.length);
    return buf;
  }
  const reader = res.body.getReader();
  const chunks: Uint8Array[] = [];
  let loaded = 0;
  for (;;) {
    const { value, done } = await reader.read();
    if (done) break;
    if (value) {
      chunks.push(value);
      loaded += value.length;
      onProgress(loaded, total);
    }
  }
  const out = new Uint8Array(loaded);
  let o = 0;
  for (const c of chunks) {
    out.set(c, o);
    o += c.length;
  }
  return out;
}
