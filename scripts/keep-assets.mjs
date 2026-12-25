/**
 * Run after the build, before a deploy: copies the scripts, styles and fonts of the last 30
 * days from the live site into dist/assets.
 *
 * A deploy replaces everything on the server. Someone who opened Studio before it, maybe with
 * earbuds connected, can still need a file of that version. Names in /assets/ carry a hash of
 * the content, so old and new files never collide.
 *
 * dist/old-assets.json is the memory between deploys: every file, its hash, and since when no
 * current version uses it. What is left out of it once is lost for good. So when the live site
 * can't be read this fails, and the site stays as it is. `--start-over` deploys without the
 * old files.
 */
import { createHash, randomUUID } from "node:crypto";
import fs from "node:fs/promises";
import path from "node:path";
import { pathToFileURL } from "node:url";

export const KEEP_DAYS = 30;
/** Pages allows 20,000 files in a deploy. Newest are kept first. */
export const MAX_KEPT = 3000;
const PARALLEL = 16;
const DAY_MS = 86_400_000;
/** Pauses before a request is sent again. */
const RETRY_AFTER_MS = [2000, 5000, 15_000];
const PATIENCE_MS = 30_000;

const sha256 = (data) => createHash("sha256").update(data).digest("hex");

/**
 * @typedef {{ sha256: string, unusedSince?: string }} Asset
 * @param {Record<string, Asset>} previous the list of the version that is live now
 * @param {Record<string, Asset>} built the files of this build
 * @param {Date} now
 * @returns {Record<string, Asset>} the old files to keep, newest first
 */
export function filesToKeep(previous, built, now) {
  const today = now.toISOString();
  return Object.fromEntries(
    Object.entries(previous)
      .filter(([name]) => !(name in built))
      .map(([name, file]) => [name, { sha256: file.sha256, unusedSince: file.unusedSince ?? today }])
      .filter(([, { unusedSince }]) => now.getTime() - Date.parse(unusedSince) < KEEP_DAYS * DAY_MS)
      .sort(([, a], [, b]) => b.unusedSince.localeCompare(a.unusedSince))
      .slice(0, MAX_KEPT),
  );
}

/** The live site must not decide where files are written. */
export function readList(json) {
  const files = json?.files ?? {};
  return Object.fromEntries(
    Object.entries(files).filter(
      ([name, file]) => /^[\w.-]+$/.test(name) && !name.startsWith(".") && /^[0-9a-f]{64}$/.test(file?.sha256),
    ),
  );
}

/** Never a plain address: an answer in the middle of a deploy would be cached for a year. */
const freshUrl = (site, file) => new URL(`${file}?fresh=${randomUUID()}`, site);

const pause = (ms) => new Promise((done) => setTimeout(done, ms));

/**
 * Downloads a file of the live site. `read` turns it into the result, or null if it is not the
 * right file. Resolves to null when the site does not have it, throws when it can't be asked.
 */
async function download(url, read, { fetch, wait }) {
  for (let attempt = 0; ; attempt++) {
    let problem = null;
    try {
      const response = await fetch(url, { signal: AbortSignal.timeout(PATIENCE_MS) });
      const result = response.ok ? read(Buffer.from(await response.arrayBuffer())) : null;
      if (result !== null) return result;
      if (!response.ok && response.status !== 404) problem = `answer ${response.status}`;
    } catch (e) {
      problem = e.message;
    }
    if (attempt === RETRY_AFTER_MS.length) {
      if (problem) throw new Error(`Could not read ${url.pathname} from the live site: ${problem}`);
      return null;
    }
    await wait(RETRY_AFTER_MS[attempt]);
  }
}

export async function keepAssets({
  site,
  dist,
  startOver = false,
  now = new Date(),
  fetch = globalThis.fetch,
  wait = pause,
  log = console.log,
}) {
  const folder = path.join(dist, "assets");
  const built = {};
  for (const name of await fs.readdir(folder)) built[name] = { sha256: sha256(await fs.readFile(path.join(folder, name))) };

  const previous = startOver
    ? null
    : await download(freshUrl(site, "old-assets.json"), (data) => readList(JSON.parse(data)), { fetch, wait });
  if (!previous) log("No list of earlier files: nothing to keep.");

  const wanted = Object.entries(filesToKeep(previous ?? {}, built, now));
  const kept = {};
  const fetchNext = async () => {
    for (let next = wanted.shift(); next; next = wanted.shift()) {
      const [name, file] = next;
      const right = (data) => (sha256(data) === file.sha256 ? data : null);
      const data = await download(freshUrl(site, `assets/${name}`), right, { fetch, wait });
      if (!data) {
        log(`Not kept, no longer on the live site: ${name}`);
        continue;
      }
      await fs.writeFile(path.join(folder, name), data);
      kept[name] = file;
    }
  };
  await Promise.all(Array.from({ length: PARALLEL }, fetchNext));
  await fs.writeFile(path.join(dist, "old-assets.json"), JSON.stringify({ files: { ...built, ...kept } }));
  log(`${Object.keys(built).length} files of this build, ${Object.keys(kept).length} kept from earlier ones.`);
  return kept;
}

if (import.meta.url === pathToFileURL(process.argv[1] ?? "").href) {
  await keepAssets({
    site: "https://studio.airpodsreplicas.com/",
    dist: "dist",
    startOver: process.argv.includes("--start-over"),
  });
}
