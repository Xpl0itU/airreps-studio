import fs from "node:fs";
import path from "node:path";

const COMMENTS = /\/\*[\s\S]*?\*\/|^\s*\/\/.*$/gm;

/** What a file needs before it can run. `import()` and `import type` are not in here. Names have "/" on Windows too. */
function staticImports(file: string): string[] {
  const code = fs.readFileSync(file, "utf8").replace(COMMENTS, "");
  return Array.from(code.matchAll(/^(?:import|export)\s(?!type\s)(?:[^"';]*?\sfrom\s+)?"(\.[^"]+)"/gm), (m) => m[1])
    .map((name) => path.posix.join(path.posix.dirname(file), name))
    .map((name) => [name, `${name}.ts`, `${name}.tsx`].find((f) => fs.existsSync(f) && fs.statSync(f).isFile()))
    .filter((f) => f !== undefined && /\.tsx?$/.test(f)) as string[];
}

/** Our own files that are loaded together with `file`, itself included. */
export function reachableFrom(file: string): Set<string> {
  const seen = new Set<string>();
  const visit = (f: string) => {
    if (seen.has(f)) return;
    seen.add(f);
    staticImports(f).forEach(visit);
  };
  visit(file);
  return seen;
}
