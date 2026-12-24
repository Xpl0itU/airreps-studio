import { use, type ComponentType } from "react";
import { reportLog } from "./report/sessionLog";

const text = (e: unknown) => (e instanceof Error ? e.message : String(e));

/** A part of Studio could not be fetched: offline, or replaced by a newer version. */
export class ViewLoadError extends Error {
  constructor(cause: unknown) {
    super(`Could not load a part of Studio: ${text(cause)}`);
    this.name = "ViewLoadError";
  }
}

/** Pauses before a failed download is tried again by itself. */
const RETRY_AFTER_MS = [1000, 4000];

/** Runs an `import()`, and again after a pause when it fails. */
export async function fetchPart<T>(load: () => Promise<T>): Promise<T> {
  for (let attempt = 0; ; attempt++) {
    try {
      return await load();
    } catch (e) {
      if (attempt === RETRY_AFTER_MS.length) {
        reportLog.error("part.load", text(e));
        throw new ViewLoadError(e);
      }
      await new Promise((done) => setTimeout(done, RETRY_AFTER_MS[attempt]));
      // If the browser stored a wrong answer under the file's name, every import gets that
      // again. Chromium names the file in the message.
      const file = /https?:\S+\.js/.exec(text(e))?.[0];
      await globalThis.studioBoot?.refetch(file ? [file] : []);
    }
  }
}

interface View {
  load: () => Promise<unknown>;
  forgetFailure: () => void;
}

const views: View[] = [];

/**
 * A view in its own file, so the start page doesn't wait for the flasher and the EQ.
 * `preloadViews()` fetches them all once the page is idle: from then on a deploy or a lost
 * connection can't take a section away from an open tab.
 *
 * `needsAll` is for the Firmware section. Nothing may wait for a download once a flash has
 * started, and a flash can lead to any other view (Home after the reconnect, the report form
 * after an error). So it opens only when every view is in memory; until then there is no
 * Install button, and if a file can't be had, the page says so instead.
 *
 * Not `React.lazy`: that remembers a failed download forever, so "Try again" could not work.
 */
export function lazyView<P extends object>(
  load: () => Promise<ComponentType<P>>,
  { needsAll = false } = {},
): ComponentType<P> {
  let Loaded: ComponentType<P> | null = null;
  let job: Promise<ComponentType<P>> | null = null;
  let failed = false;
  const self: View = {
    load: () => {
      job ??= Promise.all([
        fetchPart(load),
        ...(needsAll ? views.filter((v) => v !== self).map((v) => v.load()) : []),
      ]).then(
        ([component]) => (Loaded = component),
        (e) => {
          failed = true;
          throw e;
        },
      );
      return job;
    },
    forgetFailure: () => {
      if (failed) job = null;
      failed = false;
    },
  };
  views.push(self);
  return function LazyView(props: P) {
    const Component = Loaded ?? use(self.load() as Promise<ComponentType<P>>);
    return <Component {...props} />;
  };
}

/** Lets the views that failed to load be fetched again on their next render. */
export function retryFailedViews(): void {
  for (const view of views) view.forgetFailure();
}

/** Fetches every view that isn't here yet. Never rejects: a failed one is tried again later. */
export async function preloadViews(): Promise<void> {
  retryFailedViews();
  await Promise.allSettled(views.map((view) => view.load()));
}

/** Runs `preloadViews()` once the page has nothing better to do, and when internet is back. */
export function preloadViewsWhenIdle(): () => void {
  const run = () => void preloadViews();
  window.addEventListener("online", run);
  const idle = "requestIdleCallback" in window;
  const id = idle ? window.requestIdleCallback(run, { timeout: 4000 }) : window.setTimeout(run, 1500);
  return () => {
    window.removeEventListener("online", run);
    if (idle) window.cancelIdleCallback(id);
    else window.clearTimeout(id);
  };
}
