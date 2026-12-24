/**
 * Which build this page is. It comes from a tag in index.html (`build.ts` fills it in), so a
 * release leaves the names of unchanged scripts alone and browsers keep what they have.
 */
const tag = globalThis.document?.querySelector<HTMLMetaElement>("meta[name=studio-version]");
const [version = "dev", commit = "-", build = ""] = tag?.content.split(" ") ?? [];

export const APP_VERSION = version;
export const APP_COMMIT = commit === "-" ? null : commit;
/** Same for two deploys of the same files. Empty in `vite dev`. */
export const APP_BUILD = build;
