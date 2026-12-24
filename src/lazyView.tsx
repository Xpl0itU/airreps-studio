import { use, type ComponentType } from "react";

/** A part of Studio could not be fetched: offline, or replaced by a newer version. */
export class ViewLoadError extends Error {
  constructor(cause: unknown) {
    super(`Could not load a part of Studio: ${cause instanceof Error ? cause.message : String(cause)}`);
    this.name = "ViewLoadError";
  }
}

const views: { load: () => Promise<unknown>; forgetFailure: () => void }[] = [];

/**
 * A view in its own file, so the start page doesn't wait for the flasher and the EQ.
 * `preloadViews()` fetches them all once the page is idle: from then on a deploy or a lost
 * connection can't take a section away from an open tab, least of all during a flash.
 *
 * Not `React.lazy`: that remembers a failed download forever, so "Try again" could not work.
 */
export function lazyView<P extends object>(load: () => Promise<ComponentType<P>>): ComponentType<P> {
  let View: ComponentType<P> | null = null;
  let job: Promise<ComponentType<P>> | null = null;
  let failed = false;
  const once = () => {
    job ??= load().then(
      (component) => (View = component),
      (e) => {
        failed = true;
        throw new ViewLoadError(e);
      },
    );
    return job;
  };
  views.push({
    load: once,
    forgetFailure: () => {
      if (failed) job = null;
      failed = false;
    },
  });
  return function LazyView(props: P) {
    const Loaded = View ?? use(once());
    return <Loaded {...props} />;
  };
}

/** Fetches every view that isn't here yet. Never rejects: a failed one is tried again later. */
export async function preloadViews(): Promise<void> {
  for (const view of views) view.forgetFailure();
  await Promise.allSettled(views.map((view) => view.load()));
}

/** Lets the views that failed to load be fetched again on their next render. */
export function retryFailedViews(): void {
  for (const view of views) view.forgetFailure();
}

/** Runs `preloadViews()` once the page has nothing better to do. */
export function preloadViewsWhenIdle(): () => void {
  const run = () => void preloadViews();
  if ("requestIdleCallback" in window) {
    const id = window.requestIdleCallback(run, { timeout: 4000 });
    return () => window.cancelIdleCallback(id);
  }
  const id = setTimeout(run, 1500);
  return () => clearTimeout(id);
}
