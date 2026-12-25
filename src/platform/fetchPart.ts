import { reportLog } from "../report/sessionLog";

const text = (e: unknown) => (e instanceof Error ? e.message : String(e));

/** A part of Studio could not be fetched: offline, too slow, or replaced by a newer version. */
export class ViewLoadError extends Error {
  /** The download itself while the server has still not answered: it may arrive after all. */
  late: Promise<unknown> | null;

  constructor(cause: unknown, late: Promise<unknown> | null = null) {
    super(`Could not load a part of Studio: ${text(cause)}`);
    this.name = "ViewLoadError";
    this.late = late;
    const over = () => void (this.late = null);
    late?.then(over, over);
  }
}

/** How long one try waits for the server. A connection that broke down can stay silent forever. */
const PATIENCE_MS = 20_000;
/** Pauses before a failed download is tried again by itself. */
const RETRY_AFTER_MS = [1000, 4000];

async function inTime<T>(download: Promise<T>): Promise<T> {
  let timer: ReturnType<typeof setTimeout>;
  const silence = new Promise<never>((_, reject) => {
    timer = setTimeout(() => reject(new ViewLoadError(`no answer in ${PATIENCE_MS / 1000} s`, download)), PATIENCE_MS);
  });
  return Promise.race([download, silence]).finally(() => clearTimeout(timer));
}

/** Runs an `import()`, and again after a pause when it fails. Gives up when nothing comes back. */
export async function fetchPart<T>(load: () => Promise<T>): Promise<T> {
  for (let attempt = 0; ; attempt++) {
    try {
      return await inTime(load());
    } catch (e) {
      if (e instanceof ViewLoadError || attempt === RETRY_AFTER_MS.length) {
        reportLog.error("part.load", text(e));
        throw e instanceof ViewLoadError ? e : new ViewLoadError(e);
      }
      await new Promise((done) => setTimeout(done, RETRY_AFTER_MS[attempt]));
      // If the browser stored a wrong answer under the file's name, every import gets that
      // again. Chromium names the file in the message.
      const file = /https?:\S+\.js/.exec(text(e))?.[0];
      await globalThis.studioBoot?.refetch(file ? [file] : []);
    }
  }
}
