/**
 * Corpus generator script: writes the committed probe data
 * (corpus-data/<name>.f32, little-endian float32) and
 * corpus-data/manifest.json from corpus.ts. The committed data is
 * exactly this generator's output — regenerate and diff to audit:
 *
 *   npx esbuild dsp-emu/audio-loop/gen-corpus.ts --bundle \
 *     --platform=node --format=esm --outfile=/tmp/gen-corpus.mjs \
 *     && node /tmp/gen-corpus.mjs
 */
import { mkdirSync, writeFileSync } from "node:fs";
import { resolve } from "node:path";
import { corpusManifest, generateCorpus } from "./corpus";

// Run from the repo root (see header); argv[2] may override the dir.
const outDir = process.argv[2] ?? resolve(process.cwd(), "dsp-emu/audio-loop/corpus-data");
mkdirSync(outDir, { recursive: true });

for (const p of generateCorpus()) {
  const buf = Buffer.from(p.samples.buffer, p.samples.byteOffset, p.samples.byteLength);
  writeFileSync(resolve(outDir, `${p.name}.f32`), buf);
}
writeFileSync(resolve(outDir, "manifest.json"), JSON.stringify(corpusManifest(), null, 2) + "\n");
console.log(`wrote ${generateCorpus().length} probes to ${outDir}`);
