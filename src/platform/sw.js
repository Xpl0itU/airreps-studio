/*
 * Studio without internet. `build.ts` fills in the list of files and their hashes.
 *
 * It must never hold anyone on an old or broken version:
 * - The page itself always comes from the server; the saved copy only opens when the server
 *   can't be reached, fails, or stays silent for four seconds.
 * - Other files are answered from the copy only under their exact hashed name.
 * - A release is saved whole, every file checked against its hash, or not at all.
 * - It never touches firmware, the version check, or other servers.
 * - It never reloads a page. The off switch is in offlineSwitch.ts.
 */
const PREFIX = "__PREFIX__";
const CACHE = PREFIX + "__RELEASE__";
/** [address, hash, 1 if only saved when this browser already has it (other languages)] */
const FILES = __FILES__;
const PAGE_TIMEOUT_MS = 4000;
const FILE_TIMEOUT_MS = 3000;

const absolute = (path) => new URL(path, self.registration.scope).href;
const PAGE = absolute("./");
const COMPLETE = absolute("./__complete");
/** Address of every file of this release → its hash. */
const known = new Map(FILES.map(([path, integrity]) => [absolute(path), integrity]));
const isHashed = (url) => url.startsWith(absolute("./assets/"));

self.addEventListener("install", (event) => event.waitUntil(install()));
self.addEventListener("activate", (event) => event.waitUntil(activate()));

async function install() {
  const cache = await caches.open(CACHE);
  try {
    await Promise.all(FILES.map(([path, integrity, optional]) => save(cache, absolute(path), integrity, optional)));
    await cache.put(COMPLETE, new Response(String(Date.now())));
  } catch (error) {
    await caches.delete(CACHE);
    throw error;
  }
  await self.skipWaiting();
}

async function save(cache, url, integrity, optional) {
  const earlier = isHashed(url) && (await caches.match(url));
  if (earlier) return cache.put(url, earlier);
  // What the page just loaded is still in the browser's own cache. Not `cache: "reload"`: that
  // would store a wrong answer there too, for a year.
  let response = await fetch(url, { integrity, cache: "only-if-cached", mode: "same-origin" }).catch(() => null);
  if (!response?.ok) {
    if (optional) return;
    response = await fetch(url, { integrity, cache: "no-store" });
  }
  if (!response.ok || response.redirected) throw new Error(`${url}: ${response.status}`);
  if (url === PAGE) response = await markAsSaved(response);
  await cache.put(url, response);
}

/** Tells the page that it is the saved copy, so that it can say so. */
async function markAsSaved(response) {
  const html = await response.text();
  const headers = new Headers(response.headers);
  // They describe the answer as it travelled, not this text.
  headers.delete("content-encoding");
  headers.delete("content-length");
  return new Response(html.replace("<head>", '<head><meta name="studio-saved-copy">'), { headers });
}

/** Keeps the newest two releases: an open tab may still need a file of the previous one. */
async function activate() {
  const releases = [];
  for (const name of await caches.keys()) {
    if (!name.startsWith(PREFIX)) continue;
    const complete = await (await caches.open(name)).match(COMPLETE);
    releases.push({ name, savedAt: complete ? Number(await complete.text()) : 0 });
  }
  releases.sort((a, b) => b.savedAt - a.savedAt);
  await Promise.all(releases.slice(2).map(({ name }) => caches.delete(name)));
  await self.clients.claim();
}

/** Not `caches.open`: that would make an empty copy again after the copy was removed. */
const saved = async (url) => (await caches.match(url, { cacheName: CACHE })) ?? caches.match(url);

/** The server's answer, or nothing when it doesn't come in time. */
async function fromServer(request, timeoutMs) {
  const controller = new AbortController();
  const timer = setTimeout(() => controller.abort(), timeoutMs);
  try {
    return await fetch(request, { signal: controller.signal });
  } catch {
    return null;
  } finally {
    clearTimeout(timer);
  }
}

self.addEventListener("fetch", (event) => {
  const { request } = event;
  if (request.method !== "GET") return;
  const { origin, pathname } = new URL(request.url);
  const url = origin + pathname;
  if (origin !== self.location.origin || pathname.includes("/firmware/")) return;
  if (request.mode === "navigate") {
    if (url === PAGE) event.respondWith(page(request));
  } else if (isHashed(url)) {
    event.respondWith(hashedFile(request, url));
  } else if (known.has(url)) {
    event.respondWith(plainFile(request, url));
  }
});

async function page(request) {
  const response = await fromServer(request, PAGE_TIMEOUT_MS);
  if (response && response.status < 500) return response;
  return (await saved(PAGE)) ?? response ?? Response.error();
}

async function hashedFile(request, url) {
  if (known.has(url)) {
    const copy = await saved(url);
    if (copy) return copy;
    // A language picked after the release was saved: save it now. Unless the copy was removed:
    // until its last page is closed, a worker that was sent away still answers.
    if (await caches.has(CACHE)) await save(await caches.open(CACHE), url, known.get(url)).catch(() => {});
    return (await saved(url)) ?? fetch(request);
  }
  // Of another release: an open tab from before an update, or a newer page.
  const response = await fetch(request).catch(() => null);
  if (response?.ok) return response;
  return (await caches.match(url)) ?? response ?? Response.error();
}

async function plainFile(request, url) {
  const response = await fromServer(request, FILE_TIMEOUT_MS);
  if (response?.ok) return response;
  return (await saved(url)) ?? response ?? Response.error();
}
