import { use, type ComponentType } from "react";
import { loadAllTexts } from "./i18n";
import { ViewLoadError, fetchPart } from "./platform/fetchPart";

interface View {
  load: () => Promise<unknown>;
  /** Its download got no answer, and still waits for one. */
  isStalled: () => boolean;
  forgetFailure: () => void;
}

const views: View[] = [];

/**
 * A view in its own file, so the start page doesn't wait for the flasher and the EQ. It opens
 * when its code and all texts are there.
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
  let failure: unknown = null;
  const self: View = {
    load: () => {
      job ??= Promise.all([
        fetchPart(load),
        loadAllTexts(),
        ...(needsAll ? views.filter((v) => v !== self).map((v) => v.load()) : []),
      ]).then(
        ([component]) => (Loaded = component),
        (e) => {
          failure = e;
          throw e;
        },
      );
      return job;
    },
    isStalled: () => failure instanceof ViewLoadError && failure.late !== null,
    forgetFailure: () => {
      if (failure) job = null;
      failure = null;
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
  // The browser joins a new import() to a download that still waits for its answer, however long.
  // Only this makes it ask again. It ends downloads, not the connection to the earbuds.
  if (views.some((view) => view.isStalled())) window.stop();
  for (const view of views) view.forgetFailure();
}

/** Fetches every view that isn't here yet. Never rejects: a failed one is tried again later. */
export async function preloadViews(): Promise<void> {
  for (const view of views) view.forgetFailure();
  await Promise.allSettled(views.map((view) => view.load()));
}

/** Runs `preloadViews()` once the page has nothing better to do, and when internet is back. */
export function preloadViewsWhenIdle(): () => void {
  const run = () => void preloadViews();
  const onOnline = () => {
    retryFailedViews();
    run();
  };
  window.addEventListener("online", onOnline);
  const idle = "requestIdleCallback" in window;
  const id = idle ? window.requestIdleCallback(run, { timeout: 4000 }) : window.setTimeout(run, 1500);
  return () => {
    window.removeEventListener("online", onOnline);
    if (idle) window.cancelIdleCallback(id);
    else window.clearTimeout(id);
  };
}
