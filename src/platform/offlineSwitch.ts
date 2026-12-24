/**
 * The off switch of the offline copy. "off" publishes a worker that removes itself and
 * everything it saved, on every visitor's next visit, without reloading their page.
 *
 * Never delete sw.js from a deploy instead: browsers keep the old worker when they get a 404.
 * A second switch, for pages, is the `studio-offline` meta tag in index.html.
 */
export const OFFLINE_COPY: "on" | "off" = "on";

/** The caches of the offline copy: this, and a release id. Also in boot.js, which can't import. */
export const SAVED_COPY_PREFIX = "studio-shell-";
