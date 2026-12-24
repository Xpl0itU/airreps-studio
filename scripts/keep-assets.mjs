/**
 * Run after the build, before a deploy: copies the scripts, styles and fonts of the last 30
 * days from the live site into dist/assets.
 *
 * A deploy replaces everything on the server. Someone who opened Studio before it, maybe with
 * earbuds connected, can still need a file of that version. Names in /assets/ carry a hash of
 * the content, so old and new files never collide.
 *
 * dist/old-assets.json is the memory between deploys: every file, its hash, and since when no
 * current version uses it. If the live site has none yet, this deploy is like any other.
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

export async function keepAssets({ site, dist, now = new Date(), fetch = globalThis.fetch, log = console.log }) {
  const folder = path.join(dist, "assets");
  const built = {};
  for (const name of await fs.readdir(folder)) built[name] = { sha256: sha256(await fs.readFile(path.join(folder, name))) };

  let previous = {};
  try {
    const response = await fetch(freshUrl(site, "old-assets.json"));
    if (response.ok) previous = readList(await response.json());
    else log(`No list on the live site (${response.status}): nothing to keep.`);
  } catch (e) {
    log(`The live site did not answer (${e.message}): nothing to keep.`);
  }

  const wanted = Object.entries(filesToKeep(previous, built, now));
  const kept = {};
  const fetchNext = async () => {
    for (let next = wanted.shift(); next; next = wanted.shift()) {
      const [name, file] = next;
      try {
        const response = await fetch(freshUrl(site, `assets/${name}`));
        const data = Buffer.from(await response.arrayBuffer());
        if (!response.ok || sha256(data) !== file.sha256) throw new Error(`answer ${response.status}, other content`);
        await fs.writeFile(path.join(folder, name), data);
        kept[name] = file;
      } catch (e) {
        log(`Not kept: ${name} (${e.message})`);
      }
    }
  };
  await Promise.all(Array.from({ length: PARALLEL }, fetchNext));
  await fs.writeFile(path.join(dist, "old-assets.json"), JSON.stringify({ files: { ...built, ...kept } }));
  log(`${Object.keys(built).length} files of this build, ${Object.keys(kept).length} kept from earlier ones.`);
  return kept;
}

if (import.meta.url === pathToFileURL(process.argv[1] ?? "").href) {
  await keepAssets({ site: process.argv[2] ?? "https://studio.airpodsreplicas.com/", dist: "dist" });
}
