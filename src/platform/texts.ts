/**
 * Splits every dictionary while building: what the start page and connecting can say comes with
 * the first screen, the rest arrives a moment later, before the first section opens. Nobody has
 * to sort texts by hand: a text belongs to the start when code that is loaded at the start
 * names it. See src/i18n/more.ts for the other end.
 */
import fs from "node:fs";
import path from "node:path";
import { normalizePath, type Plugin } from "vite";
import { reachableFrom } from "./modules";

type AllTexts = typeof import("./allTexts").ALL_TEXTS;

const FOLDER = "src/i18n";
/** `zh-more` is the rest of the Chinese dictionary. */
const MORE = "\0studio-texts/";
/** The name Vite has for a file: with "/" on Windows too. */
const moduleIdOf = (file: string) => normalizePath(path.resolve(file));

/** The keys this code names: written out, or put together as in t(`bar.${tab}`). */
export function keysNamedIn(code: string, keys: readonly string[]): Set<string> {
  const written = new Set(Array.from(code.matchAll(/["'`]([\w-]+(?:\.[\w-]+)+)["'`]/g), (m) => m[1]));
  const beginnings = Array.from(code.matchAll(/`((?:[\w-]+\.)+[\w-]*)\$\{/g), (m) => m[1]);
  return new Set(keys.filter((key) => written.has(key) || beginnings.some((beginning) => key.startsWith(beginning))));
}

export function keysOfTheStart(keys: readonly string[]): Set<string> {
  const files = [...reachableFrom("src/main.tsx")].filter((file) => path.posix.dirname(file) !== `${FOLDER}/parts`);
  // The dictionaries name every key there is.
  const dictionaries = new Set(Object.values(dictionaryFiles()));
  const code = files.filter((file) => !dictionaries.has(file)).map((file) => fs.readFileSync(file, "utf8"));
  return keysNamedIn(code.join("\n"), keys);
}

/** Language → its file, as locales.ts loads it. */
export function dictionaryFiles(): Record<string, string> {
  const locales = fs.readFileSync(path.join(FOLDER, "locales.ts"), "utf8");
  const loads = locales.matchAll(/^ {2}"?([\w-]+)"?: \{[^}]*?import\("\.\/([\w-]+)"\)/gm);
  return { en: `${FOLDER}/en.ts`, ...Object.fromEntries(Array.from(loads, (m) => [m[1], `${FOLDER}/${m[2]}.ts`])) };
}

export function splitTexts(readTexts: () => Promise<AllTexts>): Plugin {
  const code = new Map<string, string>();
  let more: string[] = [];
  return {
    name: "studio-texts",
    apply: "build",
    async buildStart() {
      const languages = await readTexts();
      const keys = Object.keys(languages[0].texts);
      const start = keysOfTheStart(keys);
      more = keys.filter((key) => !start.has(key));
      const files = dictionaryFiles();
      for (const { id, texts } of languages) {
        const file = files[id];
        const name = file && /^export const (\w+)/m.exec(fs.readFileSync(file, "utf8"))?.[1];
        if (!name) this.error(`${FOLDER}/locales.ts: no dictionary found for "${id}"`);
        const part = (which: Iterable<string>) =>
          JSON.stringify(Object.fromEntries(Array.from(which, (key) => [key, texts[key as keyof typeof texts]])));
        code.set(moduleIdOf(file), `export const ${name} = ${part(start)};`);
        code.set(`${MORE}${id}-more`, `export default ${part(more)};`);
      }
      const loads = languages.map(({ id }) => `${JSON.stringify(id)}: () => import(${JSON.stringify(`${MORE}${id}-more`)})`);
      code.set(moduleIdOf(`${FOLDER}/more.ts`), `export const MORE_TEXTS = { ${loads.join(", ")} };`);
    },
    resolveId: (id) => (id.startsWith(MORE) ? id : null),
    load: (id) => code.get(id) ?? null,
    generateBundle(_, bundle) {
      // Checked against what was really built: a missing text would show up as its bare key.
      const start = new Set<string>();
      const visit = (file: string) => {
        const chunk = bundle[file];
        if (chunk?.type !== "chunk" || start.has(file)) return;
        start.add(file);
        chunk.imports.forEach(visit);
      };
      for (const chunk of Object.values(bundle)) if (chunk.type === "chunk" && chunk.isEntry) visit(chunk.fileName);
      const built = Array.from(start, (file) => (bundle[file] as { code: string }).code).join("\n");
      const late = keysNamedIn(built, more);
      if (late.size) this.error(`The start needs texts that arrive later: ${[...late].join(", ")}`);
    },
  };
}

/** The rest of a language, which only its readers need. English is for everyone: logs are written in it. */
export const isOtherLanguage = (moduleId: string | null): boolean =>
  !!moduleId &&
  (moduleId.startsWith(MORE)
    ? moduleId !== `${MORE}en-more`
    : Object.values(dictionaryFiles()).some((file) => moduleId === moduleIdOf(file)));
